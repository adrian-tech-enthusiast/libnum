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
 * @file num_rows.h
 * @brief Add the multiples of many rows to a row of sums, as a layer of a neural network does.
 *
 * num_add_multiples() is the only function here for programs. Those whose names begin with
 * num_internal_ are its parts.
 */

#ifndef NUM_ROWS_H
#define NUM_ROWS_H

#include <stddef.h>
#include "num_array.h"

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
 * a sum: the top of num_array.h says when. gcc can join them in one of the two and not in the
 * other.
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

#endif // NUM_ROWS_H
