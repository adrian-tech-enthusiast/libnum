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
 * @file array_question_unit_tests.c
 * @brief The tests of the questions to an array, and of its sums.
 */

#include <float.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <test.h>
#include <test_float.h>
#include <test_long_double.h>
#include "../include/num.h"
#include "../include/num_float.h"
#include "../include/num_long_double.h"
#include "array_question_unit_tests.h"
#include "long_double_digits.h"

/**
 * The most values that a case has.
 */
#define MOST_VALUES 4

/**
 * What the place is when an array has no largest value.
 */
#define NO_PLACE SIZE_MAX

/**
 * Stands in the place before each call. No array has so many values.
 */
#define OLD_PLACE 7

/**
 * The number of values in the room in which two arrays stand.
 */
#define ROOM_SIZE 20

/**
 * How many values each of these two arrays has.
 */
#define SHIFTED_COUNT 9

/**
 * The limit of the question about the size of the values.
 */
#define SIZE_LIMIT 2.0

/**
 * How many digits each array of the full comparison has.
 */
#define DIGIT_COUNT 4

/**
 * How many kinds of digits there are: 0, 1 and 2.
 */
#define DIGIT_KINDS 3

/**
 * How many arrays of such digits there are: 3 * 3 * 3 * 3.
 */
#define DIGIT_ARRAY_COUNT 81

/**
 * How many pairs of them hold the same digits. An array with a zeros, b ones and c twos has
 * 4! / (a! * b! * c!) orders, and this is the sum of the squares of these numbers.
 */
#define SAME_ARRAY_COUNT 639

/**
 * An array, with the answer to each question.
 */
struct array_case {

  /**
   * What is special about it.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The values, and behind them some that would change an answer.
   *
   * @var double values[MOST_VALUES].
   */
  double values[MOST_VALUES];

  /**
   * How many there are.
   *
   * @var size_t count.
   */
  size_t count;

  /**
   * Whether all are finite.
   *
   * @var bool are_finite.
   */
  bool are_finite;

  /**
   * Whether all are finite, and 0 or above.
   *
   * @var bool are_non_negative.
   */
  bool are_non_negative;

  /**
   * Whether all are at most SIZE_LIMIT in size.
   *
   * @var bool are_within.
   */
  bool are_within;

  /**
   * Whether all are probabilities.
   *
   * @var bool are_probabilities.
   */
  bool are_probabilities;

  /**
   * Whether one is NaN.
   *
   * @var bool has_nan.
   */
  bool has_nan;

  /**
   * The place of the largest one, or NO_PLACE.
   *
   * @var size_t largest.
   */
  size_t largest;

  /**
   * How far the number that is the furthest from 0 is away from it.
   *
   * @var double magnitude.
   */
  double magnitude;
};

/**
 * The arrays.
 */
static const struct array_case array_cases[] = {
  {"no value", {NAN, INFINITY, 9.0, 9.0}, 0, true, true, true, true, false, NO_PLACE, 0.0},
  {"one probability", {0.5, NAN, INFINITY, 9.0}, 1, true, true, true, true, false, 0, 0.5},
  {"three probabilities, the largest one last", {0.0, 0.5, 1.0, NAN}, 3, true, true, true, true, false, 2, 1.0},
  {"the largest one first", {1.0, 0.25, 0.5, INFINITY}, 3, true, true, true, true, false, 0, 1.0},
  {"the largest one twice", {0.25, 0.75, 0.75, NAN}, 3, true, true, true, true, false, 1, 0.75},
  {"the last one above 1", {0.0, 1.0, 1.0 + DBL_EPSILON, NAN}, 3, true, true, true, false, false, 2, 1.0 + DBL_EPSILON},
  {"zeros of both signs", {0.0, -0.0, 0.0, NAN}, 3, true, true, true, true, false, 0, 0.0},
  {"-0 before 0", {-0.0, 0.0, -1.0, NAN}, 3, true, false, true, false, false, 0, 1.0},
  {"the first one below 0", {-DBL_TRUE_MIN, 0.0, 1.0, NAN}, 3, true, false, true, false, false, 2, 1.0},
  {"numbers at the limit of the size", {-2.0, 2.0, 0.0, NAN}, 3, true, false, true, false, false, 1, 2.0},
  {"the last one above the limit", {-2.0, 0.0, 2.0 + (2.0 * DBL_EPSILON), NAN}, 3, true, false, false, false, false, 2, 2.0 + (2.0 * DBL_EPSILON)},
  {"the first one below the limit", {-2.0 - (2.0 * DBL_EPSILON), -1.0, -2.0, NAN}, 3, true, false, false, false, false, 1, 2.0 + (2.0 * DBL_EPSILON)},
  {"+infinity last", {1.0, 0.0, INFINITY, NAN}, 3, false, false, false, false, false, 2, INFINITY},
  {"-infinity first", {-INFINITY, 0.0, 1.0, NAN}, 3, false, false, false, false, false, 2, INFINITY},
  {"nothing but -infinity", {-INFINITY, -INFINITY, -INFINITY, 9.0}, 3, false, false, false, false, false, 0, INFINITY},
  {"NaN first", {NAN, 0.25, 0.5, 9.0}, 3, false, false, false, false, true, 2, NAN},
  {"NaN in the middle", {0.5, NAN, 0.25, 9.0}, 3, false, false, false, false, true, 0, NAN},
  {"NaN in the middle, and the largest one behind it", {0.25, NAN, 0.5, 9.0}, 3, false, false, false, false, true, 2, NAN},
  {"NaN last", {0.25, 0.5, NAN, 9.0}, 3, false, false, false, false, true, 1, NAN},
  {"nothing but NaN", {NAN, NAN, NAN, 9.0}, 3, false, false, false, false, true, NO_PLACE, NAN},
};

/**
 * Ask each question to each array.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_arrays(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(array_cases) / sizeof(array_cases[0]); i++) {
    const struct array_case *test = &array_cases[i];
    bool are_finite = num_are_finite(test->values, test->count);
    bool are_non_negative = num_are_finite_non_negative(test->values, test->count);
    bool are_within = num_are_within(SIZE_LIMIT, test->values, test->count);
    bool are_probabilities = num_are_probabilities(test->values, test->count);
    bool has_nan = num_has_nan(test->values, test->count);
    size_t largest = OLD_PLACE;
    bool has_largest = num_has_largest(test->values, &largest, test->count);
    size_t found = num_find_largest(test->values, test->count);
    failure_count += unit_test_report("num_are_finite()", test->name, are_finite == test->are_finite);
    failure_count += unit_test_report("num_are_finite_non_negative()", test->name, are_non_negative == test->are_non_negative);
    failure_count += unit_test_report("num_are_within()", test->name, are_within == test->are_within);
    failure_count += unit_test_report("num_are_probabilities()", test->name, are_probabilities == test->are_probabilities);
    failure_count += unit_test_report("num_has_nan()", test->name, has_nan == test->has_nan);
    failure_count += unit_test_report("num_has_largest()", test->name, has_largest == (test->largest != NO_PLACE) && largest == test->largest);
    failure_count += unit_test_report("num_find_largest()", test->name, found == test->largest);
    double magnitude = num_largest_magnitude(test->values, test->count);
    bool is_right_magnitude = isnan(test->magnitude) ? (bool)isnan(magnitude) : (magnitude == test->magnitude);
    bool has_minus = signbit(magnitude);
    failure_count += unit_test_report("num_largest_magnitude()", test->name, is_right_magnitude && !has_minus);
  }
  return failure_count;
}

/**
 * A limit, and whether two arrays are within it.
 */
struct limit_case {

  /**
   * What is special about it.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The limit.
   *
   * @var double limit.
   */
  double limit;

  /**
   * Whether 0 is within it.
   *
   * @var bool holds_zero.
   */
  bool holds_zero;

  /**
   * Whether both infinities are.
   *
   * @var bool holds_infinities.
   */
  bool holds_infinities;
};

/**
 * The limits that aren't a number above 0.
 */
static const struct limit_case limit_cases[] = {
  {"a limit that is NaN", NAN, false, false},
  {"a limit below 0", -1.0, false, false},
  {"-infinity as the limit", -INFINITY, false, false},
  {"0 as the limit", 0.0, true, false},
  {"-0 as the limit", -0.0, true, false},
  {"+infinity as the limit", INFINITY, true, true},
};

/**
 * Ask whether 0, both infinities, NaN and no value at all are within each limit.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_limits(void) {
  static const double zero[] = {0.0};
  static const double infinities[] = {INFINITY, -INFINITY};
  static const double no_number[] = {NAN};
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(limit_cases) / sizeof(limit_cases[0]); i++) {
    const struct limit_case *test = &limit_cases[i];
    bool holds_zero = num_are_within(test->limit, zero, 1);
    bool holds_infinities = num_are_within(test->limit, infinities, 2);
    bool holds_no_number = num_are_within(test->limit, no_number, 1);
    bool holds_nothing = num_are_within(test->limit, no_number, 0);
    failure_count += unit_test_report("num_are_within()", test->name, holds_zero == test->holds_zero && holds_infinities == test->holds_infinities);
    failure_count += unit_test_report("num_are_within(), a NaN and no value", test->name, !holds_no_number && holds_nothing);
  }
  return failure_count;
}

/**
 * An array of long doubles, and whether all of them are probabilities.
 */
struct probability_case {

  /**
   * What is special about it.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The values, and behind them some that are none.
   *
   * @var long double values[MOST_VALUES].
   */
  long double values[MOST_VALUES];

  /**
   * How many there are.
   *
   * @var size_t count.
   */
  size_t count;

  /**
   * Whether all are probabilities.
   *
   * @var bool expected.
   */
  bool expected;
};

/**
 * The arrays. A float holds the same numbers, so they serve for both types.
 */
static const struct probability_case probability_cases[] = {
  {"no value", {NAN, 2.0L, 2.0L, 2.0L}, 0, true},
  {"one probability", {0.5L, NAN, 2.0L, 2.0L}, 1, true},
  {"0 and 1 beside another one", {0.0L, 0.25L, 1.0L, NAN}, 3, true},
  {"the first one above 1", {1.0L + FLT_EPSILON, 0.5L, 1.0L, 2.0L}, 3, false},
  {"the last one below 0", {0.0L, 0.5L, -FLT_TRUE_MIN, 2.0L}, 3, false},
  {"NaN in the middle", {0.0L, NAN, 0.5L, 2.0L}, 3, false},
  {"+infinity last", {0.0L, 0.5L, INFINITY, 2.0L}, 3, false},
};

/**
 * Ask whether all values are probabilities, as floats and as long doubles.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_probabilities(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(probability_cases) / sizeof(probability_cases[0]); i++) {
    const struct probability_case *test = &probability_cases[i];
    float floats[MOST_VALUES];
    for (size_t k = 0; k < MOST_VALUES; k++) {
      floats[k] = (float)test->values[k];
    }
    bool float_answer = num_are_probabilitiesf(floats, test->count);
    bool long_answer = num_are_probabilitiesl(test->values, test->count);
    failure_count += unit_test_report("num_are_probabilitiesf()", test->name, float_answer == test->expected);
    failure_count += unit_test_report("num_are_probabilitiesl()", test->name, long_answer == test->expected);
  }
  return failure_count;
}

/**
 * Look for a size at each place of an array, and for one that it hasn't got.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_held_sizes(void) {
  static const size_t sizes[] = {7, 0, SIZE_MAX, 3};
  bool has_first = num_has_size(7, sizes, 3);
  bool has_zero = num_has_size(0, sizes, 3);
  bool has_last = num_has_size(SIZE_MAX, sizes, 3);
  bool has_behind = num_has_size(3, sizes, 3);
  bool has_in_none = num_has_size(7, sizes, 0);
  size_t failure_count = unit_test_report("num_has_size()", "the first one", has_first);
  failure_count += unit_test_report("num_has_size()", "0", has_zero);
  failure_count += unit_test_report("num_has_size()", "the last one, which is the largest size", has_last);
  failure_count += unit_test_report("num_has_size()", "one that stands behind the last one", !has_behind);
  return failure_count + unit_test_report("num_has_size()", "an array of no sizes", !has_in_none);
}

/**
 * Count the sizes that two arrays share.
 *
 * @return size_t
 *   The number of failed checks.
 */
static size_t check_sizes_in_both(void) {
  const size_t first[] = {7, 0, SIZE_MAX, 12, 5};
  const size_t second[] = {5, 1, 7, SIZE_MAX, 9, 12, 0};
  size_t of_all = num_count_sizes_in_both(first, 5, second, 7);
  size_t of_some = num_count_sizes_in_both(first, 4, second, 5);
  size_t the_other_way = num_count_sizes_in_both(second, 5, first, 4);
  size_t of_the_last = num_count_sizes_in_both(&first[4], 1, second, 1);
  size_t of_none = num_count_sizes_in_both(first, 1, second, 2);
  size_t failure_count = unit_test_report("num_count_sizes_in_both()", "each size of the shorter array, in another order", of_all == 5);
  failure_count += unit_test_report("num_count_sizes_in_both()", "sizes behind the two counts aren't looked at", of_some == 2);
  failure_count += unit_test_report("num_count_sizes_in_both()", "the same with the arrays exchanged", the_other_way == 2);
  failure_count += unit_test_report("num_count_sizes_in_both()", "one size each, and it is the same", of_the_last == 1);
  failure_count += unit_test_report("num_count_sizes_in_both()", "arrays that share nothing", of_none == 0);
  const size_t repeated[] = {7, 3, 7};
  size_t of_repeated = num_count_sizes_in_both(first, 5, repeated, 3);
  failure_count += unit_test_report("num_count_sizes_in_both()", "a size that one array holds twice counts twice", of_repeated == 2);
  size_t of_empty = num_count_sizes_in_both(NULL, 0, second, 7) + num_count_sizes_in_both(first, 5, NULL, 0);
  return failure_count + unit_test_report("num_count_sizes_in_both()", "NULL for no sizes", of_empty == 0);
}

/**
 * Add up numbers whose sum depends on the order: 1 is lost beside 1e16, and -1e16 takes the
 * large number away again.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_sums(void) {
  static const double values[] = {1e16, -1e16, 1.0, 9.0};
  static const double lost_first[] = {1.0, 1e16, -1e16};
  double sum = num_sum(values, 3);
  double lost_sum = num_sum(lost_first, 3);
  double single = num_sum(&values[2], 1);
  double none = num_sum(values, 0);
  size_t failure_count = unit_test_value("num_sum(): a small number behind two large ones", sum, 1.0);
  failure_count += unit_test_value("num_sum(): a small number before two large ones", lost_sum, 0.0);
  failure_count += unit_test_value("num_sum(): one number", single, 1.0);
  failure_count += unit_test_value("num_sum(): no number", none, 0.0);

  // As a float, the sum would stay at 16777216.
  static const float floats[] = {16777216.0F, 1.0F, 1.0F, 9.0F};
  double float_sum = num_sumf(floats, 3);
  double no_floats = num_sumf(floats, 0);
  failure_count += unit_test_value("num_sumf(): more digits than a float has", float_sum, 16777218.0);
  failure_count += unit_test_value("num_sumf(): no number", no_floats, 0.0);

  static const long double long_doubles[] = {0.5L, 0.25L, -2.0L, 9.0L};
  long double long_sum = num_suml(long_doubles, 3);
  long double no_long_doubles = num_suml(long_doubles, 0);
  failure_count += unit_test_valuel("num_suml(): three numbers", long_sum, -1.25L);
  return failure_count + unit_test_valuel("num_suml(): no number", no_long_doubles, 0.0L);
}

/**
 * Add up long doubles with more digits than a double has, and ask whether the number right
 * above 1 is a probability. Under Valgrind they have no more digits, and this number is 1.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_fine_digits(void) {
  bool has_all_digits = has_long_double_digits();
  long double one = strtold("1", NULL); // From a text, so that the compiler can't answer itself.
  const long double values[] = {one, LDBL_EPSILON, -one};
  long double sum = num_suml(values, 3);
  long double expected = has_all_digits ? LDBL_EPSILON : 0.0L;
  size_t failure_count = unit_test_valuel("num_suml(): more digits than a double has", sum, expected);

  const long double above_one[] = {one + LDBL_EPSILON};
  bool answer = num_are_probabilitiesl(above_one, 1);
  return failure_count + unit_test_report("num_are_probabilitiesl()", "the number right above 1", answer != has_all_digits);
}

/**
 * Give 1 + 2^-27. Its square is 1 + 2^-26 + 2^-54, and the last part is lost when the product is
 * rounded. A compiler that joins the product with the sum behind it keeps this part.
 *
 * @return double
 *   The number. It comes from a text, so that the compiler can't calculate with it itself.
 */
static double read_near_one(void) {
  return strtod("0x1.0000002p+0", NULL);
}

/**
 * Add up products: from a start value on, in order, and with a rounded product.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_sums_of_products(void) {
  static const double first[] = {2.0, -3.0, 0.5, 9.0};
  static const double second[] = {4.0, 5.0, 8.0, 9.0};
  double sum = num_sum_products(0.0, first, second, 3);
  double dot_product = num_dot_product(first, second, 3);
  double no_product = num_dot_product(first, second, 0);
  double sum_from_start = num_sum_products(100.0, first, second, 3);
  double none = num_sum_products(100.0, first, second, 0);
  size_t failure_count = unit_test_value("num_sum_products(): three products", sum, -3.0);
  failure_count += unit_test_value("num_dot_product(): three products", dot_product, -3.0);
  failure_count += unit_test_value("num_dot_product(): no product", no_product, 0.0);
  failure_count += unit_test_value("num_sum_products(): a start value", sum_from_start, 97.0);
  failure_count += unit_test_value("num_sum_products(): no product", none, 100.0);

  // The start is lost beside the first product. Added at the end, it would stay.
  static const double large[] = {1e8, -1e8};
  static const double factors[] = {1e8, 1e8};
  double lost_start = num_sum_products(1.0, large, factors, 2);
  failure_count += unit_test_value("num_sum_products(): the start value comes first", lost_start, 0.0);

  const double near_one[] = {read_near_one()};
  double rounded = num_sum_products(-1.0 - 0x1p-26, near_one, near_one, 1);
  return failure_count + unit_test_value("num_sum_products(): the product is rounded before it is added", rounded, 0.0);
}

/**
 * Take products away from a start value: in order, and with a rounded product.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_products_taken_away(void) {
  static const double first[] = {2.0, -3.0, 0.5, 9.0};
  static const double second[] = {4.0, 5.0, 8.0, 9.0};
  double rest = num_subtract_products(100.0, first, second, 3);
  double none = num_subtract_products(100.0, first, second, 0);
  size_t failure_count = unit_test_value("num_subtract_products(): three products", rest, 103.0);
  failure_count += unit_test_value("num_subtract_products(): no product", none, 100.0);

  // The start is lost beside the first product. With the sum of the products, which is 0, it would
  // stay.
  static const double large[] = {1e8, -1e8};
  static const double factors[] = {1e8, 1e8};
  double lost_start = num_subtract_products(1.0, large, factors, 2);
  failure_count += unit_test_value("num_subtract_products(): one product after the other", lost_start, 0.0);

  const double near_one[] = {read_near_one()};
  double rounded = num_subtract_products(1.0 + 0x1p-26, near_one, near_one, 1);
  return failure_count + unit_test_value("num_subtract_products(): the product is rounded before it is taken away", rounded, 0.0);
}

/**
 * Give the mean of an array: of several values, of one, and of none.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_means(void) {
  static const double values[] = {1.0, 2.0, 6.0, 100.0};
  static const double huge[] = {1e308, 1e308};
  double mean = num_mean(values, 3);
  double single = num_mean(&values[3], 1);
  double none = num_mean(values, 0);
  double too_large = num_mean(huge, 2);
  bool has_no_mean = isnan(none);
  bool is_infinite = isinf(too_large);
  size_t failure_count = unit_test_value("num_mean(): three numbers", mean, 3.0);
  failure_count += unit_test_value("num_mean(): one number", single, 100.0);
  failure_count += unit_test_report("num_mean()", "no number has no mean", has_no_mean);
  return failure_count + unit_test_report("num_mean()", "a sum that is too large for a double", is_infinite);
}

/**
 * Some values, and the largest one.
 */
struct largest_case {

  /**
   * What is special about them.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The values.
   *
   * @var long double values[MOST_VALUES].
   */
  long double values[MOST_VALUES];

  /**
   * How many there are.
   *
   * @var size_t count.
   */
  size_t count;

  /**
   * The largest one, or NaN.
   *
   * @var long double expected.
   */
  long double expected;
};

/**
 * The values, which all three types hold. What stands behind the last one is larger, so reading
 * too far shows.
 */
static const struct largest_case largest_cases[] = {
  {"no value", {9.0L, 9.0L, 9.0L, 9.0L}, 0, NAN},
  {"the largest first", {3.0L, 1.0L, 2.0L, 9.0L}, 3, 3.0L},
  {"the largest in the middle", {1.0L, 3.0L, 2.0L, 9.0L}, 3, 3.0L},
  {"the largest last", {1.0L, 2.0L, 3.0L, 9.0L}, 3, 3.0L},
  {"numbers below 0", {-3.0L, -1.0L, -2.0L, 9.0L}, 3, -1.0L},
  {"one value", {-5.0L, 9.0L, 9.0L, 9.0L}, 1, -5.0L},
  {"one value that is NaN", {NAN, 9.0L, 9.0L, 9.0L}, 1, NAN},
  {"NaN first", {NAN, 1.0L, 2.0L, 9.0L}, 3, NAN},
  {"NaN in the middle", {1.0L, NAN, 2.0L, 9.0L}, 3, NAN},
  {"NaN last", {1.0L, 2.0L, NAN, 9.0L}, 3, NAN},
  {"NaN behind +infinity", {INFINITY, NAN, 2.0L, 9.0L}, 3, NAN},
  {"NaN before +infinity", {1.0L, NAN, INFINITY, 9.0L}, 3, NAN},
  {"+infinity", {1.0L, INFINITY, 2.0L, 9.0L}, 3, INFINITY},
  {"-infinity beside a number", {-INFINITY, -7.0L, -INFINITY, 9.0L}, 3, -7.0L},
  {"nothing but -infinity", {-INFINITY, -INFINITY, -INFINITY, 9.0L}, 3, -INFINITY},
};

/**
 * Look for the largest value of each case, in the three types.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_largest_values(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(largest_cases) / sizeof(largest_cases[0]); i++) {
    const struct largest_case *test = &largest_cases[i];
    double doubles[MOST_VALUES];
    float floats[MOST_VALUES];
    for (size_t k = 0; k < MOST_VALUES; k++) {
      doubles[k] = (double)test->values[k];
      floats[k] = (float)test->values[k];
    }
    double largest = num_largest(doubles, test->count);
    float largestf = num_largestf(floats, test->count);
    long double largestl = num_largestl(test->values, test->count);
    bool is_right = unit_test_is_same_number(largest, (double)test->expected);
    failure_count += unit_test_report("num_largest()", test->name, is_right);
    is_right = unit_test_is_same_numberf(largestf, (float)test->expected);
    failure_count += unit_test_report("num_largestf()", test->name, is_right);
    is_right = unit_test_is_same_numberl(largestl, test->expected);
    failure_count += unit_test_report("num_largestl()", test->name, is_right);
  }
  return failure_count;
}

/**
 * Look for the largest of two values that differ in their last digit only.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_largest_digits(void) {
  const double doubles[] = {1.0, 1.0 + DBL_EPSILON, 1.0};
  double largest = num_largest(doubles, 3);
  size_t failure_count = unit_test_report("num_largest()", "the last digit of a double counts", largest == 1.0 + DBL_EPSILON);
  if (!has_long_double_digits()) {
    return failure_count;
  }
  const long double long_doubles[] = {1.0L, 1.0L + LDBL_EPSILON, 1.0L};
  long double largestl = num_largestl(long_doubles, 3);
  return failure_count + unit_test_report("num_largestl()", "the last digit of a long double counts", largestl == 1.0L + LDBL_EPSILON);
}

/**
 * Two arrays in one room.
 */
struct shift_case {

  /**
   * How they stand.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * Where the first one begins.
   *
   * @var size_t first_place.
   */
  size_t first_place;

  /**
   * Where the second one begins.
   *
   * @var size_t second_place.
   */
  size_t second_place;

  /**
   * How many values each has.
   *
   * @var size_t count.
   */
  size_t count;

  /**
   * Whether one begins inside the other one, but not at the same place.
   *
   * @var bool expected.
   */
  bool expected;
};

/**
 * The arrays.
 */
static const struct shift_case shift_cases[] = {
  {"one array in the place of both", 5, 5, SHIFTED_COUNT, false},
  {"the second one begins one value later", 1, 2, SHIFTED_COUNT, true},
  {"the second one begins two values later", 1, 3, SHIFTED_COUNT, true},
  {"the second one begins many values later", 1, 7, SHIFTED_COUNT, true},
  {"the second one begins at the last value of the first one", 1, 9, SHIFTED_COUNT, true},
  {"the second one stands right behind the first one", 1, 10, SHIFTED_COUNT, false},
  {"the second one stands far behind the first one", 0, 11, SHIFTED_COUNT, false},
  {"the first one begins one value later", 2, 1, SHIFTED_COUNT, true},
  {"the first one begins two values later", 3, 1, SHIFTED_COUNT, true},
  {"the first one begins many values later", 7, 1, SHIFTED_COUNT, true},
  {"the first one begins at the last value of the second one", 9, 1, SHIFTED_COUNT, true},
  {"the first one stands right behind the second one", 10, 1, SHIFTED_COUNT, false},
  {"the first one stands far behind the second one", 11, 0, SHIFTED_COUNT, false},
  {"two values side by side", 1, 2, 1, false},
  {"no values", 1, 2, 0, false},
};

/**
 * Ask about each pair of arrays, in the three types.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_shifted_arrays(void) {
  static const double doubles[ROOM_SIZE];
  static const float floats[ROOM_SIZE];
  static const long double long_doubles[ROOM_SIZE];
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(shift_cases) / sizeof(shift_cases[0]); i++) {
    const struct shift_case *test = &shift_cases[i];
    bool answer = num_are_shifted(&doubles[test->first_place], &doubles[test->second_place], test->count);
    bool answerf = num_are_shiftedf(&floats[test->first_place], &floats[test->second_place], test->count);
    bool answerl = num_are_shiftedl(&long_doubles[test->first_place], &long_doubles[test->second_place], test->count);
    failure_count += unit_test_report("num_are_shifted()", test->name, answer == test->expected);
    failure_count += unit_test_report("num_are_shiftedf()", test->name, answerf == test->expected);
    failure_count += unit_test_report("num_are_shiftedl()", test->name, answerl == test->expected);
  }
  return failure_count;
}

/**
 * Two arrays, with their largest distance and its place.
 */
struct distance_case {

  /**
   * What is special about them.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The first array. Its last value, behind the three that count, would change the answer.
   *
   * @var double first[MOST_VALUES].
   */
  double first[MOST_VALUES];

  /**
   * The second array.
   *
   * @var double second[MOST_VALUES].
   */
  double second[MOST_VALUES];

  /**
   * The largest distance.
   *
   * @var double distance.
   */
  double distance;

  /**
   * Its place, or NO_PLACE.
   *
   * @var size_t place.
   */
  size_t place;
};

/**
 * The pairs of arrays.
 */
static const struct distance_case distance_cases[] = {
  {"the largest distance first", {5.0, 1.0, 2.0, 99.0}, {1.0, 1.0, 1.0, 0.0}, 4.0, 0},
  {"the largest distance in the middle, below 0", {1.0, -3.0, 2.0, 99.0}, {1.0, 4.0, 0.0, 0.0}, 7.0, 1},
  {"the largest distance last", {1.0, 2.0, 9.0, NAN}, {1.0, 1.0, 4.0, 0.0}, 5.0, 2},
  {"two equal distances with other signs", {0.0, 3.0, 0.0, 99.0}, {0.0, 0.0, 3.0, 0.0}, 3.0, 1},
  {"two arrays that are the same", {1.0, -2.0, 3.0, 99.0}, {1.0, -2.0, 3.0, 0.0}, 0.0, 0},
  {"zeros with other signs", {0.0, -0.0, 0.0, 99.0}, {-0.0, 0.0, 0.0, 0.0}, 0.0, 0},
  {"NaN first", {NAN, 2.0, 0.0, 99.0}, {0.0, 0.0, 0.0, 0.0}, NAN, 1},
  {"NaN in the middle of the second array", {1.0, 2.0, 3.0, 99.0}, {0.0, NAN, 0.0, 0.0}, NAN, 2},
  {"NaN last", {3.0, 1.0, NAN, 99.0}, {0.0, 0.0, 0.0, 0.0}, NAN, 0},
  {"nothing but NaN", {NAN, 1.0, NAN, 99.0}, {0.0, NAN, NAN, 0.0}, NAN, NO_PLACE},
  {"+infinity", {1.0, INFINITY, 2.0, NAN}, {0.0, 0.0, 0.0, 0.0}, INFINITY, 1},
  {"-infinity", {1.0, 0.0, -INFINITY, NAN}, {0.0, 0.0, 0.0, 0.0}, INFINITY, 2},
  {"both infinities at one place", {INFINITY, 0.0, 0.0, NAN}, {-INFINITY, 9.0, 0.0, 0.0}, INFINITY, 0},
  {"the same infinity twice", {INFINITY, 1.0, 5.0, 99.0}, {INFINITY, 0.0, 1.0, 0.0}, NAN, 2},
  {"a distance that doesn't fit in a double", {0.0, DBL_MAX, 1.0, NAN}, {0.0, -DBL_MAX, 0.0, 0.0}, INFINITY, 1},
};

/**
 * Compare a distance with the one that is expected, where NaN is the same as NaN.
 *
 * @param double distance
 *   The distance.
 * @param double expected
 *   The one that is expected.
 *
 * @return bool
 *   true when they are the same, and the distance has no minus sign.
 */
static bool is_right_distance(double distance, double expected) {
  if (isnan(expected)) {
    return isnan(distance);
  }
  return distance == expected && !signbit(distance);
}

/**
 * Give the largest distance of two arrays and its place, also with the two arrays exchanged.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_distances(void) {
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(distance_cases) / sizeof(distance_cases[0]); i++) {
    const struct distance_case *test = &distance_cases[i];
    double distance = num_largest_distance(test->first, test->second, MOST_VALUES - 1);
    double exchanged = num_largest_distance(test->second, test->first, MOST_VALUES - 1);
    bool is_right = (is_right_distance(distance, test->distance) && is_right_distance(exchanged, test->distance));
    failure_count += unit_test_report("num_largest_distance()", test->name, is_right);
    size_t place = OLD_PLACE;
    bool has_one = num_has_largest_distance(test->first, test->second, &place, MOST_VALUES - 1);
    failure_count += unit_test_report("num_has_largest_distance()", test->name, has_one == (test->place != NO_PLACE) && place == test->place);
  }
  return failure_count;
}

/**
 * Compare each array of the other questions with zeros, where the distance is the largest
 * magnitude, and with itself, where it is 0.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_distances_from_zero(void) {
  static const double zeros[MOST_VALUES] = {0.0};
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(array_cases) / sizeof(array_cases[0]); i++) {
    const struct array_case *test = &array_cases[i];
    double from_zero = num_largest_distance(test->values, zeros, test->count);
    bool is_right = is_right_distance(from_zero, test->magnitude);
    failure_count += unit_test_report("num_largest_distance() from zeros", test->name, is_right);
    double from_itself = num_largest_distance(test->values, test->values, test->count);
    double expected = test->are_finite ? 0.0 : (double)NAN;
    is_right = is_right_distance(from_itself, expected);
    failure_count += unit_test_report("num_largest_distance() from itself", test->name, is_right);
  }
  return failure_count;
}

/**
 * Ask the questions about no values, where the array is NULL.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_missing_answers(void) {
  bool are_right = num_are_finite(NULL, 0) && num_are_finite_non_negative(NULL, 0) && num_are_within(SIZE_LIMIT, NULL, 0);
  bool are_probabilities = num_are_probabilities(NULL, 0) && num_are_probabilitiesf(NULL, 0) && num_are_probabilitiesl(NULL, 0);
  bool are_shifted = num_are_shifted(NULL, NULL, 0) || num_are_shiftedf(NULL, NULL, 0) || num_are_shiftedl(NULL, NULL, 0);
  size_t largest = OLD_PLACE;
  bool has_something = num_has_nan(NULL, 0) || num_has_size(0, NULL, 0) || num_has_largest(NULL, &largest, 0);
  size_t failure_count = unit_test_report("NULL for no values", "all of them are right", are_right);
  failure_count += unit_test_report("NULL for no values", "all of them are probabilities", are_probabilities);
  failure_count += unit_test_report("NULL for no values", "no array begins inside the other one", !are_shifted);
  failure_count += unit_test_report("NULL for no values", "nothing is there", !has_something && largest == NO_PLACE);
  size_t found = num_find_largest(NULL, 0);
  failure_count += unit_test_report("NULL for no values", "no place is the largest", found == NO_PLACE);
  size_t place = OLD_PLACE;
  bool has_distance = num_has_largest_distance(NULL, NULL, &place, 0);
  return failure_count + unit_test_report("NULL for no values", "no distance is there", !has_distance && place == NO_PLACE);
}

/**
 * Calculate with no values, where the array is NULL.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_missing_numbers(void) {
  bool are_sums_zero = num_sum(NULL, 0) == 0.0 && num_sumf(NULL, 0) == 0.0 && num_suml(NULL, 0) == 0.0L;
  bool are_starts_left = num_sum_products(3.0, NULL, NULL, 0) == 3.0 && num_subtract_products(3.0, NULL, NULL, 0) == 3.0;
  double dot_product = num_dot_product(NULL, NULL, 0);
  double mean = num_mean(NULL, 0);
  double largest = num_largest(NULL, 0);
  float largestf = num_largestf(NULL, 0);
  long double largestl = num_largestl(NULL, 0);
  bool are_largest_missing = isnan(largest) && isnan(largestf) && isnan(largestl);
  bool has_no_mean = isnan(mean);
  size_t failure_count = unit_test_report("NULL for no values", "the sum is 0", are_sums_zero && dot_product == 0.0);
  failure_count += unit_test_report("NULL for no values", "the start of a sum stays", are_starts_left);
  double distance = num_largest_distance(NULL, NULL, 0);
  bool is_zero = is_right_distance(distance, 0.0);
  failure_count += unit_test_report("NULL for no values", "the distance is 0", is_zero);
  failure_count += unit_test_report("NULL for no values", "there is no largest value", are_largest_missing);
  return failure_count + unit_test_report("NULL for no values", "there is no mean", has_no_mean);
}

/**
 * Check how many times an array holds a size.
 *
 * @return size_t
 *   The number of checks that failed.
 */
static size_t check_counted_sizes(void) {
  const size_t sizes[] = {7, 0, SIZE_MAX, 7, 5, 7};
  size_t sevens = num_count_size(7, sizes, 6);
  size_t first_sevens = num_count_size(7, sizes, 5);
  size_t zeros = num_count_size(0, sizes, 6);
  size_t largest = num_count_size(SIZE_MAX, sizes, 6);
  size_t missing = num_count_size(6, sizes, 6);
  size_t of_none = num_count_size(0, NULL, 0);
  size_t failure_count = unit_test_report("num_count_size()", "at the first place, inside, and at the last one", sevens == 3);
  failure_count += unit_test_report("num_count_size()", "a size behind the count isn't looked at", first_sevens == 2);
  failure_count += unit_test_report("num_count_size()", "the smallest and the largest size", zeros == 1 && largest == 1);
  failure_count += unit_test_report("num_count_size()", "a size that isn't there", missing == 0);
  return failure_count + unit_test_report("num_count_size()", "NULL for no sizes", of_none == 0);
}

/**
 * Check how many answers of a list are yes.
 *
 * @return size_t
 *   The number of checks that failed.
 */
static size_t check_counted_answers(void) {
  const bool answers[] = {true, false, true, true, false, false, true};
  size_t all = num_count_true(answers, 7);
  size_t without_last = num_count_true(answers, 6);
  size_t of_part = num_count_true(&answers[1], 3);
  size_t of_no = num_count_true(&answers[4], 2);
  size_t of_none = num_count_true(NULL, 0);
  size_t failure_count = unit_test_report("num_count_true()", "at the first place, inside, and at the last one", all == 4);
  failure_count += unit_test_report("num_count_true()", "an answer behind the count isn't looked at", without_last == 3);
  failure_count += unit_test_report("num_count_true()", "a part of an array", of_part == 2);
  failure_count += unit_test_report("num_count_true()", "an array with nothing but no", of_no == 0);
  return failure_count + unit_test_report("num_count_true()", "NULL for no answers", of_none == 0);
}

/**
 * Write the digits of a number, each one as a size, and count how many of each kind there are.
 *
 * @param size_t number
 *   The number.
 * @param size_t *digits
 *   Room for DIGIT_COUNT sizes: each is below DIGIT_KINDS.
 * @param size_t *kind_counts
 *   Room for DIGIT_KINDS counts.
 */
static void write_digits(size_t number, size_t *digits, size_t *kind_counts) {
  for (size_t i = 0; i < DIGIT_KINDS; i++) {
    kind_counts[i] = 0;
  }
  size_t rest = number;
  for (size_t i = 0; i < DIGIT_COUNT; i++) {
    digits[i] = rest % DIGIT_KINDS;
    kind_counts[digits[i]]++;
    rest /= DIGIT_KINDS;
  }
}

/**
 * Compare each array of DIGIT_COUNT digits with each other one. Two of them hold the same sizes
 * when they have equally many of each kind of digit.
 *
 * @return size_t
 *   The number of checks that failed.
 */
static size_t check_all_short_arrays(void) {
  size_t wrong_count = 0;
  size_t same_count = 0;
  for (size_t i = 0; i < DIGIT_ARRAY_COUNT * DIGIT_ARRAY_COUNT; i++) {
    size_t first[DIGIT_COUNT];
    size_t second[DIGIT_COUNT];
    size_t first_kinds[DIGIT_KINDS];
    size_t second_kinds[DIGIT_KINDS];
    write_digits(i / DIGIT_ARRAY_COUNT, first, first_kinds);
    write_digits(i % DIGIT_ARRAY_COUNT, second, second_kinds);
    bool expected = (memcmp(first_kinds, second_kinds, sizeof(first_kinds)) == 0);
    bool answer = num_has_same_sizes(first, second, DIGIT_COUNT);
    wrong_count += (answer != expected) ? 1 : 0;
    same_count += expected ? 1 : 0;
  }
  size_t failure_count = unit_test_report("num_has_same_sizes()", "the count of the pairs with the same digits", same_count == SAME_ARRAY_COUNT);
  return failure_count + unit_test_report("num_has_same_sizes()", "every pair of arrays of four digits from 0 to 2", wrong_count == 0);
}

/**
 * Check whether two arrays hold the same sizes.
 *
 * @return size_t
 *   The number of checks that failed.
 */
static size_t check_same_sizes(void) {
  const size_t first[] = {34, 2, 40, 11, 7, 1};
  const size_t second[] = {2, 7, 11, 34, 40, 3};
  bool in_another_order = num_has_same_sizes(first, second, 5);
  bool with_the_last = num_has_same_sizes(first, second, 6);
  bool of_none = num_has_same_sizes(NULL, NULL, 0);
  size_t failure_count = unit_test_report("num_has_same_sizes()", "the same sizes in another order, and none behind the count", in_another_order);
  failure_count += unit_test_report("num_has_same_sizes()", "only the last one is different", !with_the_last);
  failure_count += unit_test_report("num_has_same_sizes()", "NULL for no sizes", of_none);
  return failure_count + check_all_short_arrays();
}

/** {@inheritdoc} */
size_t run_array_question_unit_tests(void) {
  size_t failure_count = check_arrays();
  failure_count += check_limits();
  failure_count += check_probabilities();
  failure_count += check_held_sizes();
  failure_count += check_counted_sizes();
  failure_count += check_counted_answers();
  failure_count += check_same_sizes();
  failure_count += check_sizes_in_both();
  failure_count += check_sums();
  failure_count += check_fine_digits();
  failure_count += check_sums_of_products();
  failure_count += check_products_taken_away();
  failure_count += check_means();
  failure_count += check_largest_values();
  failure_count += check_largest_digits();
  failure_count += check_shifted_arrays();
  failure_count += check_distances();
  failure_count += check_distances_from_zero();
  failure_count += check_missing_answers();
  failure_count += check_missing_numbers();
  return failure_count;
}
