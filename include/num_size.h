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
 * @file num_size.h
 * @brief Questions and short calculations with whole numbers, and with arrays of sizes.
 *
 * What is read comes first, then the place for the results, and the count is the last one. Two
 * arrays with different lengths have a count each. An array may be NULL when its count is 0.
 * Otherwise it must hold as many values as the count says: a function can't find that out, and it
 * refuses nothing.
 */

#ifndef NUM_SIZE_H
#define NUM_SIZE_H

#include <stdbool.h>
#include <stddef.h>

/**
 * Tell whether an int stands between two others, or is one of them.
 *
 * @param int value
 *   The int.
 * @param int smallest
 *   The smallest int that is allowed.
 * @param int largest
 *   The largest one.
 *
 * @return bool
 *   true when it does; otherwise false.
 */
static inline bool num_is_int_between(int value, int smallest, int largest) {
  return value >= smallest && value <= largest;
}

/**
 * Tell whether a size stands between two others, or is one of them.
 *
 * @param size_t size
 *   The size.
 * @param size_t smallest
 *   The smallest size that is allowed.
 * @param size_t largest
 *   The largest one.
 *
 * @return bool
 *   true when it does; otherwise false.
 */
static inline bool num_is_size_between(size_t size, size_t smallest, size_t largest) {
  return size >= smallest && size <= largest;
}

/**
 * Give the smaller one of two sizes.
 *
 * @param size_t first
 *   The first size.
 * @param size_t second
 *   The second size.
 *
 * @return size_t
 *   The smaller one; either of them when they are equal.
 */
static inline size_t num_smaller_size(size_t first, size_t second) {
  return (first < second) ? first : second;
}

/**
 * Give the larger one of two sizes.
 *
 * @param size_t first
 *   The first size.
 * @param size_t second
 *   The second size.
 *
 * @return size_t
 *   The larger one; either of them when they are equal.
 */
static inline size_t num_larger_size(size_t first, size_t second) {
  return (first > second) ? first : second;
}

/**
 * Find the greatest common divisor of two sizes, with the algorithm of Euclid.
 *
 * @param size_t first
 *   The first size.
 * @param size_t second
 *   The second size.
 *
 * @return size_t
 *   The largest number that divides both; the other one when one of them is 0; 0 when both are.
 */
static inline size_t num_greatest_common_divisor(size_t first, size_t second) {
  size_t divisor = first;
  size_t rest = second;
  while (rest != 0) {
    size_t next_rest = divisor % rest;
    divisor = rest;
    rest = next_rest;
  }
  return divisor;
}

/**
 * Divide a size by another one, and round up: how many groups of a fixed size hold so many things?
 *
 * It is right for every count. The usual (count + divisor - 1) / divisor isn't: for a count close
 * to SIZE_MAX the sum wraps around, and the result is 0 or far too small.
 *
 * @param size_t count
 *   How many things there are: samples, rows, draws.
 * @param size_t divisor
 *   How many of them a group holds.
 *
 * @return size_t
 *   The smallest number of groups that hold all of them; 0 for a count of 0. A divisor of 0 gives
 *   0 too, although no number of empty groups holds anything: a caller that can have one looks at
 *   it first.
 */
static inline size_t num_divide_up(size_t count, size_t divisor) {
  if (divisor == 0) {
    return 0;
  }
  size_t full_groups = count / divisor;
  size_t rest = count % divisor;
  return (rest == 0) ? full_groups : full_groups + 1;
}

/**
 * Find the place of a pair in the list of all pairs.
 *
 * The pairs of the numbers from 0 to 3 are 01, 02, 03, 12, 13 and 23, in this order. With count
 * numbers, there are count * (count - 1) / 2 pairs. So an array with one value for each pair
 * needs no more room than that.
 *
 * @param size_t smaller
 *   The smaller number of the pair.
 * @param size_t larger
 *   The larger one. It isn't the same number, and it is below the count.
 * @param size_t count
 *   How many numbers there are, from 0 on; at most 2^32 where a size has 64 bits, and 2^16 where
 *   it has 32.
 *
 * @return size_t
 *   The place, from 0.
 */
static inline size_t num_find_pair(size_t smaller, size_t larger, size_t count) {
  // Each number below the smaller one has a pair with every number above it.
  size_t pairs_before = smaller * (count - 1) - smaller * (smaller - 1) / 2;
  return pairs_before + (larger - smaller - 1);
}

/**
 * Tell whether an array holds a size. It stops at the first place that has it.
 *
 * @param size_t size
 *   The size to look for.
 * @param const size_t *sizes
 *   The array.
 * @param size_t count
 *   How many sizes it has.
 *
 * @return bool
 *   true when it does; otherwise false, also when it has none.
 */
static inline bool num_has_size(size_t size, const size_t *sizes, size_t count) {
  for (size_t i = 0; i < count; i++) {
    if (sizes[i] == size) {
      return true;
    }
  }
  return false;
}

/**
 * Count how many times an array holds a size.
 *
 * @param size_t size
 *   The size to look for.
 * @param const size_t *sizes
 *   The array.
 * @param size_t count
 *   How many sizes it has.
 *
 * @return size_t
 *   How many times it is there; 0 when the array has none.
 */
static inline size_t num_count_size(size_t size, const size_t *sizes, size_t count) {
  size_t found_count = 0;
  for (size_t i = 0; i < count; i++) {
    found_count += (sizes[i] == size) ? 1 : 0;
  }
  return found_count;
}

/**
 * Tell whether two arrays of the same length hold the same sizes, in whatever order.
 *
 * A size that one array holds twice has to be twice in the other one too. It compares each size
 * with all the others, so it is made for short arrays: for long ones, sort both and compare them.
 *
 * @param const size_t *first
 *   The first array.
 * @param const size_t *second
 *   The second array.
 * @param size_t count
 *   How many sizes each of the two has.
 *
 * @return bool
 *   true when they do, also when they have none; otherwise false.
 */
static inline bool num_has_same_sizes(const size_t *first, const size_t *second, size_t count) {
  for (size_t i = 0; i < count; i++) {
    size_t first_count = num_count_size(first[i], first, count);
    size_t second_count = num_count_size(first[i], second, count);
    if (first_count != second_count) {
      return false;
    }
  }
  return true;
}

/**
 * Count the sizes that stand in both of two sets. A set is an array that holds no size twice.
 *
 * It counts each pair of equal sizes, one from each array. So with 7 once in the first array and
 * twice in the second one, which is no set then, the 7 counts twice.
 *
 * @param const size_t *first
 *   The first set.
 * @param size_t first_count
 *   How many sizes it has.
 * @param const size_t *second
 *   The second set.
 * @param size_t second_count
 *   How many sizes that one has.
 *
 * @return size_t
 *   How many they share; 0 when one of them has none.
 */
static inline size_t num_count_sizes_in_both(const size_t *first, size_t first_count, const size_t *second, size_t second_count) {
  size_t common_count = 0;
  for (size_t i = 0; i < first_count; i++) {
    for (size_t j = 0; j < second_count; j++) {
      common_count += (first[i] == second[j]) ? 1 : 0;
    }
  }
  return common_count;
}

/**
 * Count the answers of a list that are yes.
 *
 * @param const bool *answers
 *   The answers.
 * @param size_t count
 *   How many there are.
 *
 * @return size_t
 *   How many of them are true; 0 when there are none.
 */
static inline size_t num_count_true(const bool *answers, size_t count) {
  size_t found_count = 0;
  for (size_t i = 0; i < count; i++) {
    found_count += answers[i] ? 1 : 0;
  }
  return found_count;
}

/**
 * Write its own place into each element of an array: 0, 1, 2 and so on. A program begins with it to
 * shuffle or sort an order, or to draw from a pool.
 *
 * @param size_t *places_out
 *   The array.
 * @param size_t count
 *   How many elements it has. With 0 nothing is written.
 */
static inline void num_fill_places(size_t *places_out, size_t count) {
  for (size_t i = 0; i < count; i++) {
    places_out[i] = i;
  }
}

/**
 * Sort an array of sizes, the smallest one first.
 *
 * It puts each size into its place among those in front of it (Knuth, The Art of Computer
 * Programming, volume 3, section 5.2.1: insertion). So it is made for short arrays: the time can
 * grow with the square of the count. For long ones, take qsort() of C.
 *
 * @param size_t *sizes
 *   The sizes. They are sorted in their own array.
 * @param size_t count
 *   How many there are. With 0 or 1 nothing changes.
 */
static inline void num_sort_sizes(size_t *sizes, size_t count) {
  for (size_t i = 1; i < count; i++) {
    size_t size = sizes[i];
    size_t place = i;
    while (place > 0 && sizes[place - 1] > size) {
      sizes[place] = sizes[place - 1];
      place--;
    }
    sizes[place] = size;
  }
}

#endif // NUM_SIZE_H
