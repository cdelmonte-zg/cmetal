# cmetal

**A self-contained learning environment for advanced C, taught by fixing
broken code.**

Most C courses stop when a program compiles. The difficult topics of the
language come after that point: undefined behavior, aliasing, the lifetime of
memory, the use of `const`, and error handling across several function calls.
Books explain these topics. cmetal lets you practice them: it gives you
programs with defects and checks your fixes.
[rustlings](https://github.com/rust-lang/rustlings) does the same for Rust.

Each exercise is a `.c` file with a defect. You open it, fix it and save it.
cmetal compiles the file again and runs the program. It also runs the tests
and the sanitizers, where the exercise has them. Then it reports the result.

```text
  Exercise: 02_memory/memory2

  ✗ AddressSanitizer: heap-use-after-free
      free(buf);
      return buf[0];   // <- read after free

  Press [h] for a hint.
```

When the exercise passes, cmetal writes the official solution to
`my_solutions/`, and you can compare it with yours.

## How you work

1. Run `cmetal init`, and then run `cmetal` in the workspace that it creates.
   A git clone of the repository works in the same way. Your working copies
   are in `my_exercises/`. cmetal does not change the originals in
   `exercises/`.
2. Open the `.c` file of the exercise in your editor and fix the defect.
3. Save the file. cmetal verifies it again. This is
   [watch mode](guides/watch-mode.md).
4. If you need help, press `h` for a
   [hint](guides/hints-and-solutions.md).
5. When the exercise passes, cmetal shows the solution. Press `n` for the next
   exercise.

## What cmetal offers

- **Practice on advanced C.** cmetal has 62 exercises across 20 topics, from
  pointer decay to hash tables, garbage collection and bytecode. Each exercise
  has a defect of a kind that occurs in production code. See
  [the curriculum](reference/curriculum.md).
- **Your own toolchain.** cmetal uses the gcc or clang of your system, with
  AddressSanitizer and UBSan. See
  [Choosing a compiler](guides/choosing-a-compiler.md).
- **A curriculum that you can extend.** A new exercise is a program with a
  defect, its tests, its fix and a few hints. One script checks every
  exercise. See [Contributing an exercise](guides/contributing.md).

## What cmetal is not

The goal is not to teach every corner of C, but the C that appears in
production systems. cmetal is not a C course for beginners, not a C++ course,
and not an IDE or a build system. It assumes that you know the syntax of C.
The [roadmap](project/roadmap.md) describes the planned changes.

The CLI is written in Rust and runs on Linux and macOS. The exercises are
C11. On Windows, use WSL: the native toolchains do not have the sanitizers
that the exercises need.
