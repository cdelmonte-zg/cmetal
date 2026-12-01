# Quickstart

This page takes you through the first exercise.

## Start

Create a workspace once, and run cmetal inside it:

```bash
cmetal init my-cmetal-course
cd my-cmetal-course
cmetal
```

A clone of the repository works in the same way: run `cmetal` inside the
clone.

On the first run cmetal copies the exercises from `exercises/` into
`my_exercises/`. You work in `my_exercises/`, and your edits do not change the
files in `exercises/`. cmetal then opens the first unsolved exercise in watch
mode.

## Fix your first exercise

cmetal shows the current exercise, its status and the path of its file:

```text
  Exercise: 00_intro/intro1
  File:     my_exercises/00_intro/intro1.c

  ✗ Compiled and ran, but the program signalled failure.

  Commands: [n]ext [p]rev [h]int [l]ist [r]e-run [q]uit
```

Open that `.c` file in your editor. Use the file under `my_exercises/`, not
the one under `exercises/`. Read the comment at the top: it describes the
functions, says which step fails, and gives the task. Fix the code and save
the file.

cmetal sees the change and verifies the exercise again. When the exercise
passes, cmetal writes the official solution to `my_solutions/`, and you can
compare it with yours.

## Hints

Press `h` to see a hint. Each press shows one more hint. The first hint is a
question, and the last one is close to the answer. See
[Hints and solutions](../guides/hints-and-solutions.md).

## Keys

| Key | Action                    |
|-----|---------------------------|
| `n` | Next exercise             |
| `p` | Previous exercise         |
| `h` | Show the next hint        |
| `l` | List all exercises        |
| `r` | Run the current one again |
| `q` | Quit                      |

cmetal saves your progress in `.cmetal-state.txt`. You can quit at any time,
and the next `cmetal` continues from the same exercise.

## Later sessions

```bash
cmetal                    # continue from the last exercise
cmetal list               # list every exercise and your progress
cmetal solution pointers2 # show the solution of an exercise that you solved
cmetal reset              # delete the progress and restore the exercises
```

[The CLI](../guides/cli.md) lists every command.

## Next

- [Watch mode](../guides/watch-mode.md) describes how cmetal verifies a file
  when you save it.
- [The curriculum](../reference/curriculum.md) lists the 62 exercises and the
  subject of each one.
