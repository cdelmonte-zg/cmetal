# Watch mode

`cmetal` without arguments starts watch mode. cmetal opens the first unsolved
exercise and verifies it again each time you save its file.

## What it does

1. cmetal shows the current exercise: its name, the path of its `.c` file
   under `my_exercises/`, and its status.
2. cmetal watches `my_exercises/` for changes.
3. Each time you save the exercise file, cmetal compiles it, runs it and
   verifies it. You do not press a key. The screen shows the new result: a
   compiler error, a failed assertion, a sanitizer report or a pass.
4. When the exercise passes, cmetal writes its solution to `my_solutions/`.
   Press `n` to go to the next exercise.

You stay in your editor: saving the file starts the verification.

## The results

A result is one of these:

- **Compiler error.** cmetal prints the output of the compiler unchanged.
- **Failure at run time.** The program compiled and ran, but it ended with a
  status other than 0, a test assertion failed, or the program crashed. For a
  crash cmetal names the signal.
- **Sanitizer report.** In an exercise with sanitizers, AddressSanitizer or
  UBSan found an error at run time, for example a use after free, an overflow
  or a leak.
- **Pass.** Every step passed, and cmetal shows the solution.

[How verification works](../reference/how-it-works.md) lists the steps and the
compiler flags.

## Keys

| Key | Action                                             |
|-----|----------------------------------------------------|
| `n` | Move to the next exercise                          |
| `p` | Move to the previous exercise                      |
| `h` | Show the next hint, below the earlier ones         |
| `l` | List every exercise with its status                |
| `r` | Run the current exercise again                     |
| `q` | Quit (cmetal saves the progress)                   |

Use `r` when you want a new run without a change to the file.

## Progress

cmetal writes your position and the exercises that you solved to
`.cmetal-state.txt` in your workspace. The next `cmetal` continues from the
same exercise. [`cmetal reset`](cli.md) deletes the progress.

## Without watch mode

The [subcommands](cli.md) run one exercise, list the progress or show a
solution without watch mode.
