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
 * @file main.c
 * @brief Run all unit tests of libnum.
 */

#include <stddef.h>
#include <test.h>
#include "array_question_unit_tests.h"
#include "array_step_unit_tests.h"
#include "bit_unit_tests.h"
#include "multiple_unit_tests.h"
#include "number_unit_tests.h"
#include "whole_number_unit_tests.h"

/**
 * The groups of tests, in the order of the header's parts.
 */
static const struct unit_test_group groups[] = {
  {"one number", run_number_unit_tests, NULL},
  {"whole numbers", run_whole_number_unit_tests, NULL},
  {"the bits of a word", run_bit_unit_tests, NULL},
  {"questions to an array", run_array_question_unit_tests, NULL},
  {"steps with arrays", run_array_step_unit_tests, NULL},
  {"the multiples of many rows", run_multiple_unit_tests, NULL},
};

/**
 * Run every group.
 *
 * @return int
 *   EXIT_SUCCESS when all of them pass; otherwise EXIT_FAILURE.
 */
int main(void) {
  return unit_test_run_groups(groups, sizeof(groups) / sizeof(groups[0]));
}
