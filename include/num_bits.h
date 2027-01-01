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
 * @file num_bits.h
 * @brief The bits of a word: turn them, mix them.
 */

#ifndef NUM_BITS_H
#define NUM_BITS_H

#include <stddef.h>
#include <stdint.h>

/**
 * Turn the bits of a word of 64 bits to the left. What leaves it at the top comes in at the
 * bottom.
 *
 * @param uint64_t word
 *   The word.
 * @param size_t bit_count
 *   By how many places. A whole turn of 64 changes nothing.
 *
 * @return uint64_t
 *   The turned word.
 */
static inline uint64_t num_rotate_left64(uint64_t word, size_t bit_count) {
  size_t left_count = bit_count % 64;
  size_t right_count = (64 - left_count) % 64; // A shift by all 64 places isn't defined in C.
  return (word << left_count) | (word >> right_count);
}

/**
 * Turn the bits of a word of 32 bits to the right. What leaves it at the bottom comes in at
 * the top.
 *
 * @param uint32_t word
 *   The word.
 * @param size_t bit_count
 *   By how many places. A whole turn of 32 changes nothing.
 *
 * @return uint32_t
 *   The turned word.
 */
static inline uint32_t num_rotate_right32(uint32_t word, size_t bit_count) {
  size_t right_count = bit_count % 32;
  size_t left_count = (32 - right_count) % 32; // A shift by all 32 places isn't defined in C.
  return (word >> right_count) | (word << left_count);
}

/**
 * Mix the bits of a word of 64 bits, so that two words with one different bit give words with
 * about half of their bits different. Two different words never give the same one.
 *
 * The shifts and the factors are David Stafford's Mix13, and Vigna's generator SplitMix64 ends
 * with this function: num_next_splitmix64() is the whole step. It isn't a hash that keeps a secret.
 *
 * @see https://zimbry.blogspot.com/2011/09/better-bit-mixing-improving-on.html
 *   David Stafford, Better Bit Mixing (2011): the row Mix13 of the table.
 * @see https://prng.di.unimi.it/splitmix.c
 *   Sebastiano Vigna, SplitMix64 (2015): next() after the first line.
 * @see https://doi.org/10.1145/2714064.2660195
 *   Guy L. Steele Jr., Doug Lea and Christine H. Flood, Fast Splittable Pseudorandom Number
 *   Generators (2014): mix64variant13() in figure 16, which they take from Stafford. Their
 *   generator makes its numbers with another function, mix64().
 *
 * @param uint64_t word
 *   The word.
 *
 * @return uint64_t
 *   The mixed word; 0 for 0.
 */
static inline uint64_t num_mix64(uint64_t word) {
  uint64_t mixed = word;
  mixed = (mixed ^ (mixed >> 30)) * UINT64_C(0xBF58476D1CE4E5B9);
  mixed = (mixed ^ (mixed >> 27)) * UINT64_C(0x94D049BB133111EB);
  return mixed ^ (mixed >> 31);
}

/**
 * What SplitMix64 adds to its state before each number: 2^64 divided by the golden ratio, as an
 * odd number. A program that needs the number at one place alone adds the step so many times:
 *
 *   uint64_t state = seed + index * NUM_SPLITMIX64_STEP;
 *   uint64_t number = num_next_splitmix64(&state);
 */
#define NUM_SPLITMIX64_STEP UINT64_C(0x9E3779B97F4A7C15)

/**
 * Give the next number of the generator SplitMix64: the state grows by one step, and the number is
 * the mixed state.
 *
 * Each state gives another number, and all of them come once before the first one comes again. It
 * makes the seeds of a larger generator out of one number, for example. It isn't a generator that
 * keeps a secret: whoever sees one number knows all others.
 *
 * @see https://prng.di.unimi.it/splitmix.c
 *   Sebastiano Vigna, SplitMix64 (2015): next().
 * @see https://doi.org/10.1145/2714064.2660195
 *   Guy L. Steele Jr., Doug Lea and Christine H. Flood, Fast Splittable Pseudorandom Number
 *   Generators (2014): the generator with one fixed step. They mix with another function.
 *
 * @param uint64_t *state
 *   The state, which belongs to the caller. It begins as the seed, and any number is one.
 *
 * @return uint64_t
 *   The number.
 */
static inline uint64_t num_next_splitmix64(uint64_t *state) {
  *state += NUM_SPLITMIX64_STEP;
  return num_mix64(*state);
}

#endif // NUM_BITS_H
