/**
 * @file bit_unit_tests.h
 * @brief The tests of the functions of the bits of a word.
 */

#ifndef BIT_UNIT_TESTS_H
#define BIT_UNIT_TESTS_H

/**
 * Turn words by every number of places, and mix those of the known generator.
 *
 * @return int
 *   EXIT_SUCCESS when every check passed, otherwise EXIT_FAILURE.
 */
int run_bit_unit_tests(void);

#endif // BIT_UNIT_TESTS_H
