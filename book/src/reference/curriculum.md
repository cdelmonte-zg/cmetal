# The curriculum

cmetal has 62 exercises across 20 topics. The topics go from the basic model
of pointers and memory to the techniques of interpreters and binary formats.
Each exercise is a program with a defect of a kind that occurs in production
C code.

| #  | Topic                 | Exercises | Subjects                                             |
|----|-----------------------|-----------|------------------------------------------------------|
| 00 | Intro                 | 1         | The workflow of cmetal                               |
| 01 | Pointers              | 2         | Array decay, pointer arithmetic, the size of a pointer |
| 02 | Memory                | 3         | `malloc` and `free`, `realloc`, leaks, double free   |
| 03 | Undefined Behavior    | 4         | Signed overflow, order of evaluation, integer promotion, lifetime of local variables |
| 04 | Preprocessor          | 1         | Stringification, token pasting, macro arguments      |
| 05 | UB Lab                | 6         | Undefined behavior that the sanitizers report        |
| 06 | Strings               | 3         | Concatenation, tokenizing, parsing                   |
| 07 | Structs               | 3         | Layout and padding, opaque types, linked lists       |
| 08 | Function Pointers     | 3         | Callbacks, generic sort, dispatch tables             |
| 09 | Const Correctness     | 3         | `const` parameters, pointers to `const`, read-only APIs |
| 10 | Error Handling        | 3         | Return codes, validation of input, error messages    |
| 11 | Bitwise               | 3         | Bit counting, packing and unpacking, bit operations  |
| 12 | Encodings             | 3         | Byte order, varints, bit packing                     |
| 13 | Tagged Unions         | 4         | Tags, complete `switch` statements, ownership, a common header |
| 14 | Hash Tables           | 5         | FNV-1a, linear probing, deletion, growth, interning  |
| 15 | Arenas                | 3         | Bump allocation, alignment, growth in blocks, lifetime of the data |
| 16 | Garbage Collection    | 3         | Mark and sweep: reachability, cycles, the sweep, resources of an object |
| 17 | NaN Boxing            | 3         | The bits of an IEEE-754 double, type punning, masks, payloads |
| 18 | Bytecode Dispatch     | 3         | Decoding of a byte stream, a bounded stack, jump tables |
| 19 | Capstone              | 3         | A binary format: writing, validating and loading     |

## The order of the topics

**Pointers** and **Memory** come first, because every other topic depends on
them: what a pointer is, when an array becomes a pointer, which part of the
code owns a heap allocation, and when the allocation ends.

**Undefined Behavior** and the **UB Lab** have defects such as signed
overflow, use after free and dangling pointers. AddressSanitizer and UBSan
report them, and the exercises teach how to read those reports.

The next topics cover code that other people call: **Strings**, **Structs**
(layout, padding and opaque types), **Function Pointers** (callbacks and
dispatch), **Const Correctness**, **Error Handling** and **Bitwise**.

Topics 12 to 19 are the implementation track. They apply the earlier topics to
the C of interpreters, compilers and binary formats: **Encodings**, **Tagged
Unions**, **Hash Tables**, **Arenas**, a mark-and-sweep **Garbage
Collector**, **NaN Boxing**, **Bytecode Dispatch**, and a **Capstone** that
writes, validates and loads a binary format.

The track follows the editorial rule of the
[roadmap](../project/roadmap.md): every exercise must be useful to someone
who will never build an interpreter. An arena is a way to manage lifetimes,
and a varint decoder is a parser of input that can be damaged. No exercise
needs code from another exercise.

## The UB Lab

The six exercises of the UB Lab (topic 05) share one title and a number. Each
has a defect that is undefined behavior, for example a use after free across
functions or a shift by too many bits. A technical title would name the
defect, so these exercises have none. The learner finds the defect from the
code and from the report of the sanitizer.

## The current list

`cmetal list` shows every exercise with its status: solved, pending, or
skipped because it
[needs another compiler](../guides/choosing-a-compiler.md).

The [roadmap](../project/roadmap.md) lists the topics that are planned:
concurrency, alignment and the machine model, long-lived APIs, and a C23
track.
