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
 * @file num_check.h
 * @brief Questions about a number, and short calculations with one: is it finite, is it a
 * probability, does it stand between two others?
 *
 * A NaN is never finite, a probability, or between two numbers. A question about a double has the
 * same name for the other types, with the suffix f in num_float.h and the suffix l in
 * num_long_double.h.
 */

#ifndef NUM_CHECK_H
#define NUM_CHECK_H

#include <float.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>

/**
 * What libnum assumes about the machine and the compiler. One that has it otherwise stops
 * here with the message.
 */
_Static_assert(DBL_MANT_DIG == 53 && DBL_MAX_EXP == 1024, "libnum needs the usual double of 64 bits (IEEE 754): its results would be rounded in another way");
#if defined(__FINITE_MATH_ONLY__) && __FINITE_MATH_ONLY__ > 0
#error "libnum can't be used with -ffast-math or -ffinite-math-only: the compiler then takes every number for finite, and answers without a look at it"
#endif

/**
 * A full turn as an angle: 2 times pi, as the double that is the nearest one to it. The functions
 * of math.h measure an angle in this way, and C has no name for the number. M_PI, which many
 * systems have, is missing when a program asks for C alone, as with -std=c11.
 */
#define NUM_TWO_PI 6.283185307179586

/**
 * Tell whether a double is finite: neither infinite nor NaN.
 *
 * Only a finite number less itself is 0. isfinite() gives the same answer on the processor itself.
 * But Valgrind keeps only 64 bits of a number, and isfinite() takes an infinity of the widest type
 * for a finite number there. So every type asks in the way that is right in both places.
 *
 * @param double value
 *   The number.
 *
 * @return bool
 *   true when it is; otherwise false.
 */
static inline bool num_is_finite(double value) {
  return value - value == 0.0;
}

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
  return num_is_finite(value) && value > 0.0;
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
  return num_is_finite(value) && value >= 0.0;
}

/**
 * The end of the decimals: 2^52. A double of this size or above has no room for them, so each
 * finite one is a whole number.
 */
#define NUM_INTERNAL_DECIMALS_END 4503599627370496.0

/**
 * Tell whether a number is a whole one: a count that was read from a file as a double.
 *
 * It needs no function of the math library. Below 2^52, the cast to an integer cuts the decimals
 * off, so a number that had some is another one afterwards. C defines this cast for each of these
 * numbers, because all of them fit.
 *
 * Whether the number fits a type of the program is another question: 1e300 is a whole number.
 *
 * @param double value
 *   The number.
 *
 * @return bool
 *   true for a finite number without decimals, also for 0, -0.0 and a negative one; otherwise
 *   false, also for NaN and for both infinities.
 */
static inline bool num_is_whole(double value) {
  if (value > -NUM_INTERNAL_DECIMALS_END && value < NUM_INTERNAL_DECIMALS_END) {
    return (double)(int64_t)value == value;
  }
  return num_is_finite(value);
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
 * An int and a size have questions of their own in num_size.h, num_is_int_between() and
 * num_is_size_between(): from 2^53 on, a double doesn't hold each size.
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
 * @param double place
 *   The place.
 * @param const struct num_point *first
 *   One point of the line; not NULL.
 * @param const struct num_point *second
 *   Another one, whose place may also be the smaller one; not NULL.
 *
 * @return double
 *   The value; NaN when a number is NaN. It is NaN or infinite when both points have the same
 *   place, or when a step is infinite, as the difference of 1e308 and -1e308 is. The difference of
 *   the places is an exception: when only that one is infinite, the share is 0, and the first
 *   value comes back for every place.
 */
static inline double num_interpolate(double place, const struct num_point *first, const struct num_point *second) {
  double share = (place - first->place) / (second->place - first->place);
  return first->value + (share * (second->value - first->value));
}

#endif // NUM_CHECK_H
