# Anatomy of an exercise

An exercise has four parts: a C file with a defect, a test file, a reference
solution, and an entry in `info.toml`. The entry connects the files to the
[verification steps](how-it-works.md). This page describes the four parts. The
steps to add an exercise are in
[Contributing an exercise](../guides/contributing.md).

## The four parts

| Part       | Location                              | Role                                   |
|------------|---------------------------------------|----------------------------------------|
| Exercise   | `exercises/<NN_topic>/<name>.c`       | The code that the learner fixes        |
| Tests      | `exercises/<NN_topic>/<name>_test.c`  | The tests that the fix must pass       |
| Solution   | `solutions/<NN_topic>/<name>.c.enc`   | The reference fix, stored obfuscated   |
| Metadata   | `info.toml`                           | The hints and the settings of the exercise |

Learners do not edit `exercises/`. On the first run cmetal copies the exercise
files into the `my_exercises/` directory, which git ignores, and learners work
there. The files in `exercises/` are always the unsolved versions.

## The exercise file

An exercise file is plain C: the code to fix and a `main`. It compiles on its
own with `gcc <name>.c`.

```c
// <name>.c - <title>
//
// <Context: what the functions do, and their contract.>
//
// <Problem: the step that fails.>
//
// TODO: <the task, in the imperative>

#include <stdio.h>

// <A sentence that says what the function does.>
void function_with_a_defect(void) { /* ... */ }

int main(void) {
    // main calls the functions and prints the results.
}
```

The learner reads the comment at the top first. Its title names the subject of
the exercise, like a chapter title in a textbook. The text has three parts:

1. The context: what the functions do, and the contract that they must follow.
2. The problem: the step that fails when the exercise first runs.
3. The goal: one `TODO` with the task.

The comment does not state the cause or the fix. Those are in the hints. The
rules for these texts are in
[Contributing an exercise](../guides/contributing.md).

## The test file

The tests are in a second file next to the exercise:

```c
// <name>_test.c - Tests for <name>.c

#include "cmetal_exercise.h"

TEST(test_name) { ASSERT_EQ(/* ... */); }

int main(void) {
    RUN_TEST(test_name);
    TEST_REPORT();
}
```

`cmetal_exercise.h` includes the exercise file, so the exercise and its tests
form one translation unit. The tests can call every function of the exercise,
including the static ones. The test file has its own `main`, so the build
renames the `main` of the exercise.

The test file stays in `exercises/`. cmetal does not copy it into
`my_exercises/`: the learner can read it, and cmetal does not use a modified
copy. The same test file verifies the exercise and the solution.

A learner can also write tests inside the exercise file. See
[Writing your own tests](../guides/your-own-tests.md).

## The `info.toml` entry

```toml
[[exercises]]
name = "pointers3"
dir = "01_pointers"
test = true            # run the tests
sanitizers = false     # run the AddressSanitizer/UBSan step
# flags = ["-O2"]      # extra compiler flags, added to every step
# compilers = ["gcc"]  # only these compilers can detect the defect
hints = [
    "First hint: a question",
    "Second hint: the cause",
    "Third hint: the fix",
]
```

- `name` and `dir` locate the file at `<dir>/<name>.c`. Directories are named
  `NN_topic`, and files are named `<topic>N.c`, for example
  `01_pointers/pointers2.c`.
- `test`, `sanitizers`, `flags` and `compilers` control the
  [verification steps](how-it-works.md).
- `hints` holds the hints in the order in which cmetal shows them. An exercise
  can use a single `hint = "..."` in place of the list.

## Solution storage

Contributors write solutions as plain `.c` files under `solutions/`. The
repository stores them as `.c.enc` files, so that a reader of the repository
does not see an answer by accident. One script converts between the two forms:

```bash
python3 scripts/solutions_codec.py unpack   # decode .c.enc -> .c to edit
python3 scripts/solutions_codec.py pack     # encode .c -> .c.enc to commit
```

Git ignores the plain `.c` files under `solutions/` and tracks only the
`.c.enc` files.

## The invariant

An exercise must fail verification as shipped, and its solution must pass it.
`cmetal verify` and `scripts/check_exercises.py` both check this, and CI runs
the script. See
[How verification works](how-it-works.md#the-exercise-invariant).
