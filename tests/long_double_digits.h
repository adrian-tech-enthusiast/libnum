/**
 * @file long_double_digits.h
 * @brief A question about the machine, for the tests of long doubles.
 */

#ifndef LONG_DOUBLE_DIGITS_H
#define LONG_DOUBLE_DIGITS_H

/**
 * Tell whether the machine keeps all digits of a long double. Valgrind doesn't: it calculates
 * with doubles.
 *
 * @return int
 *   1 when it does; otherwise 0.
 */
int keeps_long_double_digits(void);

#endif // LONG_DOUBLE_DIGITS_H
