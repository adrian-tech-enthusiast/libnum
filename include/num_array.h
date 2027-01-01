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
 * @file num_array.h
 * @brief Questions about an array of numbers, and short steps with arrays: fill, copy, add, scale.
 *
 * A single number comes first, then what is read, then the place for the results, and the count is
 * the last one. An array may be NULL when its count is 0. Otherwise it must hold as many values as
 * the count says: a function can't find that out, and it refuses nothing.
 *
 * The place for the results may be an array that is read, itself: then each value is replaced. It
 * must not begin inside of one. Only num_copy() allows that too.
 *
 * Each step rounds on its own, from the first value to the last one. So a result has the same bits
 * as a loop that was written out. A product that is added is two steps, and a compiler may join
 * them. With -ffp-contract=off it doesn't, and gcc doesn't with -std=c11 either. What the caller is
 * compiled with decides.
 *
 * num_float.h and num_long_double.h have some of the questions for the other types.
 */

#ifndef NUM_ARRAY_H
#define NUM_ARRAY_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "num_check.h"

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
    if (!num_is_finite(values[i])) {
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
 * @param double limit
 *   The largest size that is allowed.
 * @param const double *values
 *   The values.
 * @param size_t count
 *   How many there are.
 *
 * @return bool
 *   true when all are, also when there are none; otherwise false, also when one or the limit is
 *   NaN. No value is within a limit below 0.
 */
static inline bool num_are_within(double limit, const double *values, size_t count) {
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
 * Find the largest value of an array of doubles, and give its place.
 *
 * It is for a program that has looked at its values before, or that has its own answer to an array
 * without a largest value. num_has_largest() asks that question too.
 *
 * A NaN is never the largest one, whatever place it has. Infinity can be.
 *
 * @param const double *values
 *   The values.
 * @param size_t count
 *   How many there are.
 *
 * @return size_t
 *   The place of the largest value, counted from 0; the first one of several equal values.
 *   SIZE_MAX when there is none, because the array is empty or has only NaN. Look at it before you
 *   use the place: on most computers values[SIZE_MAX] is the memory in front of the array, and the
 *   program goes on with a wrong number.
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
  return (largest < count) ? largest : SIZE_MAX;
}

/**
 * Tell whether an array has a largest value, and where it is.
 *
 * A NaN is never the largest one, whatever place it has. Infinity can be. num_find_largest() gives
 * the place as its answer, and num_largest() the value, which is NaN when there is one.
 *
 * @param const double *values
 *   The values.
 * @param size_t *place_out
 *   Receives the place of the largest value, counted from 0; the first one of several equal values.
 *   It is SIZE_MAX when there is none, which is no place of an array.
 * @param size_t count
 *   How many values there are.
 *
 * @return bool
 *   true when there is one; false for an array that is empty or has only NaN.
 */
static inline bool num_has_largest(const double *values, size_t *place_out, size_t count) {
  *place_out = num_find_largest(values, count);
  return *place_out != SIZE_MAX;
}

/**
 * Give the largest value of an array of doubles, or NaN when one of them is NaN.
 *
 * So one look at the result tells whether something is wrong with the values. num_has_largest()
 * gives the place instead, and passes over NaN.
 *
 * @param const double *values
 *   The values.
 * @param size_t count
 *   How many there are.
 *
 * @return double
 *   The largest value; NaN when one is NaN, and when there are none.
 */
static inline double num_largest(const double *values, size_t count) {
  double largest = (count > 0) ? values[0] : (double)NAN;
  for (size_t i = 1; i < count; i++) {
    // No value is above NaN, so NaN stays once it is there.
    if (values[i] > largest || isnan(values[i])) {
      largest = values[i];
    }
  }
  return largest;
}

/**
 * Give the largest magnitude in an array: how far the number that is the furthest from 0 is away
 * from it, whatever its sign is.
 *
 * A program divides by it before it squares the values, so that no square overflows.
 *
 * @param const double *values
 *   The values.
 * @param size_t count
 *   How many there are.
 *
 * @return double
 *   The largest magnitude, at least 0. It is 0 when there are no values, because then nothing is
 *   away from 0; infinite when one value is; and NaN when one is NaN, whatever the others are.
 */
static inline double num_largest_magnitude(const double *values, size_t count) {
  double largest = 0.0;
  for (size_t i = 0; i < count; i++) {
    double magnitude = fabs(values[i]);

    // No value is above NaN, so NaN stays once it is there.
    if (magnitude > largest || isnan(magnitude)) {
      largest = magnitude;
    }
  }
  return largest;
}

/**
 * Give the largest distance between two arrays: how far apart two values at the same place are, at
 * the place where they are the furthest apart.
 *
 * It is also called the Chebyshev distance, or the maximum metric. num_has_largest_distance() gives
 * the place instead, and passes over NaN.
 *
 * @param const double *first
 *   One array.
 * @param const double *second
 *   The other one.
 * @param size_t count
 *   How many values each has.
 *
 * @return double
 *   The largest distance, at least 0. It is 0 when there are no values; infinite when one distance
 *   is, or doesn't fit in a double; and NaN when one is NaN, whatever the others are. Two
 *   infinities with the same sign have no distance, so it is NaN for them too.
 *
 * @see https://en.wikipedia.org/wiki/Chebyshev_distance
 */
static inline double num_largest_distance(const double *first, const double *second, size_t count) {
  double largest = 0.0;
  for (size_t i = 0; i < count; i++) {
    double distance = fabs(first[i] - second[i]);

    // No distance is above NaN, so NaN stays once it is there.
    if (distance > largest || isnan(distance)) {
      largest = distance;
    }
  }
  return largest;
}

/**
 * Tell whether two arrays have a largest distance, and at which place.
 *
 * A distance that is NaN is never the largest one, whatever place it has. num_largest_distance()
 * gives the distance instead of its place, and NaN when there is one.
 *
 * @param const double *first
 *   One array.
 * @param const double *second
 *   The other one.
 * @param size_t *place_out
 *   Receives the place of the largest distance, counted from 0; the first one of several equal
 *   distances, which is 0 for two arrays that are the same. It is SIZE_MAX when there is none.
 * @param size_t count
 *   How many values each array has.
 *
 * @return bool
 *   true when there is one; false for arrays that are empty or have only distances that are NaN.
 */
static inline bool num_has_largest_distance(const double *first, const double *second, size_t *place_out, size_t count) {
  double largest = -1.0; // Below every distance, also below 0.
  *place_out = SIZE_MAX;
  for (size_t i = 0; i < count; i++) {
    double distance = fabs(first[i] - second[i]);
    if (distance > largest) {
      largest = distance;
      *place_out = i;
    }
  }
  return largest >= 0.0;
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
 * A sum that has a bias begins with it: added at the end, it would give other last bits. Without a
 * start value, num_dot_product() says it shorter.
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
 * Give the dot product of two arrays: the sum of their products, value by value.
 *
 * Formula: first[0] * second[0] + first[1] * second[1] + ...
 *
 * @param const double *first
 *   The values of the first array.
 * @param const double *second
 *   The values of the second array.
 * @param size_t count
 *   How many values each array has.
 *
 * @return double
 *   The sum; 0 when there are no values.
 */
static inline double num_dot_product(const double *first, const double *second, size_t count) {
  return num_sum_products(0.0, first, second, count);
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
 * Set every value of an array to 0.
 *
 * @param double *values_out
 *   The array.
 * @param size_t count
 *   How many values it has.
 */
static inline void num_clear(double *values_out, size_t count) {
  num_fill(0.0, values_out, count);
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

#endif // NUM_ARRAY_H
