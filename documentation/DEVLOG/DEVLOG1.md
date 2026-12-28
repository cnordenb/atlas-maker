# Development log, part 1

Part 1 of the development log. The decisions made in the log are listed in [DECISIONS.md](../DECISIONS.md).

- [2026-11-20](#2026-11-20)
- [2026-12-27](#2026-12-27)
- [2026-12-28](#2026-12-28)

## 2026-11-20

### 05:26:36: the project set up from the template and brought under its rules

#### What changed

- **Why.** Atlas Maker, a Windows app that packs PNG images of one resolution into a single atlas saved as lossy WebP
  at quality 90, existed before the repository template did. It had code, tests and a README, but none of the
  template's documents, rules, procedures or checks.
- **Files from the template.** Taken unchanged from github.com/cnordenb/repo_template at its commit `ab7abca`:
  `.gitattributes`, `CLAUDE.md`, `.claude/settings.json`, the skills `devlog`, `maintainer-guide`, `project-setup`,
  `rules-check`, `terminology` and `tests-doc`, `LICENSE-ub-mode.txt`, and in `.github/` `ACCESSIBILITY.md`,
  `CODE_OF_CONDUCT.md`, `CONTRIBUTING.md`, `FUNDING.yml`, `PULL_REQUEST_TEMPLATE.md`, `SECURITY.md` and
  `ISSUE_TEMPLATE/bug_report.md`. Taken and then filled in or changed, as the points below say: `AGENTS.md`,
  `ISSUE_TEMPLATE/config.yml`, `ISSUE_TEMPLATE/feature_request.md`, `scripts/check-rules.sh`, `workflows/checks.yml`
  and everything in `documentation/`. `LICENSE` was already the template's, with the year and the name filled in.
- **Placeholders.** Filled in: the project's name and description, the owner `cnordenb`, the repository
  `atlas-maker`, the chief developer in Rule 2 as `LICENSE` names its holder, the stack and the test command in
  `AGENTS.md`, and the maintenance task, its steps and the code overview in `MAINTAINER.md`. The README kept its
  badges, which already named the language.
- **ub-mode.** `.claude/skills/ub-mode/SKILL.md` is now the template's copy. The copy it replaced ended with a
  section "Commit and Push", which Rule 0 forbids to agents.
- **Other skills.** `cc`, `hfdp`, `karpathy-guidelines`, `limits` and `p10` stay in `.claude/skills/` as they were,
  and are not listed in the table of procedures in `AGENTS.md`.
- **`.gitignore`.** The template's lines and the project's own: `learning-materials/`, `build/` and `images/*.png`.
- **README.** It has the template's chapters: Description, Usage, Contributing, Maintaining and Acknowledgements. Its
  chapters "Building" and "Layout" moved into `MAINTAINER.md`. The Acknowledgements name both models used.
- **Requirements.** `REQUIREMENTS.md` has 20 requirements, drafted from what the app does and what the README said
  it does, by leave of the chief developer, who has yet to read them (question 1).
- **Comments.** Rule 10: all 55 comments were taken out of `src/`, `res/` and `CMakeLists.txt`, and what they
  explained is now in `MAINTAINER.md`, under "How an atlas is made", "The window" and "Building and running". No
  other line of `src/` changed.
- **Tests as one program.** `tests/run_tests.c` is new. It runs the table of tests at the end of
  `tests/test_layout.c`, then the one at the end of `tests/test_atlas.c`, numbers the tests as they run, and prints
  "Test 15 failed" for a test that fails. `tests/check.h` declares the tables; its `CHECK` macro is gone. In
  `CMakeLists.txt` the programs `test_layout` and `test_atlas` gave way to `run_tests`, which CTest runs as `tests`.
- **Tests.** 24, each making one check (Rules 5 and 25), where there were 9 test functions making 94 checks. Tests 1
  to 10 are in `tests/test_layout.c` and Tests 11 to 24 in `tests/test_atlas.c`. Left out, as covering no requirement
  or as covered by another test: invalid arguments to `layout_compute` and `layout_scaled_height`; the grids for 1,
  5, 9 and 56 square images and for four of 100 x 50 px; a second unchanged height; the words "same size" in the
  message; and in the atlases of three images and of 60 px tiles, the size and the pixels that the atlas of four
  already shows. Test 24 now deletes its file before it runs, so that a file left by an earlier failure cannot fail
  it.
- **Rule 14.** The main folder holds 9 files: `.gitattributes`, `.gitignore`, `AGENTS.md`, `CLAUDE.md`,
  `CMakeLists.txt`, `LICENSE`, `README.md`, `favicon.ico` and `image.png`.
- **Rules.** Rule 14: the main folder may hold 9 files, where the template allows 8. `check-rules.sh` and
  `MAINTAINER.md` say the same.
- **`check-rules.sh`.** `code_pattern` also matches `.c`, `.h`, `.rc`, `.manifest` and `CMakeLists.txt`.
- **The workflow.** `checks.yml` runs on `windows-latest` with Bash as its shell, since the tests need Windows. It
  has a step that shows the versions of gcc, CMake and Ninja, and its `TEST_COMMAND` is the test command, with `CC`
  set to `gcc`.
- **Checked.** The build gave no warning, and all 24 tests passed. The code was then broken on purpose in 17 ways,
  one at a time, in `layout.c`, `atlas.c` and `image.c`; each breakage failed at least one test, each of the 24 tests
  failed for at least one breakage, and each breakage was undone, after which all 24 passed again.
  `bash .github/scripts/check-rules.sh` passed, with the placeholder of the security contact under `todo`. dryer
  found no code written twice in `src` and `tests`. No function is over 60 lines, by reading.
- **Documents.** `TESTS.md`: Tests 1 to 24. `MAINTAINER.md`: written whole. `TERMINOLOGY.md`: image, resolution,
  input list, atlas order, tile size, cell, grid, atlas, output file and fixture. `DECISIONS.md`.

#### How the rules were read

- **Rule 26 and `CMakeLists.txt`.** Rule 26 says `*.txt` is not code, which would let `CMakeLists.txt` keep its
  comments and its long lines. It was read as code all the same, because it is the build's program and only its
  ending is that of a text file (question 5).
- **One check to a test.** A test is one function that returns one condition. Where the thing checked has two
  numbers, such as the columns and rows of a grid or the width and height of an atlas, the condition names both.
- **Rule 4, "every push".** The tests need Windows Imaging Component, so they run on GitHub's Windows machine.

#### Obstacles met, and how they were solved

- **mutator.** It stopped with `PermissionError: [WinError 5] Access is denied` while deleting its own folder under
  `target/mutation-workers/`, at a read-only file of the libwebp that each of its workers had downloaded. The folder
  was deleted by hand, and the code was broken on purpose by a script instead, as **Checked.** says.
- **A file left by a failing test.** The breakage that lets differing images through made Test 24's file, which then
  failed Test 24 on every later run. Test 24 was changed to delete it first.

#### Not done

- The workflow has not run on GitHub: nothing was pushed. Whether `windows-latest` has gcc, CMake and Ninja ready is
  what its step "Show the toolchain" will show.
- The app was built but not tried by hand after the comments were taken out.
- crapper was not run: gcovr is not installed. mutator did not finish, as said above.
- No item of `.github/ACCESSIBILITY.md` is checked or marked.
- No test checks Rule 10 or Rule 11 (question 6).
- Requirements without a test: 1, 2, 3, 6, 16, 17, 18 and 20, and of Requirement 15 that the WebP is lossy, at
  quality 90, and replaces a file already there (question 7).
- Placeholders left: the security contact in `.github/SECURITY.md`. The `project-setup` skill stays until it is
  filled in.
- `.github/FUNDING.yml` has comments (question 2).
- The "Question" link of the issue form needs Discussions turned on, on GitHub.

#### Questions

1. **The requirements.** `REQUIREMENTS.md` was drafted from the app and its README. Does each of the 20 say what is
   wanted? Proposal: read them once and change what is wrong; the tests cite them by number.
2. **Comments in `FUNDING.yml`.** By Rule 26 a `.yml` file is code, and the template's `FUNDING.yml` is all comments
   after its keys (Rule 10). Proposal: take the unused keys and their comments out when a funding platform is chosen,
   and until then exempt the file in Rule 26.
3. **The chief developer's name.** Rule 2 names the chief developer as `LICENSE` names its holder, where the template
   would take the name Git is set up with, which is the same as the owner's. Proposal: keep the name of `LICENSE`.
4. **The most common maintenance task.** `MAINTAINER.md` begins with "Updating libwebp", the one outside part that
   changes without the project. Is another task more common? Proposal: keep it.
5. **`CMakeLists.txt` as code.** Should Rule 26 say that `CMakeLists.txt` is code, though it ends in `.txt`?
   Proposal: yes, as the checks already treat it.
6. **Tests of Rules 10 and 11.** The `tests-doc` skill says rules that the script cannot check, no comments and no
   function over 60 lines, belong in a maintainability test written in C. Proposal: write the two tests, reading
   `src/`, `res/` and `tests/`.
7. **Tests of the window.** The requirements about the input list and what the window shows have no test, as the
   tests do not open the window. Proposal: leave them to checks by hand until a change to `src/gui` goes wrong.
8. **Requirement 11, fewer empty cells.** No case was found where it changes the grid: among tile sizes up to
   30 x 30 and up to 300 images, whenever two grids were equally close to square, the one with fewer cells also had
   the most columns. So no test can tell whether it holds. Proposal: keep the requirement and the code as they are.
9. **The security contact.** Where should a security hole be reported? It is asked before the first release.

### 06:16:32: requirements of one thing each, and tests of Rules 10 and 11

#### What changed

- **Answers.** Of the questions of 05:26:36, in [the project set up from the template and
  brought under its rules](#052636-the-project-set-up-from-the-template-and-brought-under-its-rules):
  the requirements were read and given a form, next point (1); Rules 10 and 11 get tests (6); Requirement 11 on
  fewer empty cells, now Requirement 18, stays as it is, with no test (8). Questions 2, 3, 4, 5, 7 and 9 are open.
- **Requirements.** `REQUIREMENTS.md` has 42 requirements where it had 20. Each has the verb "will", concerns one
  thing, can be answered with yes or no, and says what the app does: the one that was not about that, a single
  executable that needs only what comes with Windows, is gone. Line 0, where the requirements apply, is kept.
- **Tests.** 26, up from 24. Test 25 checks that no code file under `src`, `res` or `tests` has a comment and that
  no line of `CMakeLists.txt` starts with `#` (Rule 10). Test 26 checks that no function is over 60 lines of code
  (Rule 11). Both are in the new `tests/test_rules.c` and run last, as maintainability tests. Tests 1 to 24 are
  unchanged but for the numbers of the requirements they cite.
- **The test program.** `run_tests` is given the project's folder, not `tests/data`, since Tests 25 and 26 read the
  code; `atlas_tests_start` finds the fixtures under it. `CMakeLists.txt` and `tests/check.h` follow.
- **Checked.** The build gave no warning, and all 26 tests passed. With a file holding a comment put into
  `src/core`, Test 25 failed and named the file and the line; with a line starting with `#` added to
  `CMakeLists.txt`, it failed and named that line; with two slashes and a comment's signs only inside quotes, it
  passed. With a function of 61 lines put into `src/gui`, Test 26 failed and named the file; with one of 60 lines,
  it passed. Each was undone, and all 26 passed again. `bash .github/scripts/check-rules.sh` passed.
- **Documents.** `TESTS.md`: the requirements cited by Tests 1 to 24, and Tests 25 and 26. `MAINTAINER.md`: the
  chapter on tests. `DECISIONS.md`.

#### Not done

- Requirements without a test: 1 to 6, 10, 11, 18, 22, 28, 29, 31 to 41.
- Test 26 knows a function only by braces standing alone at the start of a line, and Test 25 does not see the
  later lines of a comment of several lines, only its first.
- What was not done at 05:26:36 is still not done, but for the tests of Rules 10 and 11.

#### Questions

1. **The form of a requirement.** The four marks of a requirement are written in no file of the project. Should
   they be a rule in `RULES.md`, so that they are kept when requirements are added? Proposal: yes, as a new rule.

## 2026-12-27

### 22:34:29: an atlas made from the command line by convert

#### What changed

- **Why.** An atlas could be made only in the window. A command line version was asked for, used as
  `convert [input_directory] [output_directory]`, with its code in `src/cli`.
- **`convert`.** The new program `convert.exe` is built from one file, `src/cli/convert.c`. It takes every image in
  the input folder, which is every file there whose name ends in `.png`, in capitals or not, and saves the atlas as
  `atlas.webp` in the output folder. It creates the output folder, with any folder missing above it, and replaces an
  `atlas.webp` already there. It does not resize: its tile size is the resolution of the images.
- **What it prints.** Before the atlas is created, `Images:`, `Grid:`, `Tile size:` and `Atlas:` with their numbers;
  after, `Saved 200 x 200 px atlas to` and the full path. When no atlas can be made it prints why: the message of
  `atlas_inspect` or `atlas_build`, `No PNG images were found in` the input folder, or that the atlas would be too
  large. With other than two arguments it prints its usage. It ends with code 0 when the atlas was saved, else 1.
- **How it is made.** `find_images` lists the input folder in atlas order, `plan` calls `atlas_inspect` and
  `layout_compute` and prints the first four lines, and `save` calls `atlas_build`: the same three functions of
  `src/core` that the window calls. Both folders are made full paths once, in `wmain`, by `_wfullpath`. Both outputs
  are in the mode `_O_U8TEXT`, so that a console shows every letter of a file name and a file or another program
  gets UTF-8. The code 1 is written once, in `fail`. No memory is freed, since the program runs once and ends.
- **`src/core`.** `join_path` moved, unchanged, from `src/gui/actions.c` to `atlas.c` as `atlas_file_path`, because
  `convert` joins a folder and a file name by the same rule. `ATLAS_FILE_NAME` in `atlas.h` is new: `atlas.webp`,
  which the save dialog of the window proposes and `convert` saves to. Nothing else in `src/gui` or `src/core`
  changed.
- **`CMakeLists.txt`.** The target `convert`, linked with `-static` as `atlas_maker` is. `run_tests` depends on it
  and is given the place of `convert.exe` as its second argument.
- **Tests.** 36, up from 26. Tests 25 to 34 are new, in the new `tests/test_convert.c`: each starts `convert.exe` and
  makes one check of what it printed or wrote. They check that every image of the input folder is taken (25), that
  the atlas is saved in the output folder (26), that the grid, the tile size and the size of the atlas are shown
  (27 to 29), that the saved size and place are shown (30, 31), and that a differing image, a folder without images
  and too large an atlas are said (32 to 34). The tests of Rules 10 and 11 were 25 and 26 and are now 35 and 36;
  `test_rules.c` reads `src/cli` too. `run_tests.c` counts the tests as it runs them, where it added up the tables.
- **Fixtures.** `tests/data/wide_16384x1.png` is new: 16384 x 1 px, grey, one pixel wider than an atlas may be. The
  tests of `convert` copy fixtures into folders they make in the folder they are run from, which under CTest is
  `build`, and add a `notes.txt` that is no image.
- **Checked.** The build gave no warning, and all 36 tests passed. Each of Tests 25 to 34 was written before the
  code it checks and was seen to fail then. mutator then changed `convert.c` in 33 places, one at a time: 29 of the
  changes failed a test and 4 did not. It changed `atlas_file_path` in 18 places: 13 failed a test and 5 did not.
  The 9 are under Not done. `bash .github/scripts/check-rules.sh` passed, with the placeholder of the security
  contact under `todo`.
- **Tried by hand.** `convert` was run on folders with spaces and with `ä` and `ö` in their names; with `/`, a last
  `\`, `.` and an empty name; with `.PNG` in capitals; beside a `.txt` file, a `.pngx` file and a folder named
  `sub.png`, all three left out; with one image; with a file that is no image, which it named; with an input folder
  that does not exist; with an output folder missing two levels deep, which it created; with a file in the place of
  the output folder, a drive that does not exist and a name of 5000 characters, each refused with a message; and
  with no arguments. It was also run inside a pseudo console, which stands in for a console window, where `ö` was
  printed right, and from PowerShell and `cmd`.
- **crapper.** It ran on this project for the first time. No function of `convert.c` scores over 4.1; `wmain` scored
  10.5 until `run` was split from it. `atlas_file_path` scores 6.0.
- **dryer.** No two functions of `src` and `tests` are alike at 0.8 or above.
- **What mutator led to.** Its first run on `convert.c` left 13 of 46 changes unnoticed. After it, `notes.txt` was
  put in the test's input folder, so that Test 25 fails when a file that is no PNG is taken; the two buffers of 1024
  characters for the folders, and the checks of their length, gave way to `_wfullpath`; the freeing of memory, which
  no test can see, was taken out; two starting values that were never read were taken out; and `run` got its code
  from `fail`.
- **Documents.** `README.md`: "From the command line" under Usage. `MAINTAINER.md`: the chapter "The command line",
  `src/cli/` in the table of files, the diagram, the two programs under "Building and running", `test_convert.c`,
  its folders and the wide fixture under "Tests", Tests 35 and 36, and how crapper and mutator are run on this
  project. `TESTS.md`: Tests 25 to 34, and the numbers of Tests 35 and 36. `TERMINOLOGY.md`: convert, input folder
  and output folder. `DECISIONS.md`.

#### How the rules were read

- **Requirements for `convert`.** `REQUIREMENTS.md` says in its line 0 that its requirements apply to the app with
  one window. It has none for the command line, and may not be changed here (Rule 2). The requirements that do not
  speak of the window were read as holding for `convert` too: the images in the input folder are its input list,
  and `atlas.webp` in the output folder is its output file. On that reading Tests 25 to 34 cite Requirements 1, 9,
  12, 28, 29, 30, 34, 35, 36, 39, 40 and 41 (question 1).
- **No test without a requirement** (Rules 5 and 25). The usage text, the two codes `convert` ends with and the
  creating of the output folder follow from no requirement, so they have no test, though mutator shows that the
  codes could be wrong unnoticed.
- **Rule 15.** `src/gui/main.c` exists, so the file of `convert` is `convert.c` and not a second `main.c`.
- **"Folder" and "directory".** The documents and the terms say folder, as the rules do. `input_directory` and
  `output_directory` are written only in the usage line, as it was given.

#### Obstacles met, and how they were solved

- **CMake and Ninja.** Neither was found from the command line. The copies that come with Visual Studio were put on
  the path for the session; nothing was installed.
- **gcovr.** It was not installed, which is why crapper had not run before. It was installed into a Python virtual
  environment in a temporary folder outside the project.
- **crapper's numbers.** In the first coverage build `atlas_file_name` showed as run by no test. The build was an
  optimised one, in which the compiler had folded the function into its callers. With `-DCMAKE_BUILD_TYPE=Debug`
  the numbers were right.
- **mutator.** At 05:26:36 on 2026-11-20 it stopped at read-only files of the libwebp that each of its workers had
  downloaded. With `-DFETCHCONTENT_SOURCE_DIR_LIBWEBP` in its `--test-command`, set to the libwebp already in
  `build/_deps`, no worker downloads anything, and it ran to its end three times. `MAINTAINER.md` has the commands.
- **Windows' own `convert`.** `C:\Windows\System32\convert.exe` changes a disk to NTFS. PowerShell and Git Bash run
  that one for the bare name; `cmd` runs the one in the current folder first. `README.md` and `MAINTAINER.md` say to
  run this one by its path (question 2).
- **A folder in quotes that ends with `\`.** Windows hands `\"` to a program as a quote mark, so `convert` is given
  two wrong folders and says that it found no images in a folder with a `"` in its name. `README.md` and
  `MAINTAINER.md` warn of it; `convert` does not mend it.

#### Not done

- The window was not tried by hand after `join_path` moved and the save dialog got its name from
  `ATLAS_FILE_NAME`. It was built, and `atlas_file_path` runs under Tests 25 to 34.
- `convert` was not tried in a console window by a person, only through a pseudo console and with its output read
  by another program.
- Four changes by mutator to `convert.c` fail no test. Two are the codes it ends with: the 1 after a failure, in
  `fail`, and the 0 after an atlas is saved, in `save`. No requirement speaks of them (question 1). Two are the 0
  given to `_wfullpath`, which ignores it when it allocates the memory itself, so no test could fail for them.
- Five changes by mutator to `atlas_file_path` fail no test. All are in the line that decides whether a backslash
  is added, for a folder that is empty or already ends in one, as `C:\` does. No test gives such a folder, and no
  requirement speaks of it.
- crapper scores these 10 or more, and they were left as they are, being outside this change: `image_load` 15.8,
  `frame_size` 13.1 and `write_file` 13.1 in `image.c`, `layout_compute` 12.0, and 16 functions of `src/gui`, which
  no test runs (question 5).
- Requirements 1, 28, 29, 34 to 36 and 39 to 41 are now tested for `convert` only; for the window they are still
  checked by hand. Still without a test: 2 to 6, 10, 11, 18, 22, 31 to 33, 37 and 38.
- `convert` cannot resize (question 4).
- Started by hand in the project's folder, and not by CTest, `run_tests` leaves `test_atlas_out.webp` and the four
  `test_convert_` folders there, and `check-rules.sh` then fails until they are deleted. That happened once here.
- The workflow has still not run on GitHub: nothing was pushed.
- What was not done at 06:16:32 on 2026-11-20 is still not done, but for the run of crapper.

#### Questions

1. **Requirements for `convert`.** There are none: line 0 of `REQUIREMENTS.md` limits the 42 to the app with one
   window. Until there are, the usage text, the codes `convert` ends with and the creating of the output folder can
   have no test. Proposal: a chapter "The command line" in `REQUIREMENTS.md`, saying that `convert` takes the input
   folder and the output folder, takes every PNG image in the input folder, saves the atlas as `atlas.webp` in the
   output folder, creates that folder when it is missing, shows its usage when the two folders are not given, and
   ends with code 0 only when the atlas was saved; and a line 0 that says which requirements hold for both.
2. **The name `convert`.** Windows has a tool of that name, which PowerShell and Git Bash find first. Should the
   program keep the name? Proposal: keep it, as the usage was given, and run it by its path.
3. **The name of the output file.** It is always `atlas.webp`, so a second input folder converted to the same output
   folder replaces the atlas of the first. It could instead be named after the input folder, as `png_files.webp`.
   Proposal: keep `atlas.webp`.
4. **Resizing.** The usage has no width, so `convert` cannot resize (Requirement 21). Should it take a width, such
   as a third argument? Proposal: not until it is needed.
5. **Functions that crapper scores 10 or more.** Should those outside this change be split or tested? Tests of
   Requirements 10 and 11, a file that cannot be read as an image, would run much of what is not run in `image.c`.
   Proposal: a change of its own.

### 23:18:01: the command line program named atlas-maker

#### What changed

- **Why.** The program for the command line was to be named `atlas-maker` instead of `convert`.
- **Answers.** Of the questions of 22:34:29, in
  [an atlas made from the command line by convert](#223429-an-atlas-made-from-the-command-line-by-convert): the
  program does not keep the name `convert` and is named `atlas-maker` (2). Questions 1, 3, 4 and 5 are open.
- **The program.** `build/convert.exe` is now `build/atlas-maker.exe`, and its usage text starts with
  `usage: atlas-maker [input_directory] [output_directory]`. What it does, and what else it prints, did not change.
- **The name in one place.** `CLI_NAME` in `CMakeLists.txt` is the only place in the code where the name is
  written. CMake names the file by it and hands it to `cli.c`, whose `USAGE` shows it. Before, the name stood in
  the usage text and in the names of the target, of two files, and of functions and folders of the tests.
- **Names in the code.** They now follow the command line, `cli`, and not the program. `src/cli/convert.c` is
  `src/cli/cli.c`, and its function `convert` is `make_atlas`. `tests/test_convert.c` is `tests/test_cli.c`, with
  `cli_tests`, `cli_test_count` and `cli_tests_start`, and its folders are `test_cli_in`, `test_cli_empty`,
  `test_cli_wide` and `test_cli_out`. The target in `CMakeLists.txt` is `atlas_cli`; `atlas_maker`, with an
  underscore, is the target of the window and stays. The usage text of `run_tests` says `<command line program>`.
- **Tests.** 36, as before. None was added, removed, changed or renumbered: Tests 25 to 34 are at the same lines,
  now of `tests/test_cli.c`.
- **Checked.** All 36 tests passed before the change and after it, and the build gave no warning. By hand,
  `atlas-maker` printed its usage text when given no folders, and made an atlas of a folder of four images: from
  Git Bash, PowerShell and `cmd`, as `.\atlas-maker` in its own folder and by its bare name from another folder
  with its folder on the `PATH`. crapper scores no function of `cli.c` over 4.1, as before. dryer found no two
  functions alike at 0.8 or above. mutator changed `cli.c` in 33 places: 29 of the changes failed a test
  and 4 did not, the same 4 as at 22:34:29. `bash .github/scripts/check-rules.sh` passed.
- **Replaced.** The decision of 22:34:29, in
  [an atlas made from the command line by convert](#223429-an-atlas-made-from-the-command-line-by-convert), that
  the program keeps the name `convert`.
- **Documents.** `README.md`: the name, how to run the program, and which of the two files is which.
  `MAINTAINER.md`: the name, `cli.c`, `test_cli.c` and the test folders throughout; the two programs and their
  targets under "Building and running"; where the name is written and how to run the program, in "The command
  line", where the point on Windows' own `convert` is gone. `TESTS.md`: the file and the name in Tests 25 to 34.
  `TERMINOLOGY.md`: atlas-maker in the place of convert. `DECISIONS.md`.

#### How the rules were read

- **No test of the name** (Rules 5 and 25). No requirement speaks of the program's name or of its usage text, so
  no test was written before the change; the usage text was read by hand. The tests need no change when the name
  changes, since CTest gives `run_tests` the place of the program.
- **Rule 15.** No other file is named `cli.c` or `test_cli.c`.
- **The section of 22:34:29** says `convert`, `convert.c` and `test_convert.c`, as the project was then. It was not
  changed, and the links to it in `DECISIONS.md` keep its title.

#### Obstacles met, and how they were solved

- **A bare name in `cmd`.** In its own folder `atlas-maker` was not found by `cmd`, while `.\atlas-maker` ran. The
  environment variable `NoDefaultCurrentDirectoryInExePath` was set where this was tried, which makes `cmd` leave
  the current folder out, as PowerShell always does. `README.md` and `MAINTAINER.md` say `.\atlas-maker`, or the
  `PATH`.
- **The name in the usage text.** It was first taken from the name the program was started by, which printed
  `atlas-maker.exe` from PowerShell and Git Bash and `atlas-maker` from `cmd`. Then it was written into `USAGE`,
  which made two places for one name. `CLI_NAME` gave one place and one text.

#### Not done

- The window was still not tried by hand since `join_path` moved, nor `atlas-maker` in a console window by a
  person.
- The 4 changes by mutator to `cli.c` that fail no test are those of 22:34:29: the two codes the program
  ends with, and the 0 given twice to `_wfullpath`. mutator was not run again on `atlas_file_path`, which did not
  change.
- `atlas_maker.exe` and `atlas-maker.exe` differ in one character (question 1).
- `cli.c` cannot be compiled without `CMakeLists.txt`, which gives it `CLI_NAME`.
- What else was not done at 22:34:29 is still not done.

#### Questions

1. **Two files one character apart.** `build` holds `atlas_maker.exe`, the window, and `atlas-maker.exe`, the
   command line. A `_` typed for the `-` opens the window instead of making an atlas, and in a list of files the
   two are easily taken for each other. Should the window's file get another name, such as
   `atlas-maker-window.exe`? One program for both was not tried: Windows makes a program either for the console or
   for a window, and one made for a window does not by itself print to the console it was started from. Proposal:
   leave both names; the window's file carries the icon, and `README.md` and `MAINTAINER.md` say which is which.

## 2026-12-28

### 00:23:24: one program for the window and the command line, built with gcc alone

#### What changed

- **Why.** The README was to say how to compile the project with MinGW-w64, and the build was to follow that of
  the project civeditor: one `gcc` command makes a build program, which does the rest. It was then decided that
  CMake goes, and that the window and the command line are one program.
- **Answers.** Of the questions of 23:18:01 on 2026-12-27, in
  [the command line program named atlas-maker](#231801-the-command-line-program-named-atlas-maker): the two
  files one character apart are one file now, `atlas-maker.exe` (1). Questions 1, 3, 4 and 5 of 22:34:29, in
  [an atlas made from the command line by convert](#223429-an-atlas-made-from-the-command-line-by-convert), are
  open.
- **One program.** `build/atlas-maker.exe` is the window and the command line; `atlas_maker.exe` is gone. `wmain`
  in the new `src/main.c` opens the window when the program is given nothing, and otherwise calls the command
  line, which wants two folders and prints its usage text for anything else, as before. `src/gui/main.c` is now
  `src/gui/gui.c`, and its `wWinMain` is `gui_run`. `wmain` of `src/cli/cli.c` is `cli_run`, declared in the new
  `src/cli/cli.h`.
- **No console window.** The program is made for a console, so that a terminal waits for it, shows what it prints
  and gets the code it ends with. `res/app.manifest` sets `consoleAllocationPolicy` to `detached`, by which
  Windows 11 from version 24H2 on opens no console window when the program is double-clicked. Older Windows
  opens one, and `leave_own_console` in `src/main.c` closes it when the program is alone in it.
- **The build program.** `tools/build.c` is new. `gcc -o build.exe tools/build.c` makes it. `.\build.exe` downloads
  libwebp 1.6.0 with `curl` and `tar`, which ship with Windows, and compiles it into `build/libwebp-1.6.0.a`, once;
  compiles `atlas-maker.exe` and `run_tests.exe`; runs the tests; and ends with code 0 only when they passed.
  Words given to it are handed to `gcc`. Nothing but MinGW-w64 needs installing.
- **CMake.** `CMakeLists.txt` was deleted; CMake, Ninja and CTest are no longer used.
  `.github/workflows/checks.yml` shows the version of `gcc` and runs
  `gcc -o build.exe tools/build.c && ./build.exe`. `AGENTS.md` names the build program in its stack and its test
  command, and points to `MAINTAINER.md` for the commands of crapper and mutator. `check-rules.sh` no longer lists
  `CMakeLists.txt` as code.
- **The name in one place.** `CLI_NAME` moved from `CMakeLists.txt` to `src/cli/cli.h`. `cli.c` shows it in
  `USAGE`, and the build program names the file by it and tells the tests where the program is.
- **`.gitignore`.** `build/` is now `/build/`, which is the folder in the main folder only, and `/build.exe` is
  new.
- **Tests.** 36, as before. None was added, removed or renumbered. Tests 35 and 36 now read the code in `src`
  itself and in `tools` too, through `code_folders`, and Test 35 no longer reads `CMakeLists.txt`:
  `starts_with_hash` and `build_file_breaks` were removed from `tests/test_rules.c`, where the two tests are now
  at lines 100-103 and 105-108.
- **Checked.** In a clean copy of the project, in PowerShell, the four steps of the README built everything from
  nothing in under two minutes and ended with `36 of 36 tests passed`, `Build and tests passed.` and code 0. A
  second run took about 30 s. The build program ran from Git Bash and from `cmd` too. Run in another folder it
  said so and ended with code 1, and so it ended when given a word that `gcc` does not know. Neither the build
  program nor the code gave a warning. `atlas-maker.exe` made an atlas of a folder of four images and ended with
  code 0, and given one word it printed its usage text and ended with code 1. Started without a console, as a
  double-click starts it, it opened the window titled `Atlas Maker` with no console window, and ended with code 0
  when the window was closed. A copy built without the line in `app.manifest`, which is how older Windows reads
  the file, got a console and let it go: no console host was left, where a program that keeps its console had
  one. With a comment added to `src/main.c`, and then to `tools/build.c`, Test 35 failed and named the file and
  the line; with 61 lines added to `main` of `tools/build.c`, Test 36 failed. The files were put back, and all 36
  tests passed again. crapper scores `leave_own_console` 6.0, `wmain` and `cli_run` 2.5, and no function of
  `cli.c` over 4.1; the functions of the build program score 6.0 at most, with no test run measured for them.
  dryer found no two functions alike at 0.8 or above in `src`, `tests` and `tools`. mutator changed `src/main.c`
  in 4 places, `cli.c` in 33 and `tools/build.c` in 22; what it found is under "Not done".
  `bash .github/scripts/check-rules.sh` passed.
- **Replaced.** Of 22:34:29 and 23:18:01 on 2026-12-27, in
  [an atlas made from the command line by convert](#223429-an-atlas-made-from-the-command-line-by-convert) and
  [the command line program named atlas-maker](#231801-the-command-line-program-named-atlas-maker): the command line
  as a program of its own, `CLI_NAME` in `CMakeLists.txt` with the target `atlas_cli`, CTest giving `run_tests`
  the place of the program, and the coverage build apart from `build`. Of 05:26:36 on 2026-11-20, in
  [the project set up from the template and
  brought under its rules](#052636-the-project-set-up-from-the-template-and-brought-under-its-rules):
  `CMakeLists.txt` as code, and building explained in `MAINTAINER.md` and not in the README.
- **Documents.** `README.md`: the chapter "Compilation", new, in four steps; under "Usage", one program, started
  by a double-click or given two folders, and the console window on older Windows. `MAINTAINER.md`: "Updating
  libwebp", still the first chapter, now by the build program; the table of files and the diagram; "Building and
  running", written anew; "How the program starts", new; `cli_run`, `gui_run` and `cli.h` in "The window" and "The
  command line"; in "Tests", how the tests are run, Test 35, and the commands for crapper and mutator.
  `TESTS.md`: the lines and the folders of Tests 35 and 36. `TERMINOLOGY.md`: atlas-maker, defined anew, and
  build program, new. `DECISIONS.md`.

#### How the rules were read

- **No test of how the program starts, nor of the build program** (Rules 5 and 25). No requirement speaks of
  either (question 1). Tests 25 to 34 start the program with two folders, so they fail when the command line is
  not reached. The build program is checked by its own run, which ends with code 0 only when the tests passed.
- **Rules 10 and 11.** `src` and `tools` were added to `code_folders`, so Tests 35 and 36 read `src/main.c` and
  the build program.
- **Rule 12.** The line for `consoleAllocationPolicy` in `app.manifest` was 127 characters long. It was split
  inside its start tag, and the program was seen to start without a console window after that.
- **Rule 14.** The main folder holds 8 files without `CMakeLists.txt`. `src` holds one file, `src/cli` two and
  `tools` one.
- **Rule 15.** `src/gui/main.c` became `gui.c`, so `src/main.c` is the only `main.c`. No other file is named
  `build.c` or `cli.h`.
- **Rule 26.** With `CMakeLists.txt` gone, no `.txt` file is code.
- **Rule 0.** Nothing was committed. Until a commit, Git shows `CMakeLists.txt` and `src/gui/main.c` as deleted
  and `src/gui/gui.c` as new.

#### Obstacles met, and how they were solved

- **`gdi32`.** The window's program was linked with `-mwindows`, which adds the library `gdi32`. Made for a
  console, the one program lacked `GetDeviceCaps`, `CreateFontIndirectW` and `DeleteObject` until `-lgdi32` was
  written out.
- **Folders named `build`.** The build program was first `tools/build/build.c`, as in civeditor. crapper and
  dryer skip every folder named `build` and found no code there, and `build/` in `.gitignore` left the folder
  out of Git. It became the file `tools/build.c`.
- **Test 35 and `CMakeLists.txt`.** In a clean copy without that file Test 35 failed, since it could not read
  it. The check of the file was removed from `tests/test_rules.c`.
- **A bare name in `cmd`.** As at 23:18:01 on 2026-12-27, `cmd` did not run a program in the current folder by
  its bare name. The build program runs the tests as `.\run_tests.exe` and gives them `.\atlas-maker.exe`.
- **libwebp without CMake.** libwebp's own CMake files give `-msse4.1` and `-mavx2` to the files that need them.
  One plain `gcc` command compiles those files to nothing, and libwebp then uses its code for SSE2. An atlas of
  five pictures of 520 x 465 px was made both ways: the two files were the same byte for byte, 135,964 bytes,
  and both took about 0.46 s. The plain command was kept.
- **Half a minute a run.** Every file that includes `windows.h` takes about 2 s to compile. `WIN32_LEAN_AND_MEAN`
  saved little and broke `actions.c`, which needs `FNERR_BUFFERTOOSMALL`. The build program was left to compile
  everything on every run (question 3).

#### Not done

- The workflow has still not run on GitHub: nothing was pushed. Whether GitHub's Windows has `gcc`, `curl` and
  `tar` where the build program finds them was not seen.
- The console window on Windows 10, and on Windows 11 before version 24H2, was not seen: the work was done on
  Windows 11 build 26300. How long it shows there is not known.
- The window was opened and closed, not used: no image was added and no atlas created in it, also not since
  `join_path` moved at 22:34:29 on 2026-12-27.
- Started from a terminal without folders, the program keeps the terminal waiting until the window is closed.
- Given something that is not two folders where there is no console, as when a folder is dropped on the file in
  Explorer, the program ends with code 1 and nobody sees its usage text (question 2).
- The build program compiles all of the project on every run, about 30 s (question 3).
- mutator: of its 4 changes to `src/main.c`, 1 failed a test and 1 did not: with it the program never opens the
  window, which no test starts. The other 2 are in `leave_own_console`, which no test runs. Of its 33 changes to
  `cli.c`, 29 failed a test and 4 did not, the same 4 as at 22:34:29 on 2026-12-27: the two codes the program
  ends with, and the 0 given twice to `_wfullpath`.
- Of the 22 changes by mutator to `tools/build.c`, tried against the build program's own run, 14 made it fail and
  8 did not. With 2 of them nothing is compiled, and the tests pass on the programs that an earlier run left in
  `build`; with 1 the tests are not run and are reported as passed. Nothing outside the build program checks it.
  3 are in `join`, which has nothing to do when no words are given; 1 is the line that `report` prints, which
  nothing reads; 1 is reached only outside the project's folder. All of these were tried by hand, as "Checked"
  says: words were given, a failing test ended the run with `Tests failed.` and code 1, and the build program was
  run in another folder.
- crapper scores 20 functions 10 or more, as at 22:34:29 on 2026-12-27: `image_load` 15.8, `frame_size` 13.1 and
  `write_file` 13.1 in `image.c`, `layout_compute` 12.0, and 16 functions of `src/gui`, which no test runs. One
  of them is `gui_run`, 12.0, which was `wWinMain`.
- What else was not done at 22:34:29 and 23:18:01 on 2026-12-27 is still not done, but for the two files one
  character apart, and `cli.c` needing `CMakeLists.txt`.

#### Questions

1. **How the program starts.** No requirement says that `atlas-maker.exe` opens the window when it is given
   nothing and makes an atlas without the window when it is given two folders. Should `REQUIREMENTS.md` say so?
   Proposal: yes, in the chapter proposed in question 1 of 22:34:29 on 2026-12-27; a test of it could then start
   the program with nothing and look for the window.
2. **Something given without a console.** A folder dropped on `atlas-maker.exe` in Explorer starts it with one
   thing given and no console, so it ends without showing anything. Two folders dropped on it make an atlas of
   the first in the second, also without showing anything. Should the program show a message box when it has no
   console, or open the window with what was dropped? Proposal: leave it as it is until it is asked for.
3. **A build that compiles only what changed.** The build program compiles all of the project on every run,
   about 30 s, of which most is `windows.h` read again for each file. Compiling only the changed files would need
   the build program to compare the times of files and to know which file includes which. Proposal: leave it as
   it is, three lists of commands (Rule 3).

### 00:37:39: the README says where Windows finds atlas-maker

#### What changed

- **Why.** After the steps of "Compilation", the example of the README was typed in `cmd` in another folder:
  `atlas-maker` with an input folder and an output folder. `cmd` answered that `atlas-maker` is not recognized
  as a command. The README named the `PATH` only in a sentence after its example.
- **`README.md`.** "From the command line" now says before its example that Windows finds the name `atlas-maker`
  only when the folder that holds `atlas-maker.exe` is in the `PATH`, what Windows answers otherwise, and what to
  write then: the whole path of the file, or `.\atlas-maker` in its own folder. "Compilation" has a fifth step:
  to run the program as `atlas-maker` from any folder, the project's `build` folder is added to the `PATH`.
- **Tests.** 36, as before. No code changed.
- **Checked.** Where the answer was met, `where atlas-maker` found nothing, and the folder `build` was in the
  `PATH` neither of the user nor of the machine. Started there by its whole path, on the same input folder, the
  program made an atlas of 512 x 512 px from 3 images and ended with code 0. All 36 tests passed, and
  `bash .github/scripts/check-rules.sh` passed.
- **Documents.** `README.md`.

#### Not done

- The fifth step was not followed: no `PATH` was changed, so the bare name was not seen to work after it.
- The build program leaves the program in `build` and puts it nowhere else (question 1).

#### Questions

1. **A place in the `PATH`.** Should the build program do more than leave `atlas-maker.exe` in `build`, such as
   copy it to a folder that is in the `PATH`? Proposal: no. Where programs are kept differs from machine to
   machine, and the fifth step of "Compilation" is one line.

### 02:36:06: every function scored under 10 by crapper, and the window under test

#### What changed

- **Why.** crapper scored 21 functions at 10 or more: 16 in `src/gui`, which no test ran, 4 in `src/core`, and
  `has_comment` in `tests/test_rules.c`. The highest was `on_command`, at 110. The aim was a highest score under
  10, with nothing at 0.8 or more by dryer.
- **Requirements.** `REQUIREMENTS.md` had gained a chapter "User interface" before this change began: Requirements
  43 to 50 on the window and 51 on the command line. The new tests cite them. This change did not touch the file.
- **`src/core`.** Four functions were split, and do what they did. `layout_compute` keeps its checks, and
  `best_layout` tries the columns. `frame_size` is now `source_size`, with `usable_size` for the limits of a size.
  `image_load` hands the picture to `read_pixels`, which has `fit` resize it when its size differs. `write_file`
  leaves the writing to `write_all`.
- **The dialogs.** Every dialog of the window moved into the new `src/gui/dialogs.c`: `dialog_open_images`,
  `dialog_save_atlas`, and `dialog_error`, which was `show_error` in `actions.c`. The message for too many files
  moved with the first. Nothing else in `src/gui` opens a dialog.
- **The window.** `window_open` makes the window, and `window_close` takes down what it made: the window, its font,
  its class and the input list. `window_run` is the two with `message_loop` between them, and none of them takes an
  `HINSTANCE` any more. `start` was split into `screen_dpi`, `message_font` and `register_class`. `on_command`
  reads a table, `commands`, where it was a `switch` of ten branches. A button now acts on `BN_CLICKED` alone, the
  one notice that a button of this kind sends.
- **A fault mended.** With an image wider than 16383 px in the input list and no resizing, the window said "Enter a
  width from 1 to 16383 px.", though the width field was greyed. `tile_size` now holds a width to that range only
  when the user entered it, and the window says that the atlas would be too large (Requirement 28). Test 48 failed
  on it when first run, and now guards it.
- **The build program.** `run_tests.exe` is also made from `src/gui/window.c` and `src/gui/actions.c`, which
  `WINDOW` names. Both programs are compiled with `-Isrc/gui`, and `-lgdi32` moved into `CORE`.
- **Tests.** 60, up from 36. Test 35, in `tests/test_cli.c`, starts `atlas-maker.exe` without folders and waits for
  its window. Tests 36 to 58, in the new `tests/test_gui.c`, open the window hidden, press its buttons by their
  labels and read what its controls show, with a new window for every test. They are built without `dialogs.c` and
  answer the dialogs themselves. The two tests of the rules, 35 and 36, are now 59 and 60, and their `has_comment`
  was split: `starts_comment` knows the three ways a comment begins.
- **Checked.** Built with `-Wall -Wextra -Wpedantic -Wshadow -Wconversion`: no warning, `60 of 60 tests passed`,
  `Build and tests passed.`, code 0. `check-rules.sh` passed.
  - crapper, with the lines run counted anew: 187 functions, 81 in `src` and `tools` and 106 in the test files.
    The highest are `layout_compute` and `layout_scaled_height` at 8.3 in the code, and `has_comment` at 9.2 in the
    tests. None is at 10 or more, where 21 were.
  - dryer at 0.8 over `src`, `tests` and `tools`: no duplicate. The closest pair is still `longer_side` and
    `shorter_side`, at 0.65.
  - Every new test was seen failing. In copies of the project the code was broken on purpose, once for each of
    Tests 35 to 58, and each time that test failed; a copy left whole passed 60 of 60. Test 59 was seen failing for
    `//`, for `/*` and for `<!--`, since `has_comment` had changed. No breakage was made in the project itself.
  - The break first tried for Test 41 was a list of the kind `LBS_NOSEL`, and no test failed: Windows selects a
    clicked line in such a list all the same. The break was then a list that is switched off, which `left_click`
    now leaves alone as a click would, and Tests 41 and 42 failed.
  - The dialogs themselves, which no test opens: the built program was started hidden, and a small program pressed
    **Add PNGs...** and **Browse...**. The dialogs "Add PNG images" and "Save atlas as" opened and were closed, and
    the program ended with code 0.
- **Documents.** `TESTS.md`: Tests 35 to 58, the two tests of the rules as 59 and 60, and the lines of every test in
  `test_cli.c` and `test_rules.c`. `MAINTAINER.md`: the table of files, the diagram, the tables `commands` and
  `WINDOW`, the dialogs, how the tests use the window, and how crapper scores the test files. `TERMINOLOGY.md`:
  "dialog". `DECISIONS.md`.
- **Answers.** Of the questions of 22:34:29, in
  [an atlas made from the command line by convert](#223429-an-atlas-made-from-the-command-line-by-convert):
  the functions that crapper scored at 10 or more were split or put under test until none was left (5), and
  Requirement 51 now speaks of the command line (1, in part). What `atlas-maker` prints, the codes it ends with and
  the creating of the output folder still have no requirement.
- **Replaced.** That how the program starts has no test, decided at 00:23:24 in
  [one program for the window and the command line, built with gcc
  alone](#002324-one-program-for-the-window-and-the-command-line-built-with-gcc-alone):
  Test 35 checks that the program opens the window. And that `REQUIREMENTS.md` has no requirement of its own for
  the command line, decided at 22:34:29: Requirement 51 is one.

#### How the rules were read

- **Rules 5 and 25.** Each new test cites a requirement that the window itself must meet, and checks what the
  window shows or does for it. Where `src/core` or `atlas-maker` has a test of the same requirement, such as Test
  27 of the grid that `atlas-maker` prints, the test of the window is of another thing: the grid that the window
  shows, in Test 50.
- **No test to please a tool.** What no requirement speaks of got no test: the dialogs in `dialogs.c`, and what the
  window does when it cannot be made. Those functions were kept small instead.
- **Requirement 0.** Test 35 is read from it: it speaks of a desktop app with one window. See question 4.
- **Requirement 48** is read as: ticking the box makes the width field usable. Test 45 types the width only where
  the field is switched on. See question 1.
- **Rules 13 and 14.** `test_gui.c` came to exactly 400 lines, and `tests` holds its 7 files. Test 35 and what it
  needs were moved to `test_cli.c`, which holds the other tests that start the program. `test_gui.c` has 345 lines.

#### Not done

- mutator was not run again. At its last run it had not tried the 177 places of `src/gui`, which no test ran then.
- `dialogs.c` has no test. Its dialogs for the images and for the output file were seen once, as said above; its
  error dialog was not seen.
- Requirements 10 and 11, a file that cannot be read as an image, still have no test.
- Whether the tests of the window pass on GitHub's `windows-latest` is not known until the next push.
- `has_comment` scores 9.2, with little room left under 10.
- The app was not used by hand.

#### Questions

1. **Requirement 48, "reveal".** It says that the ticked box "will reveal a textfield". The width field is always
   shown, and greyed until the box is ticked. Should it be hidden until then? Proposal: keep it greyed, and let the
   requirement say that the box makes the textfield usable.
2. **Requirements 49 and 50, "output directory".** They say that the user selects an output directory. In the
   window "Browse..." chooses an output file, as Requirements 29 and 30 say, and only `atlas-maker` takes an output
   folder. Which is meant for the window? Proposal: the output file, with 49 and 50 saying so.
3. **Labels.** Requirements 48 and 49 name "Resize each image to width" and "Output file". In the window both end
   with a colon. Should the colons go? Proposal: keep them.
4. **A requirement for the window opening.** Test 35 rests on Requirement 0. Proposal: a requirement under "gui",
   such as "Started without folders, atlas-maker will open the window", which Test 35 would then cite. This is
   question 1 of 00:23:24 again, in
   [one program for the window and the command line, built with gcc
   alone](#002324-one-program-for-the-window-and-the-command-line-built-with-gcc-alone).

### 03:01:31: only what changed is compiled, and ten questions answered

#### What changed

- **Why.** It was decided that the build program compiles only what changed. Until now every run compiled all of
  the code, about 30 seconds, also when nothing had changed.
- **The build program.** `tools/build.c` compiles each `.c` file by itself into an object in `build`, and again
  only when the file, or a header of the project that it includes, was saved at or after the time the object was
  made. `gcc -MMD` writes the list of those headers beside the object, and `stale` reads it. The objects are in a
  folder named by a number that `hash` makes from the whole `gcc` command, such as `build/obj-81f5f191`, so that
  objects made with other options, as with `--coverage`, are kept apart. The two programs are a table, `programs`,
  in the place of `MAKE_PROGRAMS` and `WINDOW`. A file that both programs need is compiled once, where it was
  compiled twice. The resource and the two programs are still made on every run, which takes about a second.
- **What it says.** It names each file it compiles, as `Compiling src/main.c`, where it said `Compiling Atlas
  Maker`. A folder that should hold code and holds none is named, and the build fails.
- **Tests.** 60, unchanged. The build program still has no test: no requirement speaks of how the project is built.
- **Checked.** With all warnings on, `tools/build.c` compiles without one. `check-rules.sh` passed.
  - The first run compiled the 15 files in 34 seconds: `60 of 60 tests passed`. The next, with nothing changed,
    compiled none and took 3.4 seconds: `60 of 60 tests passed`.
  - With `src/cli/cli.c` saved again, only it was compiled. With `src/core/layout.h` saved again, the six files
    that include it were compiled and no other: `actions.c`, `cli.c`, `atlas.c`, `layout.c`, `test_atlas.c` and
    `test_layout.c`. With `src/gui/app.h`, seven.
  - A file given the very time of its object was compiled once more, and not on the run after.
  - With `-g` given, all 15 were compiled into a second folder, and the program had 650,600 bytes. Without it
    again, none was compiled, and the program had its 540,244 bytes.
  - In a copy of the project, a fault written into `layout.c` gave the message of `gcc`, `Build failed.` and code
    1, on two runs; mended, the file was compiled and all passed. With `cli.c` moved away it said `No file matches
    src/cli/*.c` and `Build failed.`, code 1. Run in another folder it said so, code 1. With a test made to fail it
    said `Test 36 failed` and `Tests failed.`, code 1.
  - crapper, with the `--coverage` command that `MAINTAINER.md` gives, found the lines run in the folder of the
    objects: 198 functions, 92 in `src` and `tools` and 106 in the test files, the highest at 8.3 and 9.2 as
    before, none at 10 or more. Each of the 20 functions of `tools/build.c` has one branch at most, since nothing
    measures them. dryer at 0.8 found no duplicate.
- **Documents.** `MAINTAINER.md`: under "Building and running", what the build program says and how it works, and
  where the objects of a `--coverage` build stay. `TERMINOLOGY.md`: "object". `DECISIONS.md`.
- **Answers.** Ten questions were answered:
  - The width field stays as it is: shown, and greyed until "Resize each image to width:" is ticked. It is not
    hidden, though Requirement 48 says that the ticked box "will reveal a textfield".
  - The window keeps choosing an output file with "Browse...", though Requirements 49 and 50 say "output
    directory".
  - The labels "Resize each image to width:" and "Output file:" keep their colons, which the requirements write
    without.
  - No requirement is written for how the program starts: that it opens the window when given nothing, and makes
    an atlas without the window when given two folders. Test 35 keeps resting on Requirement 0.
  - `atlas-maker` keeps saving the atlas as `atlas.webp` in the output folder, also where that replaces an atlas
    made before. In the window the user chooses the name.
  - `atlas-maker` takes no width and so does not resize, for now.
  - The build program compiles only what changed, which this section carries out.
  - The build program keeps leaving `atlas-maker.exe` in `build`, and puts it in no folder of the `PATH`.
  - Two were left for later and are asked again in full below.

  They were questions 1, 3 and 4 of 22:34:29, in
  [an atlas made from the command line by convert](#223429-an-atlas-made-from-the-command-line-by-convert);
  1, 2 and 3 of 00:23:24, in
  [one program for the window and the command line, built with gcc
  alone](#002324-one-program-for-the-window-and-the-command-line-built-with-gcc-alone);
  1 of 00:37:39, in
  [the README says where Windows finds atlas-maker](#003739-the-readme-says-where-windows-finds-atlas-maker);
  and 1 to 4 of 02:36:06, in
  [every function scored under 10 by crapper, and the window under
  test](#023606-every-function-scored-under-10-by-crapper-and-the-window-under-test).
- **Replaced.** That the build program compiles all of the project on every run, decided at 00:23:24 in
  [one program for the window and the command line, built with gcc
  alone](#002324-one-program-for-the-window-and-the-command-line-built-with-gcc-alone).

#### Not done

- mutator was not run with the new build program.
- The first run is no faster: the files are compiled one after another, about 2 seconds each.
- A file put back from a copy that kept an older date is not seen as changed. `MAINTAINER.md` says to delete
  `build` then.
- Whether the build passes on GitHub is not known until the next push.
- The app was not used by hand.

#### Questions

Both were left for later, and are still open.

1. **More requirements for the command line.** `atlas-maker` has one, Requirement 51: the user can give it an input
   path and an output path "to convert all png images in input path to a webp atlas in output directory". Three
   things that it does have no requirement, and so no test: it prints a usage text when it is not given two
   folders; it ends with code 0 when the atlas was saved and with 1 otherwise; it creates the output folder when
   that is missing. Proposal: one requirement for each.
2. **Something dropped on the program.** A folder dropped on `atlas-maker.exe` in Explorer starts it with one thing
   given and no console: it ends at once and shows nothing. Two folders dropped on it make an atlas of the first in
   the second, also without showing anything. Should it show a message box when it has no console, or open the
   window with what was dropped? Proposal: leave it as it is until it is wanted.
