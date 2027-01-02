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
 * @file num.h
 * @brief Small questions about numbers, and short steps with arrays of them.
 *
 * This header includes five others. A program that needs one subject alone can include that one:
 * - num_check.h asks about a number: is it finite, is it a probability, does it stand between
 *   two others?
 * - num_size.h has whole numbers and arrays of sizes: which of two is smaller, how many groups
 *   does a count need, is a size in the list?
 * - num_bits.h turns and mixes the bits of a word.
 * - num_array.h asks about an array and does short steps with it: is every value finite, what is
 *   the sum, fill, copy, add, scale.
 * - num_rows.h adds the multiples of many rows at once.
 *
 * The functions are for double. num_float.h and num_long_double.h have those that a program also
 * needs for the other types. num.h doesn't include these two.
 *
 * Every function is static inline: they are small and called often, so the compiler can place
 * their code where they are called. Those whose names begin with num_internal_ are parts of
 * another one, and no program calls them. None keeps anything between two calls, so several threads
 * can use them at the same time.
 */

#ifndef NUM_H
#define NUM_H

#include "num_array.h"
#include "num_bits.h"
#include "num_check.h"
#include "num_rows.h"
#include "num_size.h"

#endif // NUM_H
