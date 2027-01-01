/*
  +----------------------------------------------------------------------+
  | Copyright 2026 Adrián Morelos                                        |
  +----------------------------------------------------------------------+
  | This source file is subject to the Apache License 2.0 that is        |
  | bundled with this package in the file LICENSE, and is available      |
  | through the World Wide Web at                                        |
  | <https://www.apache.org/licenses/LICENSE-2.0>.                       |
  |                                                                      |
  | SPDX-License-Identifier: Apache-2.0                                  |
  +----------------------------------------------------------------------+
  | Author: Adrián Morelos <https://github.com/adrian-tech-enthusiast>   |
  +----------------------------------------------------------------------+
*/

/**
 * @file bit_unit_tests.c
 * @brief The tests of the functions of the bits of a word.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <test.h>
#include "../include/num.h"
#include "bit_unit_tests.h"

/**
 * The most places by which the tests turn a word: more than two whole turns of 64.
 */
#define MOST_PLACES 130

/**
 * Turn a word of 64 bits by one place after the other, and compare each time. A shift by all 64
 * places isn't defined in C, and gives the right word on many machines: only the sanitizers
 * notice one.
 *
 * @return int
 *   The number of failures.
 */
static int check_left_turns(void) {
  uint64_t start = UINT64_C(0x8123456789ABCDEF);
  uint64_t expected = start;
  size_t wrong_count = 0;
  for (size_t i = 0; i <= MOST_PLACES; i++) {
    uint64_t turned = num_rotate_left64(start, i);
    wrong_count += (turned != expected) ? 1 : 0;
    uint64_t top_bit = expected >> 63;
    expected = (expected << 1) | top_bit;
  }
  uint64_t by_a_byte = num_rotate_left64(start, 8);
  int failure_count = unit_test_report("num_rotate_left64()", by_a_byte == UINT64_C(0x23456789ABCDEF81), "by 8 places");
  return failure_count + unit_test_report("num_rotate_left64()", wrong_count == 0, "by 0 to 130 places, the same as one place after the other");
}

/**
 * Turn a word of 32 bits by one place after the other, and compare each time. Only the
 * sanitizers notice a shift by all 32 places, as with the 64 above.
 *
 * @return int
 *   The number of failures.
 */
static int check_right_turns(void) {
  uint32_t start = UINT32_C(0x81234567);
  uint32_t expected = start;
  size_t wrong_count = 0;
  for (size_t i = 0; i <= MOST_PLACES; i++) {
    uint32_t turned = num_rotate_right32(start, i);
    wrong_count += (turned != expected) ? 1 : 0;
    uint32_t bottom_bit = expected & 1;
    expected = (expected >> 1) | (bottom_bit << 31);
  }
  uint32_t by_a_byte = num_rotate_right32(start, 8);
  int failure_count = unit_test_report("num_rotate_right32()", by_a_byte == UINT32_C(0x67812345), "by 8 places");
  return failure_count + unit_test_report("num_rotate_right32()", wrong_count == 0, "by 0 to 130 places, the same as one place after the other");
}

/**
 * What the SplitMix64 generator gives with the seed 1234567. Its state grows by one constant
 * before each number, and the number is the mixed state.
 */
static const uint64_t known_numbers[] = {
  UINT64_C(6457827717110365317),
  UINT64_C(3203168211198807973),
  UINT64_C(9817491932198370423),
  UINT64_C(4593380528125082431),
  UINT64_C(16408922859458223821),
};

/**
 * Mix the states of the generator.
 *
 * @return int
 *   The number of failures.
 */
static int check_mixed_words(void) {
  uint64_t state = 1234567;
  size_t wrong_count = 0;
  for (size_t i = 0; i < sizeof(known_numbers) / sizeof(known_numbers[0]); i++) {
    state = state + UINT64_C(0x9E3779B97F4A7C15);
    uint64_t mixed = num_mix64(state);
    wrong_count += (mixed != known_numbers[i]) ? 1 : 0;
  }
  uint64_t mixed_zero = num_mix64(0);
  int failure_count = unit_test_report("num_mix64()", wrong_count == 0, "the first numbers of SplitMix64");
  return failure_count + unit_test_report("num_mix64()", mixed_zero == 0, "0 stays 0");
}

/**
 * Take the numbers of the generator one after the other, and each of them alone.
 *
 * @return int
 *   The number of failures.
 */
static int check_generator(void) {
  uint64_t seed = 1234567;
  uint64_t state = seed;
  size_t wrong_count = 0;
  size_t wrong_place_count = 0;
  for (size_t i = 0; i < sizeof(known_numbers) / sizeof(known_numbers[0]); i++) {
    uint64_t number = num_next_splitmix64(&state);
    wrong_count += (number != known_numbers[i]) ? 1 : 0;
    uint64_t place = seed + (uint64_t)i * NUM_SPLITMIX64_STEP;
    uint64_t number_alone = num_next_splitmix64(&place);
    wrong_place_count += (number_alone != known_numbers[i] || place != state) ? 1 : 0;
  }
  int failure_count = unit_test_report("num_next_splitmix64()", wrong_count == 0, "the known numbers, one after the other");
  failure_count += unit_test_report("num_next_splitmix64()", wrong_place_count == 0, "each known number alone, with the step");

  // The state of 0 is one like every other, and a sum above the largest number begins at 0 again.
  uint64_t zero_state = 0;
  uint64_t zero_number = num_next_splitmix64(&zero_state);
  failure_count += unit_test_report("num_next_splitmix64()", zero_number == UINT64_C(0xE220A8397B1DCDAF), "the first number for the seed 0");
  uint64_t last_state = 0 - NUM_SPLITMIX64_STEP;
  uint64_t last_number = num_next_splitmix64(&last_state);
  return failure_count + unit_test_report("num_next_splitmix64()", last_state == 0 && last_number == 0, "the state begins at 0 again");
}

/** {@inheritdoc} */
int run_bit_unit_tests(void) {
  int failure_count = check_left_turns();
  failure_count += check_right_turns();
  failure_count += check_mixed_words();
  failure_count += check_generator();
  return (failure_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
