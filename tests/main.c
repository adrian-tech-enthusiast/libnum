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
  {"one number", run_number_unit_tests},
  {"whole numbers", run_whole_number_unit_tests},
  {"the bits of a word", run_bit_unit_tests},
  {"questions to an array", run_array_question_unit_tests},
  {"steps with arrays", run_array_step_unit_tests},
  {"the multiples of many rows", run_multiple_unit_tests},
};

/**
 * Run every group.
 *
 * @return int
 *   EXIT_SUCCESS when all of them pass; otherwise EXIT_FAILURE.
 */
int main(void) {
  return unit_test_run_groups(groups, sizeof(groups) / sizeof(groups[0]), NULL, NULL);
}
