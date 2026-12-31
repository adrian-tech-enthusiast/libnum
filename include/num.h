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
 * @file num.h
 * @brief Small questions about numbers, and short steps with arrays of them.
 *
 * It has five parts:
 * - One number: is it finite, is it a probability, does it stand between two others, and what is
 *   the value there?
 * - Whole numbers: does one stand between two others, which of two sizes is smaller, how many
 *   groups does a count need?
 * - The bits of a word: turn them, mix them.
 * - Questions about an array: is every value finite, which one is the largest, what is the sum?
 * - Steps with arrays: fill, copy, add, scale.
 *
 * Every function is static inline: they are small and called often, so the compiler can place
 * their code where they are called. Those whose names begin with num_internal_ are parts of
 * another one, and no program calls them.
 *
 * A function is for double. Where a caller has the other types, it also comes for float with
 * the suffix f, and for long double with the suffix l. So no number is converted before a
 * question: a long double just above 1 is 1 as a double, and would be a probability then.
 *
 * A NaN is never finite, a probability, or between two numbers.
 *
 * What a function reads comes first, then the place for its results, and the count is the last
 * one. Two arrays with different lengths have a count each. An array may be NULL when its
 * count is 0, which every function takes but num_largest(). Otherwise it must hold as many
 * values as the count says: a function can't find that out, and it refuses nothing.
 *
 * The place for the results may be an array that is read, itself: then each value is
 * replaced. It must not begin inside of one. For num_add_multiples() it is neither.
 *
 * Each step rounds on its own, from the first value to the last one. So a result has the same
 * bits as a loop that was written out. A product that is added is two steps, and a compiler may
 * join them. With -ffp-contract=off it doesn't, and gcc doesn't with -std=c11 either. What the
 * caller is compiled with decides.
 */

#ifndef NUM_H
#define NUM_H

#include <float.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

/**
 * What libnum assumes about the machine and the compiler. One that has it otherwise stops
 * here with the message.
 */
_Static_assert(DBL_MANT_DIG == 53 && DBL_MAX_EXP == 1024, "libnum needs the usual double of 64 bits (IEEE 754): its results would be rounded in another way");
#if defined(__FINITE_MATH_ONLY__) && __FINITE_MATH_ONLY__ > 0
#error "libnum can't be used with -ffast-math or -ffinite-math-only: the compiler then takes every number for finite, and answers without a look at it"
#endif

/**
 * Tell whether a number is finite and above 0: a learning rate, a divisor.
 *
 * The question value > 0.0 alone lets infinity through.
 *
 * @param double value
 *   The number.
 *
 * @return bool
 *   true when it is; otherwise false, also for NaN.
 */
static inline bool num_is_finite_positive(double value) {
  return isfinite(value) && value > 0.0;
}

/**
 * Tell whether a number is finite, and 0 or above: a weight, a tolerance.
 *
 * The question value < 0.0 for a wrong number lets NaN and infinity through.
 *
 * @param double value
 *   The number.
 *
 * @return bool
 *   true when it is, also for -0.0; otherwise false, also for NaN.
 */
static inline bool num_is_finite_non_negative(double value) {
  return isfinite(value) && value >= 0.0;
}

/**
 * Tell whether a double is a probability: from 0 to 1, and both of them are.
 *
 * @param double value
 *   The number.
 *
 * @return bool
 *   true when it is, also for -0.0; otherwise false, also for NaN.
 */
static inline bool num_is_probability(double value) {
  return value >= 0.0 && value <= 1.0;
}

/**
 * Tell whether a float is a probability: from 0 to 1, and both of them are.
 *
 * @param float value
 *   The number.
 *
 * @return bool
 *   true when it is, also for -0.0; otherwise false, also for NaN.
 */
static inline bool num_is_probabilityf(float value) {
  return value >= 0.0F && value <= 1.0F;
}

/**
 * Tell whether a long double is a probability: from 0 to 1, and both of them are.
 *
 * @param long double value
 *   The number.
 *
 * @return bool
 *   true when it is, also for -0.0; otherwise false, also for NaN.
 */
static inline bool num_is_probabilityl(long double value) {
  return value >= 0.0L && value <= 1.0L;
}

/**
 * Tell whether a number is a probability below 1: from 0 up to 1, without 1.
 *
 * A generator of random numbers gives such numbers. A dropout rate is one too: at 1, nothing
 * would be left.
 *
 * @param double value
 *   The number.
 *
 * @return bool
 *   true when it is, also for -0.0; otherwise false, also for NaN.
 */
static inline bool num_is_probability_below_one(double value) {
  return value >= 0.0 && value < 1.0;
}

/**
 * Tell whether a number stands between two others, or is one of them.
 *
 * An int has num_is_int_between(), which needs no conversion. A size has
 * num_is_size_between(): from 2^53 on, a double doesn't hold each of them.
 *
 * @param double value
 *   The number.
 * @param double smallest
 *   The smallest number that is allowed.
 * @param double largest
 *   The largest one.
 *
 * @return bool
 *   true when it does; otherwise false, also when one of the three is NaN.
 */
static inline bool num_is_between(double value, double smallest, double largest) {
  return value >= smallest && value <= largest;
}

/**
 * Cut a number to two bounds: one below the smallest gives the smallest, and one above the
 * largest gives the largest. A bound that is NaN cuts nothing, and the other one still does.
 *
 * @param double value
 *   The number.
 * @param double smallest
 *   The smallest number that is allowed. It isn't above the largest one.
 * @param double largest
 *   The largest one.
 *
 * @return double
 *   The number, cut; NaN stays NaN.
 */
static inline double num_clamp(double value, double smallest, double largest) {
  double raised = (value < smallest) ? smallest : value;
  return (raised > largest) ? largest : raised;
}

/**
 * Multiply a double by a weight, where a weight of 0 leaves the number out.
 *
 * The usual product is NaN for infinity times 0. Here a weight of 0 gives 0 for every number, as
 * a sum such as that of p * log(p) needs it. That holds for NaN too: a caller that has to notice
 * one looks at the number itself. This 0 is never -0.0, also for a number below 0 and for a weight
 * of -0.0.
 *
 * Only the second argument is the weight: num_weigh(INFINITY, 0) is 0, and num_weigh(0, INFINITY)
 * is NaN.
 *
 * @param double value
 *   The number, which may be infinite.
 * @param double weight
 *   The weight, such as a probability.
 *
 * @return double
 *   0 when the weight is 0; otherwise the product.
 */
static inline double num_weigh(double value, double weight) {
  return (weight == 0.0) ? 0.0 : value * weight;
}

/**
 * Multiply a float by a weight, where a weight of 0 leaves the number out, as num_weigh() does.
 *
 * @param float value
 *   The number, which may be infinite.
 * @param float weight
 *   The weight, such as a probability.
 *
 * @return float
 *   0 when the weight is 0; otherwise the product.
 */
static inline float num_weighf(float value, float weight) {
  return (weight == 0.0F) ? 0.0F : value * weight;
}

/**
 * Multiply a long double by a weight, where a weight of 0 leaves the number out, as num_weigh()
 * does.
 *
 * @param long double value
 *   The number, which may be infinite.
 * @param long double weight
 *   The weight, such as a probability.
 *
 * @return long double
 *   0 when the weight is 0; otherwise the product.
 */
static inline long double num_weighl(long double value, long double weight) {
  return (weight == 0.0L) ? 0.0L : value * weight;
}

/**
 * Give the difference of two numbers as a share of the expected one.
 *
 * Formula: |value - expected| / |expected|
 *
 * It is also infinity when a step of the formula is too large for a double: for 1e308 beside
 * -1e308, where 2 would be right. So a question like share <= 0.01 is still answered right.
 *
 * @param double value
 *   The number.
 * @param double expected
 *   What it should be.
 *
 * @return double
 *   The share; 0.0 for two equal finite numbers, also when both are 0; infinity when only the
 *   expected one is 0, or only the value is infinite; NaN when one of them is NaN or the
 *   expected one is infinite.
 */
static inline double num_relative_difference(double value, double expected) {
  double distance = fabs(value - expected);
  return (distance > 0.0) ? distance / fabs(expected) : distance;
}

/**
 * One point of a line.
 */
struct num_point {

  /**
   * Where the point is.
   *
   * @var double place.
   */
  double place;

  /**
   * The value there.
   *
   * @var double value.
   */
  double value;
};

/**
 * Give the value of a straight line at a place, when two points of the line are known.
 *
 * Formula: first.value + ((place - first.place) / (second.place - first.place)) *
 * (second.value - first.value)
 *
 * The steps are done in this order, and that is a promise: another order gives other last bits.
 * Outside the two points, the line goes on. A point is a struct, because five numbers in a row
 * are easy to mix up.
 *
 * For finite points with two places, this holds as long as no step is too large for a double:
 * - At the first place it is the first value, but -0.0 can come back as 0.0.
 * - At the second place it differs from the second value by at most DBL_EPSILON times the larger
 *   one of the two values in size. So from 1e16 to 1, it is 0 there.
 *
 * @param const struct num_point *first
 *   One point of the line; not NULL.
 * @param const struct num_point *second
 *   Another one, whose place may also be the smaller one; not NULL.
 * @param double place
 *   The place.
 *
 * @return double
 *   The value; NaN when a number is NaN. It is NaN or infinite when both points have the same
 *   place, or when a step is infinite, as the difference of 1e308 and -1e308 is. The difference of
 *   the places is an exception: when only that one is infinite, the share is 0, and the first
 *   value comes back for every place.
 */
static inline double num_interpolate(const struct num_point *first, const struct num_point *second, double place) {
  double share = (place - first->place) / (second->place - first->place);
  return first->value + (share * (second->value - first->value));
}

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
 * with this function. It isn't a hash that keeps a secret.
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
 * Tell whether every value of an array is finite. It stops at the first one that isn't.
 *
 * @param const double *values
 *   The values.
 * @param size_t count
 *   How many there are.
 *
 * @return bool
 *   true when all are, also when there are none; otherwise false.
 */
static inline bool num_are_finite(const double *values, size_t count) {
  for (size_t i = 0; i < count; i++) {
    if (!isfinite(values[i])) {
      return false;
    }
  }
  return true;
}

/**
 * Tell whether every value of an array is finite, and 0 or above: counts, weights. It stops at
 * the first one that isn't.
 *
 * @param const double *values
 *   The values.
 * @param size_t count
 *   How many there are.
 *
 * @return bool
 *   true when all are, also for -0.0 and when there are none; otherwise false.
 */
static inline bool num_are_finite_non_negative(const double *values, size_t count) {
  for (size_t i = 0; i < count; i++) {
    if (!num_is_finite_non_negative(values[i])) {
      return false;
    }
  }
  return true;
}

/**
 * Tell whether every value of an array is at most a limit in size. It stops at the first one
 * that isn't.
 *
 * Formula: |values[i]| <= limit
 *
 * @param const double *values
 *   The values.
 * @param double limit
 *   The largest size that is allowed.
 * @param size_t count
 *   How many there are.
 *
 * @return bool
 *   true when all are, also when there are none; otherwise false, also when one or the limit is
 *   NaN. No value is within a limit below 0.
 */
static inline bool num_are_within(const double *values, double limit, size_t count) {
  for (size_t i = 0; i < count; i++) {
    if (!(fabs(values[i]) <= limit)) {
      return false;
    }
  }
  return true;
}

/**
 * Tell whether every value of an array of doubles is a probability. It stops at the first one that
 * isn't.
 *
 * @param const double *values
 *   The values.
 * @param size_t count
 *   How many there are.
 *
 * @return bool
 *   true when all are, also when there are none; otherwise false.
 */
static inline bool num_are_probabilities(const double *values, size_t count) {
  for (size_t i = 0; i < count; i++) {
    if (!num_is_probability(values[i])) {
      return false;
    }
  }
  return true;
}

/**
 * Tell whether every value of an array of floats is a probability. It stops at the first
 * one that isn't.
 *
 * @param const float *values
 *   The values.
 * @param size_t count
 *   How many there are.
 *
 * @return bool
 *   true when all are, also when there are none; otherwise false.
 */
static inline bool num_are_probabilitiesf(const float *values, size_t count) {
  for (size_t i = 0; i < count; i++) {
    if (!num_is_probabilityf(values[i])) {
      return false;
    }
  }
  return true;
}

/**
 * Tell whether every value of an array of long doubles is a probability. It stops at the first
 * one that isn't.
 *
 * @param const long double *values
 *   The values.
 * @param size_t count
 *   How many there are.
 *
 * @return bool
 *   true when all are, also when there are none; otherwise false.
 */
static inline bool num_are_probabilitiesl(const long double *values, size_t count) {
  for (size_t i = 0; i < count; i++) {
    if (!num_is_probabilityl(values[i])) {
      return false;
    }
  }
  return true;
}

/**
 * Tell whether an array holds a NaN. It stops at the first one.
 *
 * @param const double *values
 *   The values.
 * @param size_t count
 *   How many there are.
 *
 * @return bool
 *   true when it does; otherwise false, also when it has no values.
 */
static inline bool num_has_nan(const double *values, size_t count) {
  for (size_t i = 0; i < count; i++) {
    if (isnan(values[i])) {
      return true;
    }
  }
  return false;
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
 * Count the sizes that two sets share. A set is an array that holds no size twice.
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
static inline size_t num_count_common_sizes(const size_t *first, size_t first_count, const size_t *second, size_t second_count) {
  size_t common_count = 0;
  for (size_t i = 0; i < first_count; i++) {
    for (size_t j = 0; j < second_count; j++) {
      common_count += (first[i] == second[j]) ? 1 : 0;
    }
  }
  return common_count;
}

/**
 * Find the largest value of an array.
 *
 * A NaN is never the largest one, whatever place it has. Infinity can be. num_largest() gives the
 * value instead of its place, and NaN when there is one.
 *
 * @param const double *values
 *   The values.
 * @param size_t count
 *   How many there are.
 *
 * @return size_t
 *   The place of the largest value, counted from 0; the first one of several equal values;
 *   the count when there is none, because the array is empty or has only NaN.
 */
static inline size_t num_find_largest(const double *values, size_t count) {
  size_t largest = 0;
  while (largest < count && isnan(values[largest])) {
    largest++;
  }

  // A NaN behind this place is never larger than another number.
  for (size_t i = largest + 1; i < count; i++) {
    if (values[i] > values[largest]) {
      largest = i;
    }
  }
  return largest;
}

/**
 * Give the largest value of an array of doubles, or NaN when one of them is NaN.
 *
 * So one look at the result tells whether something is wrong with the values. num_find_largest()
 * gives the place instead, and passes over NaN.
 *
 * @param const double *values
 *   The values.
 * @param size_t count
 *   How many there are, at least 1: without a value there is no largest one.
 *
 * @return double
 *   The largest value, or NaN.
 */
static inline double num_largest(const double *values, size_t count) {
  double largest = values[0];
  for (size_t i = 1; i < count; i++) {
    // No value is above NaN, so NaN stays once it is there.
    if (values[i] > largest || isnan(values[i])) {
      largest = values[i];
    }
  }
  return largest;
}

/**
 * Give the largest value of an array of floats, or NaN when one of them is NaN.
 *
 * @param const float *values
 *   The values.
 * @param size_t count
 *   How many there are, at least 1: without a value there is no largest one.
 *
 * @return float
 *   The largest value, or NaN.
 */
static inline float num_largestf(const float *values, size_t count) {
  float largest = values[0];
  for (size_t i = 1; i < count; i++) {
    // No value is above NaN, so NaN stays once it is there.
    if (values[i] > largest || isnan(values[i])) {
      largest = values[i];
    }
  }
  return largest;
}

/**
 * Give the largest value of an array of long doubles, or NaN when one of them is NaN.
 *
 * @param const long double *values
 *   The values.
 * @param size_t count
 *   How many there are, at least 1: without a value there is no largest one.
 *
 * @return long double
 *   The largest value, or NaN.
 */
static inline long double num_largestl(const long double *values, size_t count) {
  long double largest = values[0];
  for (size_t i = 1; i < count; i++) {
    // No value is above NaN, so NaN stays once it is there.
    if (values[i] > largest || isnan(values[i])) {
      largest = values[i];
    }
  }
  return largest;
}

/**
 * Tell whether one of two arrays of doubles begins inside the other one, but not at the same place.
 *
 * A function that writes its results into an array of the caller can refuse such a pair: a result
 * would be written over a value that is still needed, or over one that the caller wants to keep.
 *
 * It compares the addresses one after the other, because C puts two addresses in an order only
 * inside one array. So the time grows with the count.
 *
 * @param const double *first
 *   One array.
 * @param const double *second
 *   The other one.
 * @param size_t count
 *   How many values each has.
 *
 * @return bool
 *   true when one begins inside the other one, but not at the same place; otherwise false, also for
 *   two arrays that stand side by side, and for no values.
 */
static inline bool num_are_shifted(const double *first, const double *second, size_t count) {
  for (size_t i = 1; i < count; i++) {
    if (&first[i] == second || &second[i] == first) {
      return true;
    }
  }
  return false;
}

/**
 * Tell whether one of two arrays of floats begins inside the other one, but not at the same place.
 *
 * @param const float *first
 *   One array.
 * @param const float *second
 *   The other one.
 * @param size_t count
 *   How many values each has.
 *
 * @return bool
 *   true when one begins inside the other one, but not at the same place; otherwise false, also for
 *   two arrays that stand side by side, and for no values.
 */
static inline bool num_are_shiftedf(const float *first, const float *second, size_t count) {
  for (size_t i = 1; i < count; i++) {
    if (&first[i] == second || &second[i] == first) {
      return true;
    }
  }
  return false;
}

/**
 * Tell whether one of two arrays of long doubles begins inside the other one, but not at the same
 * place.
 *
 * @param const long double *first
 *   One array.
 * @param const long double *second
 *   The other one.
 * @param size_t count
 *   How many values each has.
 *
 * @return bool
 *   true when one begins inside the other one, but not at the same place; otherwise false, also for
 *   two arrays that stand side by side, and for no values.
 */
static inline bool num_are_shiftedl(const long double *first, const long double *second, size_t count) {
  for (size_t i = 1; i < count; i++) {
    if (&first[i] == second || &second[i] == first) {
      return true;
    }
  }
  return false;
}

/**
 * Add up the values of an array of doubles, from the first one to the last one.
 *
 * @param const double *values
 *   The values.
 * @param size_t count
 *   How many there are.
 *
 * @return double
 *   The sum; 0 when there are none.
 */
static inline double num_sum(const double *values, size_t count) {
  double sum = 0.0;
  for (size_t i = 0; i < count; i++) {
    sum = sum + values[i];
  }
  return sum;
}

/**
 * Add up the values of an array of floats, from the first one to the last one.
 *
 * The sum is a double, because a float would lose too much of it for many values.
 *
 * @param const float *values
 *   The values.
 * @param size_t count
 *   How many there are.
 *
 * @return double
 *   The sum; 0 when there are none.
 */
static inline double num_sumf(const float *values, size_t count) {
  double sum = 0.0;
  for (size_t i = 0; i < count; i++) {
    sum = sum + (double)values[i];
  }
  return sum;
}

/**
 * Add up the values of an array of long doubles, from the first one to the last one.
 *
 * @param const long double *values
 *   The values.
 * @param size_t count
 *   How many there are.
 *
 * @return long double
 *   The sum; 0 when there are none.
 */
static inline long double num_suml(const long double *values, size_t count) {
  long double sum = 0.0L;
  for (size_t i = 0; i < count; i++) {
    sum = sum + values[i];
  }
  return sum;
}

/**
 * Give the mean of the values of an array: their sum, as num_sum() gives it, divided by how many
 * there are.
 *
 * @param const double *values
 *   The values.
 * @param size_t count
 *   How many there are.
 *
 * @return double
 *   The mean; NaN when there are no values. It is infinite when the sum is too large for a double.
 */
static inline double num_mean(const double *values, size_t count) {
  double sum = num_sum(values, count);
  return sum / (double)count;
}

/**
 * Add up the products of two arrays, value by value, from a start value on.
 *
 * With a start of 0.0 it is the dot product. A sum that has a bias begins with it: added at the
 * end, it would give other last bits.
 *
 * Formula: start + first[0] * second[0] + first[1] * second[1] + ...
 *
 * @param double start
 *   What the sum begins with.
 * @param const double *first
 *   The values of the first array.
 * @param const double *second
 *   The values of the second array.
 * @param size_t count
 *   How many values each array has.
 *
 * @return double
 *   The sum; the start value when there are no values.
 */
static inline double num_sum_products(double start, const double *first, const double *second, size_t count) {
  double sum = start;
  for (size_t i = 0; i < count; i++) {
    double product = first[i] * second[i];
    sum = sum + product;
  }
  return sum;
}

/**
 * Take the products of two arrays away from a start value, one after the other.
 *
 * It isn't the start value less num_sum_products(): that is rounded in another order, and gives
 * other last bits.
 *
 * Formula: start - first[0] * second[0] - first[1] * second[1] - ...
 *
 * @param double start
 *   What the products are taken away from.
 * @param const double *first
 *   The values of the first array.
 * @param const double *second
 *   The values of the second array.
 * @param size_t count
 *   How many values each array has.
 *
 * @return double
 *   What is left; the start value when there are no values.
 */
static inline double num_subtract_products(double start, const double *first, const double *second, size_t count) {
  double rest = start;
  for (size_t i = 0; i < count; i++) {
    double product = first[i] * second[i];
    rest = rest - product;
  }
  return rest;
}

/**
 * Set every value of an array to one number.
 *
 * @param double value
 *   The number.
 * @param double *values_out
 *   The array.
 * @param size_t count
 *   How many values it has.
 */
static inline void num_fill(double value, double *values_out, size_t count) {
  for (size_t i = 0; i < count; i++) {
    values_out[i] = value;
  }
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
 * Copy an array into another one, bit for bit.
 *
 * The two may share any part of their values: the copies are always what the source was.
 *
 * @param const double *source
 *   The values.
 * @param double *copies_out
 *   The place for the copies.
 * @param size_t count
 *   How many there are.
 */
static inline void num_copy(const double *source, double *copies_out, size_t count) {
  // C doesn't allow NULL for memmove(), also when there is nothing to copy.
  if (count > 0) {
    memmove(copies_out, source, count * sizeof(double));
  }
}

/**
 * Add two arrays, value by value.
 *
 * Formula: sums_out[i] = first[i] + second[i]
 *
 * @param const double *first
 *   The values of the first array.
 * @param const double *second
 *   The values of the second array.
 * @param double *sums_out
 *   The place for the sums.
 * @param size_t count
 *   How many values each array has.
 */
static inline void num_add(const double *first, const double *second, double *sums_out, size_t count) {
  for (size_t i = 0; i < count; i++) {
    sums_out[i] = first[i] + second[i];
  }
}

/**
 * Subtract the second array from the first one, value by value.
 *
 * Formula: differences_out[i] = first[i] - second[i]
 *
 * @param const double *first
 *   The values of the first array.
 * @param const double *second
 *   The values of the second array.
 * @param double *differences_out
 *   The place for the differences.
 * @param size_t count
 *   How many values each array has.
 */
static inline void num_subtract(const double *first, const double *second, double *differences_out, size_t count) {
  for (size_t i = 0; i < count; i++) {
    differences_out[i] = first[i] - second[i];
  }
}

/**
 * Multiply two arrays, value by value.
 *
 * Formula: products_out[i] = first[i] * second[i]
 *
 * @param const double *first
 *   The values of the first array.
 * @param const double *second
 *   The values of the second array.
 * @param double *products_out
 *   The place for the products.
 * @param size_t count
 *   How many values each array has.
 */
static inline void num_multiply(const double *first, const double *second, double *products_out, size_t count) {
  for (size_t i = 0; i < count; i++) {
    products_out[i] = first[i] * second[i];
  }
}

/**
 * Multiply every value of an array by one factor.
 *
 * Formula: products_out[i] = factor * values[i]
 *
 * @param double factor
 *   The factor.
 * @param const double *values
 *   The values.
 * @param double *products_out
 *   The place for the products.
 * @param size_t count
 *   How many values each array has.
 */
static inline void num_scale(double factor, const double *values, double *products_out, size_t count) {
  for (size_t i = 0; i < count; i++) {
    products_out[i] = factor * values[i];
  }
}

/**
 * Divide every value of an array by one divisor. It isn't the same as num_scale() with
 * 1 / divisor, which rounds twice.
 *
 * Formula: quotients_out[i] = values[i] / divisor
 *
 * @param double divisor
 *   The divisor.
 * @param const double *values
 *   The values.
 * @param double *quotients_out
 *   The place for the quotients.
 * @param size_t count
 *   How many values each array has.
 */
static inline void num_divide(double divisor, const double *values, double *quotients_out, size_t count) {
  for (size_t i = 0; i < count; i++) {
    quotients_out[i] = values[i] / divisor;
  }
}

/**
 * Add a multiple of an array to another one.
 *
 * Formula: sums[i] = sums[i] + factor * values[i]
 *
 * @param double factor
 *   The factor.
 * @param const double *values
 *   The values.
 * @param double *sums
 *   What the products are added to.
 * @param size_t count
 *   How many values each array has.
 */
static inline void num_add_multiple(double factor, const double *values, double *sums, size_t count) {
  for (size_t i = 0; i < count; i++) {
    double product = factor * values[i];
    sums[i] = sums[i] + product;
  }
}

/**
 * The rows that num_add_multiples() adds in one pass over its sums. The sums are loaded and stored
 * once for each pass, so 2 rows take up to half as long again. With 8, some sizes are a little
 * faster and others slower, and more rows are left at the end, which take a pass each.
 *
 * The times beside these constants come from gcc 15.2 with -O3, on an AMD Ryzen AI MAX+ 395.
 */
#define NUM_INTERNAL_ROWS_PER_PASS 4

/**
 * The sums that num_add_multiples() calculates side by side. With 8 the processor waits for its
 * additions, and many rows take up to half as long again. With 32 a few rows take up to four times
 * as long, and only many rows gain a little.
 *
 * A caller that cuts its own work into blocks takes this size, as libdense does.
 */
#define NUM_SUMS_PER_BLOCK 16

/**
 * The sums of a smaller block, for those that are left. Without it, 8 sums of many rows take more
 * than twice as long: the compiler makes its fastest code only for a number of sums that it knows.
 */
#define NUM_INTERNAL_SUMS_PER_HALF_BLOCK 8

/**
 * Some rows of values and a factor for each of them: what num_add_multiples() adds up.
 */
struct num_multiples {

  /**
   * The factor of the first row.
   *
   * @var const double *factors.
   */
  const double *factors;

  /**
   * The number of values from one factor to the next: 1 when they stand side by side.
   *
   * @var size_t factor_step.
   */
  size_t factor_step;

  /**
   * The first value of the first row.
   *
   * @var const double *rows.
   */
  const double *rows;

  /**
   * The number of values from the start of one row to the start of the next: how many a row has,
   * when nothing stands between them.
   *
   * @var size_t row_step.
   */
  size_t row_step;

  /**
   * The number of rows. With 0 the sums stay as they are, and there need be no rows and no factors.
   *
   * @var size_t row_count.
   */
  size_t row_count;
};

/**
 * Add the product of two numbers to a sum. The product is a step of its own, as in
 * num_add_multiple(): clang joins the two of one expression, and the bits would be others.
 *
 * @param double sum
 *   The sum.
 * @param double factor
 *   The first number.
 * @param double value
 *   The second number.
 *
 * @return double
 *   The new sum.
 */
static inline double num_internal_add_product(double sum, double factor, double value) {
  double product = factor * value;
  return sum + product;
}

/**
 * Add the products of one column to its sum, for the first NUM_INTERNAL_ROWS_PER_PASS rows. They
 * are written out: with a loop over them, gcc takes up to three times as long with -O2, and as
 * long with -O3.
 *
 * @param const struct num_multiples *multiples
 *   The rows and their factors.
 * @param size_t column
 *   The column.
 * @param double start
 *   The sum before.
 *
 * @return double
 *   The sum with the products, added in the order of the rows.
 */
static inline double num_internal_add_column(const struct num_multiples *multiples, size_t column, double start) {
  const double *factors = multiples->factors;
  const double *values = &multiples->rows[column];
  size_t factor_step = multiples->factor_step;
  size_t row_step = multiples->row_step;
  double sum = num_internal_add_product(start, factors[0], values[0]);
  sum = num_internal_add_product(sum, factors[factor_step], values[row_step]);
  sum = num_internal_add_product(sum, factors[2 * factor_step], values[2 * row_step]);
  return num_internal_add_product(sum, factors[3 * factor_step], values[3 * row_step]);
}

/**
 * Add the products of the first NUM_INTERNAL_ROWS_PER_PASS rows to the sums from one place up to
 * another.
 *
 * @param const struct num_multiples *multiples
 *   The rows and their factors.
 * @param double *sums
 *   The sums, from the first one on.
 * @param size_t start
 *   The place of the first sum that gets products.
 * @param size_t end
 *   The place behind the last one.
 */
static inline void num_internal_add_columns(const struct num_multiples *multiples, double *sums, size_t start, size_t end) {
  for (size_t i = start; i < end; i++) {
    sums[i] = num_internal_add_column(multiples, i, sums[i]);
  }
}

/**
 * Add the products of the first NUM_INTERNAL_ROWS_PER_PASS rows to some sums, in one pass over
 * them.
 *
 * Each half of a whole block has a loop of its own. With a single loop, gcc joins two passes to one
 * of eight rows when a program calls num_add_multiples() in one place. The sums stay in memory
 * then, and many rows take up to a quarter longer. Fewer sums have a single loop: with two of them,
 * 8 sums and fewer take up to twice as long in some programs.
 *
 * @param const struct num_multiples *multiples
 *   The rows and their factors.
 * @param double *sums
 *   The sums.
 * @param size_t count
 *   How many sums there are.
 */
static inline void num_internal_add_pass(const struct num_multiples *multiples, double *sums, size_t count) {
  if (count < NUM_SUMS_PER_BLOCK) {
    num_internal_add_columns(multiples, sums, 0, count);
    return;
  }
  size_t half = count / 2;
  num_internal_add_columns(multiples, sums, 0, half);
  num_internal_add_columns(multiples, sums, half, count);
}

/**
 * Give the part of some rows that begins at one row and at one column.
 *
 * @param const struct num_multiples *multiples
 *   The rows and their factors.
 * @param size_t row
 *   The first row of the part.
 * @param size_t column
 *   The first column of the part.
 *
 * @return struct num_multiples
 *   The part, down to the last row.
 */
static inline struct num_multiples num_internal_find_part(const struct num_multiples *multiples, size_t row, size_t column) {
  struct num_multiples part = *multiples;
  part.factors = &multiples->factors[row * multiples->factor_step];
  part.rows = &multiples->rows[(row * multiples->row_step) + column];
  part.row_count = multiples->row_count - row;
  return part;
}

/**
 * Give the rows behind the first ones. When there are none, the answer has no rows and no pointers:
 * behind the last row there is no place that a pointer may have.
 *
 * @param const struct num_multiples *multiples
 *   The rows and their factors.
 * @param size_t count
 *   How many rows to leave out, at most all.
 *
 * @return struct num_multiples
 *   The rows that are left.
 */
static inline struct num_multiples num_internal_skip_rows(const struct num_multiples *multiples, size_t count) {
  struct num_multiples rest = {.row_count = 0};
  if (multiples->row_count > count) {
    rest = num_internal_find_part(multiples, count, 0);
  }
  return rest;
}

/**
 * Add the products of all rows to some sums that stand side by side: pass after pass, and then the
 * rows that are left, one after the other.
 *
 * The rows that are left go along in a copy of the struct. In a loop over the numbers of the rows,
 * gcc adds up the products of two rows at once in some programs. It has to collect their values one
 * by one then, and three rows take twice as long.
 *
 * @param const struct num_multiples *multiples
 *   The rows and their factors.
 * @param double *sums
 *   The sums.
 * @param size_t count
 *   How many sums there are.
 */
static inline void num_internal_add_rows(const struct num_multiples *multiples, double *sums, size_t count) {
  struct num_multiples rest = *multiples;
  while (rest.row_count >= NUM_INTERNAL_ROWS_PER_PASS) {
    num_internal_add_pass(&rest, sums, count);
    rest = num_internal_skip_rows(&rest, NUM_INTERNAL_ROWS_PER_PASS);
  }
  while (rest.row_count > 0) {
    num_add_multiple(rest.factors[0], rest.rows, sums, count);
    rest = num_internal_skip_rows(&rest, 1);
  }
}

/**
 * Add the products of all rows to one block of sums. They are in an array of this function
 * meanwhile: the compiler knows that no row and no factor shares memory with it, so it can keep the
 * sums in registers.
 *
 * @param const struct num_multiples *multiples
 *   The rows and their factors.
 * @param double *sums
 *   The sums.
 * @param size_t count
 *   How many sums there are, at most NUM_SUMS_PER_BLOCK.
 */
static inline void num_internal_add_block(const struct num_multiples *multiples, double *sums, size_t count) {
  double block[NUM_SUMS_PER_BLOCK];

  // Loops, and not num_copy(): its memmove() would take as long as the sums of a few rows.
  for (size_t i = 0; i < count; i++) {
    block[i] = sums[i];
  }
  num_internal_add_rows(multiples, block, count);
  for (size_t i = 0; i < count; i++) {
    sums[i] = block[i];
  }
}

/**
 * Add the products of all rows to the sums behind the last whole block: half a block when there are
 * enough, and then those that are left.
 *
 * @param const struct num_multiples *multiples
 *   The rows and their factors.
 * @param double *sums
 *   The sums.
 * @param size_t count
 *   How many sums there are, fewer than NUM_SUMS_PER_BLOCK.
 */
static inline void num_internal_add_last_sums(const struct num_multiples *multiples, double *sums, size_t count) {
  size_t done = 0;
  if (count >= NUM_INTERNAL_SUMS_PER_HALF_BLOCK) {
    num_internal_add_block(multiples, sums, NUM_INTERNAL_SUMS_PER_HALF_BLOCK);
    done = NUM_INTERNAL_SUMS_PER_HALF_BLOCK;
  }
  if (done < count) {
    const struct num_multiples columns = num_internal_find_part(multiples, 0, done);
    num_internal_add_block(&columns, &sums[done], count - done);
  }
}

/**
 * Add the products of all rows to the sums, block after block.
 *
 * @param const struct num_multiples *multiples
 *   The rows and their factors. There is at least one row.
 * @param double *sums
 *   The sums.
 * @param size_t count
 *   How many sums there are.
 */
static inline void num_internal_add_blocks(const struct num_multiples *multiples, double *sums, size_t count) {
  size_t blocks_end = count - (count % NUM_SUMS_PER_BLOCK);
  for (size_t i = 0; i < blocks_end; i += NUM_SUMS_PER_BLOCK) {
    const struct num_multiples columns = num_internal_find_part(multiples, 0, i);
    num_internal_add_block(&columns, &sums[i], NUM_SUMS_PER_BLOCK);
  }
  if (blocks_end < count) {
    const struct num_multiples columns = num_internal_find_part(multiples, 0, blocks_end);
    num_internal_add_last_sums(&columns, &sums[blocks_end], count - blocks_end);
  }
}

/**
 * Add the multiples of many rows to a row of sums: num_add_multiple() for each row, in their order.
 *
 * Formula: sums[i] = sums[i] + factors[0] * rows[i] + factors[factor_step] * rows[row_step + i] +
 * ...
 *
 * Each sum adds its products one at a time, from the first row to the last one. So the bits are
 * those of a call of num_add_multiple() for each row, as long as the compiler joins no product with
 * a sum: the top of this file says when. gcc can join them in one of the two and not in the other.
 *
 * For many rows it is mostly faster than these calls, because it loads and stores the sums less
 * often.
 *
 * The sums share no memory with the rows or the factors, also not from the same place on.
 *
 * @param const struct num_multiples *multiples
 *   The rows and their factors. Each row has a value for each sum, and a factor.
 * @param double *sums
 *   What the products are added to.
 * @param size_t count
 *   How many sums there are.
 */
static inline void num_add_multiples(const struct num_multiples *multiples, double *sums, size_t count) {
  if (multiples->row_count == 0) {
    return;
  }

  // A block would only copy the sums of a single row there and back.
  if (multiples->row_count == 1) {
    num_add_multiple(multiples->factors[0], multiples->rows, sums, count);
    return;
  }
  num_internal_add_blocks(multiples, sums, count);
}

#endif // NUM_H
