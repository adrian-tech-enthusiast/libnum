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
 * @file array_step_unit_tests.c
 * @brief The tests of the steps with arrays.
 */

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <test.h>
#include <test_arrays.h>
#include "../include/num.h"
#include "../include/num_float.h"
#include "../include/num_long_double.h"
#include "array_step_unit_tests.h"

/**
 * The most values of an array: enough for the code that takes several at once, and for some
 * that are left.
 */
#define MOST_VALUES 19

/**
 * The room for the results: one number stands before them, and at least one behind them.
 */
#define ROOM_SIZE (MOST_VALUES + 2)

/**
 * The room for the sizes that are sorted: five, and one behind them.
 */
#define SORTED_ROOM 6

/**
 * The room for the name of a check.
 */
#define NAME_SIZE 120

/**
 * The factor, the divisor and the number to fill with. No power of 2, so results are rounded.
 */
#define FACTOR 0.7

/**
 * Take a step with arrays. A step that reads fewer than two leaves the others alone.
 */
typedef void (*step_function)(const double *first, const double *second, double *results, size_t count);

/**
 * Do for one value what the step does for each.
 */
typedef double (*value_function)(double first, double second, double before);

/**
 * Fill the results with one number: a step_function.
 *
 * @param const double *first
 *   Not used.
 * @param const double *second
 *   Not used.
 * @param double *results
 *   The array.
 * @param size_t count
 *   How many values it has.
 */
static void fill(const double *first, const double *second, double *results, size_t count) {
  (void)first;
  (void)second;
  num_fill(FACTOR, results, count);
}

/**
 * Set the results to 0: a step_function.
 *
 * @param const double *first
 *   Not used.
 * @param const double *second
 *   Not used.
 * @param double *results
 *   The array.
 * @param size_t count
 *   How many values it has.
 */
static void clear(const double *first, const double *second, double *results, size_t count) {
  (void)first;
  (void)second;
  num_clear(results, count);
}

/**
 * Copy the first array: a step_function.
 *
 * @param const double *first
 *   The values.
 * @param const double *second
 *   Not used.
 * @param double *results
 *   The copies.
 * @param size_t count
 *   How many there are.
 */
static void copy(const double *first, const double *second, double *results, size_t count) {
  (void)second;
  num_copy(first, results, count);
}

/**
 * Multiply the first array by the factor: a step_function.
 *
 * @param const double *first
 *   The values.
 * @param const double *second
 *   Not used.
 * @param double *results
 *   The products.
 * @param size_t count
 *   How many there are.
 */
static void scale(const double *first, const double *second, double *results, size_t count) {
  (void)second;
  num_scale(FACTOR, first, results, count);
}

/**
 * Divide the first array by the factor: a step_function.
 *
 * @param const double *first
 *   The values.
 * @param const double *second
 *   Not used.
 * @param double *results
 *   The quotients.
 * @param size_t count
 *   How many there are.
 */
static void divide(const double *first, const double *second, double *results, size_t count) {
  (void)second;
  num_divide(FACTOR, first, results, count);
}

/**
 * Add a multiple of the first array to the results: a step_function.
 *
 * @param const double *first
 *   The values.
 * @param const double *second
 *   Not used.
 * @param double *results
 *   The sums.
 * @param size_t count
 *   How many there are.
 */
static void add_multiple(const double *first, const double *second, double *results, size_t count) {
  (void)second;
  num_add_multiple(FACTOR, first, results, count);
}

/**
 * Give the factor: a value_function.
 *
 * @param double first
 *   Not used.
 * @param double second
 *   Not used.
 * @param double before
 *   Not used.
 *
 * @return double
 *   The factor.
 */
static double give_factor(double first, double second, double before) {
  (void)first;
  (void)second;
  (void)before;
  return FACTOR;
}

/**
 * Give 0: a value_function.
 *
 * @param double first
 *   Not used.
 * @param double second
 *   Not used.
 * @param double before
 *   Not used.
 *
 * @return double
 *   0.
 */
static double give_zero(double first, double second, double before) {
  (void)first;
  (void)second;
  (void)before;
  return 0.0;
}

/**
 * Give the first value: a value_function.
 *
 * @param double first
 *   The value of the first array.
 * @param double second
 *   Not used.
 * @param double before
 *   Not used.
 *
 * @return double
 *   The value.
 */
static double give_first(double first, double second, double before) {
  (void)second;
  (void)before;
  return first;
}

/**
 * Add the two values: a value_function.
 *
 * @param double first
 *   The value of the first array.
 * @param double second
 *   The value of the second array.
 * @param double before
 *   Not used.
 *
 * @return double
 *   The sum.
 */
static double add_values(double first, double second, double before) {
  (void)before;
  return first + second;
}

/**
 * Subtract the second value: a value_function.
 *
 * @param double first
 *   The value of the first array.
 * @param double second
 *   The value of the second array.
 * @param double before
 *   Not used.
 *
 * @return double
 *   The difference.
 */
static double subtract_values(double first, double second, double before) {
  (void)before;
  return first - second;
}

/**
 * Multiply the two values: a value_function.
 *
 * @param double first
 *   The value of the first array.
 * @param double second
 *   The value of the second array.
 * @param double before
 *   Not used.
 *
 * @return double
 *   The product.
 */
static double multiply_values(double first, double second, double before) {
  (void)before;
  return first * second;
}

/**
 * Multiply the first value by the factor: a value_function.
 *
 * @param double first
 *   The value of the first array.
 * @param double second
 *   Not used.
 * @param double before
 *   Not used.
 *
 * @return double
 *   The product.
 */
static double scale_value(double first, double second, double before) {
  (void)second;
  (void)before;
  return FACTOR * first;
}

/**
 * Divide the first value by the factor: a value_function.
 *
 * @param double first
 *   The value of the first array.
 * @param double second
 *   Not used.
 * @param double before
 *   Not used.
 *
 * @return double
 *   The quotient.
 */
static double divide_value(double first, double second, double before) {
  (void)second;
  (void)before;
  return first / FACTOR;
}

/**
 * Add the scaled first value to the number that was there: a value_function.
 *
 * @param double first
 *   The value of the first array.
 * @param double second
 *   Not used.
 * @param double before
 *   The number that stood in the place of the result.
 *
 * @return double
 *   The sum.
 */
static double add_scaled_value(double first, double second, double before) {
  (void)second;
  double product = FACTOR * first;
  return before + product;
}

/**
 * A step, and what it does for one value.
 */
struct step_case {

  /**
   * The function of the library.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * The step.
   *
   * @var step_function take_step.
   */
  step_function take_step;

  /**
   * The same for one value.
   *
   * @var value_function compute.
   */
  value_function compute;
};

/**
 * The steps.
 */
static const struct step_case step_cases[] = {
  {"num_fill()", fill, give_factor},
  {"num_clear()", clear, give_zero},
  {"num_copy()", copy, give_first},
  {"num_add()", num_add, add_values},
  {"num_subtract()", num_subtract, subtract_values},
  {"num_multiply()", num_multiply, multiply_values},
  {"num_scale()", scale, scale_value},
  {"num_divide()", divide, divide_value},
  {"num_add_multiple()", add_multiple, add_scaled_value},
};

/**
 * Two arrays that are read, and the room for the results.
 */
struct step_arrays {

  /**
   * The first array.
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
   * The results, from the second place on.
   *
   * @var double room[ROOM_SIZE].
   */
  double room[ROOM_SIZE];

  /**
   * What the room has to hold afterwards.
   *
   * @var double expected[ROOM_SIZE].
   */
  double expected[ROOM_SIZE];
};

/**
 * Fill two arrays with numbers whose sums, products and quotients are rounded, and the room
 * with others. Beside them stand -0, an infinity and a number far larger than the others.
 *
 * @param struct step_arrays *arrays
 *   The arrays.
 */
static void start_arrays(struct step_arrays *arrays) {
  for (size_t i = 0; i < MOST_VALUES; i++) {
    arrays->first[i] = 0.1 + (1.3 * (double)i);
    arrays->second[i] = 7.7 - (0.9 * (double)i);
  }
  arrays->first[0] = -0.0;
  arrays->first[2] = 1e300;
  arrays->second[1] = INFINITY;
  for (size_t i = 0; i < ROOM_SIZE; i++) {
    arrays->room[i] = 1000.1 + (double)i;
    arrays->expected[i] = arrays->room[i];
  }
}

/**
 * Take a step into the room, and compare all of it: the results, and the numbers around them.
 *
 * @param const struct step_case *test
 *   The step.
 * @param size_t count
 *   How many values it takes.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_step(const struct step_case *test, size_t count) {
  struct step_arrays arrays;
  start_arrays(&arrays);
  for (size_t i = 0; i < count; i++) {
    arrays.expected[i + 1] = test->compute(arrays.first[i], arrays.second[i], arrays.room[i + 1]);
  }
  test->take_step(arrays.first, arrays.second, &arrays.room[1], count);
  char name[NAME_SIZE];
  (void)snprintf(name, sizeof(name), "%s with %zu values", test->name, count); // The room is enough for each name.
  return unit_test_identical(name, arrays.room, arrays.expected, ROOM_SIZE);
}

/**
 * Take a step whose results replace the first array, one where they replace the second, and one
 * where all three are the same array.
 *
 * @param const struct step_case *test
 *   The step.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_replaced_input(const struct step_case *test) {
  struct step_arrays arrays;
  start_arrays(&arrays);
  double instead_of_first[MOST_VALUES];
  double instead_of_second[MOST_VALUES];
  for (size_t i = 0; i < MOST_VALUES; i++) {
    instead_of_first[i] = test->compute(arrays.first[i], arrays.second[i], arrays.first[i]);
    instead_of_second[i] = test->compute(arrays.first[i], arrays.second[i], arrays.second[i]);
  }
  test->take_step(arrays.first, arrays.second, arrays.second, MOST_VALUES);
  char name[NAME_SIZE];
  (void)snprintf(name, sizeof(name), "%s into the second array", test->name); // The room is enough for each name.
  size_t failure_count = unit_test_identical(name, arrays.second, instead_of_second, MOST_VALUES);

  start_arrays(&arrays);
  test->take_step(arrays.first, arrays.second, arrays.first, MOST_VALUES);
  (void)snprintf(name, sizeof(name), "%s into the first array", test->name); // The same.
  failure_count += unit_test_identical(name, arrays.first, instead_of_first, MOST_VALUES);

  start_arrays(&arrays);
  for (size_t i = 0; i < MOST_VALUES; i++) {
    instead_of_second[i] = test->compute(arrays.second[i], arrays.second[i], arrays.second[i]);
  }
  test->take_step(arrays.second, arrays.second, arrays.second, MOST_VALUES);
  (void)snprintf(name, sizeof(name), "%s with one array for all three", test->name); // The same.
  return failure_count + unit_test_identical(name, arrays.second, instead_of_second, MOST_VALUES);
}

/**
 * Take each step with several numbers of values, into its own arrays, and with no array.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_steps(void) {
  static const size_t counts[] = {0, 1, 2, 3, 8, MOST_VALUES};
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(step_cases) / sizeof(step_cases[0]); i++) {
    for (size_t k = 0; k < sizeof(counts) / sizeof(counts[0]); k++) {
      failure_count += check_step(&step_cases[i], counts[k]);
    }
    failure_count += check_replaced_input(&step_cases[i]);
    step_cases[i].take_step(NULL, NULL, NULL, 0); // The sanitizers stop a function that uses NULL here.
  }
  return failure_count;
}

/**
 * Copy an array into a part of itself, one place forwards and one place backwards.
 *
 * @return size_t
 *   The number of failures.
 */
static size_t check_shifted_copies(void) {
  double forwards[] = {1.0, 2.0, 3.0, 4.0, 5.0};
  double backwards[] = {1.0, 2.0, 3.0, 4.0, 5.0};
  num_copy(forwards, &forwards[1], 4);
  num_copy(&backwards[1], backwards, 4);
  static const double shifted_forwards[] = {1.0, 1.0, 2.0, 3.0, 4.0};
  static const double shifted_backwards[] = {2.0, 3.0, 4.0, 5.0, 5.0};
  size_t failure_count = unit_test_identical("num_copy() one place forwards", forwards, shifted_forwards, 5);
  return failure_count + unit_test_identical("num_copy() one place backwards", backwards, shifted_backwards, 5);
}

/**
 * Check that num_fill_places() writes 0, 1, 2 and so on, and leaves the element behind the last one
 * as it is.
 *
 * @return size_t
 *   How many checks failed.
 */
static size_t check_places(void) {
  static const size_t counts[] = {0, 1, 2, MOST_VALUES};
  size_t failure_count = 0;
  for (size_t c = 0; c < sizeof(counts) / sizeof(counts[0]); c++) {
    size_t places[ROOM_SIZE];
    unit_test_mark_bytes(places, sizeof(places));
    num_fill_places(places, counts[c]);
    size_t wrong_count = 0;
    for (size_t i = 0; i < counts[c]; i++) {
      wrong_count += (size_t)(places[i] != i);
    }
    size_t change_count = unit_test_count_changed_bytes(&places[counts[c]], (ROOM_SIZE - counts[c]) * sizeof(size_t));
    char name[NAME_SIZE];
    (void)snprintf(name, sizeof(name), "writes %zu places and nothing behind them", counts[c]); // The room is enough for each number.
    failure_count += unit_test_report("num_fill_places()", name, wrong_count == 0 && change_count == 0);
  }
  return failure_count;
}

/**
 * An array for num_sort_sizes(), and what stands in it afterwards.
 */
struct sort_case {

  /**
   * What the array is, for the report.
   *
   * @var const char *name.
   */
  const char *name;

  /**
   * How many of its sizes are sorted.
   *
   * @var size_t count.
   */
  size_t count;

  /**
   * The array before.
   *
   * @var size_t sizes[SORTED_ROOM].
   */
  size_t sizes[SORTED_ROOM];

  /**
   * The array afterwards. What stands behind the count is the same as before.
   *
   * @var size_t expected_sizes[SORTED_ROOM].
   */
  size_t expected_sizes[SORTED_ROOM];
};

/**
 * Check that num_sort_sizes() sorts as many sizes as the count says, and none behind them.
 *
 * @return size_t
 *   How many checks failed.
 */
static size_t check_sorted_sizes(void) {
  static const struct sort_case cases[] = {
    {.name = "no size", .count = 0, .sizes = {2, 1}, .expected_sizes = {2, 1}},
    {.name = "one size", .count = 1, .sizes = {2, 1}, .expected_sizes = {2, 1}},
    {.name = "two sizes, and a smaller one behind them", .count = 2, .sizes = {2, 1, 0}, .expected_sizes = {1, 2, 0}},
    {.name = "sizes in order", .count = 5, .sizes = {1, 2, 3, 4, 5}, .expected_sizes = {1, 2, 3, 4, 5}},
    {.name = "the largest size first, and 0 last", .count = 5, .sizes = {SIZE_MAX, 4, 3, 2, 0, 1}, .expected_sizes = {0, 2, 3, 4, SIZE_MAX, 1}},
    {.name = "equal sizes", .count = 5, .sizes = {3, 1, 3, 1, 2}, .expected_sizes = {1, 1, 2, 3, 3}},
  };
  size_t failure_count = 0;
  for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
    size_t sizes[SORTED_ROOM];
    memcpy(sizes, cases[i].sizes, sizeof(sizes));
    num_sort_sizes(sizes, cases[i].count);
    int order = memcmp(sizes, cases[i].expected_sizes, sizeof(sizes));
    failure_count += unit_test_report("num_sort_sizes()", cases[i].name, order == 0);
  }
  num_sort_sizes(NULL, 0); // The sanitizers stop a function that uses NULL here.
  return failure_count;
}

/**
 * Fill and clear arrays of float. Look at the value in front of each one too, and at those
 * behind it.
 *
 * @return size_t
 *   How many checks failed.
 */
static size_t check_float_steps(void) {
  static const size_t counts[] = {0, 1, 2, MOST_VALUES};
  size_t failure_count = 0;
  for (size_t c = 0; c < sizeof(counts) / sizeof(counts[0]); c++) {
    size_t count = counts[c];
    float room[ROOM_SIZE];
    unit_test_mark_bytes(room, sizeof(room));
    num_fillf(0.1F, &room[1], count);
    size_t wrong_count = 0;
    for (size_t i = 1; i <= count; i++) {
      wrong_count += (size_t)(room[i] != 0.1F);
    }
    num_clearf(&room[1], count);
    size_t left_count = 0;
    for (size_t i = 1; i <= count; i++) {
      left_count += (size_t)(room[i] != 0.0F);
    }
    size_t changes_before = unit_test_count_changed_bytes(room, sizeof(room[0]));
    size_t changes_behind = unit_test_count_changed_bytes(&room[count + 1], (ROOM_SIZE - 1 - count) * sizeof(room[0]));
    bool is_rest_kept = changes_before == 0 && changes_behind == 0;
    char name[NAME_SIZE];
    (void)snprintf(name, sizeof(name), "%zu values, and nothing beside them", count); // The room is enough for each number.
    failure_count += unit_test_report("num_fillf()", name, wrong_count == 0 && is_rest_kept);
    failure_count += unit_test_report("num_clearf()", name, left_count == 0 && is_rest_kept);
  }
  num_fillf(0.1F, NULL, 0); // The sanitizers stop a function that uses NULL here.
  num_clearf(NULL, 0);
  return failure_count;
}

/**
 * Fill and clear arrays of long double. Look at the value in front of each one too, and at those
 * behind it.
 *
 * @return size_t
 *   How many checks failed.
 */
static size_t check_long_double_steps(void) {
  static const size_t counts[] = {0, 1, 2, MOST_VALUES};
  size_t failure_count = 0;
  for (size_t c = 0; c < sizeof(counts) / sizeof(counts[0]); c++) {
    size_t count = counts[c];
    long double room[ROOM_SIZE];
    unit_test_mark_bytes(room, sizeof(room));
    num_filll(0.1L, &room[1], count);
    size_t wrong_count = 0;
    for (size_t i = 1; i <= count; i++) {
      wrong_count += (size_t)(room[i] != 0.1L);
    }
    num_clearl(&room[1], count);
    size_t left_count = 0;
    for (size_t i = 1; i <= count; i++) {
      left_count += (size_t)(room[i] != 0.0L);
    }
    size_t changes_before = unit_test_count_changed_bytes(room, sizeof(room[0]));
    size_t changes_behind = unit_test_count_changed_bytes(&room[count + 1], (ROOM_SIZE - 1 - count) * sizeof(room[0]));
    bool is_rest_kept = changes_before == 0 && changes_behind == 0;
    char name[NAME_SIZE];
    (void)snprintf(name, sizeof(name), "%zu values, and nothing beside them", count); // The room is enough for each number.
    failure_count += unit_test_report("num_filll()", name, wrong_count == 0 && is_rest_kept);
    failure_count += unit_test_report("num_clearl()", name, left_count == 0 && is_rest_kept);
  }
  num_filll(0.1L, NULL, 0); // The sanitizers stop a function that uses NULL here.
  num_clearl(NULL, 0);
  return failure_count;
}

/** {@inheritdoc} */
size_t run_array_step_unit_tests(void) {
  size_t failure_count = check_steps();
  failure_count += check_shifted_copies();
  failure_count += check_places();
  failure_count += check_sorted_sizes();
  failure_count += check_float_steps();
  failure_count += check_long_double_steps();
  return failure_count;
}
