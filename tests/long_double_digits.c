/**
 * @file long_double_digits.c
 * @brief A question about the machine, for the tests of long doubles.
 */

#include <float.h>
#include <stddef.h>
#include <stdlib.h>
#include "long_double_digits.h"

/** {@inheritdoc} */
int keeps_long_double_digits(void) {
  // The number comes from a text, so that the compiler can't answer the question itself.
  long double one = strtold("1", NULL);
  return one + LDBL_EPSILON > one;
}
