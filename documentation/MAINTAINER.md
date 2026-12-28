# Atlas Maker: maintainer's guide

1. [Updating libwebp](#updating-libwebp)
2. [How the code works](#how-the-code-works)
   - [Files and folders](#files-and-folders)
   - [Diagram](#diagram)
   - [Building and running](#building-and-running)
   - [How the program starts](#how-the-program-starts)
   - [How an atlas is made](#how-an-atlas-is-made)
   - [The window](#the-window)
   - [The command line](#the-command-line)
   - [Tests](#tests)
   - [Rules for changing the code](#rules-for-changing-the-code)

## Updating libwebp

libwebp is the one library Atlas Maker does not get from Windows. It writes the WebP file. When a new version of it
is out, at https://github.com/webmproject/libwebp/tags, take it in like this. You need what
[Building and running](#building-and-running) lists, a connection to the internet, and about ten minutes.

1. **Change the version.** In `tools/build.c`, find the line `#define WEBP_VERSION "1.6.0"` and write the new
   version, such as `"1.7.0"`: the tag without its `v`.
2. **Build and test.** In PowerShell, in the project's folder:

   ```
   gcc -o build.exe tools/build.c
   .\build.exe
   ```

   The first command makes the build program again, with the new version in it. The second downloads and compiles
   the new libwebp, since `build` has none of that version yet, and then compiles all of Atlas Maker against it.
   At the end you should see `60 of 60 tests passed` and `Build and tests passed.`
   - If you see `Test 15 failed`, or another number, look the test up in [TESTS.md](TESTS.md) to see what no longer
     holds, and put the old version back if you cannot mend it.
   - If `curl` says `404`, libwebp has no tag of that name. Check the version you wrote.
   - If you see `Build failed.` right under `Compiling libwebp`, libwebp has moved its code. `MAKE_LIBWEBP` in
     `tools/build.c` names the folders that are compiled: `src/dec`, `src/dsp`, `src/enc`, `src/utils`, `sharpyuv`.
3. **Try the app.** Start `build/atlas-maker.exe`, add a few PNG images of one resolution, choose an output file,
   and press **Create atlas**. Open the WebP file and look at it.
4. **Write the new version down.** Change `1.6.0` in `AGENTS.md`, and record the change in the development log, as
   [Rules for changing the code](#rules-for-changing-the-code) says.

## How the code works

Atlas Maker is one program, `atlas-maker.exe`, in three parts. `src/core` knows how to make an atlas and knows
nothing about windows or the command line. `src/gui` is the window: it collects what the user wants and hands it to
`src/core`. `src/cli` does the same from the command line. `src/main.c` is where the program starts, and chooses
between the two. The tests call `src/core`, press the buttons of the window, and run `atlas-maker` as a user would.

### Files and folders

| File or folder | What it holds |
| --- | --- |
| `src/core/` | Making an atlas: `layout` chooses the grid, `image` reads, resizes and writes pictures, `atlas` puts them together. |
| `src/main.c` | Where the program starts: it opens the window, or hands the folders it was given to the command line. See [How the program starts](#how-the-program-starts). |
| `src/gui/` | The window: `gui.c` starts it, `window.c` builds it, `actions.c` does what each button does, `dialogs.c` opens the dialogs, `app.h` is shared by the four. |
| `src/cli/` | The command line: `cli.c` makes an atlas from two folders, `cli.h` holds the name of the program, `CLI_NAME`. |
| `res/` | What is built into `atlas-maker.exe` besides code: `app.rc` lists it, `app.manifest` asks Windows for themed controls, sharp text and no console window, `resource.h` numbers the icon. |
| `tests/` | The tests, and in `tests/data/` the fixtures they use. See [Tests](#tests). |
| `tools/build.c` | The build program: it downloads and compiles libwebp, compiles the code and runs the tests. See [Building and running](#building-and-running). |
| `favicon.ico` | The app's icon. |
| `image.png` | The screenshot shown in `README.md`. |
| `documentation/` | This guide, `RULES.md`, `REQUIREMENTS.md`, `TESTS.md`, `DECISIONS.md`, `TERMINOLOGY.md`, and the development log in `DEVLOG/`. |
| `README.md` | Introduces the project. |
| `LICENSE` | The terms under which anyone may use the project. |
| `AGENTS.md` | What an AI agent must know before it changes anything here: what to read first, what it must never do, and when a change is done. |
| `CLAUDE.md` | The same for Claude Code, which reads this file by itself. It loads `AGENTS.md` and `RULES.md`. |
| `.claude/skills/` | Step-by-step procedures for AI agents, one folder each, such as how to write the development log. `ub-mode` is copied from another project and keeps its licence beside it. |
| `.claude/settings.json` | Stops Claude Code from committing and from changing `REQUIREMENTS.md`. |
| `.github/` | What GitHub shows contributors: how to contribute, report a bug or a security hole, the pull request form, and the accessibility checklist. |
| `.github/workflows/checks.yml` | Tells GitHub to run the checks and the tests on every push and pull request, on Windows. |
| `.github/scripts/check-rules.sh` | Checks the rules a script can check; see [Tests](#tests). |
| `.gitattributes`, `.gitignore` | How Git treats line endings, and which files it leaves out. |

### Diagram

```mermaid
flowchart TD
    tests[tests/] --> main[main.c]
    main --> gui[gui.c]
    main --> cli[cli.c]
    gui --> window[window.c]
    tests --> window
    window --> actions[actions.c]
    actions --> dialogs[dialogs.c]
    actions --> atlas[atlas.c]
    cli --> atlas
    tests --> atlas
    atlas --> layout[layout.c]
    atlas --> image[image.c]
    image --> wic[Windows Imaging Component]
    image --> webp[libwebp]
```

`actions.c`, `cli.c` and the tests also call `layout.c` directly, to learn the grid before any picture is read. The
tests do not call `main.c`: they start `atlas-maker.exe`, which begins there. They open the window of `window.c`
themselves, and answer its dialogs in the place of `dialogs.c`; see [Tests](#tests). `tools/build.c` is not in the
diagram: it is a program of its own, which makes the others.

### Building and running

You need Windows 10 or 11 and [MinGW-w64](https://www.mingw-w64.org/), with the folder that holds `gcc.exe` in the
`PATH`, so that `gcc` is found from the command line. Nothing else needs installing. In PowerShell or `cmd`, in the
project's folder:

```
gcc -o build.exe tools/build.c
.\build.exe
```

In Git Bash, write `./build.exe`. The first command makes the build program, `build.exe`, and is needed again only
when `tools/build.c` or `src/cli/cli.h` has changed. The second command does the rest, and says what it is doing.
The first time, that is:

```
Downloading libwebp 1.6.0
Compiling libwebp
Compiling src/main.c
Compiling src/gui/actions.c
...
Running the tests
60 of 60 tests passed
Build and tests passed.
```

It names each file it compiles. The first run compiles them all, which takes about half a minute. Later runs
compile only the files that changed, and take a few seconds when none did.

The result is `build/atlas-maker.exe`, a single file that needs only what ships with Windows 10 and 11. Double-click
it for the window, or give it two folders, as [The command line](#the-command-line) says.

How `tools/build.c` works:

- **It runs the commands a person would type**, each handed to `cmd`: `MAKE_LIBWEBP`, `MAKE_RESOURCE`, one `gcc`
  command for each file to compile, one for each program to link, and `RUN_TESTS`. It stops at the first that fails.
- **libwebp** is downloaded and compiled only while `build/libwebp-1.6.0.a` is missing, so only the first run needs
  the internet, and only it takes over a minute. `curl` and `tar`, which ship with Windows, fetch and unpack the code
  into `build/libwebp-1.6.0`, `gcc` compiles it there, and `ar` packs the result into the `.a` file. libwebp's own
  command-line tools are not built. The version is part of every name, so a new `WEBP_VERSION` is fetched by itself.
- **The two programs** are the two lines of the table `programs`: the file to make, the code it is made from, and
  what else goes into it. Every `.c` file in `src`, `src/gui`, `src/cli` and `src/core` goes into `atlas-maker.exe`,
  with `build/app.res`; every one in `tests` and `src/core` goes into `run_tests.exe`, with `window.c` and
  `actions.c` of the window. A new file in one of those folders needs no change here, unless it is a file of the
  window that the tests need: name that one in the second line. A new folder must be added to `programs`.
- **Only what changed is compiled.** Each `.c` file is compiled by itself into an object, a file ending in `.o`,
  kept in a folder such as `build/obj-81f5f191`. Beside it `gcc` writes a file ending in `.d`, which lists the `.c`
  file and every header of the project that it includes; `-MMD` asks for that. `stale` reads the list: the file is
  compiled again when the object or the list is missing, or when a file in the list was saved at or after the time
  the object was made. So a changed header compiles every file that includes it, and no other. A file that both
  programs need is compiled once.
- **Objects are kept apart by how they were made.** The number at the end of the folder's name is worked out by
  `hash` from the whole `gcc` command: the options in `GCC`, the place of libwebp, and the words given to
  `build.exe`. Objects made in another way get a folder of their own and are never mixed, and going back to an
  earlier way finds its objects still there.
- **The resource and the two programs are made on every run**, since that takes about a second in all. `windres`
  turns `res/app.rc` into `build/app.res`, which puts the icon and `app.manifest` into the program, and `gcc` links
  each program from its objects. An object whose `.c` file is gone is left in its folder and not linked.
- **`GCC`** holds what every compile shares. `-static` is why the program needs no file from MinGW-w64 beside it,
  and `-municode` makes the program start at `wmain`, with its arguments as wide text.
- **The tests** run inside `build`, where they leave their folders and files.
- **It ends** with `Build and tests passed.` and code 0, or with `Tests failed.` or `Build failed.` and code 1. What
  the failing command said stands above that line.
- **Words given to `build.exe`** are handed to `gcc` when it compiles Atlas Maker and the tests, after its other
  options. `.\build.exe -g`, for one, keeps what a debugger needs.
- **It must be run in the project's folder.** Anywhere else it says so and does nothing.
- **To start over**, delete the folder `build`. Do that too when a file was put back from a copy that kept an older
  date: the build program goes by the time a file was saved, and does not see such a change.

### How the program starts

`wmain` in `src/main.c` looks at what the program was given. Given nothing, it opens the window, with `gui_run`.
Given anything, it calls `cli_run`, which wants two folders and otherwise prints the usage text.

Windows makes a program either for a console or for a window. This one is made for a console, because only then
does a terminal wait for it, show what it prints and learn the code it ends with. Such a program gets a console
window of its own when it is started by a double-click, though. Two things keep that window away:

- `app.manifest` sets `consoleAllocationPolicy` to `detached`. Windows 11 from version 24H2 on then opens no console
  window for the program. Started from a terminal, the program still uses that terminal.
- Older Windows does not know that line and opens the console window. `leave_own_console` in `main.c` closes it at
  once: when the program is alone in its console, the console was made for it, and `FreeConsole` lets it go. There
  the console window is seen for a moment.

Started from a terminal without folders, the program opens the window, and the terminal waits until it is closed.

### How an atlas is made

`atlas_build` in `atlas.c` takes an `AtlasRequest`: the paths of the images in any order, the tile size, and the
output file. It works in four steps, and returns 0, or -1 with a message for the user.

1. **Sort.** `atlas_sort` puts the paths in atlas order. It compares file names without regard to case and without
   the language of the machine, so the order is the same everywhere. Two files of the same name in different folders
   are ordered by their whole paths.
2. **Inspect.** `atlas_inspect` reads only the resolution of each image, and stops with a message that names the file
   if one cannot be read or differs from the first.
3. **Lay out.** `layout_compute` in `layout.c` tries every number of columns and keeps the best grid: the one closest
   to square, then the one with fewer cells, then the one with more columns. "Closest to square" compares the longer
   side divided by the shorter. The two divisions are compared by multiplying crosswise, in whole numbers, so that
   two equal shapes are found exactly equal. Example: two images of 200 x 100 px make 1 column and 2 rows, 200 x 200.
4. **Draw and save.** A canvas of the atlas's size is filled with zeros, which is why a cell without an image is
   transparent. Each image is read at the tile size by `image_load`, copied into its cell, and the canvas is written
   by `image_save_webp` at `ATLAS_WEBP_QUALITY`, 90.

Things in `layout.c` worth knowing:

- `LAYOUT_MAX_DIM`, 16383, is the widest and tallest picture WebP can hold.
- `layout_scaled_height` gives the height for a new width, rounded to the nearest pixel and at least 1. A height over
  the limit comes back as `LAYOUT_MAX_DIM + 1`, which `layout_compute` then refuses.
- A `Layout` holds `cols`, `rows`, the tile size, and `width` and `height`, which are `cols` and `rows` times the
  tile size.

Things in `image.c` worth knowing:

- It uses Windows Imaging Component, which needs COM. Call `CoInitializeEx` and then `image_startup` once, before
  any other `image_` function, and `image_shutdown` at the end. `gui.c`, `cli.c` and the tests do this.
- An `Image` holds its pixels as red, green, blue, alpha, 4 bytes each, rows from the top, alpha not premultiplied.
  Free it with `image_free`.
- `IMAGE_ERR_READ` means the file is missing, unreadable or not an image, or memory ran out.
- When an image must be resized, it is first converted to premultiplied alpha and then scaled. Otherwise the colours
  hidden under transparent pixels would bleed into the edges.
- `INTERPOLATION_HIGH_QUALITY_CUBIC` is written as the number 4 because MinGW's `wincodec.h` lacks the name
  `WICBitmapInterpolationModeHighQualityCubic`, which Windows 10 and later have.
- `advance` swaps one step of the picture pipeline for the next: when the step worked it releases the old one, and
  when it failed it leaves the old one alone.
- If writing the file fails halfway, the file is deleted, so no cut-off file is left behind.

### The window

`window.c` holds a table, `controls`, with one line for each label, button and box: its text, its place and size, and
where to keep its handle if the code needs it later. Places and sizes are written for a screen at 96 DPI and
multiplied up by `scale` for the screen in use. To move or add a control, change the table.

A second table, `commands`, says what each control does: one line names the control, the notice it sends, such as
`BN_CLICKED` for a button that was pressed, and the function to call. `on_command` looks every notice up in it. To
make a new button do something, add a line.

All that the window remembers is in one `App`, named `app`, declared in `app.h`: the handles, and the input list as
`paths` and `count`, which the app owns and keeps in atlas order. `src_w` and `src_h` are the resolution the images
share, or 0 while they cannot be used.

`actions.c` has one function for each thing the user does: `on_add`, `on_remove`, `on_clear`, `on_browse` and
`on_create`. After any of them, one of two functions brings the window up to date:

- `inputs_changed` when the input list changed: it sorts the list, shows it, and inspects the images.
- `settings_changed` when the width or the output file changed: it works out the tile size and the grid, shows the
  summary line, and switches **Create atlas** on only when an atlas can be made and an output file is chosen.

`dialogs.c` holds the three dialogs, and nothing else in `src/gui` opens one: `dialog_open_images` lets the user
pick images, `dialog_save_atlas` the output file, and `dialog_error` shows a message. They are kept apart because no
test can answer a dialog of Windows. The tests are built without `dialogs.c` and bring three functions of the same
names, which answer at once. So keep `dialogs.c` to the dialogs themselves: what is decided there, no test checks.

`window_open` makes the window, and `window_close` takes down all that `window_open` made: the window, its font,
its class and the input list. `window_run` is the two with `message_loop` between them. The tests call
`window_open` and `window_close` themselves, so that each test has a new window.

Things worth knowing:

- The dialog for adding files gives back either one whole path, or a folder followed by file names, each ended by a
  zero character. `add_selection` reads both forms. The buffer for it, `OPEN_BUFFER_LEN`, has room for a few thousand
  file names; with more, `dialog_open_images` asks the user to add them in smaller batches.
- `tile_size` holds a width to 1 to `LAYOUT_MAX_DIM` only when the user entered it. Images that are themselves
  wider are left to `layout_compute`, so that the window says the atlas would be too large, and asks for no width.
- `add_path` takes over the path it is given and frees it if it is not kept. `atlas_file_path` in `atlas.c`, which
  `cli.c` uses too, adds a backslash between folder and name only when the folder does not already end in one,
  as `C:\` does.
- The width box takes 5 digits at most, as many as `LAYOUT_MAX_DIM` has.
- `message_loop` passes each message through `IsDialogMessageW`, which is what makes the Tab key move between the
  controls.
- `gui_run` in `gui.c` starts COM and Windows Imaging Component, runs the window with `window_run`, and stops them
  again. If Windows Imaging Component cannot start, it says so with `dialog_error`.
- Windows makes the small icon of the title bar from the one icon in `app.rc`.
- The file name the save dialog proposes is `ATLAS_FILE_NAME` in `atlas.h`, `atlas.webp`, which `atlas-maker` uses too.

### The command line

Given the input folder and the output folder, `atlas-maker` makes an atlas without the window:

```
build\atlas-maker.exe "C:\Users\me\Pictures\png_files" "C:\Users\me\Pictures\webp_atlas"
```

Every image in the input folder goes into the atlas, at its own resolution, and the atlas is saved in the output
folder as `atlas.webp`. It prints this, and ends with code 0:

```
Images: 4
Grid: 2 x 2
Tile size: 100 x 100 px
Atlas: 200 x 200 px
Saved 200 x 200 px atlas to C:\Users\me\Pictures\webp_atlas\atlas.webp
```

When no atlas can be made it prints why, as the window would, and ends with code 1.

`cli.c` works in four steps, one function each. `cli_run` takes the first, and `make_atlas` calls the other three
in turn:

1. **`cli_run`** checks that two folders were given, or prints `USAGE`, and makes each a full path with
   `_wfullpath`, once. From there on the code trusts them.
2. **`find_images`** lists the input folder and keeps every file that `is_png` accepts: a name that ends in `.png`,
   in capitals or not, that is not itself a folder. It leaves the list in atlas order.
3. **`plan`** inspects the images and chooses the grid, with the same `atlas_inspect` and `layout_compute` as the
   window, and prints the first four lines. Nothing has been drawn or written yet.
4. **`save`** creates the output folder, calls `atlas_build`, and prints where the atlas was saved.

Things worth knowing:

- PowerShell runs a program in the current folder only when it is given with its path, as `.\atlas-maker`, and
  `cmd` can be set up to do the same. To run it by its bare name from any folder, add its folder to the `PATH`.
- The name `atlas-maker` is written once in the code, as `CLI_NAME` in `src/cli/cli.h`. `cli.c` shows it in the
  usage text, `USAGE`, and `tools/build.c` names the file by it and tells the tests where the program is. To change
  the name, change `CLI_NAME`, make the build program again, then change the documents.
- A folder given in quotes must not end with `\`, as in `"C:\my pictures\"`: Windows hands `\"` to the program as
  a quote mark, so the two folders arrive joined or cut wrongly. The message then shows a `"` in the folder's name.
- `_wfullpath` is why a folder may be given with `/`, with `..`, or without its drive: Windows turns all of them
  into one form. An empty name, `""`, means the folder `atlas-maker` was started in.
- `cli_run` puts both outputs in the mode `_O_U8TEXT`. A console then shows every letter of a file name right, and a
  file or another program gets the text as UTF-8. After that only the wide functions, such as `wprintf` and
  `fwprintf`, may print: the narrow ones, such as `printf`, would stop the program.
- `fail` prints why to the error output and returns 1, the code `atlas-maker` ends with after any failure; that
  number is written nowhere else. `must` ends the program at once when memory has run out.
- `cli.c` frees no memory. On the command line the program runs once and ends, and Windows takes the memory back
  then.
- `plan` ends with `fflush`, so that its lines are shown before the atlas is created, also when they go to a file.
- `SHCreateDirectoryExW` creates the output folder together with any folder missing above it. What it returns is not
  checked: when the folder could not be created, `atlas_build` says that the file could not be written.
- `run` starts COM and Windows Imaging Component around `make_atlas`, as `gui_run` does around the window.
- On the command line `atlas-maker` cannot resize: its tile size is always the resolution of the images.

### Tests

The build program runs the tests every time, after it has compiled the code:

```
.\build.exe
```

GitHub runs them on every push and pull request; a green tick in the repository's **Actions** tab means they all
passed.

The tests are one program, `run_tests`. Each test is a small function that makes one check and returns whether it
held. `tests/test_layout.c` holds the tests of the grid, `tests/test_atlas.c` the tests that build an atlas from
the fixtures and read the WebP file back, `tests/test_cli.c` the tests that start `atlas-maker.exe`,
`tests/test_gui.c` the tests that use the window, and `tests/test_rules.c` the tests that read the code itself. Each
file lists its tests in a table at its end, in the order they run. `tests/run_tests.c` runs the five tables and
numbers the tests as they run, so a failure reads `Test 15 failed`, and [TESTS.md](TESTS.md) says what Test 15
checks. `tests/check.h` is shared by the six. The build program gives `run_tests` the project's folder, where it
finds the fixtures and the code, and the place of `atlas-maker.exe`.

The tests in `test_gui.c` open the window, hidden, and use it as the user would. `click` presses a button, found by
its label, unless the button is switched off; `tick` ticks a box, `type` writes in a field and `left_click` clicks a
line of the list. `shows` tells whether any control of the window shows a text. What the user would pick in a dialog
is said beforehand: `add(FIX_DATE, 4)` picks four fixtures, from `date.png` on, and presses **Add PNGs...**, and
`browse` picks the output file and presses **Browse...**. The three functions named `dialog_` at the top of the file
are the tests' own dialogs, as [The window](#the-window) says. Every test begins with `open_window`, which closes
the window of the test before it, so no test depends on another. The atlas is saved to `test_gui_out.webp`.

Test 35, the last in `test_cli.c`, starts `atlas-maker.exe` without folders, hidden, waits up to ten seconds for a
window of that program titled `Atlas Maker`, and closes it. A program that does not end by itself is stopped.

The tests in `test_rules.c` keep two rules that `check-rules.sh` cannot check. Test 59 fails when a code file under
`src`, `res`, `tests` or `tools` has a comment; it does not mind `//` inside quotes, as in a web address. Test 60
fails when a function is over 60 lines. It knows a function by its `{` and `}` standing alone at the start of a
line, as all the code here is written. Both name the file and the line. A new folder of code must be added to
`code_folders` at the top of `test_rules.c`.

The fixtures in `tests/data/` are 100 x 100 px, each of one colour: `apple.png` red, `Banana.png` green, `cherry.png`
blue and `date.png` yellow. `odd_50x50.png` is 50 x 50 px, for the tests of images that differ, and
`wide_16384x1.png` is 16384 x 1 px, one pixel wider than any atlas may be. Lossy WebP shifts colours a little, so a
colour passes when each channel is within 24 of the fixture's, `COLOR_SLACK`.

The tests of `atlas-maker` need folders to run it on, which they make each time they start, in the folder they are
run from; the build program runs them in `build`. `test_cli_in` gets copies of the four fixtures of 100 x 100 px and a
`notes.txt` that is no image, `test_cli_wide` the wide fixture, and `test_cli_empty` nothing. `atlas-maker` saves to
`test_cli_out`. For images that differ the tests give it `tests/data` itself.

When you add, change or remove a test, add or remove it in the table at the end of its file, and update `TESTS.md`:
the numbers follow the order of the tables: `layout_tests`, `atlas_tests`, `cli_tests`, `gui_tests`, then
`rules_tests`. See a new or changed test fail once, by breaking on purpose the code it protects.

GitHub also runs `.github/scripts/check-rules.sh`, which checks what a script can check without knowing the language of
the code: that no folder holds too many files, that no two files share a name, that no line or file of code is too long,
that the development log keeps its form, and that `TESTS.md` numbers its tests 1, 2, 3 and so on. Run it yourself before
you commit, from the project's folder:

```
bash .github/scripts/check-rules.sh
```

On Windows, run it in Git Bash. Each line says `ok`, `skip`, `todo` or `FAIL`, and every `FAIL` names the file and the
rule. A `todo` does not fail: it lists the placeholders, names in double braces, still to fill in from the template.

Most of accessibility cannot be tested. `.github/ACCESSIBILITY.md` lists every success criterion of WCAG 2.2 AA; those
marked **human verification required** you check yourself, by using the interface as the item says, whenever a change
touches what the item is about. Mark each `[x]` when it holds.

AI agents write code by `ub-mode`, which runs three tools that are not part of the project: crapper, which scores
each function by how complex it is and how much of it the tests run; dryer, which finds code written twice; and
mutator, which changes the code on purpose to see whether a test notices. They need Python 3.11 or newer; for C also
gcc and gcovr (`pip install gcovr`). To have them, clone them once next to the project's folder, in Git Bash:

```
cd ..
git clone https://github.com/cnordenb/crapper
git clone https://github.com/cnordenb/dryer
git clone https://github.com/cnordenb/mutator
```

The first run of each sets itself up. What they write in the project, `.metrics/` and `target/`, Git leaves out.
`AGENTS.md` lists the languages they work for.

crapper and mutator must be told how to build and test, since C has no usual way. Both hand their commands to
`cmd`. Give crapper this `--coverage-command`, in one line:

```
gcc -o build.exe tools/build.c && .\build.exe --coverage -O0
  && (if not exist target\coverage\c mkdir target\coverage\c)
  && gcovr --root . --filter src/ --delete --lcov target/coverage/c/lcov.info build
  && .\build.exe
```

`--coverage` makes the programs count the lines they run. `-O0` matters: in an optimised build the compiler folds
small functions into their callers, and they then look as if no test ran them. `gcovr` turns the counts into the
report that the tools read, and `--delete` clears the counts for the next time. The last `.\build.exe` puts the
ordinary programs back in `build`: a program built with `--coverage` must never be given to a user. The objects
made with `--coverage` keep a folder of their own in `build`, with their `.gcno` files, and do no harm. The build
program itself is not measured, so every function of
`tools/build.c` shows as run by no test, and neither are the dialogs in `dialogs.c`, which no test opens. crapper
scores the test files only when `--filter tests/` is added to the `gcovr` line and the files are named to it one by
one, as `tests/test_gui.c`.

Give mutator `--use-existing-coverage` once crapper has run, and this `--test-command`:

```
gcc -o build.exe tools/build.c && .\build.exe
```

Each of mutator's workers starts without a `build` folder, so each downloads and compiles libwebp once. mutator
leaves `tools/build.c` alone, since nothing measures it, unless it is given `--no-coverage` in the place of
`--use-existing-coverage`. crapper and dryer skip every folder named `build`, which is why the build program is the
file `tools/build.c` and does not live in a folder of that name.

### Rules for changing the code

`RULES.md` has the full list; the tests and `check-rules.sh` check most of it.

- No file over 400 lines of code, no function over 60, and no line over 120 characters.
- No folder over 7 files, except `documentation/DEVLOG/`; the main folder may hold 9.
- No two files with the same name, except `SKILL.md`.
- No comments in the code. Explain what needs explaining in this guide instead.
- `REQUIREMENTS.md` defines what the project does, and only the chief developer may change it.
- Record what you change, and why, in the last part of `documentation/DEVLOG/`, under the day's date, and list any
  decision in `DECISIONS.md`.
- Only humans commit. AI agents leave their work for a human to read, test and commit.
