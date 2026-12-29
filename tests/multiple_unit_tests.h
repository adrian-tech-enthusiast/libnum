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
