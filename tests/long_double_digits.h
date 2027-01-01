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
 * @file long_double_digits.h
 * @brief A question about the machine, for the tests of long doubles.
 */

#ifndef LONG_DOUBLE_DIGITS_H
#define LONG_DOUBLE_DIGITS_H

#include <stdbool.h>

/**
 * Tell whether the machine keeps all digits of a long double. Valgrind doesn't: it calculates
 * with doubles.
 *
 * @return bool
 *   true when it does; otherwise false.
 */
bool has_long_double_digits(void);

#endif // LONG_DOUBLE_DIGITS_H
