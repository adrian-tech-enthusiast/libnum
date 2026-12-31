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
 * @file multiple_unit_tests.c
 * @brief The tests of num_add_multiples().
 */

#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <test.h>
#include "../include/num.h"
#include "multiple_unit_tests.h"

/**
 * The most rows: two passes, and one row that is left.
 */
#define MOST_ROWS 9

/**
 * The most sums: two blocks, and a half one. The numbers below have each way through the blocks,
 * with each number of sums that are left.
 */
#define MOST_SUMS 40

/**
 * The most values between the end of a row and the start of the next one, and between two factors.
 */
#define MOST_GAP 3

/**
 * The room for the factors, for the rows, and for the sums with a number before and behind them.
 */
#define FACTOR_ROOM (MOST_ROWS * (MOST_GAP + 1))
#define ROW_ROOM (MOST_ROWS * (MOST_SUMS + MOST_GAP))
#define SUM_ROOM (MOST_SUMS + 2)

/**
 * The room for the name of a check.
 */
#define NAME_SIZE 120

/**
 * The columns in which something isn't an ordinary number, counted in each 8 columns: so each block
 * has them, and also a sum of those that are left.
 */
enum special_column {

  /**
   * The third row has an infinity here, and the sum is infinite.
   */
  COLUMN_INFINITE = 1,

  /**
   * The second row has a NaN here, and so does the sum.
   */
  COLUMN_NAN = 3,

  /**
   * The sum before and all values are -0.0, and the sum stays -0.0.
   */
  COLUMN_NEGATIVE_ZERO = 4,

  /**
   * The sum before is -0.0 and all values are 0.0, so the first of them makes the sum 0.0.
   */
  COLUMN_ZERO = 6,

  /**
   * How many columns there are until the next ones of these four.
   */
  COLUMN_PERIOD = 8,
};

/**
 * The arrays of a check.
 */
struct multiple_arrays {

  /**
   * The factors. The ones that are used stand at the end, so that a sanitizer stops whoever reads
   * behind them.
   *
   * @var double factors[FACTOR_ROOM].
   */
  double factors[FACTOR_ROOM];

  /**
   * The rows, at the end too.
   *
   * @var double rows[ROW_ROOM].
   */
  double rows[ROW_ROOM];

  /**
   * The sums, from the second place on.
   *
   * @var double room[SUM_ROOM].
   */
  double room[SUM_ROOM];

  /**
   * What the room has to hold afterwards.
   *
   * @var double expected[SUM_ROOM].
   */
  double expected[SUM_ROOM];

  /**
   * What one call of num_add_multiple() for each row makes of the room.
   *
   * @var double one_by_one[SUM_ROOM].
   */
  double one_by_one[SUM_ROOM];
};

/**
 * Give a value of a row. The ordinary ones have both signs and very different sizes, so that a sum
 * with another order of the rows is rounded in another way.
 *
 * @param size_t row
 *   The row.
 * @param size_t column
 *   The column.
 *
 * @return double
 *   The value.
 */
static double get_value(size_t row, size_t column) {
  size_t place = column % COLUMN_PERIOD;
  if (place == COLUMN_NEGATIVE_ZERO) {
    return -0.0;
  }
  if (place == COLUMN_ZERO) {
    return 0.0;
  }
  if (place == COLUMN_INFINITE && row == 2) {
    return INFINITY;
  }
  if (place == COLUMN_NAN && row == 1) {
    return NAN;
  }
  double value = 0.1 + (1.3 * (double)row) + (0.7 * (double)column);
  return ((row + column) % 3 == 0) ? -1000.0 * value : value;
}

/**
 * Write the rows, the factors and the sums. Each value that nobody may use is NaN.
 *
 * @param struct multiple_arrays *arrays
 *   The arrays.
 * @param const struct num_multiples *shape
 *   The two steps and the number of rows. The two pointers aren't used.
 * @param size_t count
 *   How many sums there are.
 *
 * @return struct num_multiples
 *   The rows and their factors.
 */
static struct num_multiples start_arrays(struct multiple_arrays *arrays, const struct num_multiples *shape, size_t count) {
  num_fill(NAN, arrays->factors, FACTOR_ROOM);
  num_fill(NAN, arrays->rows, ROW_ROOM);
  size_t steps = (shape->row_count == 0) ? 0 : shape->row_count - 1;
  double *factors = &arrays->factors[FACTOR_ROOM - 1 - (steps * shape->factor_step)];
  double *rows = &arrays->rows[ROW_ROOM - count - (steps * shape->row_step)];
  for (size_t r = 0; r < shape->row_count; r++) {
    factors[r * shape->factor_step] = 0.3 + (0.7 * (double)r);
    for (size_t i = 0; i < count; i++) {
      rows[(r * shape->row_step) + i] = get_value(r, i);
    }
  }
  for (size_t i = 0; i < SUM_ROOM; i++) {
    // The sum of column c stands at place c + 1.
    size_t place = i % COLUMN_PERIOD;
    bool is_zero = (place == COLUMN_NEGATIVE_ZERO + 1 || place == COLUMN_ZERO + 1);
    arrays->room[i] = (is_zero) ? -0.0 : 1000.1 + (double)i;
  }
  struct num_multiples multiples = *shape;
  multiples.factors = factors;
  multiples.rows = rows;
  return multiples;
}

/**
 * Add the multiples in both other ways: with a plain loop over each column, and with one call of
 * num_add_multiple() for each row.
 *
 * @param struct multiple_arrays *arrays
 *   The arrays. The room has the sums before.
 * @param const struct num_multiples *multiples
 *   The rows and their factors.
 * @param size_t count
 *   How many sums there are.
 */
static void add_in_other_ways(struct multiple_arrays *arrays, const struct num_multiples *multiples, size_t count) {
  num_copy(arrays->room, arrays->expected, SUM_ROOM);
  num_copy(arrays->room, arrays->one_by_one, SUM_ROOM);
  for (size_t i = 0; i < count; i++) {
    for (size_t r = 0; r < multiples->row_count; r++) {
      double product = multiples->factors[r * multiples->factor_step] * multiples->rows[(r * multiples->row_step) + i];
      arrays->expected[i + 1] = arrays->expected[i + 1] + product;
    }
  }
  for (size_t r = 0; r < multiples->row_count; r++) {
    num_add_multiple(multiples->factors[r * multiples->factor_step], &multiples->rows[r * multiples->row_step], &arrays->one_by_one[1], count);
  }
}

/**
 * Add the multiples of some rows to every number of sums.
 *
 * @param size_t row_count
 *   How many rows there are.
 * @param size_t gap
 *   How many values stand between two rows, and between two factors.
 *
 * @return int
 *   The number of failures.
 */
static int check_rows(size_t row_count, size_t gap) {
  static struct multiple_arrays arrays;
  size_t same_count = 0;
  for (size_t count = 0; count <= MOST_SUMS; count++) {
    const struct num_multiples shape = {.factor_step = gap + 1, .row_step = count + gap, .row_count = row_count};
    const struct num_multiples multiples = start_arrays(&arrays, &shape, count);
    add_in_other_ways(&arrays, &multiples, count);
    num_add_multiples(&multiples, &arrays.room[1], count);
    bool is_expected = unit_test_are_same_numbers(arrays.room, arrays.expected, SUM_ROOM);
    bool is_as_one_by_one = unit_test_are_same_numbers(arrays.room, arrays.one_by_one, SUM_ROOM);
    same_count += (is_expected && is_as_one_by_one) ? 1 : 0;
  }
  char name[NAME_SIZE];
  (void)snprintf(name, sizeof(name), "num_add_multiples() with %zu rows and %zu values between two", row_count, gap); // The room is enough for each name.
  return unit_test_report(name, same_count == MOST_SUMS + 1, "each sum has the bits of a plain loop, with 0 to 40 sums");
}

/**
 * Give no array where nothing is read: no rows, or no sums.
 *
 * @return int
 *   The number of failures.
 */
static int check_missing_arrays(void) {
  // The sanitizers stop a function that uses NULL here.
  const struct num_multiples no_rows = {.factor_step = 1, .row_step = MOST_SUMS, .row_count = 0};
  double sums[MOST_SUMS];
  double expected[MOST_SUMS];
  num_fill(-0.0, sums, MOST_SUMS);
  num_fill(-0.0, expected, MOST_SUMS);
  num_add_multiples(&no_rows, sums, MOST_SUMS);
  int failure_count = unit_test_identical("num_add_multiples() without an array of rows", sums, expected, MOST_SUMS);

  const double factors[] = {0.7, 0.7};
  const struct num_multiples no_values = {.factors = factors, .factor_step = 1, .row_step = 0, .row_count = 2};
  num_add_multiples(&no_values, NULL, 0);
  return failure_count;
}

/** {@inheritdoc} */
int run_multiple_unit_tests(void) {
  int failure_count = 0;
  for (size_t row_count = 0; row_count <= MOST_ROWS; row_count++) {
    failure_count += check_rows(row_count, 0);
    failure_count += check_rows(row_count, MOST_GAP);
  }
  failure_count += check_missing_arrays();
  return (failure_count == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
