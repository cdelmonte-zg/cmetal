# How verification works

cmetal verifies an exercise when you save its file, and when you run
`cmetal run` or `cmetal verify`. The CI check of the repository does the same.
This page lists the steps and the compiler flags.

## The steps

cmetal runs these steps in order for each exercise:

1. **Compile and run `main`.** cmetal compiles the `.c` file with the base
   flags and runs the program. The step fails if the compiler reports an error,
   or if the program ends with a status other than 0.
2. **Compile and run the tests**, if the exercise sets `test = true`. cmetal
   compiles the test file `<name>_test.c` together with your exercise file and
   runs the tests. The step fails if an assertion fails. If your exercise file
   holds tests of its own, cmetal runs them first, and they must pass too (see
   [Writing your own tests](../guides/your-own-tests.md)).
3. **Compile and run with the sanitizers**, if the exercise sets
   `sanitizers = true`. cmetal compiles the exercise file again with
   AddressSanitizer and UBSan and runs it. Then it compiles the test file with
   the sanitizers and runs the tests again. The step fails if a sanitizer
   reports an error.

An exercise passes when every step that applies to it passes.

## What cmetal reports

When a step fails, cmetal names the step and prints the output of the compiler
or of the program.

If the program dies from a signal, cmetal says so and names the signal, for
example `killed by signal 11 (SIGSEGV, invalid memory access)`. The test runner
prints the name of each test before it runs the test. If a test crashes, the
last name in the output is the test that crashed.

## The flags

Steps 1 and 2 use the base flags:

```text
-Iinclude -Wall -Wextra -Werror -pedantic -std=c11 -g
```

Step 2 adds `-DCMETAL_TESTING` and `-DCMETAL_EXERCISE="<your file>"` when it
compiles the test file. It adds `-DTEST` when it compiles the tests inside your
exercise file.

`-Werror` turns every warning into an error. An exercise does not pass while
the compiler reports a warning.

Step 3 uses the sanitizer flags:

```text
-Iinclude -fsanitize=address,undefined -fno-sanitize-recover=all -g -std=c11
```

`-fno-sanitize-recover=all` makes the program stop at the first error that a
sanitizer reports. Step 3 does not use `-Werror`, because it checks the
behavior of the program at run time and not the warnings.

cmetal appends the `flags` of an exercise from `info.toml`, for example `-O2`,
to the flags of every step.

### `main` in the test build

The test file has its own `main`, so cmetal renames the `main` of the exercise
when it compiles the tests. C11 lets `main` end without a `return` statement,
but the renamed function is an ordinary function. cmetal therefore turns the
warning about a missing `return` off for the exercise in the test build.

Step 1 compiles the same file with that warning on, and the tests run only
after step 1 passes. A missing `return` in another function of the exercise
still fails step 1. The warning also stays on for the test file and for the
tests inside your exercise file.

One case remains. Code that an exercise file puts inside
`#ifdef CMETAL_TESTING` is compiled only in the test build, so the compiler
does not report a missing `return` there. cmetal reserves `CMETAL_TESTING` for
its own headers, and no exercise uses it.

## Settings of an exercise

Four fields in [`info.toml`](anatomy.md) change the steps for an exercise:

- `test`: run step 2.
- `sanitizers`: run step 3.
- `flags`: extra compiler flags for every step.
- `compilers`: the compilers that can detect the defect of the exercise (see
  below).

## The exercise invariant

Every exercise must fail verification as shipped, and every solution must pass
it. `scripts/check_exercises.py` checks both halves. It runs the same steps on
the files in `exercises/` and on the solutions, and CI runs it on every push
and pull request.

## Compiler restriction

Some defects are reported by one compiler only, for example through a warning
that only gcc has. Such an exercise declares `compilers = ["gcc"]`. With
another compiler cmetal skips the exercise, because the exercise would not
fail as shipped there. `cmetal list` shows it as "requires gcc". The solution
of the exercise must still pass with every compiler. See
[Choosing a compiler](../guides/choosing-a-compiler.md).

## Undefined behavior and the first failing step

Many exercises have a defect that is undefined behavior: a read past the end of
an array, a use of freed memory, a signed overflow. The C standard does not say
what such a program does. One system can crash in `main`, another can fail a
test, and a third can run to the end and fail only in step 3.

The header of such an exercise therefore describes that part with a
conditional sentence: "main may crash", "Some tests may fail", or "main and
the tests may appear to work". A header states a fact without "may" only
where the result does not depend on the system, for example "Two tests fail"
when the tests themselves have defined behavior. The sanitizers of step 3
report almost all of these defects, also when the earlier steps pass.

One kind of defect has weaker coverage. AddressSanitizer reports memory leaks
on Linux, but not on macOS. An exercise whose only remaining defect is a leak
can pass on macOS.
