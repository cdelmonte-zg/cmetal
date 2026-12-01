# Choosing a compiler

cmetal compiles the exercises with the gcc or the clang of your system. It
does not bundle a compiler.

## Selecting a compiler

cmetal uses gcc by default. To use clang:

```bash
cmetal --compiler clang
```

The choice applies to every exercise of that session. The welcome screen and
the header of watch mode show the compiler in use. The subcommands accept the
same option:

```bash
cmetal run bitwise2 --compiler clang
cmetal verify --compiler clang
```

## Differences between the compilers

gcc and clang report different warnings, and they word the same error
differently. Some defects are reported by one of them only. An exercise that
depends on a warning of gcc compiles without errors with clang, so it would
pass there without a fix.

## Exercises for one compiler

For that reason an exercise can declare which compilers detect its defect,
with `compilers = [...]` in `info.toml`. When you run cmetal with a compiler
that is not in the list, cmetal skips the exercise and does not count it as
solved. [`cmetal list`](cli.md) shows it as "requires gcc" or "requires
clang".

[Anatomy of an exercise](../reference/anatomy.md) and
[How verification works](../reference/how-it-works.md) describe this setting
for authors of exercises.

## Which compiler to use

Both work. If you learn C for a codebase that uses one of them, use that one.
Both need C11 support, which every recent version has.
