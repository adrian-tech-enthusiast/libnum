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
 * @file number_unit_tests.c
 * @brief The tests of the functions of one number.
 */

#include <float.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <test.h>
#include <test_float.h>
#include <test_long_double.h>
#include "../include/num.h"
#include "../include/num_float.h"
#include "../include/num_long_double.h"
#include "long_double_digits.h"
#include "number_unit_tests.h"

/**
 * A number, and the answer to each question that has fixed ends.
 */
struct number_case {

  /**
   * What the number is.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The number.
   *
   * @var double value.
   */
  double value;

  /**
   * Whether it is finite.
   *
   * @var bool is_finite.
   */
  bool is_finite;

  /**
   * Whether it is finite and above 0.
   *
   * @var bool is_positive.
   */
  bool is_positive;

  /**
   * Whether it is finite, and 0 or above.
   *
   * @var bool is_non_negative.
   */
  bool is_non_negative;

  /**
   * Whether it is a probability.
   *
   * @var bool is_probability.
   */
  bool is_probability;

  /**
   * Whether it is a probability below 1.
   *
   * @var bool is_below_one.
   */
  bool is_below_one;
};

/**
 * The numbers, from the smallest to the largest one.
 */
static const struct number_case number_cases[] = {
  {"NaN", NAN, false, false, false, false, false},
  {"-infinity", -INFINITY, false, false, false, false, false},
  {"the smallest finite number", -DBL_MAX, true, false, false, false, false},
  {"-1", -1.0, true, false, false, false, false},
  {"the number right below 0", -DBL_TRUE_MIN, true, false, false, false, false},
  {"-0", -0.0, true, false, true, true, true},
  {"0", 0.0, true, false, true, true, true},
  {"the number right above 0", DBL_TRUE_MIN, true, true, true, true, true},
  {"0.5", 0.5, true, true, true, true, true},
  {"the number right below 1", 1.0 - (DBL_EPSILON / 2.0), true, true, true, true, true},
  {"1", 1.0, true, true, true, true, false},
  {"the number right above 1", 1.0 + DBL_EPSILON, true, true, true, false, false},
  {"the largest finite number", DBL_MAX, true, true, true, false, false},
  {"+infinity", INFINITY, false, false, false, false, false},
};

/**
 * Ask the five questions about each number.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_numbers(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(number_cases) / sizeof(number_cases[0]); i++) {
    const struct number_case *test = &number_cases[i];
    bool is_finite = num_is_finite(test->value);
    bool is_positive = num_is_finite_positive(test->value);
    bool is_non_negative = num_is_finite_non_negative(test->value);
    bool is_probability = num_is_probability(test->value);
    bool is_below_one = num_is_probability_below_one(test->value);
    failure_count += unit_test_report("num_is_finite()", test->name, is_finite == test->is_finite);
    failure_count += unit_test_report("num_is_finite_positive()", test->name, is_positive == test->is_positive);
    failure_count += unit_test_report("num_is_finite_non_negative()", test->name, is_non_negative == test->is_non_negative);
    failure_count += unit_test_report("num_is_probability()", test->name, is_probability == test->is_probability);
    failure_count += unit_test_report("num_is_probability_below_one()", test->name, is_below_one == test->is_below_one);
  }
  return failure_count;
}

/**
 * A number, and whether it is a whole one.
 */
struct whole_case {

  /**
   * What the number is.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The number.
   *
   * @var double value.
   */
  double value;

  /**
   * Whether it is a whole number.
   *
   * @var bool is_whole.
   */
  bool is_whole;
};

/**
 * Check which numbers have decimals, on both sides of 2^52, where the room for them ends.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_whole_numbers(void) {
  const struct whole_case cases[] = {
    {"0", 0.0, true},
    {"-0", -0.0, true},
    {"1", 1.0, true},
    {"-3", -3.0, true},
    {"0.5", 0.5, false},
    {"-2.75", -2.75, false},
    {"the number right above 0", DBL_TRUE_MIN, false},
    {"the number right below 0", -DBL_TRUE_MIN, false},
    {"the number right below 1", 1.0 - (DBL_EPSILON / 2.0), false},
    {"the number right above 1", 1.0 + DBL_EPSILON, false},
    {"the number right below 2^31, which has decimals", 2147483648.0 - 0x1p-22, false},
    {"2^31", 2147483648.0, true},
    {"the last number with decimals, 2^52 - 0.5", 0x1p52 - 0.5, false},
    {"the whole number before 2^52", 0x1p52 - 1.0, true},
    {"2^52", 0x1p52, true},
    {"2^52 + 1", 0x1p52 + 1.0, true},
    {"the first number with decimals, -2^52 + 0.5", -0x1p52 + 0.5, false},
    {"-2^52", -0x1p52, true},
    {"2^63, which fits no integer of 64 bits", 0x1p63, true},
    {"the largest finite number", DBL_MAX, true},
    {"the smallest finite number", -DBL_MAX, true},
    {"+infinity", INFINITY, false},
    {"-infinity", -INFINITY, false},
    {"NaN", NAN, false},
  };
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
    bool is_whole = num_is_whole(cases[i].value);
    failure_count += unit_test_report("num_is_whole()", cases[i].name, is_whole == cases[i].is_whole);
  }
  return failure_count;
}

/**
 * A float, and the answer to each question.
 */
struct float_case {

  /**
   * What the number is.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The number.
   *
   * @var float value.
   */
  float value;

  /**
   * Whether it is finite.
   *
   * @var bool is_finite.
   */
  bool is_finite;

  /**
   * Whether it is a probability.
   *
   * @var bool is_probability.
   */
  bool is_probability;
};

/**
 * The floats.
 */
static const struct float_case float_cases[] = {
  {"NaN", NAN, false, false},
  {"-infinity", -INFINITY, false, false},
  {"the smallest finite float", -FLT_MAX, true, false},
  {"the number right below 0", -FLT_TRUE_MIN, true, false},
  {"-0", -0.0F, true, true},
  {"0", 0.0F, true, true},
  {"the number right above 0", FLT_TRUE_MIN, true, true},
  {"0.5", 0.5F, true, true},
  {"1", 1.0F, true, true},
  {"the number right above 1", 1.0F + FLT_EPSILON, true, false},
  {"the largest finite float", FLT_MAX, true, false},
  {"+infinity", INFINITY, false, false},
};

/**
 * Ask the two questions about each float.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_floats(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(float_cases) / sizeof(float_cases[0]); i++) {
    const struct float_case *test = &float_cases[i];
    bool is_finite = num_is_finitef(test->value);
    bool is_probability = num_is_probabilityf(test->value);
    failure_count += unit_test_report("num_is_finitef()", test->name, is_finite == test->is_finite);
    failure_count += unit_test_report("num_is_probabilityf()", test->name, is_probability == test->is_probability);
  }
  return failure_count;
}

/**
 * A long double, and the answer to each question.
 */
struct long_double_case {

  /**
   * What the number is.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The number.
   *
   * @var long double value.
   */
  long double value;

  /**
   * Whether it is finite.
   *
   * @var bool is_finite.
   */
  bool is_finite;

  /**
   * Whether it is a probability.
   *
   * @var bool is_probability.
   */
  bool is_probability;
};

/**
 * The long doubles that a double holds too.
 */
static const struct long_double_case long_double_cases[] = {
  {"NaN", NAN, false, false},
  {"-infinity", -INFINITY, false, false},
  {"-1", -1.0L, true, false},
  {"-0", -0.0L, true, true},
  {"0", 0.0L, true, true},
  {"0.5", 0.5L, true, true},
  {"1", 1.0L, true, true},
  {"a number above 1", 1.0L + DBL_EPSILON, true, false},
  {"the largest finite double", DBL_MAX, true, false},
  {"the smallest finite double", -DBL_MAX, true, false},
  {"+infinity", INFINITY, false, false},
};

/**
 * Those that only a long double holds. As a double they are 1, 0 and infinite, so a function that
 * converts them gives another answer.
 */
static const struct long_double_case fine_cases[] = {
  {"the number right above 1", 1.0L + LDBL_EPSILON, true, false},
  {"the number right below 0", -LDBL_TRUE_MIN, true, false},
  {"the number right above 0", LDBL_TRUE_MIN, true, true},
  {"the largest finite long double", LDBL_MAX, true, false},
  {"the smallest finite long double", -LDBL_MAX, true, false},
};

/**
 * Ask the two questions about each long double of a table.
 *
 * @param const struct long_double_case *cases
 *   The table.
 * @param size_t count
 *   How many cases it has.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_long_double_cases(const struct long_double_case *cases, size_t count) {
  size_t failure_count = 0;
  for (size_t i = 0; i < count; i++) {
    bool is_finite = num_is_finitel(cases[i].value);
    bool is_probability = num_is_probabilityl(cases[i].value);
    failure_count += unit_test_report("num_is_finitel()", cases[i].name, is_finite == cases[i].is_finite);
    failure_count += unit_test_report("num_is_probabilityl()", cases[i].name, is_probability == cases[i].is_probability);
  }
  return failure_count;
}

/**
 * Ask the two questions about each long double.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_long_doubles(void) {
  size_t failure_count = check_long_double_cases(long_double_cases, sizeof(long_double_cases) / sizeof(long_double_cases[0]));
  if (has_long_double_digits()) {
    failure_count += check_long_double_cases(fine_cases, sizeof(fine_cases) / sizeof(fine_cases[0]));
  }
  return failure_count;
}

/**
 * A number and two others, with what num_is_between() and num_clamp() give.
 */
struct range_case {

  /**
   * How the three stand.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The number.
   *
   * @var double value.
   */
  double value;

  /**
   * The smallest number that is allowed.
   *
   * @var double smallest.
   */
  double smallest;

  /**
   * The largest one.
   *
   * @var double largest.
   */
  double largest;

  /**
   * Whether the number stands between them.
   *
   * @var bool is_between.
   */
  bool is_between;

  /**
   * The number, cut to them.
   *
   * @var double clamped.
   */
  double clamped;
};

/**
 * The ranges.
 */
static const struct range_case range_cases[] = {
  {"a number inside", 0.5, -2.0, 3.0, true, 0.5},
  {"the smallest one", -2.0, -2.0, 3.0, true, -2.0},
  {"the largest one", 3.0, -2.0, 3.0, true, 3.0},
  {"right below the smallest one", -2.0 - (2.0 * DBL_EPSILON), -2.0, 3.0, false, -2.0},
  {"right above the largest one", 3.0 + (2.0 * DBL_EPSILON), -2.0, 3.0, false, 3.0},
  {"far below", -DBL_MAX, -2.0, 3.0, false, -2.0},
  {"far above", DBL_MAX, -2.0, 3.0, false, 3.0},
  {"-infinity", -INFINITY, -2.0, 3.0, false, -2.0},
  {"+infinity", INFINITY, -2.0, 3.0, false, 3.0},
  {"+infinity where it is allowed", INFINITY, -2.0, INFINITY, true, INFINITY},
  {"NaN", NAN, -2.0, 3.0, false, NAN},
  {"a range of one number, and this one", 7.0, 7.0, 7.0, true, 7.0},
  {"a range of one number, and a larger one", 8.0, 7.0, 7.0, false, 7.0},
  {"-0 from 0 on", -0.0, 0.0, 1.0, true, -0.0},
  {"NaN as the smallest number, and one below the largest", 1.0, NAN, 3.0, false, 1.0},
  {"NaN as the smallest number, and one above the largest", 5.0, NAN, 3.0, false, 3.0},
  {"NaN as the largest number, and one above the smallest", 1.0, -2.0, NAN, false, 1.0},
  {"NaN as the largest number, and one below the smallest", -5.0, -2.0, NAN, false, -2.0},
  {"NaN as both bounds", 1.0, NAN, NAN, false, 1.0},
};

/**
 * Ask about each range, and cut to it.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_ranges(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(range_cases) / sizeof(range_cases[0]); i++) {
    const struct range_case *test = &range_cases[i];
    bool is_between = num_is_between(test->value, test->smallest, test->largest);
    double clamped = num_clamp(test->value, test->smallest, test->largest);
    failure_count += unit_test_report("num_is_between()", test->name, is_between == test->is_between);
    bool is_right = unit_test_is_same_number(clamped, test->clamped);
    failure_count += unit_test_report("num_clamp()", test->name, is_right);
  }
  return failure_count;
}

/**
 * Two numbers, and their difference as a share.
 */
struct difference_case {

  /**
   * What is special about them.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The number.
   *
   * @var double value.
   */
  double value;

  /**
   * What it should be.
   *
   * @var double expected.
   */
  double expected;

  /**
   * The share.
   *
   * @var double share.
   */
  double share;
};

/**
 * The differences. Each share is exact, and changes when the two numbers change places.
 */
static const struct difference_case difference_cases[] = {
  {"a larger number", 3.0, 2.0, 0.5},
  {"a smaller number", 1.0, 4.0, 0.75},
  {"two numbers below 0", -3.0, -2.0, 0.5},
  {"two sides of 0", 1.0, -2.0, 1.5},
  {"the same number", 0.1, 0.1, 0.0},
  {"0 and 0", 0.0, -0.0, 0.0},
  {"0 where a number should be", 0.0, 5.0, 1.0},
  {"a number where 0 should be", 5.0, 0.0, INFINITY},
  {"+infinity where a number should be", INFINITY, 5.0, INFINITY},
  {"+infinity where 0 should be", INFINITY, 0.0, INFINITY},
  {"a number where +infinity should be", 5.0, INFINITY, NAN},
  {"the same infinity", INFINITY, INFINITY, NAN},
  {"two infinities on two sides of 0", INFINITY, -INFINITY, NAN},
  {"a difference too large for a double", 1e308, -1e308, INFINITY},
  {"NaN", NAN, 5.0, NAN},
  {"NaN where a number should be", 5.0, NAN, NAN},
};

/**
 * Compare each two numbers.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_differences(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(difference_cases) / sizeof(difference_cases[0]); i++) {
    const struct difference_case *test = &difference_cases[i];
    double share = num_relative_difference(test->value, test->expected);
    bool is_right = unit_test_is_same_number(share, test->share);
    failure_count += unit_test_report("num_relative_difference()", test->name, is_right);
  }
  return failure_count;
}

/**
 * A line through two points, and its value at one place.
 */
struct line_case {

  /**
   * What is special about it.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * One point of the line.
   *
   * @var struct num_point first.
   */
  struct num_point first;

  /**
   * The other point.
   *
   * @var struct num_point second.
   */
  struct num_point second;

  /**
   * The place.
   *
   * @var double place.
   */
  double place;

  /**
   * The value at the place.
   *
   * @var double value.
   */
  double value;
};

/**
 * The lines. The numbers of the cases about the order of the steps were calculated by hand with
 * each order: only this one gives these last bits.
 */
static const struct line_case line_cases[] = {
  {"halfway", {1.0, 10.0}, {3.0, 20.0}, 2.0, 15.0},
  {"a quarter of the way", {1.0, 10.0}, {3.0, 20.0}, 1.5, 12.5},
  {"a line that goes down", {1.0, 20.0}, {3.0, 10.0}, 1.5, 17.5},
  {"the second point on the left", {3.0, 20.0}, {1.0, 10.0}, 1.5, 12.5},
  {"a flat line", {1.0, 5.0}, {3.0, 5.0}, 7.25, 5.0},
  {"a place before the first point", {1.0, 10.0}, {3.0, 20.0}, 0.0, 5.0},
  {"a place behind the second point", {1.0, 10.0}, {3.0, 20.0}, 5.0, 30.0},
  {"the first place gives exactly the first value", {0.1, 1.0 / 7.0}, {0.3, 0.7}, 0.1, 1.0 / 7.0},
  {"the second place gives the second value but for its last bit", {0.0, 1.0 / 7.0}, {1.0, 1.0 / 30.0}, 1.0, 0x1.111111111111p-5},
  {"the order of the steps, below 1", {0.1, 1.0 / 7.0}, {0.3, 1.0}, 0.2, 0x1.2492492492494p-1},
  {"the order of the steps, above 1", {0.4, 4.0 / 7.0}, {0.7, 7.0 / 3.0}, 0.5, 0x1.28a28a28a28a2p+0},
  {"two points at the same place, and another place", {1.0, 10.0}, {1.0, 20.0}, 2.0, INFINITY},
  {"two points at the same place, and this place", {1.0, 10.0}, {1.0, 20.0}, 1.0, NAN},
  {"a place that is NaN", {1.0, 10.0}, {3.0, 20.0}, NAN, NAN},
  {"a value that is NaN", {1.0, NAN}, {3.0, 20.0}, 2.0, NAN},
  {"a second value that is infinite", {1.0, 10.0}, {3.0, INFINITY}, 2.0, INFINITY},
  {"a second place that is infinite", {1.0, 10.0}, {INFINITY, 20.0}, 2.0, 10.0},
  {"a first place that is infinite", {INFINITY, 10.0}, {1.0, 20.0}, 2.0, NAN},
  {"the first place, where the first value is -0", {1.0, -0.0}, {3.0, 5.0}, 1.0, 0.0},
  {"a second value that is lost beside the first one", {0.0, 1e16}, {1.0, 1.0}, 1.0, 0.0},
  {"values too far from each other, at the first place", {0.0, 1e308}, {1.0, -1e308}, 0.0, NAN},
  {"values too far from each other, halfway", {0.0, 1e308}, {1.0, -1e308}, 0.5, -INFINITY},
  {"places too far from each other, halfway", {-1e308, 1.0}, {1e308, 2.0}, 0.0, 1.0},
  {"places too far from each other, at the second place", {-1e308, 1.0}, {1e308, 2.0}, 1e308, NAN},
  {"a place too far from the first one", {-1e308, 1.0}, {0.0, 2.0}, 1e308, INFINITY},
  {"a place too far from the first one, on a flat line", {-1e308, 1.0}, {0.0, 1.0}, 1e308, NAN},
};

/**
 * Check each line at one place.
 *
 * @return size_t
 *   The number of checks that failed.
 */
static size_t check_lines(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(line_cases) / sizeof(line_cases[0]); i++) {
    const struct line_case *test = &line_cases[i];
    double value = num_interpolate(test->place, &test->first, &test->second);
    bool is_right = unit_test_is_same_number(value, test->value);
    failure_count += unit_test_report("num_interpolate()", test->name, is_right);
  }
  return failure_count;
}

/**
 * A number, a weight, and what num_weigh() gives.
 */
struct weight_case {

  /**
   * What the two are.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The number.
   *
   * @var long double value.
   */
  long double value;

  /**
   * The weight.
   *
   * @var long double weight.
   */
  long double weight;

  /**
   * The product, with its sign.
   *
   * @var long double expected.
   */
  long double expected;
};

/**
 * The weights. All three types hold these numbers. The usual product is NaN in the first three
 * cases, and -0 in the next three.
 */
static const struct weight_case weight_cases[] = {
  {"+infinity and 0", INFINITY, 0.0L, 0.0L},
  {"-infinity and 0", -INFINITY, 0.0L, 0.0L},
  {"NaN and 0", NAN, 0.0L, 0.0L},
  {"a number below 0, and 0", -3.0L, 0.0L, 0.0L},
  {"-0 and 0", -0.0L, 0.0L, 0.0L},
  {"a number and -0", 3.0L, -0.0L, 0.0L},
  {"a number below 0, and -0", -3.0L, -0.0L, 0.0L},
  {"-infinity and -0", -INFINITY, -0.0L, 0.0L},
  {"a number and 0", 3.0L, 0.0L, 0.0L},
  {"a number and a weight", 3.0L, 0.25L, 0.75L},
  {"a number below 0, and a weight", -3.0L, 0.25L, -0.75L},
  {"a number and a weight below 0", 3.0L, -0.5L, -1.5L},
  {"a weight above 1", 3.0L, 4.0L, 12.0L},
  {"0 and a weight below 0", 0.0L, -0.5L, -0.0L},
  {"+infinity and a weight", INFINITY, 0.25L, INFINITY},
  {"-infinity and a weight", -INFINITY, 0.25L, -INFINITY},
  {"NaN and a weight", NAN, 0.25L, NAN},
  {"a weight that is NaN", 3.0L, NAN, NAN},
  {"0 and an infinite weight", 0.0L, INFINITY, NAN},
};

/**
 * Multiply each number by its weight, in the three types.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_weights(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(weight_cases) / sizeof(weight_cases[0]); i++) {
    const struct weight_case *test = &weight_cases[i];
    double product = num_weigh((double)test->value, (double)test->weight);
    float productf = num_weighf((float)test->value, (float)test->weight);
    long double productl = num_weighl(test->value, test->weight);
    bool is_right = unit_test_is_same_number(product, (double)test->expected);
    failure_count += unit_test_report("num_weigh()", test->name, is_right);
    is_right = unit_test_is_same_numberf(productf, (float)test->expected);
    failure_count += unit_test_report("num_weighf()", test->name, is_right);
    is_right = unit_test_is_same_numberl(productl, test->expected);
    failure_count += unit_test_report("num_weighl()", test->name, is_right);
  }
  return failure_count;
}

/**
 * Check that the product of doubles isn't one of floats, and that of long doubles isn't one of
 * doubles.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_digits_of_weights(void) {
  double product = num_weigh(1.0 + DBL_EPSILON, 0.5);
  size_t failure_count = unit_test_report("num_weigh()", "the last digit of a double stays", product == 0.5 + (DBL_EPSILON / 2.0));
  if (!has_long_double_digits()) {
    return failure_count;
  }
  long double productl = num_weighl(1.0L + LDBL_EPSILON, 0.5L);
  return failure_count + unit_test_report("num_weighl()", "the last digit of a long double stays", productl == 0.5L + (LDBL_EPSILON / 2.0L));
}

/**
 * Compare the full turn with its bits, and with the angle that the cosine gives for a half turn.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_full_turn(void) {
  double half_turn = acos(-1.0);
  size_t failure_count = unit_test_report("NUM_TWO_PI", "has the bits of the nearest double", NUM_TWO_PI == 0x1.921fb54442d18p+2);
  return failure_count + unit_test_report("NUM_TWO_PI", "is twice the angle whose cosine is -1", NUM_TWO_PI == 2.0 * half_turn);
}

/** {@inheritdoc} */
size_t run_number_unit_tests(void) {
  size_t failure_count = check_numbers();
  failure_count += check_whole_numbers();
  failure_count += check_floats();
  failure_count += check_long_doubles();
  failure_count += check_ranges();
  failure_count += check_differences();
  failure_count += check_lines();
  failure_count += check_weights();
  failure_count += check_digits_of_weights();
  failure_count += check_full_turn();
  return failure_count;
}
