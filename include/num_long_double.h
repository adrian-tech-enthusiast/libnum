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
 * @file num_long_double.h
 * @brief The questions, the sum and two steps of num_check.h and num_array.h for long doubles.
 *
 * Each function does what the one without the suffix l does, and that one says more about it. So no
 * number is converted before a question: a long double just above 1 is 1 as a double, and would be
 * a probability then.
 *
 * num.h doesn't include this header, because most programs calculate with double alone.
 */

#ifndef NUM_LONG_DOUBLE_H
#define NUM_LONG_DOUBLE_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include "num_check.h"

/**
 * Tell whether a long double is finite: neither infinite nor NaN.
 *
 * Only a finite number less itself is 0. isfinite() gives the same answer on the processor itself.
 * But Valgrind keeps only 64 bits of a number, and isfinite() takes an infinity of the widest type
 * for a finite number there. So every type asks in the way that is right in both places.
 *
 * @param long double value
 *   The number.
 *
 * @return bool
 *   true when it is; otherwise false.
 */
static inline bool num_is_finitel(long double value) {
  return value - value == 0.0L;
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
 * Give the largest value of an array of long doubles, or NaN when one of them is NaN.
 *
 * @param const long double *values
 *   The values.
 * @param size_t count
 *   How many there are.
 *
 * @return long double
 *   The largest value; NaN when one is NaN, and when there are none.
 */
static inline long double num_largestl(const long double *values, size_t count) {
  long double largest = (count > 0) ? values[0] : (long double)NAN;
  for (size_t i = 1; i < count; i++) {
    // No value is above NaN, so NaN stays once it is there.
    if (values[i] > largest || isnan(values[i])) {
      largest = values[i];
    }
  }
  return largest;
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
 * Set every value of an array to one number.
 *
 * @param long double value
 *   The number.
 * @param long double *values_out
 *   The array.
 * @param size_t count
 *   How many values it has.
 */
static inline void num_filll(long double value, long double *values_out, size_t count) {
  for (size_t i = 0; i < count; i++) {
    values_out[i] = value;
  }
}

/**
 * Set every value of an array to 0.
 *
 * @param long double *values_out
 *   The array.
 * @param size_t count
 *   How many values it has.
 */
static inline void num_clearl(long double *values_out, size_t count) {
  num_filll(0.0L, values_out, count);
}

#endif // NUM_LONG_DOUBLE_H
