# Decisions

- [Rules, and how they are read](#rules-and-how-they-are-read)
- [Requirements, and how they are read](#requirements-and-how-they-are-read)
- [Code and files](#code-and-files)
- [Tests](#tests)
- [Documents](#documents)

The decisions recorded in the development log in [DEVLOG/](DEVLOG/DEVLOG1.md), by subject (Rule 23). Each ends with the
day it was made, and the time where the log has one, as a link to its entry in the log. Where a later decision replaced
an earlier one, the earlier one is named after it, with its own link.

## Rules, and how they are read

- **The main folder may hold 9 files** (Rule 14), where the template allows 8, so that `favicon.ico` and `image.png`
  stay where they are.
  [2026-11-20 05:26:36](DEVLOG/DEVLOG1.md#052636-the-project-set-up-from-the-template-and-brought-under-its-rules)
- **No `.txt` file is code** (Rule 26), and `check-rules.sh` lists none. Replaced: `CMakeLists.txt` is code, a file
  that is gone.
  [2026-11-20 05:26:36](DEVLOG/DEVLOG1.md#052636-the-project-set-up-from-the-template-and-brought-under-its-rules)
  [2026-12-28 00:23:24](DEVLOG/DEVLOG1.md#002324-one-program-for-the-window-and-the-command-line-built-with-gcc-alone)
- **One check to a test is read strictly** (Rules 5 and 25): a test is one function that returns one condition, which
  names both numbers where the thing checked has two, such as columns and rows.
  [2026-11-20 05:26:36](DEVLOG/DEVLOG1.md#052636-the-project-set-up-from-the-template-and-brought-under-its-rules)
- **How the program is built has no test** (Rules 5 and 25): no requirement speaks of it. The build program is
  checked by its own run, which ends with code 0 only when the tests passed. That the program opens the window is
  checked by Test 35, read from Requirement 0. Replaced: how the program starts has no test.
  [2026-12-28 00:23:24](DEVLOG/DEVLOG1.md#002324-one-program-for-the-window-and-the-command-line-built-with-gcc-alone)
  [2026-12-28 02:36:06](DEVLOG/DEVLOG1.md#023606-every-function-scored-under-10-by-crapper-and-the-window-under-test)
- **A test of the window is not a second test of `src/core` or of `atlas-maker`** (Rule 5): it checks what the
  window itself shows or does for a requirement, as Test 50 does for the grid that Test 27 reads from `atlas-maker`.
  [2026-12-28 02:36:06](DEVLOG/DEVLOG1.md#023606-every-function-scored-under-10-by-crapper-and-the-window-under-test)
- **What no requirement speaks of is kept small and has no test** (Rules 5 and 25): the dialogs in `dialogs.c`, and
  what the window does when it cannot be made.
  [2026-12-28 02:36:06](DEVLOG/DEVLOG1.md#023606-every-function-scored-under-10-by-crapper-and-the-window-under-test)

## Requirements, and how they are read

- **The first requirements were drafted from the app as it was**, and its README, for the chief developer to read and
  correct.
  [2026-11-20 05:26:36](DEVLOG/DEVLOG1.md#052636-the-project-set-up-from-the-template-and-brought-under-its-rules)
- **A requirement has the verb "will", concerns one thing, can be answered with yes or no, and is functional.**
  [2026-11-20 06:16:32](DEVLOG/DEVLOG1.md#061632-requirements-of-one-thing-each-and-tests-of-rules-10-and-11)
- **The tie-break on fewer empty cells stays a requirement** (Requirement 18), though no case was found where it
  changes the grid, so it has no test.
  [2026-11-20 06:16:32](DEVLOG/DEVLOG1.md#061632-requirements-of-one-thing-each-and-tests-of-rules-10-and-11)
- **The requirements that do not speak of the window hold for `atlas-maker` too.** The images in the input folder are
  its input list, and `atlas.webp` in the output folder is its output file. Requirement 51 is the one that names
  the command line. Replaced: `REQUIREMENTS.md` has none of its own for the command line.
  [2026-12-27 22:34:29](DEVLOG/DEVLOG1.md#223429-an-atlas-made-from-the-command-line-by-convert)
  [2026-12-28 02:36:06](DEVLOG/DEVLOG1.md#023606-every-function-scored-under-10-by-crapper-and-the-window-under-test)
- **The window stays as it is where Requirements 48 to 50 say otherwise.** The width field is shown greyed until
  the box is ticked, and is not hidden. "Browse..." chooses an output file, as Requirements 29 and 30 say, and not
  a folder. The labels "Resize each image to width:" and "Output file:" keep their colons.
  [2026-12-28 02:36:06](DEVLOG/DEVLOG1.md#023606-every-function-scored-under-10-by-crapper-and-the-window-under-test)
  [2026-12-28 03:01:31](DEVLOG/DEVLOG1.md#030131-only-what-changed-is-compiled-and-ten-questions-answered)
- **How the program starts gets no requirement of its own.** Test 35, which sees the window open, stays read from
  Requirement 0.
  [2026-12-28 03:01:31](DEVLOG/DEVLOG1.md#030131-only-what-changed-is-compiled-and-ten-questions-answered)

## Code and files

- **`ub-mode` is the template's copy.** The copy with a section on committing and pushing was replaced (Rule 0).
  [2026-11-20 05:26:36](DEVLOG/DEVLOG1.md#052636-the-project-set-up-from-the-template-and-brought-under-its-rules)
- **The skills `cc`, `hfdp`, `karpathy-guidelines`, `limits` and `p10` stay**, and are not listed in `AGENTS.md`.
  [2026-11-20 05:26:36](DEVLOG/DEVLOG1.md#052636-the-project-set-up-from-the-template-and-brought-under-its-rules)
- **The security contact is left open** until before the first release; its placeholder stays in `SECURITY.md`.
  [2026-11-20 05:26:36](DEVLOG/DEVLOG1.md#052636-the-project-set-up-from-the-template-and-brought-under-its-rules)
- **Atlas Maker is one program, `atlas-maker.exe`.** Given nothing it opens the window; given anything it works
  from the command line, which wants two folders. `wmain` in `src/main.c` chooses. The command line is the one
  file `src/cli/cli.c`, on the same `src/core` as the window. Replaced: a program of its own for the command line,
  beside `atlas_maker.exe`; and before that its name `convert`, which Windows has a tool of.
  [2026-12-27 22:34:29](DEVLOG/DEVLOG1.md#223429-an-atlas-made-from-the-command-line-by-convert)
  [2026-12-27 23:18:01](DEVLOG/DEVLOG1.md#231801-the-command-line-program-named-atlas-maker)
  [2026-12-28 00:23:24](DEVLOG/DEVLOG1.md#002324-one-program-for-the-window-and-the-command-line-built-with-gcc-alone)
- **The program is made for a console and shows no console window.** `app.manifest` asks Windows 11 from version
  24H2 on for none. On older Windows the program lets its console go, where the console window is seen for a
  moment. A terminal that starts the program without folders waits until the window is closed.
  [2026-12-28 00:23:24](DEVLOG/DEVLOG1.md#002324-one-program-for-the-window-and-the-command-line-built-with-gcc-alone)
- **The name `atlas-maker` is written once in the code, as `CLI_NAME` in `src/cli/cli.h`**, for the usage text and
  for the build program, which names the file by it. Files, functions and tests are named after the command
  line, `cli`. Replaced: `CLI_NAME` in `CMakeLists.txt`, and the target `atlas_cli`.
  [2026-12-27 23:18:01](DEVLOG/DEVLOG1.md#231801-the-command-line-program-named-atlas-maker)
  [2026-12-28 00:23:24](DEVLOG/DEVLOG1.md#002324-one-program-for-the-window-and-the-command-line-built-with-gcc-alone)
- **The project is built with MinGW-w64 GCC alone, by its own build program**, `tools/build.c`:
  `gcc -o build.exe tools/build.c`, then `.\build.exe`, which downloads and compiles libwebp once, compiles the
  code and runs the tests. CMake, Ninja and CTest are not used.
  [2026-12-28 00:23:24](DEVLOG/DEVLOG1.md#002324-one-program-for-the-window-and-the-command-line-built-with-gcc-alone)
- **The build program compiles only what changed.** Each code file has an object in `build`, made again when the
  file or a header it includes was saved after it. Objects made with other options have a folder of their own.
  The resource and the two programs are made on every run. It is the file `tools/build.c` and not a folder
  `tools/build/`, since crapper and dryer skip every folder named `build`. Replaced: all of the project compiled
  on every run, so that the build program was three lists of commands and nothing more.
  [2026-12-28 00:23:24](DEVLOG/DEVLOG1.md#002324-one-program-for-the-window-and-the-command-line-built-with-gcc-alone)
  [2026-12-28 03:01:31](DEVLOG/DEVLOG1.md#030131-only-what-changed-is-compiled-and-ten-questions-answered)
- **The build program leaves `atlas-maker.exe` in `build`** and puts it in no folder of the `PATH`. The fifth step
  of the README's "Compilation" leaves that to the user.
  [2026-12-28 03:01:31](DEVLOG/DEVLOG1.md#030131-only-what-changed-is-compiled-and-ten-questions-answered)
- **libwebp is compiled by one plain `gcc` command**, so without its code for SSE4.1 and AVX2, which needs options
  for single files. An atlas made with that code and without it was the same file, made as fast.
  [2026-12-28 00:23:24](DEVLOG/DEVLOG1.md#002324-one-program-for-the-window-and-the-command-line-built-with-gcc-alone)
- **`atlas-maker` saves the atlas as `atlas.webp` in the output folder**, which it creates with any folder missing
  above it. `ATLAS_FILE_NAME` in `atlas.h` holds the name, for the save dialog of the window too. The name stays,
  also where it replaces an atlas made before: in the window the user chooses the name.
  [2026-12-27 22:34:29](DEVLOG/DEVLOG1.md#223429-an-atlas-made-from-the-command-line-by-convert)
  [2026-12-28 03:01:31](DEVLOG/DEVLOG1.md#030131-only-what-changed-is-compiled-and-ten-questions-answered)
- **`atlas-maker` does not resize, for now**: its usage has no width, so its tile size is the resolution of the
  images.
  [2026-12-27 22:34:29](DEVLOG/DEVLOG1.md#223429-an-atlas-made-from-the-command-line-by-convert)
  [2026-12-28 03:01:31](DEVLOG/DEVLOG1.md#030131-only-what-changed-is-compiled-and-ten-questions-answered)
- **What the window and `atlas-maker` both need is in `src/core`**: `atlas_file_path`, which was `join_path` in
  `actions.c`.
  [2026-12-27 22:34:29](DEVLOG/DEVLOG1.md#223429-an-atlas-made-from-the-command-line-by-convert)
- **`atlas-maker` ends with code 0 when the atlas was saved and with 1 otherwise, prints in `_O_U8TEXT`, and frees
  no memory**, since it runs once and ends.
  [2026-12-27 22:34:29](DEVLOG/DEVLOG1.md#223429-an-atlas-made-from-the-command-line-by-convert)
- **The dialogs are in `src/gui/dialogs.c` and nowhere else**, so that the window can be tested: the tests are
  built without that file, and answer the dialogs themselves.
  [2026-12-28 02:36:06](DEVLOG/DEVLOG1.md#023606-every-function-scored-under-10-by-crapper-and-the-window-under-test)
- **`window_open` makes the window and `window_close` takes down all that it made**, for `window_run` and for the
  tests alike. What each control does is the table `commands` in `window.c`; a button acts on `BN_CLICKED`.
  [2026-12-28 02:36:06](DEVLOG/DEVLOG1.md#023606-every-function-scored-under-10-by-crapper-and-the-window-under-test)
- **The window holds a width to 1 to 16383 only when the user entered it** (Requirements 22 and 28). Images that
  are themselves wider make it say that the atlas would be too large.
  [2026-12-28 02:36:06](DEVLOG/DEVLOG1.md#023606-every-function-scored-under-10-by-crapper-and-the-window-under-test)
- **Every function scores under 10 by crapper, those of the tests too, and dryer finds nothing at 0.8 or more.**
  Functions were split, and the window was put under test.
  [2026-12-28 02:36:06](DEVLOG/DEVLOG1.md#023606-every-function-scored-under-10-by-crapper-and-the-window-under-test)

## Tests

- **The tests are one program that numbers them as they run.** `run_tests` runs the tables of `test_layout.c`,
  `test_atlas.c`, `test_cli.c`, `test_gui.c` and `test_rules.c` in that order, so a test's number in `TESTS.md` is
  its place in the tables.
  [2026-11-20 05:26:36](DEVLOG/DEVLOG1.md#052636-the-project-set-up-from-the-template-and-brought-under-its-rules)
  [2026-12-27 22:34:29](DEVLOG/DEVLOG1.md#223429-an-atlas-made-from-the-command-line-by-convert)
  [2026-12-28 02:36:06](DEVLOG/DEVLOG1.md#023606-every-function-scored-under-10-by-crapper-and-the-window-under-test)
- **Rules 10 and 11 are kept by tests written in C**, Tests 59 and 60 in `tests/test_rules.c`, which read the code.
  [2026-11-20 06:16:32](DEVLOG/DEVLOG1.md#061632-requirements-of-one-thing-each-and-tests-of-rules-10-and-11)
- **GitHub runs the checks and the tests on Windows**, `windows-latest`, since the tests need Windows Imaging
  Component.
  [2026-11-20 05:26:36](DEVLOG/DEVLOG1.md#052636-the-project-set-up-from-the-template-and-brought-under-its-rules)
- **`atlas-maker` is tested by starting `atlas-maker.exe`**, as its user does, and reading what it prints and
  writes. The build program gives `run_tests` its place, so the tests do not hold its name. Replaced: CTest gives
  `run_tests` its place.
  [2026-12-27 22:34:29](DEVLOG/DEVLOG1.md#223429-an-atlas-made-from-the-command-line-by-convert)
  [2026-12-28 00:23:24](DEVLOG/DEVLOG1.md#002324-one-program-for-the-window-and-the-command-line-built-with-gcc-alone)
- **A change by mutator that no test notices is left alone where a test for it would have no requirement behind
  it** (Rules 5 and 25), as with the codes `atlas-maker` ends with.
  [2026-12-27 22:34:29](DEVLOG/DEVLOG1.md#223429-an-atlas-made-from-the-command-line-by-convert)
- **The window is tested through itself.** The tests open it hidden, press its buttons by their labels and read
  what its controls show, with a new window for every test. Test 35 starts `atlas-maker.exe` and waits for its
  window.
  [2026-12-28 02:36:06](DEVLOG/DEVLOG1.md#023606-every-function-scored-under-10-by-crapper-and-the-window-under-test)
- **The tests of the window run after those of `atlas-maker`**, as Tests 36 to 58, so that only the two tests of
  the rules were renumbered.
  [2026-12-28 02:36:06](DEVLOG/DEVLOG1.md#023606-every-function-scored-under-10-by-crapper-and-the-window-under-test)
- **A new test is seen failing in a copy of the project**, where the code is broken on purpose once for each test,
  so that no breakage is made in the project itself.
  [2026-12-28 02:36:06](DEVLOG/DEVLOG1.md#023606-every-function-scored-under-10-by-crapper-and-the-window-under-test)

## Documents

- **The README says how to compile the project, in four steps under "Compilation".** How the build program works
  and the layout of the code are explained in `MAINTAINER.md`. Replaced: building explained in `MAINTAINER.md`
  and not in the README.
  [2026-11-20 05:26:36](DEVLOG/DEVLOG1.md#052636-the-project-set-up-from-the-template-and-brought-under-its-rules)
  [2026-12-28 00:23:24](DEVLOG/DEVLOG1.md#002324-one-program-for-the-window-and-the-command-line-built-with-gcc-alone)
- **The Acknowledgements of the README name both models** that the development was accelerated with.
  [2026-11-20 05:26:36](DEVLOG/DEVLOG1.md#052636-the-project-set-up-from-the-template-and-brought-under-its-rules)
- **The words are "input folder" and "output folder".** `input_directory` and `output_directory` stand only in the
  usage line of `atlas-maker`, as it was given.
  [2026-12-27 22:34:29](DEVLOG/DEVLOG1.md#223429-an-atlas-made-from-the-command-line-by-convert)
- **How crapper and mutator are run on this project is in `MAINTAINER.md`**: the build program with
  `--coverage -O0`, then once more without, so that `build` holds the ordinary program again. Replaced: a coverage
  build apart from `build`, with the libwebp already downloaded.
  [2026-12-27 22:34:29](DEVLOG/DEVLOG1.md#223429-an-atlas-made-from-the-command-line-by-convert)
  [2026-12-28 00:23:24](DEVLOG/DEVLOG1.md#002324-one-program-for-the-window-and-the-command-line-built-with-gcc-alone)
