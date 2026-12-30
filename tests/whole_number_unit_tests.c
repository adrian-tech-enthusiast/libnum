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
 * @file whole_number_unit_tests.c
 * @brief The tests of the functions of whole numbers.
 */

#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <test.h>
#include "../include/num.h"
#include "whole_number_unit_tests.h"

/**
 * Two sizes, with what the functions of two sizes give.
 */
struct pair_case {

  /**
   * What is special about them.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The one size.
   *
   * @var size_t first.
   */
  size_t first;

  /**
   * The other one.
   *
   * @var size_t second.
   */
  size_t second;

  /**
   * The smaller one.
   *
   * @var size_t smaller.
   */
  size_t smaller;

  /**
   * The larger one.
   *
   * @var size_t larger.
   */
  size_t larger;

  /**
   * Their greatest common divisor.
   *
   * @var size_t divisor.
   */
  size_t divisor;
};

/**
 * The pairs. No two answers of one pair are the same where they can differ.
 */
static const struct pair_case pair_cases[] = {
  {.name = "12 and 18", .first = 12, .second = 18, .smaller = 12, .larger = 18, .divisor = 6},
  {.name = "18 and 12", .first = 18, .second = 12, .smaller = 12, .larger = 18, .divisor = 6},
  {.name = "7 and 13, without a common divisor", .first = 7, .second = 13, .smaller = 7, .larger = 13, .divisor = 1},
  {.name = "5 and 15, where one divides the other", .first = 5, .second = 15, .smaller = 5, .larger = 15, .divisor = 5},
  {.name = "9 and 9", .first = 9, .second = 9, .smaller = 9, .larger = 9, .divisor = 9},
  {.name = "1 and 8", .first = 1, .second = 8, .smaller = 1, .larger = 8, .divisor = 1},
  {.name = "0 and 5", .first = 0, .second = 5, .smaller = 0, .larger = 5, .divisor = 5},
  {.name = "5 and 0", .first = 5, .second = 0, .smaller = 0, .larger = 5, .divisor = 5},
  {.name = "0 and 0", .first = 0, .second = 0, .smaller = 0, .larger = 0, .divisor = 0},
  {.name = "the largest size and 3", .first = SIZE_MAX, .second = 3, .smaller = 3, .larger = SIZE_MAX, .divisor = 3},
  {.name = "the largest size and the one below", .first = SIZE_MAX, .second = SIZE_MAX - 1, .smaller = SIZE_MAX - 1, .larger = SIZE_MAX, .divisor = 1},
  {.name = "the largest size twice", .first = SIZE_MAX, .second = SIZE_MAX, .smaller = SIZE_MAX, .larger = SIZE_MAX, .divisor = SIZE_MAX},
};

/**
 * Compare each two sizes, and find their greatest common divisor.
 *
 * @return int
 *   The number of failures.
 */
static int check_pairs(void) {
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(pair_cases) / sizeof(pair_cases[0]); i++) {
    const struct pair_case *test = &pair_cases[i];
    size_t smaller = num_smaller_size(test->first, test->second);
    size_t larger = num_larger_size(test->first, test->second);
    size_t divisor = num_greatest_common_divisor(test->first, test->second);
    failure_count += unit_test_report("num_smaller_size()", smaller == test->smaller, test->name);
    failure_count += unit_test_report("num_larger_size()", larger == test->larger, test->name);
    failure_count += unit_test_report("num_greatest_common_divisor()", divisor == test->divisor, test->name);
  }
  return failure_count;
}

/**
 * A size and two others.
 */
struct size_range_case {

  /**
   * How they stand.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The size.
   *
   * @var size_t size.
   */
  size_t size;

  /**
   * The smallest size that is allowed.
   *
   * @var size_t smallest.
   */
  size_t smallest;

  /**
   * The largest one.
   *
   * @var size_t largest.
   */
  size_t largest;

  /**
   * Whether the size stands between them.
   *
   * @var int expected.
   */
  int expected;
};

/**
 * The ranges of sizes. In the last two, a double holds the same number for the size and for the
 * bound.
 */
static const struct size_range_case size_range_cases[] = {
  {.name = "a size inside", .size = 5, .smallest = 2, .largest = 9, .expected = 1},
  {.name = "the smallest one", .size = 2, .smallest = 2, .largest = 9, .expected = 1},
  {.name = "the largest one", .size = 9, .smallest = 2, .largest = 9, .expected = 1},
  {.name = "one below the smallest", .size = 1, .smallest = 2, .largest = 9, .expected = 0},
  {.name = "one above the largest", .size = 10, .smallest = 2, .largest = 9, .expected = 0},
  {.name = "0 from 1 on", .size = 0, .smallest = 1, .largest = 9, .expected = 0},
  {.name = "a range of one size", .size = 7, .smallest = 7, .largest = 7, .expected = 1},
  {.name = "the whole range, at its end", .size = SIZE_MAX, .smallest = 0, .largest = SIZE_MAX, .expected = 1},
  {.name = "one above a large bound", .size = ((size_t)1 << 53) + 1, .smallest = 0, .largest = (size_t)1 << 53, .expected = 0},
  {.name = "one below a large bound", .size = SIZE_MAX - 1, .smallest = SIZE_MAX, .largest = SIZE_MAX, .expected = 0},
};

/**
 * Ask about each range of sizes.
 *
 * @return int
 *   The number of failures.
 */
static int check_size_ranges(void) {
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(size_range_cases) / sizeof(size_range_cases[0]); i++) {
    const struct size_range_case *test = &size_range_cases[i];
    int answer = num_is_size_between(test->size, test->smallest, test->largest);
    failure_count += unit_test_report("num_is_size_between()", answer == test->expected, test->name);
  }
  return failure_count;
}

/**
 * An int and two others.
 */
struct int_range_case {

  /**
   * How they stand.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The int.
   *
   * @var int value.
   */
  int value;

  /**
   * The smallest int that is allowed.
   *
   * @var int smallest.
   */
  int smallest;

  /**
   * The largest one.
   *
   * @var int largest.
   */
  int largest;

  /**
   * Whether the int stands between them.
   *
   * @var int expected.
   */
  int expected;
};

/**
 * The ranges of ints.
 */
static const struct int_range_case int_range_cases[] = {
  {.name = "an int inside", .value = 5, .smallest = -2, .largest = 9, .expected = 1},
  {.name = "the smallest one", .value = -2, .smallest = -2, .largest = 9, .expected = 1},
  {.name = "the largest one", .value = 9, .smallest = -2, .largest = 9, .expected = 1},
  {.name = "one below the smallest", .value = -3, .smallest = -2, .largest = 9, .expected = 0},
  {.name = "one above the largest", .value = 10, .smallest = -2, .largest = 9, .expected = 0},
  {.name = "a range of one int", .value = 7, .smallest = 7, .largest = 7, .expected = 1},
  {.name = "the whole range, at its start", .value = INT_MIN, .smallest = INT_MIN, .largest = INT_MAX, .expected = 1},
  {.name = "the whole range, at its end", .value = INT_MAX, .smallest = INT_MIN, .largest = INT_MAX, .expected = 1},
  {.name = "the smallest int from 0 on", .value = INT_MIN, .smallest = 0, .largest = INT_MAX, .expected = 0},
};

/**
 * Ask about each range of ints.
 *
 * @return int
 *   The number of failures.
 */
static int check_int_ranges(void) {
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(int_range_cases) / sizeof(int_range_cases[0]); i++) {
    const struct int_range_case *test = &int_range_cases[i];
    int answer = num_is_int_between(test->value, test->smallest, test->largest);
    failure_count += unit_test_report("num_is_int_between()", answer == test->expected, test->name);
  }
  return failure_count;
}

/**
 * Ask which sizes an int can hold.
 *
 * @return int
 *   The number of failures.
 */
static int check_int_sizes(void) {
  size_t largest_int = (size_t)INT_MAX;
  int fits_none = num_fits_int(0);
  int fits_largest = num_fits_int(largest_int);
  int fits_above = num_fits_int(largest_int + 1);
  int fits_all = num_fits_int(SIZE_MAX);
  int failure_count = unit_test_report("num_fits_int()", fits_none == 1, "0");
  failure_count += unit_test_report("num_fits_int()", fits_largest == 1, "the largest int");
  failure_count += unit_test_report("num_fits_int()", fits_above == 0, "one above the largest int");
  return failure_count + unit_test_report("num_fits_int()", fits_all == 0, "the largest size");
}

/**
 * Go through all pairs of some numbers, and find the place of each: they come one after the
 * other, from 0 on.
 *
 * @param size_t count
 *   How many numbers there are.
 * @param size_t pair_count
 *   How many pairs they have.
 * @param const char *name
 *   What is said about them.
 *
 * @return int
 *   0 when the check passed, otherwise 1.
 */
static int check_pair_places(size_t count, size_t pair_count, const char *name) {
  size_t place = 0;
  size_t mismatches = 0;
  for (size_t smaller = 0; smaller < count; smaller++) {
    for (size_t larger = smaller + 1; larger < count; larger++) {
      mismatches += (num_find_pair(smaller, larger, count) == place) ? 0 : 1;
      place++;
    }
  }
  return unit_test_report("num_find_pair()", mismatches == 0 && place == pair_count, name);
}

/**
 * Find the places of pairs.
 *
 * @return int
 *   The number of failures.
 */
static int check_all_pairs(void) {
  int failure_count = check_pair_places(2, 1, "two numbers have one pair");
  failure_count += check_pair_places(4, 6, "four numbers have six pairs, each at its place");
  failure_count += check_pair_places(43, 903, "43 numbers have 903 pairs, each at its place");

  // 2^32 numbers have 2^31 * (2^32 - 1) pairs.
  size_t last_place = num_find_pair(4294967294, 4294967295, 4294967296);
  size_t place_of_first = num_find_pair(0, 1, 4294967296);
  failure_count += unit_test_report("num_find_pair()", last_place == 9223372034707292159, "the last pair of 2^32 numbers");
  failure_count += unit_test_report("num_find_pair()", place_of_first == 0, "the first pair of 2^32 numbers");
  return failure_count;
}

/**
 * A count of things, and how many of them a group holds.
 */
struct group_case {

  /**
   * What is special about them.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * How many things there are.
   *
   * @var size_t count.
   */
  size_t count;

  /**
   * How many of them a group holds.
   *
   * @var size_t divisor.
   */
  size_t divisor;

  /**
   * How many groups hold all of them.
   *
   * @var size_t expected.
   */
  size_t expected;
};

/**
 * The borders of a group, and the largest sizes.
 */
static const struct group_case group_cases[] = {
  {.name = "no things", .count = 0, .divisor = 7, .expected = 0},
  {.name = "one thing needs a group", .count = 1, .divisor = 7, .expected = 1},
  {.name = "one full group", .count = 7, .divisor = 7, .expected = 1},
  {.name = "one thing more than a full group", .count = 8, .divisor = 7, .expected = 2},
  {.name = "groups of one", .count = 5, .divisor = 1, .expected = 5},
  {.name = "the largest count in groups of one", .count = SIZE_MAX, .divisor = 1, .expected = SIZE_MAX},
  {.name = "the largest count in groups of two", .count = SIZE_MAX, .divisor = 2, .expected = (SIZE_MAX / 2) + 1},
  {.name = "the largest count in one group", .count = SIZE_MAX, .divisor = SIZE_MAX, .expected = 1},
  {.name = "the largest count, one too many for a group", .count = SIZE_MAX, .divisor = SIZE_MAX - 1, .expected = 2},
  {.name = "one thing in the largest group", .count = 1, .divisor = SIZE_MAX, .expected = 1},
  {.name = "a rest that only a size_t holds", .count = (SIZE_MAX / 2) + 1, .divisor = SIZE_MAX, .expected = 1},
  {.name = "no things in groups of nothing", .count = 0, .divisor = 0, .expected = 0},
  {.name = "one thing in groups of nothing", .count = 1, .divisor = 0, .expected = 0},
  {.name = "the largest count in groups of nothing", .count = SIZE_MAX, .divisor = 0, .expected = 0},
};

/**
 * The small counts and divisors go up to this one.
 */
#define LARGEST_SMALL_SIZE 64

/**
 * Divide the sizes of the table, and all pairs of small ones: there, groups are added by hand until
 * they hold the count.
 *
 * @return int
 *   The number of failures.
 */
static int check_groups(void) {
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(group_cases) / sizeof(group_cases[0]); i++) {
    const struct group_case *test = &group_cases[i];
    size_t groups = num_divide_up(test->count, test->divisor);
    failure_count += unit_test_report("num_divide_up()", groups == test->expected, test->name);
  }

  size_t mismatches = 0;
  for (size_t divisor = 1; divisor <= LARGEST_SMALL_SIZE; divisor++) {
    size_t added_groups = 0;
    for (size_t count = 0; count <= LARGEST_SMALL_SIZE; count++) {
      added_groups += (added_groups * divisor < count) ? 1 : 0;
      mismatches += (num_divide_up(count, divisor) == added_groups) ? 0 : 1;
    }
  }
  return failure_count + unit_test_report("num_divide_up()", mismatches == 0, "all counts up to 64 in all groups up to 64");
}

/** {@inheritdoc} */
int run_whole_number_unit_tests(void) {
  int failure_count = check_pairs();
  failure_count += check_size_ranges();
  failure_count += check_int_ranges();
  failure_count += check_int_sizes();
  failure_count += check_all_pairs();
  failure_count += check_groups();
  return (failure_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
