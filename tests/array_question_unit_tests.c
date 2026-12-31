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
#include <limits.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <test.h>
#include "../include/num.h"
#include "array_question_unit_tests.h"
#include "long_double_digits.h"

/**
 * The most values that a case has.
 */
#define MOST_VALUES 4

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
 * A value, and what an array with it alone counts.
 */
struct answer_case {

  /**
   * What the value is.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The value.
   *
   * @var int value.
   */
  int value;

  /**
   * 1 when it isn't 0; otherwise 0.
   *
   * @var size_t expected.
   */
  size_t expected;
};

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
   * @var int are_finite.
   */
  int are_finite;

  /**
   * Whether all are finite, and 0 or above.
   *
   * @var int are_non_negative.
   */
  int are_non_negative;

  /**
   * Whether all are at most SIZE_LIMIT in size.
   *
   * @var int are_within.
   */
  int are_within;

  /**
   * Whether all are probabilities.
   *
   * @var int are_probabilities.
   */
  int are_probabilities;

  /**
   * Whether one is NaN.
   *
   * @var int holds_nan.
   */
  int holds_nan;

  /**
   * The place of the largest one, or the count.
   *
   * @var size_t largest.
   */
  size_t largest;
};

/**
 * The arrays.
 */
static const struct array_case array_cases[] = {
  {"no value", {NAN, INFINITY, 9.0, 9.0}, 0, 1, 1, 1, 1, 0, 0},
  {"one probability", {0.5, NAN, INFINITY, 9.0}, 1, 1, 1, 1, 1, 0, 0},
  {"three probabilities, the largest one last", {0.0, 0.5, 1.0, NAN}, 3, 1, 1, 1, 1, 0, 2},
  {"the largest one first", {1.0, 0.25, 0.5, INFINITY}, 3, 1, 1, 1, 1, 0, 0},
  {"the largest one twice", {0.25, 0.75, 0.75, NAN}, 3, 1, 1, 1, 1, 0, 1},
  {"the last one above 1", {0.0, 1.0, 1.0 + DBL_EPSILON, NAN}, 3, 1, 1, 1, 0, 0, 2},
  {"zeros of both signs", {0.0, -0.0, 0.0, NAN}, 3, 1, 1, 1, 1, 0, 0},
  {"-0 before 0", {-0.0, 0.0, -1.0, NAN}, 3, 1, 0, 1, 0, 0, 0},
  {"the first one below 0", {-DBL_TRUE_MIN, 0.0, 1.0, NAN}, 3, 1, 0, 1, 0, 0, 2},
  {"numbers at the limit of the size", {-2.0, 2.0, 0.0, NAN}, 3, 1, 0, 1, 0, 0, 1},
  {"the last one above the limit", {-2.0, 0.0, 2.0 + (2.0 * DBL_EPSILON), NAN}, 3, 1, 0, 0, 0, 0, 2},
  {"the first one below the limit", {-2.0 - (2.0 * DBL_EPSILON), -1.0, -2.0, NAN}, 3, 1, 0, 0, 0, 0, 1},
  {"+infinity last", {1.0, 0.0, INFINITY, NAN}, 3, 0, 0, 0, 0, 0, 2},
  {"-infinity first", {-INFINITY, 0.0, 1.0, NAN}, 3, 0, 0, 0, 0, 0, 2},
  {"nothing but -infinity", {-INFINITY, -INFINITY, -INFINITY, 9.0}, 3, 0, 0, 0, 0, 0, 0},
  {"NaN first", {NAN, 0.25, 0.5, 9.0}, 3, 0, 0, 0, 0, 1, 2},
  {"NaN in the middle", {0.5, NAN, 0.25, 9.0}, 3, 0, 0, 0, 0, 1, 0},
  {"NaN last", {0.25, 0.5, NAN, 9.0}, 3, 0, 0, 0, 0, 1, 1},
  {"nothing but NaN", {NAN, NAN, NAN, 9.0}, 3, 0, 0, 0, 0, 1, 3},
};

/**
 * Ask each question to each array.
 *
 * @return int
 *   The number of failures.
 */
static int check_arrays(void) {
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(array_cases) / sizeof(array_cases[0]); i++) {
    const struct array_case *test = &array_cases[i];
    int are_finite = num_are_finite(test->values, test->count);
    int are_non_negative = num_are_finite_non_negative(test->values, test->count);
    int are_within = num_are_within(test->values, SIZE_LIMIT, test->count);
    int are_probabilities = num_are_probabilities(test->values, test->count);
    int holds_nan = num_holds_nan(test->values, test->count);
    size_t largest = num_find_largest(test->values, test->count);
    failure_count += unit_test_report("num_are_finite()", are_finite == test->are_finite, test->name);
    failure_count += unit_test_report("num_are_finite_non_negative()", are_non_negative == test->are_non_negative, test->name);
    failure_count += unit_test_report("num_are_within()", are_within == test->are_within, test->name);
    failure_count += unit_test_report("num_are_probabilities()", are_probabilities == test->are_probabilities, test->name);
    failure_count += unit_test_report("num_holds_nan()", holds_nan == test->holds_nan, test->name);
    failure_count += unit_test_report("num_find_largest()", largest == test->largest, test->name);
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
   * @var int holds_zero.
   */
  int holds_zero;

  /**
   * Whether both infinities are.
   *
   * @var int holds_infinities.
   */
  int holds_infinities;
};

/**
 * The limits that aren't a number above 0.
 */
static const struct limit_case limit_cases[] = {
  {"a limit that is NaN", NAN, 0, 0},
  {"a limit below 0", -1.0, 0, 0},
  {"-infinity as the limit", -INFINITY, 0, 0},
  {"0 as the limit", 0.0, 1, 0},
  {"-0 as the limit", -0.0, 1, 0},
  {"+infinity as the limit", INFINITY, 1, 1},
};

/**
 * Ask whether 0, both infinities, NaN and no value at all are within each limit.
 *
 * @return int
 *   The number of failures.
 */
static int check_limits(void) {
  static const double zero[] = {0.0};
  static const double infinities[] = {INFINITY, -INFINITY};
  static const double no_number[] = {NAN};
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(limit_cases) / sizeof(limit_cases[0]); i++) {
    const struct limit_case *test = &limit_cases[i];
    int holds_zero = num_are_within(zero, test->limit, 1);
    int holds_infinities = num_are_within(infinities, test->limit, 2);
    int holds_no_number = num_are_within(no_number, test->limit, 1);
    int holds_nothing = num_are_within(no_number, test->limit, 0);
    failure_count += unit_test_report("num_are_within()", holds_zero == test->holds_zero && holds_infinities == test->holds_infinities, test->name);
    failure_count += unit_test_report("num_are_within(), a NaN and no value", holds_no_number == 0 && holds_nothing == 1, test->name);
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
   * @var int expected.
   */
  int expected;
};

/**
 * The arrays. A float holds the same numbers, so they serve for both types.
 */
static const struct probability_case probability_cases[] = {
  {"no value", {NAN, 2.0L, 2.0L, 2.0L}, 0, 1},
  {"one probability", {0.5L, NAN, 2.0L, 2.0L}, 1, 1},
  {"0 and 1 beside another one", {0.0L, 0.25L, 1.0L, NAN}, 3, 1},
  {"the first one above 1", {1.0L + FLT_EPSILON, 0.5L, 1.0L, 2.0L}, 3, 0},
  {"the last one below 0", {0.0L, 0.5L, -FLT_TRUE_MIN, 2.0L}, 3, 0},
  {"NaN in the middle", {0.0L, NAN, 0.5L, 2.0L}, 3, 0},
  {"+infinity last", {0.0L, 0.5L, INFINITY, 2.0L}, 3, 0},
};

/**
 * Ask whether all values are probabilities, as floats and as long doubles.
 *
 * @return int
 *   The number of failures.
 */
static int check_probabilities(void) {
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(probability_cases) / sizeof(probability_cases[0]); i++) {
    const struct probability_case *test = &probability_cases[i];
    float floats[MOST_VALUES];
    for (size_t k = 0; k < MOST_VALUES; k++) {
      floats[k] = (float)test->values[k];
    }
    int float_answer = num_are_probabilitiesf(floats, test->count);
    int long_answer = num_are_probabilitiesl(test->values, test->count);
    failure_count += unit_test_report("num_are_probabilitiesf()", float_answer == test->expected, test->name);
    failure_count += unit_test_report("num_are_probabilitiesl()", long_answer == test->expected, test->name);
  }
  return failure_count;
}

/**
 * Look for a size at each place of an array, and for one that it hasn't got.
 *
 * @return int
 *   The number of failures.
 */
static int check_held_sizes(void) {
  static const size_t sizes[] = {7, 0, SIZE_MAX, 3};
  int holds_first = num_holds_size(7, sizes, 3);
  int holds_zero = num_holds_size(0, sizes, 3);
  int holds_last = num_holds_size(SIZE_MAX, sizes, 3);
  int holds_behind = num_holds_size(3, sizes, 3);
  int holds_in_none = num_holds_size(7, sizes, 0);
  int failure_count = unit_test_report("num_holds_size()", holds_first == 1, "the first one");
  failure_count += unit_test_report("num_holds_size()", holds_zero == 1, "0");
  failure_count += unit_test_report("num_holds_size()", holds_last == 1, "the last one, which is the largest size");
  failure_count += unit_test_report("num_holds_size()", holds_behind == 0, "one that stands behind the last one");
  return failure_count + unit_test_report("num_holds_size()", holds_in_none == 0, "an array of no sizes");
}

/**
 * Count the sizes that two arrays share.
 *
 * @return int
 *   The number of failed checks.
 */
static int check_common_sizes(void) {
  const size_t first[] = {7, 0, SIZE_MAX, 12, 5};
  const size_t second[] = {5, 1, 7, SIZE_MAX, 9, 12, 0};
  size_t of_all = num_count_common_sizes(first, 5, second, 7);
  size_t of_some = num_count_common_sizes(first, 4, second, 5);
  size_t the_other_way = num_count_common_sizes(second, 5, first, 4);
  size_t of_the_last = num_count_common_sizes(&first[4], 1, second, 1);
  size_t of_none = num_count_common_sizes(first, 1, second, 2);
  int failure_count = unit_test_report("num_count_common_sizes()", of_all == 5, "each size of the shorter array, in another order");
  failure_count += unit_test_report("num_count_common_sizes()", of_some == 2, "sizes behind the two counts aren't looked at");
  failure_count += unit_test_report("num_count_common_sizes()", the_other_way == 2, "the same with the arrays exchanged");
  failure_count += unit_test_report("num_count_common_sizes()", of_the_last == 1, "one size each, and it is the same");
  failure_count += unit_test_report("num_count_common_sizes()", of_none == 0, "arrays that share nothing");
  const size_t repeated[] = {7, 3, 7};
  size_t of_repeated = num_count_common_sizes(first, 5, repeated, 3);
  failure_count += unit_test_report("num_count_common_sizes()", of_repeated == 2, "a size that one array holds twice counts twice");
  size_t of_empty = num_count_common_sizes(NULL, 0, second, 7) + num_count_common_sizes(first, 5, NULL, 0);
  return failure_count + unit_test_report("num_count_common_sizes()", of_empty == 0, "NULL for no sizes");
}

/**
 * Add up numbers whose sum depends on the order: 1 is lost beside 1e16, and -1e16 takes the
 * large number away again.
 *
 * @return int
 *   The number of failures.
 */
static int check_sums(void) {
  static const double values[] = {1e16, -1e16, 1.0, 9.0};
  static const double lost_first[] = {1.0, 1e16, -1e16};
  double sum = num_sum(values, 3);
  double lost_sum = num_sum(lost_first, 3);
  double single = num_sum(&values[2], 1);
  double none = num_sum(values, 0);
  int failure_count = unit_test_value("num_sum(): a small number behind two large ones", sum, 1.0, 0.0);
  failure_count += unit_test_value("num_sum(): a small number before two large ones", lost_sum, 0.0, 0.0);
  failure_count += unit_test_value("num_sum(): one number", single, 1.0, 0.0);
  failure_count += unit_test_value("num_sum(): no number", none, 0.0, 0.0);

  // As a float, the sum would stay at 16777216.
  static const float floats[] = {16777216.0F, 1.0F, 1.0F, 9.0F};
  double float_sum = num_sumf(floats, 3);
  double no_floats = num_sumf(floats, 0);
  failure_count += unit_test_value("num_sumf(): more digits than a float has", float_sum, 16777218.0, 0.0);
  failure_count += unit_test_value("num_sumf(): no number", no_floats, 0.0, 0.0);

  static const long double long_doubles[] = {0.5L, 0.25L, -2.0L, 9.0L};
  long double long_sum = num_suml(long_doubles, 3);
  long double no_long_doubles = num_suml(long_doubles, 0);
  failure_count += unit_test_valuel("num_suml(): three numbers", long_sum, -1.25L, 0.0L);
  return failure_count + unit_test_valuel("num_suml(): no number", no_long_doubles, 0.0L, 0.0L);
}

/**
 * Add up long doubles with more digits than a double has, and ask whether the number right
 * above 1 is a probability. Under Valgrind they have no more digits, and this number is 1.
 *
 * @return int
 *   The number of failures.
 */
static int check_fine_digits(void) {
  int has_all_digits = keeps_long_double_digits();
  long double one = strtold("1", NULL); // From a text, so that the compiler can't answer itself.
  const long double values[] = {one, LDBL_EPSILON, -one};
  long double sum = num_suml(values, 3);
  long double expected = (has_all_digits != 0) ? LDBL_EPSILON : 0.0L;
  int failure_count = unit_test_valuel("num_suml(): more digits than a double has", sum, expected, 0.0L);

  const long double above_one[] = {one + LDBL_EPSILON};
  int answer = num_are_probabilitiesl(above_one, 1);
  return failure_count + unit_test_report("num_are_probabilitiesl()", answer != has_all_digits, "the number right above 1");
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
 * @return int
 *   The number of failures.
 */
static int check_sums_of_products(void) {
  static const double first[] = {2.0, -3.0, 0.5, 9.0};
  static const double second[] = {4.0, 5.0, 8.0, 9.0};
  double sum = num_sum_products(0.0, first, second, 3);
  double sum_from_start = num_sum_products(100.0, first, second, 3);
  double none = num_sum_products(100.0, first, second, 0);
  int failure_count = unit_test_value("num_sum_products(): three products", sum, -3.0, 0.0);
  failure_count += unit_test_value("num_sum_products(): a start value", sum_from_start, 97.0, 0.0);
  failure_count += unit_test_value("num_sum_products(): no product", none, 100.0, 0.0);

  // The start is lost beside the first product. Added at the end, it would stay.
  static const double large[] = {1e8, -1e8};
  static const double factors[] = {1e8, 1e8};
  double lost_start = num_sum_products(1.0, large, factors, 2);
  failure_count += unit_test_value("num_sum_products(): the start value comes first", lost_start, 0.0, 0.0);

  const double near_one[] = {read_near_one()};
  double rounded = num_sum_products(-1.0 - 0x1p-26, near_one, near_one, 1);
  return failure_count + unit_test_value("num_sum_products(): the product is rounded before it is added", rounded, 0.0, 0.0);
}

/**
 * Take products away from a start value: in order, and with a rounded product.
 *
 * @return int
 *   The number of failures.
 */
static int check_products_taken_away(void) {
  static const double first[] = {2.0, -3.0, 0.5, 9.0};
  static const double second[] = {4.0, 5.0, 8.0, 9.0};
  double rest = num_subtract_products(100.0, first, second, 3);
  double none = num_subtract_products(100.0, first, second, 0);
  int failure_count = unit_test_value("num_subtract_products(): three products", rest, 103.0, 0.0);
  failure_count += unit_test_value("num_subtract_products(): no product", none, 100.0, 0.0);

  // The start is lost beside the first product. With the sum of the products, which is 0, it would
  // stay.
  static const double large[] = {1e8, -1e8};
  static const double factors[] = {1e8, 1e8};
  double lost_start = num_subtract_products(1.0, large, factors, 2);
  failure_count += unit_test_value("num_subtract_products(): one product after the other", lost_start, 0.0, 0.0);

  const double near_one[] = {read_near_one()};
  double rounded = num_subtract_products(1.0 + 0x1p-26, near_one, near_one, 1);
  return failure_count + unit_test_value("num_subtract_products(): the product is rounded before it is taken away", rounded, 0.0, 0.0);
}

/**
 * Give the mean of an array: of several values, of one, and of none.
 *
 * @return int
 *   The number of failures.
 */
static int check_means(void) {
  static const double values[] = {1.0, 2.0, 6.0, 100.0};
  static const double huge[] = {1e308, 1e308};
  double mean = num_mean(values, 3);
  double single = num_mean(&values[3], 1);
  double none = num_mean(values, 0);
  double too_large = num_mean(huge, 2);
  int has_no_mean = isnan(none);
  int is_infinite = isinf(too_large);
  int failure_count = unit_test_value("num_mean(): three numbers", mean, 3.0, 0.0);
  failure_count += unit_test_value("num_mean(): one number", single, 100.0, 0.0);
  failure_count += unit_test_report("num_mean()", has_no_mean != 0, "no number has no mean");
  return failure_count + unit_test_report("num_mean()", is_infinite != 0, "a sum that is too large for a double");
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
 * @return int
 *   The number of failures.
 */
static int check_largest_values(void) {
  int failure_count = 0;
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
    int is_right = unit_test_is_same_number(largest, (double)test->expected);
    failure_count += unit_test_report("num_largest()", is_right != 0, test->name);
    is_right = unit_test_is_same_numberf(largestf, (float)test->expected);
    failure_count += unit_test_report("num_largestf()", is_right != 0, test->name);
    is_right = unit_test_is_same_numberl(largestl, test->expected);
    failure_count += unit_test_report("num_largestl()", is_right != 0, test->name);
  }
  return failure_count;
}

/**
 * Look for the largest of two values that differ in their last digit only.
 *
 * @return int
 *   The number of failures.
 */
static int check_largest_digits(void) {
  const double doubles[] = {1.0, 1.0 + DBL_EPSILON, 1.0};
  double largest = num_largest(doubles, 3);
  int failure_count = unit_test_report("num_largest()", largest == 1.0 + DBL_EPSILON, "the last digit of a double counts");
  if (!keeps_long_double_digits()) {
    return failure_count;
  }
  const long double long_doubles[] = {1.0L, 1.0L + LDBL_EPSILON, 1.0L};
  long double largestl = num_largestl(long_doubles, 3);
  return failure_count + unit_test_report("num_largestl()", largestl == 1.0L + LDBL_EPSILON, "the last digit of a long double counts");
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
   * 1 when one begins inside the other one, but not at the same place; otherwise 0.
   *
   * @var int expected.
   */
  int expected;
};

/**
 * The arrays.
 */
static const struct shift_case shift_cases[] = {
  {"one array in the place of both", 5, 5, SHIFTED_COUNT, 0},
  {"the second one begins one value later", 1, 2, SHIFTED_COUNT, 1},
  {"the second one begins two values later", 1, 3, SHIFTED_COUNT, 1},
  {"the second one begins many values later", 1, 7, SHIFTED_COUNT, 1},
  {"the second one begins at the last value of the first one", 1, 9, SHIFTED_COUNT, 1},
  {"the second one stands right behind the first one", 1, 10, SHIFTED_COUNT, 0},
  {"the second one stands far behind the first one", 0, 11, SHIFTED_COUNT, 0},
  {"the first one begins one value later", 2, 1, SHIFTED_COUNT, 1},
  {"the first one begins two values later", 3, 1, SHIFTED_COUNT, 1},
  {"the first one begins many values later", 7, 1, SHIFTED_COUNT, 1},
  {"the first one begins at the last value of the second one", 9, 1, SHIFTED_COUNT, 1},
  {"the first one stands right behind the second one", 10, 1, SHIFTED_COUNT, 0},
  {"the first one stands far behind the second one", 11, 0, SHIFTED_COUNT, 0},
  {"two values side by side", 1, 2, 1, 0},
  {"no values", 1, 2, 0, 0},
};

/**
 * Ask about each pair of arrays, in the three types.
 *
 * @return int
 *   The number of failures.
 */
static int check_shifted_arrays(void) {
  static const double doubles[ROOM_SIZE];
  static const float floats[ROOM_SIZE];
  static const long double long_doubles[ROOM_SIZE];
  int failure_count = 0;
  for (size_t i = 0; i < sizeof(shift_cases) / sizeof(shift_cases[0]); i++) {
    const struct shift_case *test = &shift_cases[i];
    int answer = num_are_shifted(&doubles[test->first_place], &doubles[test->second_place], test->count);
    int answerf = num_are_shiftedf(&floats[test->first_place], &floats[test->second_place], test->count);
    int answerl = num_are_shiftedl(&long_doubles[test->first_place], &long_doubles[test->second_place], test->count);
    failure_count += unit_test_report("num_are_shifted()", answer == test->expected, test->name);
    failure_count += unit_test_report("num_are_shiftedf()", answerf == test->expected, test->name);
    failure_count += unit_test_report("num_are_shiftedl()", answerl == test->expected, test->name);
  }
  return failure_count;
}

/**
 * Ask about no values, where the array is NULL.
 *
 * @return int
 *   The number of failures.
 */
static int check_missing_arrays(void) {
  int are_finite = num_are_finite(NULL, 0);
  int are_non_negative = num_are_finite_non_negative(NULL, 0);
  int are_within = num_are_within(NULL, SIZE_LIMIT, 0);
  int are_probabilities = num_are_probabilities(NULL, 0);
  int are_probabilitiesf = num_are_probabilitiesf(NULL, 0);
  int are_probabilitiesl = num_are_probabilitiesl(NULL, 0);
  int holds_nan = num_holds_nan(NULL, 0);
  int holds_size = num_holds_size(0, NULL, 0);
  size_t largest = num_find_largest(NULL, 0);
  double sum = num_sum(NULL, 0);
  double sumf = num_sumf(NULL, 0);
  long double suml = num_suml(NULL, 0);
  double sum_of_products = num_sum_products(3.0, NULL, NULL, 0);
  double rest = num_subtract_products(3.0, NULL, NULL, 0);
  int are_right = are_finite != 0 && are_non_negative != 0 && are_within != 0;
  int are_all_probabilities = are_probabilities != 0 && are_probabilitiesf != 0 && are_probabilitiesl != 0;
  int hold_nothing = holds_nan == 0 && holds_size == 0 && largest == 0;
  int are_shifted = num_are_shifted(NULL, NULL, 0);
  int are_shiftedf = num_are_shiftedf(NULL, NULL, 0);
  int are_shiftedl = num_are_shiftedl(NULL, NULL, 0);
  int stand_apart = are_shifted == 0 && are_shiftedf == 0 && are_shiftedl == 0;
  double mean = num_mean(NULL, 0);
  int have_no_sum = sum == 0.0 && sumf == 0.0 && suml == 0.0L;
  int has_no_mean = isnan(mean);
  int are_starts_left = sum_of_products == 3.0 && rest == 3.0;
  int failure_count = unit_test_report("NULL for no values", are_right != 0, "all of them are right");
  failure_count += unit_test_report("NULL for no values", are_all_probabilities != 0, "all of them are probabilities");
  failure_count += unit_test_report("NULL for no values", hold_nothing != 0, "nothing is there");
  failure_count += unit_test_report("NULL for no values", stand_apart != 0, "no array begins inside the other one");
  failure_count += unit_test_report("NULL for no values", have_no_sum != 0 && are_starts_left != 0, "the sum is 0, or its start");
  return failure_count + unit_test_report("NULL for no values", has_no_mean != 0, "there is no mean");
}

/**
 * Check how many times an array holds a size.
 *
 * @return int
 *   The number of checks that failed.
 */
static int check_counted_sizes(void) {
  const size_t sizes[] = {7, 0, SIZE_MAX, 7, 5, 7};
  size_t sevens = num_count_size(7, sizes, 6);
  size_t first_sevens = num_count_size(7, sizes, 5);
  size_t zeros = num_count_size(0, sizes, 6);
  size_t largest = num_count_size(SIZE_MAX, sizes, 6);
  size_t missing = num_count_size(6, sizes, 6);
  size_t of_none = num_count_size(0, NULL, 0);
  int failure_count = unit_test_report("num_count_size()", sevens == 3, "at the first place, inside, and at the last one");
  failure_count += unit_test_report("num_count_size()", first_sevens == 2, "a size behind the count isn't looked at");
  failure_count += unit_test_report("num_count_size()", zeros == 1 && largest == 1, "the smallest and the largest size");
  failure_count += unit_test_report("num_count_size()", missing == 0, "a size that isn't there");
  return failure_count + unit_test_report("num_count_size()", of_none == 0, "NULL for no sizes");
}

/**
 * Check how many values of an array aren't 0.
 *
 * @return int
 *   The number of checks that failed.
 */
static int check_counted_answers(void) {
  const int values[] = {-1, 0, 2, INT_MIN, 0, 0, 1};
  size_t all = num_count_nonzero(values, 7);
  size_t without_last = num_count_nonzero(values, 6);
  size_t of_part = num_count_nonzero(&values[1], 3);
  size_t of_zeros = num_count_nonzero(&values[4], 2);
  size_t of_none = num_count_nonzero(NULL, 0);
  int failure_count = unit_test_report("num_count_nonzero()", all == 4, "at the first place, inside, and at the last one");
  failure_count += unit_test_report("num_count_nonzero()", without_last == 3, "a value behind the count isn't looked at");
  failure_count += unit_test_report("num_count_nonzero()", of_part == 2, "a part of an array");
  failure_count += unit_test_report("num_count_nonzero()", of_zeros == 0, "an array of zeros");
  return failure_count + unit_test_report("num_count_nonzero()", of_none == 0, "NULL for no values");
}

/**
 * Check that one value counts once when it isn't 0, whatever it is.
 *
 * @return int
 *   The number of checks that failed.
 */
static int check_single_answers(void) {
  static const struct answer_case cases[] = {
    {.name = "0", .value = 0, .expected = 0},
    {.name = "1", .value = 1, .expected = 1},
    {.name = "2", .value = 2, .expected = 1},
    {.name = "-1", .value = -1, .expected = 1},
    {.name = "256, whose last byte is 0", .value = 256, .expected = 1},
    {.name = "the largest int", .value = INT_MAX, .expected = 1},
    {.name = "the smallest int", .value = INT_MIN, .expected = 1},
  };
  int failure_count = 0;
  for (size_t i = 0; i < (sizeof(cases) / sizeof(cases[0])); i++) {
    size_t answer = num_count_nonzero(&cases[i].value, 1);
    failure_count += unit_test_report("num_count_nonzero(), one value", answer == cases[i].expected, cases[i].name);
  }
  return failure_count;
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
 * @return int
 *   The number of checks that failed.
 */
static int check_all_short_arrays(void) {
  size_t wrong_count = 0;
  size_t same_count = 0;
  for (size_t i = 0; i < DIGIT_ARRAY_COUNT * DIGIT_ARRAY_COUNT; i++) {
    size_t first[DIGIT_COUNT];
    size_t second[DIGIT_COUNT];
    size_t first_kinds[DIGIT_KINDS];
    size_t second_kinds[DIGIT_KINDS];
    write_digits(i / DIGIT_ARRAY_COUNT, first, first_kinds);
    write_digits(i % DIGIT_ARRAY_COUNT, second, second_kinds);
    int expected = (memcmp(first_kinds, second_kinds, sizeof(first_kinds)) == 0) ? 1 : 0;
    int answer = num_have_same_sizes(first, second, DIGIT_COUNT);
    wrong_count += (answer != expected) ? 1 : 0;
    same_count += (expected != 0) ? 1 : 0;
  }
  int failure_count = unit_test_report("num_have_same_sizes()", same_count == SAME_ARRAY_COUNT, "the count of the pairs with the same digits");
  return failure_count + unit_test_report("num_have_same_sizes()", wrong_count == 0, "every pair of arrays of four digits from 0 to 2");
}

/**
 * Check whether two arrays hold the same sizes.
 *
 * @return int
 *   The number of checks that failed.
 */
static int check_same_sizes(void) {
  const size_t first[] = {34, 2, 40, 11, 7, 1};
  const size_t second[] = {2, 7, 11, 34, 40, 3};
  int in_another_order = num_have_same_sizes(first, second, 5);
  int with_the_last = num_have_same_sizes(first, second, 6);
  int of_none = num_have_same_sizes(NULL, NULL, 0);
  int failure_count = unit_test_report("num_have_same_sizes()", in_another_order == 1, "the same sizes in another order, and none behind the count");
  failure_count += unit_test_report("num_have_same_sizes()", with_the_last == 0, "only the last one is different");
  failure_count += unit_test_report("num_have_same_sizes()", of_none == 1, "NULL for no sizes");
  return failure_count + check_all_short_arrays();
}

/** {@inheritdoc} */
int run_array_question_unit_tests(void) {
  int failure_count = check_arrays();
  failure_count += check_limits();
  failure_count += check_probabilities();
  failure_count += check_held_sizes();
  failure_count += check_counted_sizes();
  failure_count += check_counted_answers();
  failure_count += check_single_answers();
  failure_count += check_same_sizes();
  failure_count += check_common_sizes();
  failure_count += check_sums();
  failure_count += check_fine_digits();
  failure_count += check_sums_of_products();
  failure_count += check_products_taken_away();
  failure_count += check_means();
  failure_count += check_largest_values();
  failure_count += check_largest_digits();
  failure_count += check_shifted_arrays();
  failure_count += check_missing_arrays();
  return (failure_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
