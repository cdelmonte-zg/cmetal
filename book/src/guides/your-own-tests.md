# Writing your own tests

Every exercise comes with tests. They are in a file next to the pristine
exercise, for example `exercises/01_pointers/pointers2_test.c`. cmetal runs
them against your working copy in `my_exercises/`. You can read that file.
cmetal always uses the file in `exercises/`, so a modified copy of it has no
effect.

You can add tests of your own inside your exercise file. cmetal runs them
before its own tests. An exercise passes when both sets pass. Your tests do not
replace the tests of cmetal.

## How to add them

Put `main` and your tests in the two branches of `#ifndef TEST`:

```c
#include <stdio.h>

int add(int a, int b) { return a + b; }

#ifndef TEST
int main(void) {
    printf("%d\n", add(2, 3));
    return 0;
}
#else
#include "cmetal_test.h"

TEST(test_add_negative) {
    ASSERT_EQ(add(-2, 2), 0);
}

int main(void) {
    RUN_TEST(test_add_negative);
    TEST_REPORT();
}
#endif
```

cmetal looks for a line that includes `cmetal_test.h` in your file. When it
finds one, it compiles the file with `-DTEST` and runs your tests. The output
calls this step `own tests`.

cmetal runs your tests without the sanitizers. The sanitizer step runs `main`
and the tests of cmetal.

## The assertions

`cmetal_test.h` provides:

| Macro                  | Passes when                         |
|------------------------|-------------------------------------|
| `ASSERT(expr)`         | `expr` is true                      |
| `ASSERT_EQ(a, b)`      | `a == b`                            |
| `ASSERT_NE(a, b)`      | `a != b`                            |
| `ASSERT_STR_EQ(a, b)`  | the strings `a` and `b` are equal   |

`TEST(name)` defines a test, `RUN_TEST(name)` runs it, and `TEST_REPORT()`
prints the totals and returns from `main`.

## Exercises from earlier versions

Up to version 0.4.2 the tests of an exercise were inside the exercise file.
Later versions keep them in a separate file, and they changed some exercises:
a function has a new name, or a contract has a new case. A working copy that
you edited with an earlier version still has the old tests inside, and it can
fail the new tests although it was correct.

cmetal never overwrites a working copy that you edited. It handles these
copies as follows.

**A workspace that you update with `cmetal update`.** The update keeps every
working copy that you edited and lists these copies. cmetal goes on checking
each of them with the tests inside the copy, and not with the new test file.
An exercise that you solved stays solved. To move a copy to the new version of
its exercise, run `cmetal diff <name>` to see the differences, and then
`cmetal reset <name>`. The reset discards your edits to that exercise.

**A workspace that you do not update.** Its `exercises/` directory still holds
the old curriculum, with the tests inside the exercise files. cmetal checks
your copies with those tests.

**A git checkout that you update with `git pull`.** cmetal cannot know which
working copies come from the earlier version. It checks every copy with the
new test file, and it also runs the tests inside the copy. If the new tests
fail for a copy that has tests of its own, the output adds a note that names
`cmetal diff <name>` and `cmetal reset <name>`.

## A missing test file

If the test file of an exercise is missing from `exercises/`, the workspace is
incomplete, and cmetal reports the missing file. The exercise does not pass,
also when your own tests pass. In a git checkout, `git restore exercises`
brings the file back.
