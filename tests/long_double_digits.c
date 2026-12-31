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
 * @file long_double_digits.c
 * @brief A question about the machine, for the tests of long doubles.
 */

#include <float.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "long_double_digits.h"

/** {@inheritdoc} */
bool has_long_double_digits(void) {
  // The number comes from a text, so that the compiler can't answer the question itself.
  long double one = strtold("1", NULL);
  return one + LDBL_EPSILON > one;
}
