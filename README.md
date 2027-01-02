# libnum

| **Language** | **Coverage** |
|---|---|
| ![C11](.github/language.svg) | [![coverage](.github/coverage.svg)](https://github.com/adrian-tech-enthusiast/libnum/actions/workflows/unit-tests.yml) |

A C library with small questions about numbers, and short steps with arrays of them. Is this number
finite? Is it a probability? Which size is the larger one? Where is the largest value? The library
is headers alone, so the compiler can place each function's code where it is called.

## Features

- **Questions that know NaN and infinity:** `value > 0.0` lets infinity through, and `value < 0.0`
  as the question for a wrong number lets NaN through. `num_is_finite_positive()` and
  `num_is_finite_non_negative()` let neither of them through.
- **Steps with the bits of a plain loop:** each one goes from the first value to the last one, and
  rounds after each operation. So a loop that was written out can be replaced, and no result
  changes, as long as the compiler doesn't join a product with the sum behind it. It doesn't with
  `-ffp-contract=off`, and `gcc` doesn't with `-std=c11` either.
- **Results in the place of an input:** `num_add(sums, values, sums, count)` adds to `sums`.
- **Many rows at once:** `num_add_multiples()` adds a multiple of each row of a matrix to a row of
  sums, as a layer of a neural network does. It takes blocks of sums that fit into the registers,
  and gives the bits of one `num_add_multiple()` after the other.
- **Nothing to link, or at most the math library:** `gcc` with glibc doesn't need that one either.
  There is no library file, no global state and no allocation.

**What belongs here:** a question about plain numbers or about plain arrays of them, a short
calculation with a few numbers, or a step with an array, that any program could need. Whether two
arrays begin inside each other is such a question. A function stays when several programs
or libraries need it, also when it is one comparison: it has one name then, and the same answer for
NaN everywhere.

**What doesn't:** anything that keeps something between two calls, memory, random numbers, text,
statistics beyond a mean, or the methods of one field, such as a statistical test. The mixing of a
word is here although random numbers aren't, and so is the short generator SplitMix64: hash tables
and the seeds of other generators need them, and its state belongs to the caller.

## Standards and papers

| Source | What the library takes from it | Where |
|---|---|---|
| David Stafford, [Better Bit Mixing](https://zimbry.blogspot.com/2011/09/better-bit-mixing-improving-on.html) (2011) | the shifts and the factors that mix a word: his Mix13 | `num_mix64()` |
| Sebastiano Vigna, [SplitMix64](https://prng.di.unimi.it/splitmix.c), his code (2015) | the same function in C, as the last step of a generator, and the generator | `num_mix64()`, `num_next_splitmix64()` |
| Guy L. Steele Jr., Doug Lea and Christine H. Flood, [Fast Splittable Pseudorandom Number Generators](https://doi.org/10.1145/2714064.2660195) (OOPSLA, 2014), figure 16 | the same function, which is `mix64variant13()` there and names Stafford | `num_mix64()` |

What is different: `num_mix64()` only mixes, and `num_next_splitmix64()` adds the constant to the
state before, as Vigna's code does. The generator of the paper makes its numbers with another
function, `mix64()`, so they are other numbers.

## Requirements

You need a C11 compiler, such as `gcc` or `clang`, and the standard library that comes with it.
`num_check.h` stops the compiler with a message in two cases. The other headers for numbers with a
point include it, and `num_size.h` and `num_bits.h` need neither:

- **`-ffast-math` or `-ffinite-math-only`:** the compiler then takes every number for finite, and
  answers the questions without a look at it.
- **A `double` that isn't the usual one of 64 bits.**

Compile with `-ffp-contract=off` when a result has to have the same bits on each machine. Without
it, a compiler may join a product and the sum behind it into one step, which rounds once and not
twice. `gcc` does so without a `-std` option, where the processor can, and not with `-std=c11`.
`clang` does so in `num_interpolate()`, with `-std=c11` too.

Only the tests need [libtest](https://github.com/adrian-tech-enthusiast/libtest), and
`.github/build.sh` fetches it.

## Installation

The library is eight headers: each function is `static inline`, so there is no library file. The
newest version is on the [releases
page](https://github.com/adrian-tech-enthusiast/libnum/releases). These commands install version
2.3.0:

```bash
VERSION=v2.3.0
for header in num num_array num_bits num_check num_float num_long_double num_rows num_size; do
  sudo curl -fL https://raw.githubusercontent.com/adrian-tech-enthusiast/libnum/$VERSION/include/$header.h -o /usr/local/include/$header.h
done
```

## Usage

This program gets three scores and their weights, and gives the weighted mean and the best score.
It refuses a score that isn't a number, and weights that add up to nothing.

```c
#include <stdio.h>
#include <num.h>

int main(void) {
  const double scores[] = {7.5, 9.0, 6.0};
  const double weights[] = {0.5, 0.25, 0.25};
  size_t count = sizeof(scores) / sizeof(scores[0]);
  double weight_sum = num_sum(weights, count);
  size_t best = 0;
  if (!num_are_finite(scores, count) || !num_is_finite_positive(weight_sum) || !num_has_largest(scores, &best, count)) {
    fprintf(stderr, "Error: the scores and the weights have to be finite numbers, and the sum of the weights has to be above 0.\n");
    return 1;
  }
  double weighted_sum = num_dot_product(weights, scores, count);
  printf("mean: %.3f\n", weighted_sum / weight_sum);
  printf("best: score %zu\n", best + 1);
  return 0;
}
```

It prints:

```text
mean: 7.500
best: score 2
```

Save it as `my_program.c`, and compile it:

```bash
gcc -o my_program my_program.c -lm
```

## API

A program includes `num.h`, or only the header that has what it needs. Each one describes its
functions:

| Header | What it has |
|---|---|
| [`num.h`](include/num.h) | the next five |
| [`num_check.h`](include/num_check.h) | questions about a number, and calculations with one |
| [`num_size.h`](include/num_size.h) | whole numbers, and arrays of sizes |
| [`num_bits.h`](include/num_bits.h) | the bits of a word |
| [`num_array.h`](include/num_array.h) | questions about an array, and steps with arrays |
| [`num_rows.h`](include/num_rows.h) | `num_add_multiples()`, for many rows at once |
| [`num_float.h`](include/num_float.h) | the functions for `float`, whose names end in `f` |
| [`num_long_double.h`](include/num_long_double.h) | the functions for `long double`, whose names end in `l` |

A question gives a `bool`, and the answer for NaN is no.

**One number:**

| Function | What it does |
|---|---|
| `bool num_is_finite(double value)`, `num_is_finitef()`, `num_is_finitel()` | neither infinite nor NaN? Right under Valgrind too, where `isfinite()` is wrong for a `long double` |
| `bool num_is_finite_positive(double value)` | finite, and above 0? |
| `bool num_is_finite_non_negative(double value)` | finite, and 0 or above? |
| `bool num_is_whole(double value)` | finite, and without decimals? |
| `bool num_is_probability(double value)`, `num_is_probabilityf()`, `num_is_probabilityl()` | from 0 to 1? |
| `bool num_is_probability_below_one(double value)` | from 0 up to 1, without 1? |
| `bool num_is_between(double value, double smallest, double largest)` | between two others, or one of them? |
| `double num_clamp(double value, double smallest, double largest)` | cuts a number to two bounds |
| `double num_weigh(double value, double weight)`, `num_weighf()`, `num_weighl()` | the product; 0 for a weight of 0, also when the number is infinite or NaN |
| `double num_relative_difference(double value, double expected)` | the difference as a share of the expected number |
| `double num_interpolate(double place, const struct num_point *first, const struct num_point *second)` | the value at a place of the straight line through two points |
| `NUM_TWO_PI` | no function, but a number: a full turn as an angle, 2 times pi |

**Whole numbers:**

| Function | What it does |
|---|---|
| `bool num_is_int_between(int value, int smallest, int largest)` | between two others, or one of them? |
| `bool num_is_size_between(size_t size, size_t smallest, size_t largest)` | the same for a size |
| `size_t num_smaller_size(size_t first, size_t second)`, `num_larger_size()` | the smaller and the larger one of two sizes |
| `size_t num_greatest_common_divisor(size_t first, size_t second)` | the largest number that divides both |
| `size_t num_divide_up(size_t count, size_t divisor)` | how many groups of a fixed size hold so many things? The division, rounded up; right for `SIZE_MAX` too, and 0 for a divisor of 0 |
| `size_t num_find_pair(size_t smaller, size_t larger, size_t count)` | the place of a pair in the list of all pairs: 01, 02, 03, 12, 13, 23 |

**The bits of a word:**

| Function | What it does |
|---|---|
| `uint64_t num_rotate_left64(uint64_t word, size_t bit_count)`, `uint32_t num_rotate_right32(uint32_t word, size_t bit_count)` | turn a word: what leaves it at one end comes in at the other one |
| `uint64_t num_mix64(uint64_t word)` | mixes the bits, so that words that are close to each other give words that aren't |
| `uint64_t num_next_splitmix64(uint64_t *state)` | the next number of the generator SplitMix64. `NUM_SPLITMIX64_STEP` is what it adds to the state |

**Questions about an array.** A single number comes first and the count last. Two arrays with
different lengths have a count each:

| Function | What it does |
|---|---|
| `bool num_are_finite(const double *values, size_t count)` | is every value finite? |
| `bool num_are_finite_non_negative(const double *values, size_t count)` | is every value finite, and 0 or above? |
| `bool num_are_within(double limit, const double *values, size_t count)` | is every value at most the limit in size? |
| `bool num_are_probabilities(const double *values, size_t count)`, `num_are_probabilitiesf()`, `num_are_probabilitiesl()` | is every value from 0 to 1? |
| `bool num_has_nan(const double *values, size_t count)` | is one of them NaN? |
| `bool num_has_size(size_t size, const size_t *sizes, size_t count)` | is this size one of them? |
| `size_t num_count_size(size_t size, const size_t *sizes, size_t count)` | how many times is this size there? |
| `size_t num_count_true(const bool *answers, size_t count)` | how many answers of a list are yes? |
| `bool num_has_same_sizes(const size_t *first, const size_t *second, size_t count)` | have two short arrays the same sizes, in whatever order? |
| `size_t num_count_sizes_in_both(const size_t *first, size_t first_count, const size_t *second, size_t second_count)` | how many sizes do two sets share? |
| `bool num_has_largest(const double *values, size_t *place_out, size_t count)` | is there a largest value, passing over NaN? It writes its place |
| `size_t num_find_largest(const double *values, size_t count)` | the same place as the answer; `SIZE_MAX` when there is none |
| `double num_largest(const double *values, size_t count)`, `num_largestf()`, `num_largestl()` | the largest value itself; NaN when one of them is NaN, and without a value |
| `double num_largest_magnitude(const double *values, size_t count)` | how far the number that is the furthest from 0 is away from it; 0 without a value, and NaN when one of them is NaN |
| `double num_largest_distance(const double *first, const double *second, size_t count)` | how far apart two arrays are where they differ most, the [Chebyshev distance](https://en.wikipedia.org/wiki/Chebyshev_distance); 0 without a value, and NaN when one distance is NaN |
| `bool num_has_largest_distance(const double *first, const double *second, size_t *place_out, size_t count)` | is there a largest distance, passing over NaN? It writes its place |
| `bool num_are_shifted(const double *first, const double *second, size_t count)`, `num_are_shiftedf()`, `num_are_shiftedl()` | does one array begin inside the other one, but not at the same place? |
| `double num_sum(const double *values, size_t count)`, `num_sumf()`, `num_suml()` | the sum; the one of floats is a `double` |
| `double num_mean(const double *values, size_t count)` | the sum, divided by how many values there are; NaN without a value |
| `double num_sum_products(double start, const double *first, const double *second, size_t count)` | the start value and the products of two arrays, added up |
| `double num_dot_product(const double *first, const double *second, size_t count)` | the same without a start value |
| `double num_subtract_products(double start, const double *first, const double *second, size_t count)` | the start value less the products of two arrays, one after the other |

**Steps with arrays.** A single number comes first, then what is read, then the place for the
results, and the count is the last argument:

| Function | What it does with each value |
|---|---|
| `void num_fill(double value, double *values_out, size_t count)`, `num_fillf()`, `num_filll()` | sets it to one number |
| `void num_clear(double *values_out, size_t count)`, `num_clearf()`, `num_clearl()` | sets it to 0 |
| `void num_fill_places(size_t *places_out, size_t count)` | writes its own place into it: 0, 1, 2 and so on, for an order to shuffle or sort, or a pool to draw from |
| `void num_sort_sizes(size_t *sizes, size_t count)` | sorts it, the smallest size first; made for short arrays |
| `void num_copy(const double *source, double *copies_out, size_t count)` | copies it, also when the arrays share a part |
| `void num_add(const double *first, const double *second, double *sums_out, size_t count)` | first + second |
| `void num_subtract(const double *first, const double *second, double *differences_out, size_t count)` | first - second |
| `void num_multiply(const double *first, const double *second, double *products_out, size_t count)` | first * second |
| `void num_scale(double factor, const double *values, double *products_out, size_t count)` | factor * value |
| `void num_divide(double divisor, const double *values, double *quotients_out, size_t count)` | value / divisor |
| `void num_add_multiple(double factor, const double *values, double *sums, size_t count)` | sum + factor * value |
| `void num_add_multiples(const struct num_multiples *multiples, double *sums, size_t count)` | the same for many rows, one after the other: each has its factor in the struct |

**What a caller has to know:**

- **No array is refused.** A function can't find out how long an array is, so the count has to be
  right. NULL is allowed only when the count is 0.
- **The results may stand in the place of an input, but not begin inside of one.** Only
  `num_copy()` allows that too. The sums of `num_add_multiples()` share no memory with its rows and
  factors at all.

## How it is built

Each header has one subject, and includes the ones that it needs: `num_array.h` needs `num_check.h`,
and `num_rows.h` needs `num_array.h`. Most functions stand alone. Fourteen call another one:
`num_are_probabilities()` asks `num_is_probability()` for each value, and so do its forms for
`float` and `long double` with theirs. `num_are_finite()` asks `num_is_finite()`, which
`num_is_finite_positive()` and `num_is_finite_non_negative()` begin with, and
`num_are_finite_non_negative()` asks the last one.
`num_mean()` begins with `num_sum()`, and `num_has_same_sizes()`
compares two answers of `num_count_size()`. `num_clear()` calls `num_fill()` with 0, as its two
other forms do with theirs, and
`num_dot_product()` calls `num_sum_products()` in the same way.
`num_add_multiples()` calls `num_add_multiple()` for a single row, and for the rows that are left
behind the last four.

`num_add_multiples()` is the only one with parts of its own, whose names begin with
`num_internal_`. It cuts the sums into blocks of 16, one of 8, and those that are left. A block is
loaded once, takes four rows in each pass, and is stored at the end. The constants stand in
`num_rows.h`, each with its reason.

A function comes for `double`. It has a second and a third form, with the suffixes `f` and `l`,
only where a program needs them. These stand in `num_float.h` and `num_long_double.h`. Their code is
the same, so a change in one belongs into the others too.

## Upgrading

[UPGRADING.md](UPGRADING.md) says what a program has to change for each new major version.

## Contributing

Bug reports and pull requests are welcome.

1. Fork the repository, and create a branch for your change.
2. Make the change with a test for it, and run `.github/build.sh`, which builds the library and
   runs the tests.
3. Open a pull request that says what you changed and why.

What you send in comes under Apache-2.0 too, as section 5 of the license says.

## License

[Apache License 2.0](LICENSE), from version 1.9.0 on. You may use, change and pass on the library,
also in a program that is closed or sold. The license, the copyright lines and [NOTICE](NOTICE) have
to stay with it, and a file that you change has to say so. The versions before stay under the GNU
General Public License v3.0.

To credit the library, name it with its author and its address:

> libnum by Adrián Morelos,
> https://github.com/adrian-tech-enthusiast/libnum

[CITATION.cff](CITATION.cff) has the same for a program that writes a list of references.

## Contact

Mr. Adrián Morelos, <adrian.tech.enthusiast@gmail.com>
