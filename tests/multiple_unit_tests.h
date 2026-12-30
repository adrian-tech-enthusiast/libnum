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
 * @file multiple_unit_tests.h
 * @brief The tests of num_add_multiples().
 */

#ifndef MULTIPLE_UNIT_TESTS_H
#define MULTIPLE_UNIT_TESTS_H

/**
 * Add the multiples of few and of many rows to few and to many sums, and compare them with a plain
 * loop and with one call of num_add_multiple() for each row.
 *
 * @return int
 *   EXIT_SUCCESS when every check passed, otherwise EXIT_FAILURE.
 */
int run_multiple_unit_tests(void);

#endif // MULTIPLE_UNIT_TESTS_H
