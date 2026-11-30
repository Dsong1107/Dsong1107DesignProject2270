# Lifting Log — CSCI 2270 Design Project

A command-line strength-training log. Sets are read from a CSV file into a binary
search tree keyed on exercise name; each tree node holds every set logged for that
exercise. The program can list the whole log alphabetically, look up one exercise,
and compute its best set, estimated one-rep max, and total training volume.

## Repository layout

```
app/      main.cpp          interactive menu application
code/     LiftTree.{hpp,cpp} the data structure
data/     lifting_log.csv    39 logged sets across 9 exercises
docs/     specifications, reflection, chat history
tests/    GoogleTest suites + fixtures + screenshots
build/    out-of-source build directory (contents ignored by git)
```

## Requirements

- CMake 3.14 or newer
- A C++11 compiler
- Git and a network connection on the first build — CMake downloads GoogleTest
  automatically via `FetchContent`

## Build

```bash
cd build
cmake ..
make
```

That produces two executables in `build/`:

| executable | what it does |
|---|---|
| `run_tests` | the full GoogleTest suite |
| `run_app` | the interactive application |

## Run the tests

```bash
cd build
./run_tests
```

The CSV-loading tests read `../tests/fixtures/*.csv` and `../data/lifting_log.csv`
with paths relative to `build/`, so run the binary from inside `build/`.

## Run the application

```bash
cd build
./run_app
```

Also run this from `build/`, since the program loads `../data/lifting_log.csv` on
startup. It prints how many sets it loaded, then shows a menu:

```
==== Lifting Log ====
1. Show full log
2. Look up an exercise
3. Best set
4. Estimated one-rep max
5. Total volume
6. Add a set
7. Delete a set
8. Quit
```

Exercise names are matched exactly and are case sensitive — enter `Bench Press`,
not `bench press`.

## Data format

`data/lifting_log.csv` has a header row and four comma-separated fields per row.
One row is one logged set.

```
exercise,date,weight,reps
Bench Press,2026-09-07,185,5
```

A row is skipped if it has fewer than four fields, or if `weight` or `reps` does
not parse completely as a number. That is also how the header row is skipped, with
no special case for it.

## Troubleshooting on macOS

If the build fails with `fatal error: 'iosfwd' file not found` (or any other
standard header), the Command Line Tools have a stale, nearly empty
`/Library/Developer/CommandLineTools/usr/include/c++/v1` that shadows the real
libc++ headers in the SDK. Either point the compiler at the SDK copy for one
build:

```bash
CPLUS_INCLUDE_PATH=/Library/Developer/CommandLineTools/SDKs/MacOSX.sdk/usr/include/c++/v1 make
```

or move the stale directory aside once, which fixes it system wide:

```bash
sudo mv /Library/Developer/CommandLineTools/usr/include/c++ \
        /Library/Developer/CommandLineTools/usr/include/c++.stale
```

Linux and GitHub Codespaces are unaffected.
