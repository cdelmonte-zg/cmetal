# Contributing to cmetal

Questions and ideas go in
[Discussions](https://github.com/cdelmonte-zg/cmetal/discussions). Bugs go in
[Issues](https://github.com/cdelmonte-zg/cmetal/issues).

> **Note:** learners do not edit `exercises/`. cmetal copies it into the
> `my_exercises/` directory on the first run, and git ignores that
> directory. `exercises/` must hold only the unsolved versions.

## Adding an exercise

1. Create the exercise file in `exercises/<topic_dir>/<name>.c`.
2. Create its tests in `exercises/<topic_dir>/<name>_test.c`.
3. Create the solution in `solutions/<topic_dir>/<name>.c`, and then run
   `python3 scripts/solutions_codec.py pack`. The repository stores the
   solutions obfuscated, as `.c.enc` files, so that a learner does not see
   one by accident. cmetal writes a solution to `my_solutions/` when its
   exercise passes. To edit the solutions, run `unpack`, edit them, and run
   `pack` again.
4. Add an entry in `info.toml` with the hints.

### Naming

- Topic directories: `NN_topic` (for example `01_pointers`, `06_strings`)
- Exercise files: `<topic>N.c` (for example `pointers1.c`, `pointers2.c`)

The suffix `_test` is reserved for the test files. Do not name an exercise
`<something>_test`.

### Exercise structure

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
void function_with_a_defect(void) { ... }

int main(void) {
    // main calls the functions and prints the results.
}
```

The exercise file is plain C: the code and a `main`. It holds no tests. The
solution has the same shape.

### Writing the texts

The comments of an exercise must not solve it. A learner has to read the
code, run it and read what the tools report.

- **Title.** The first line is `// <name>.c - <title>`. The title is a short
  technical name for the subject, like a chapter title in a textbook. It
  does not describe the defect or the fix: "Order of evaluation", not
  "Unsequenced side effects". When every technical title would give away the
  diagnosis, the exercises of a topic share one title and a number:
  "Undefined behavior lab 3".
- **Header.** The header has three parts, in this order:
  1. *Context.* What the functions do, and the contract that they must
     follow. A fact about the code also goes here, for example "unpack_rgb
     is correct". The context can have several paragraphs.
  2. *Problem.* One paragraph that says what the learner observes on the
     first run, and nothing else. See the next section for the sentences
     that it can use.
  3. *Goal.* One `TODO` paragraph with the task, in the imperative: "fix
     mark". It has no description of the code and no success criterion.
     cmetal accepts an exercise when every step passes, and `intro1` says so
     once.
- **Functions.** Each function has a comment with its contract. Do not mark
  the defect: no `BUG:` comments, and no comment that says where the problem
  is. This also holds for the comments in the test file, which the learner
  can read.
- **Hints.** The diagnosis and the fix go in the hints of `info.toml`. The
  first hint asks a question, the next one names the cause, and the last one
  gives the fix.
- **Solution.** The header of the solution explains the cause and the
  correction.
- **Style.** Write complete sentences, each with its subject and verb:
  "safe_divide stores a / b in *result", not "Stores a / b". Do not write
  fragments or telegraphic notes. Name the functions, types and values. Do
  not use metaphors, emphasis in capital letters or ironic quotes. Use the
  words that the learner sees in the file: say `main`, not "the demo".
- **Width.** No line is longer than 64 columns in the exercise, the tests,
  the solution and the hints, so that the files are readable on a narrow
  screen.

### The problem paragraph

The problem paragraph says what the learner observes on the first run. It
uses only the sentences of the two tables below.

**Plain sentences** state a fact. The script checks each of them with a run.

| Sentence | Meaning |
|---|---|
| `The file does not compile.` | The first build fails. |
| `The file does not compile: main and the tests already call the new contract.` | The first build fails because the exercise changes a signature. |
| `The tests do not compile.` | The build of the tests fails. |
| `Two tests fail.` | That number of tests fails. |
| `main prints the right values.` | `main` runs and exits with 0. |
| `The sanitizer step fails.` | The sanitizers report an error. |

**Conditional sentences** are for the part of an exercise that executes
undefined behavior. The result of undefined behavior depends on the
compiler, the allocator and the CPU: the same code can crash on one system
and print the right values on another. A conditional sentence says what can
happen, and promises nothing.

| Sentence | Use it when |
|---|---|
| `main may crash.` | `main` executes undefined behavior, and a crash is the usual result. |
| `main may appear to work.` | `main` executes undefined behavior, and it usually runs to the end. |
| `The tests may crash.` | The tests execute undefined behavior, and a crash is the usual result. |
| `Some tests may fail.` | The tests execute undefined behavior, and wrong values are the usual result. |
| `main and the tests may appear to work.` | Both execute undefined behavior, and both usually pass. |

The two kinds combine. In `tagged3`, `main` frees a block twice, and the
tests have defined behavior: "main may crash. Two tests fail."

Do not quote what a tool reports, do not give the wrong values, and do not
say what happens after the first fix. The learner finds all of that by
running the exercise. A hint or a comment must not promise a crash, a wrong
value or a message that only one system produces.

`scripts/check_exercises.py` enforces these rules:

- It rejects a paragraph with a sentence that is not in the tables.
- It checks every plain sentence with a run of the shipped exercise.
- It builds `main` and the tests with the sanitizers. A part that executes
  undefined behavior needs a conditional sentence, and it cannot have a
  plain sentence about its result. A part without undefined behavior cannot
  have a conditional sentence.
- It does not check the outcome that a conditional sentence names. The
  choice between "may crash" and "may appear to work" needs a reviewer.

Two lists in the script hold the exceptions. `HEADER_EXEMPT` holds `intro1`,
which teaches the workflow and says what to change. `UB_NOT_DETECTED` holds
the exercises whose undefined behavior the sanitizers do not report, such as
a read of an uninitialized object: the script takes their undefined behavior
from the list.

The script also checks the width, rejects a `BUG` marker in an exercise or
in its tests, and reports a missing test file. The other rules need a
reviewer. `preprocessor1` is an exception to one of them: it names the
operators, because the output of the compiler does not lead to them.

### Test file structure

```c
// <name>_test.c - Tests for <name>.c

#include "cmetal_exercise.h"

TEST(test_name) { ASSERT_EQ(...); }

int main(void) {
    RUN_TEST(test_name);
    TEST_REPORT();
}
```

`cmetal_exercise.h` includes the exercise, so the tests can call every
function of the exercise, including the static ones. The same test file
verifies the exercise and the solution. It stays in `exercises/`, and cmetal
does not copy it into `my_exercises/`.

### Writing the tests

The tests decide which fixes cmetal accepts. Write them against the
contract in the header, and not against the reference solution.

- Test every bullet of the contract, including the limits: the first value
  that is not valid, an empty input, a buffer that is exactly full.
- Before you submit, write the wrong fixes that a learner is likely to try:
  a fix of only one of two defects, an off-by-one, a wider type with a late
  check. Each of them must fail.
- Do not test a detail that the contract does not state. Two correct fixes
  with different internals must both pass.
- Some rules cannot be tested at run time, for example "do not use a
  `default` label". State such a rule in the header and explain it in the
  hints and in the solution.
- A test that needs an allocation to fail uses `cmetal_fail_next_alloc()`
  (see below).
- On macOS the sanitizers do not report memory leaks. Where a functional
  assertion can show a leak or a lost block, add it.

### info.toml entry

```toml
[[exercises]]
name = "pointers3"
dir = "01_pointers"
test = true          # compile and run <name>_test.c
sanitizers = false   # compile with ASan/UBSan
# flags = ["-O2"]    # optional extra compiler flags for this exercise
# compilers = ["gcc"]  # optional: only these compilers detect the defect
                       # (default: all). cmetal skips the exercise when
                       # it runs with another compiler.
hints = [
    "First hint: a question",
    "Second hint: the cause",
    "Third hint: the fix",
]
```

Set `sanitizers = true` when the defect is undefined behavior: the sanitizer
step is the one that reports it on every system.

### Requirements for solutions

- A solution compiles with `-Wall -Wextra -Werror -pedantic -std=c11`.
- It passes with both `gcc` and `clang`.
- It passes with `-fsanitize=address,undefined`. CI runs every solution with
  the sanitizers, also where the exercise has them off.
- It uses C11 only, and no POSIX-specific features.

### Language and platform

Exercises can rely on facts of the common ABIs: 8-bit bytes, a 32-bit `int`,
8-byte alignment of `double`. They must not present these facts as
guarantees of C. When an exercise depends on such a fact, state it in the
code with a `_Static_assert` (see `ub3`, `structs1`, `bitwise1`, `strings3`).
Write the comments so that the reader can tell what the C standard
guarantees from what the target ABI provides.

### Fallible allocations

If the contract of an exercise includes an allocation failure ("returns -1
and leaves the object unchanged"), allocate with `CMETAL_MALLOC` and
`CMETAL_REALLOC` from `include/cmetal_alloc.h`, and not with malloc and
realloc directly. In a normal build they are malloc and realloc. In a test
build, a test can make the next allocation fail with
`cmetal_fail_next_alloc()` and then check the failure path (see `memory2`,
`structs2`, `function_pointers2`).

### Stand-alone exercises

Every exercise stands alone: solving one never needs the code or the
concepts of another. Every exercise, including those of the implementation
track, must be useful to someone who will never build an interpreter (see
the editorial rule in [VISION.md](VISION.md)).

### The exercise invariant

Every exercise must **fail** verification as shipped, and every solution
must **pass** it. An exercise that passes as shipped teaches nothing. CI
checks this on every push and pull request:

```bash
python3 scripts/check_exercises.py
```

The script runs the verification steps of `cmetal` (the base flags, and the
`test`, `sanitizers` and `flags` settings of each exercise from
`info.toml`). Run it when you add or change an exercise, and before you
push, so that you do not publish an exercise in its solved state. Git can
run it on every push:

```bash
git config core.hooksPath scripts/hooks
```

## Running tests locally

```bash
cargo test                # Rust unit and integration tests
cargo clippy -- -D warnings
python3 scripts/check_exercises.py   # the exercise invariant and the texts
python3 -m unittest discover -s scripts -p "test_*.py"   # the checker
```

## Releasing

A release is a version bump that is merged through a PR, followed by a
`vX.Y.Z` tag on main. The tag starts `.github/workflows/release.yml`. The
workflow builds the four prebuilt archives, publishes the GitHub release,
updates the Homebrew tap formula and publishes the crate on crates.io. The
version must grow with every release: `cmetal update` does nothing when the
versions are equal, so a release without a bump leaves the existing
workspaces on the old curriculum.

`scripts/release.sh` runs the manual steps and checks the outcome:

```bash
scripts/release.sh status           # what main has accumulated since the last tag
scripts/release.sh prepare 0.5.0    # bump on release/0.5.0, local checks, open the PR
scripts/release.sh tag 0.5.0        # after the merge: tag main, watch the workflow, verify
scripts/release.sh verify 0.5.0     # assets, tap formula, crates.io, tarball smoke test
```

`--dry-run` stops `prepare` before the push and `tag` before the tag.
`--skip-checks` skips the local build, test and publish dry run, which CI
runs on the PR. `--no-watch` returns after the push of the tag.

When a release changes an exercise or its tests, say so in the release
notes: a working copy that passed before can fail after `cmetal update`.

## Code style

- **C:** follow the existing style, with an indent of 4 spaces.
- **Rust:** `cargo fmt` and `cargo clippy`.
