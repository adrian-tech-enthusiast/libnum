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
 * @file num_float.h
 * @brief The questions, the sum and two steps of num_check.h and num_array.h for floats.
 *
 * Each function does what the one without the suffix f does, and that one says more about it. So no
 * number is converted before a question, and none is rounded.
 *
 * num.h doesn't include this header, because most programs calculate with double alone.
 */

#ifndef NUM_FLOAT_H
#define NUM_FLOAT_H

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include "num_check.h"

/**
 * Tell whether a float is finite: neither infinite nor NaN.
 *
 * Only a finite number less itself is 0. isfinite() gives the same answer on the processor itself.
 * But Valgrind keeps only 64 bits of a number, and isfinite() takes an infinity of the widest type
 * for a finite number there. So every type asks in the way that is right in both places.
 *
 * @param float value
 *   The number.
 *
 * @return bool
 *   true when it is; otherwise false.
 */
static inline bool num_is_finitef(float value) {
  return value - value == 0.0F;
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
 * Give the largest value of an array of floats, or NaN when one of them is NaN.
 *
 * @param const float *values
 *   The values.
 * @param size_t count
 *   How many there are.
 *
 * @return float
 *   The largest value; NaN when one is NaN, and when there are none.
 */
static inline float num_largestf(const float *values, size_t count) {
  float largest = (count > 0) ? values[0] : NAN;
  for (size_t i = 1; i < count; i++) {
    // No value is above NaN, so NaN stays once it is there.
    if (values[i] > largest || isnan(values[i])) {
      largest = values[i];
    }
  }
  return largest;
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
 * Set every value of an array to one number.
 *
 * @param float value
 *   The number.
 * @param float *values_out
 *   The array.
 * @param size_t count
 *   How many values it has.
 */
static inline void num_fillf(float value, float *values_out, size_t count) {
  for (size_t i = 0; i < count; i++) {
    values_out[i] = value;
  }
}

/**
 * Set every value of an array to 0.
 *
 * @param float *values_out
 *   The array.
 * @param size_t count
 *   How many values it has.
 */
static inline void num_clearf(float *values_out, size_t count) {
  num_fillf(0.0F, values_out, count);
}

#endif // NUM_FLOAT_H
