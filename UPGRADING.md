# Upgrading libnum

What a program has to change for each new major version of libnum, with the newest first.

## From version 1 to version 2

Every calculation gives the same result as before, bit for bit. The compiler finds each of these
places:

| Version 1 | Version 2 |
|---|---|
| `num_holds_nan(values, count)` | `num_has_nan(values, count)` |
| `num_holds_size(size, sizes, count)` | `num_has_size(size, sizes, count)` |
| `num_have_same_sizes(first, second, count)` | `num_has_same_sizes(first, second, count)` |
| `num_count_common_sizes(first, first_count, second, second_count)` | `num_count_sizes_in_both(first, first_count, second, second_count)` |
| `num_count_nonzero(values, count)`, with `const int *values` | `num_count_true(answers, count)`, with `const bool *answers` |
| `num_fits_int(size)` | `size <= INT_MAX`, with `limits.h`. A count that stays a `size_t` needs no such question |
| `num_are_within(values, limit, count)` | `num_are_within(limit, values, count)` |
| `num_interpolate(&first, &second, place)` | `num_interpolate(place, &first, &second)` |

**Look at each `num_find_largest()` yourself.** In version 1 it gave the count for an array without a
largest value, and now it gives `SIZE_MAX`. So `place == count` is never true any more. Write
`place == SIZE_MAX`, or ask `num_has_largest(values, &place, count)`. Versions 2.0.0 and 2.1.0 don't
have the function, so only there does the compiler find the place.

Here most programs need no change:

- **The library is eight headers now.** `num.h` includes the five for `double`, so a program that
  includes it finds them as before. Install all eight.
- **The functions for `float` and `long double` need an `#include` of their own:** `num_float.h`
  has those whose names end in `f`, and `num_long_double.h` those that end in `l`.
- **A question gives a `bool`.** Its answer is `true` or `false`, which are 1 and 0. So
  `if (num_are_finite(values, count))` works as before, and so does a comparison with 0 or 1.
- **`num_rotate_left64()` and `num_rotate_right32()` take a `size_t`** for how many places they
  turn a word.
- **`num_largest()` gives NaN for no values,** and so do `num_largestf()` and `num_largestl()`.
  Version 1 read a value that wasn't there.
