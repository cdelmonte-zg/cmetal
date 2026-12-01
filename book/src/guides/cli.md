# The CLI

`cmetal` without arguments starts [watch mode](watch-mode.md). Each subcommand
on this page does one action and exits.

`run`, `hint`, `solution` and `diff` take the name of an exercise. Without a
name they use the current exercise.

## `cmetal init [dir]`

Creates a workspace from the curriculum inside the binary. It does not need a
git clone. Without an argument it creates `./cmetal-workspace`. The target
must be a new or an empty directory: `init` does not write into a directory
that has content.

```bash
cmetal init my-cmetal-course
cd my-cmetal-course
cmetal
```

## `cmetal run <name>`

Compiles, runs and verifies one exercise, prints the result and exits.

```bash
cmetal run pointers1
cmetal run bitwise2 --compiler clang
```

## `cmetal hint <name> [--level N]`

Prints the hints of an exercise. Without `--level` it prints the first hint.
`--level N` prints the first `N` hints. See
[Hints and solutions](hints-and-solutions.md).

```bash
cmetal hint pointers1
cmetal hint pointers1 --level 3
```

## `cmetal solution <name>`

Shows the official solution of an exercise. It works only for an exercise
that you solved.

```bash
cmetal solution pointers2
```

## `cmetal diff <name>`

Shows the differences between your working copy and the pristine exercise, as
a unified diff. Use it after `cmetal update` reports that an exercise changed
while you had edits.

```bash
cmetal diff pointers1
```

## `cmetal list`

Lists every exercise with its status: solved, pending or skipped. A skipped
exercise needs [another compiler](choosing-a-compiler.md), and the list shows
it as "requires gcc" or "requires clang".

```bash
cmetal list
```

## `cmetal verify`

Verifies all the exercises and reports the results. Use it to check your
toolchain, or after you change the compiler.

```bash
cmetal verify
cmetal verify --compiler clang
```

## `cmetal update`

Updates a workspace that `cmetal init` created to the curriculum inside the
binary. Upgrade the binary first: new exercises come with a new binary.

`update` never overwrites a working copy that you edited. It replaces the
copies that you did not touch. It keeps the copies that you edited, lists
them, and names `cmetal diff` and `cmetal reset` for each. It also lists the
exercises whose tests changed. If an update is interrupted, the next
`cmetal update` repairs the workspace.

[Exercises from earlier versions](your-own-tests.md#exercises-from-earlier-versions)
describes how cmetal checks the copies that it keeps. In a git checkout, use
`git pull`.

```bash
cmetal update
```

## `cmetal reset [name]`

With a name, `reset` restores the working copy of that exercise to the
pristine version and marks the exercise as pending. It keeps the rest of your
progress. Without a name, it clears all the progress and restores every
exercise in `my_exercises/`.

`reset` asks for confirmation before it discards a file that you edited.
`--force` skips the question. `reset` does not change anything outside the
workspace.

```bash
cmetal reset pointers1   # do one exercise again
cmetal reset             # start the course again
```

## `--compiler <gcc|clang>`

This option selects the compiler. Watch mode and the subcommands that compile
accept it. The default is gcc. See
[Choosing a compiler](choosing-a-compiler.md).

## Keys in watch mode

| Key | Action                          |
|-----|---------------------------------|
| `n` | Next exercise                   |
| `p` | Previous exercise               |
| `h` | Show the next hint              |
| `l` | List all exercises              |
| `r` | Run the current exercise again  |
| `q` | Quit                            |
