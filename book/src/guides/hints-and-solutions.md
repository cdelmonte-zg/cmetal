# Hints and solutions

cmetal gives help in two forms: hints that you ask for one at a time, and the
solution of an exercise after you solve it.

## Hints

Every exercise has a list of hints. The first hint is a question, the next one
names the cause, and the last one is close to the fix. In watch mode, press
`h` to see the first hint, and press `h` again for the next one. The earlier
hints stay on the screen.

The CLI shows hints without watch mode:

```bash
cmetal hint pointers1              # first hint
cmetal hint pointers1 --level 2    # first two hints
```

## Solutions

When an exercise passes, cmetal writes its official solution to
`my_solutions/`. You can then compare your fix with the reference. An exercise
often has more than one correct fix.

- **cmetal shows a solution only after you solve the exercise.** The file is
  not in `my_solutions/` before that.
- **The repository stores the solutions obfuscated**, as `.c.enc` files. A
  reader of the repository does not see an answer by accident. cmetal decodes
  a solution into `my_solutions/` when its exercise passes.

To see the solution of an exercise that you solved:

```bash
cmetal solution pointers2
```

## Starting over

To do one exercise again:

```bash
cmetal reset pointers1
```

This restores the pristine file of that exercise and marks the exercise as
not solved. It keeps the rest of your progress.

To start the whole course again:

```bash
cmetal reset
```

This restores `my_exercises/` from `exercises/`, removes the solutions that
cmetal showed you, and clears `.cmetal-state.txt`. It does not change
anything else in your workspace or checkout.
