<!-- The repository README deep-links to this page as
     getting-started/install.html. If this file moves, add an
     [output.html.redirect] entry in book/book.toml for the old path. -->

# Install

The `cmetal` binary contains the whole course. After you install it,
`cmetal init` creates a workspace with every exercise. You do not need git or
a clone of the repository. Contributors work from the repository: see
[Contributing](../guides/contributing.md).

## Prerequisites

- **gcc or clang** with C11 support. cmetal compiles the exercises with the
  toolchain of your system. It uses gcc by default. Start it with
  `--compiler clang` to use clang (see
  [Choosing a compiler](../guides/choosing-a-compiler.md)).
- **git and a Rust toolchain**, only if you contribute, install with Cargo or
  build from source.

## Option 1: Homebrew (macOS, Linux)

This option does not need Rust.

```bash
brew install cdelmonte-zg/tap/cmetal
```

## Option 2: Cargo (crates.io)

This option needs a Rust toolchain.

```bash
cargo install cmetal
```

## Option 3: prebuilt binary

This option does not need Rust. Download the archive for your platform from
the [latest release](https://github.com/cdelmonte-zg/cmetal/releases/latest),
and then run:

```bash
tar -xzf cmetal-<version>-<target>.tar.gz
sudo mv cmetal-<version>-<target>/cmetal /usr/local/bin/
```

> **macOS:** the binaries are not code-signed yet. If Gatekeeper blocks the
> first run, remove the quarantine flag:
> `xattr -d com.apple.quarantine $(which cmetal)`.

## Option 4: build from source

```bash
git clone https://github.com/cdelmonte-zg/cmetal.git
cd cmetal
cargo install --path .
```

## Get the exercises

The binary contains the curriculum. Create a workspace from it:

```bash
cmetal init my-cmetal-course   # or `cmetal init`
cd my-cmetal-course
cmetal
```

A clone of the repository works in the same way. Use a clone to contribute
exercises or to follow changes that are not released yet:

```bash
git clone https://github.com/cdelmonte-zg/cmetal.git
cd cmetal
cmetal
```

In both cases cmetal copies the exercises into `my_exercises/` on the first
run, and you work there. Continue with the [Quickstart](quickstart.md).

## Upgrade

New exercises come with a new binary. Upgrade the binary in the way in which
you installed it:

```bash
brew upgrade cmetal              # Homebrew
cargo install cmetal             # crates.io (installs the newest release)
cargo install --path . --force   # built from source
```

If you installed a prebuilt binary, download the new archive from the
[latest release](https://github.com/cdelmonte-zg/cmetal/releases/latest) and
replace `/usr/local/bin/cmetal`.

Then update your workspace to the curriculum of the new binary:

```bash
cd my-cmetal-course
cmetal update
```

`cmetal update` never overwrites a working copy that you edited. It replaces
the working copies that you did not touch. It keeps the ones that you edited
and lists them. For each of them, `cmetal diff <name>` shows the differences,
and `cmetal reset <name>` takes the new version and discards your edits.
[Exercises from earlier versions](../guides/your-own-tests.md#exercises-from-earlier-versions)
describes how cmetal checks the copies that it keeps.

In a git checkout, update with `git pull`.

## Uninstall

Remove the binary in the way in which you installed it:

```bash
brew uninstall cmetal            # Homebrew
sudo rm /usr/local/bin/cmetal    # prebuilt binary
cargo uninstall cmetal           # crates.io or built from source
```

Your progress, `my_exercises/` and the solutions that cmetal showed you are
inside your workspace or your clone. Delete that directory to remove them.
