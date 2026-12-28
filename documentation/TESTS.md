# Tests

This project strives to have sensible testing. The goal is not to have 100% test coverage but to have tests which _sufficiently_ ensure the functional completeness, functional correctness, maintainability, and accessibility of Atlas Maker. For more guidelines on software quality and accessibility, see [ISO/IEC 25010:2011](https://cdn.standards.iteh.ai/samples/35733/2ca18b477b7845a5b8cae39d6de0c098/ISO-IEC-25010-2011.pdf), [ISO/IEC 25010:2023](https://cdn.standards.iteh.ai/samples/78176/13ff8ea97048443f99318920757df124/ISO-IEC-25010-2023.pdf) and [WCAG 2.2](https://www.w3.org/TR/WCAG22/).

This document lists each test, its purpose, and in which test file it resides. This document is an effort to mitigate redundant tests and ensure test quality. It is intended as an aid in the trouble-shooting of potential false positives.

Test descriptions must remain brief and parameters (eg. Purpose) may not exceed 120 characters. Tests are ordered in order of their execution.

The test report names each test by its number here, such as "Test 15 failed": a test's number is its place in the order
the tests run. So when a test is added, removed or moved, renumber this document to match.

<!--
Each test has an entry of this form, after the table of contents, in the order the tests run:

## Test N

### File residence:
`path/to/test_file`, lines 24-26

### Purpose:
Verify that ... (Req. 3, 4).

### Assertion expectation:
What must hold for the test to pass.
-->

## Table of contents per category

Functional completeness & correctness tests:

- [Test 1](#test-1): four images in a square grid
- [Test 2](#test-2): a square grid with an empty cell
- [Test 3](#test-3): squareness measured in pixels
- [Test 4](#test-4): more columns on a tie
- [Test 5](#test-5): the largest atlas allowed
- [Test 6](#test-6): no atlas wider than the limit
- [Test 7](#test-7): no atlas taller than the limit
- [Test 8](#test-8): resized height keeps the aspect ratio
- [Test 9](#test-9): resized height rounded to nearest
- [Test 10](#test-10): resized height at least 1
- [Test 11](#test-11): atlas order
- [Test 12](#test-12): the shared resolution
- [Test 13](#test-13): the differing image named
- [Test 14](#test-14): no atlas from an empty list
- [Test 15](#test-15): the saved atlas and its size
- [Test 16](#test-16): first image top left
- [Test 17](#test-17): second image top right
- [Test 18](#test-18): third image bottom left
- [Test 19](#test-19): fourth image bottom right
- [Test 20](#test-20): a resized atlas
- [Test 21](#test-21): a resized image fills its cell
- [Test 22](#test-22): an empty cell is transparent
- [Test 23](#test-23): no atlas from differing images
- [Test 24](#test-24): no file after a failure
- [Test 25](#test-25): every image of the input folder
- [Test 26](#test-26): the atlas in the output folder
- [Test 27](#test-27): the grid shown by atlas-maker
- [Test 28](#test-28): the tile size shown by atlas-maker
- [Test 29](#test-29): the atlas size shown by atlas-maker
- [Test 30](#test-30): the saved size shown by atlas-maker
- [Test 31](#test-31): the saved place shown by atlas-maker
- [Test 32](#test-32): the differing image shown by atlas-maker
- [Test 33](#test-33): no atlas from a folder without images
- [Test 34](#test-34): too large an atlas refused by atlas-maker
- [Test 35](#test-35): the window of atlas-maker
- [Test 36](#test-36): "Add PNGs..." adds the chosen images
- [Test 37](#test-37): images added to a list that holds images
- [Test 38](#test-38): no image added twice
- [Test 39](#test-39): file names in the list
- [Test 40](#test-40): the list in atlas order
- [Test 41](#test-41): an image selected by a left-click
- [Test 42](#test-42): "Remove" removes the selected image
- [Test 43](#test-43): "Clear" empties the list
- [Test 44](#test-44): the differing image named in the window
- [Test 45](#test-45): images resized to an entered width
- [Test 46](#test-46): no width below 1
- [Test 47](#test-47): no width above 16383
- [Test 48](#test-48): too large an atlas refused in the window
- [Test 49](#test-49): the output file chosen with "Browse..."
- [Test 50](#test-50): the grid shown in the window
- [Test 51](#test-51): the tile size shown in the window
- [Test 52](#test-52): the atlas size shown in the window
- [Test 53](#test-53): "Create atlas" unusable with an empty list
- [Test 54](#test-54): "Create atlas" unusable without an output file
- [Test 55](#test-55): "Create atlas" saves the atlas
- [Test 56](#test-56): the saved size shown in the window
- [Test 57](#test-57): the saved place shown in the window
- [Test 58](#test-58): a failure explained in the window

Accessibility tests:

Maintainability tests:

- [Test 59](#test-59): no comments in the code
- [Test 60](#test-60): no function over 60 lines

## Test 1

### File residence:
`tests/test_layout.c`, lines 18-21

### Purpose:
Verify that four square images make a grid of 2 columns and 2 rows (Req. 17).

### Assertion expectation:
`layout_compute(4, 100, 100)` succeeds with `cols` 2 and `rows` 2.

## Test 2

### File residence:
`tests/test_layout.c`, lines 23-26

### Purpose:
Verify that the grid closest to square is used even when it leaves a cell empty (Req. 17).

### Assertion expectation:
`layout_compute(3, 100, 100)` succeeds with `cols` 2 and `rows` 2.

## Test 3

### File residence:
`tests/test_layout.c`, lines 28-31

### Purpose:
Verify that closeness to square is measured in pixels, not in cells (Req. 17).

### Assertion expectation:
`layout_compute(2, 200, 100)` succeeds with `cols` 1 and `rows` 2.

## Test 4

### File residence:
`tests/test_layout.c`, lines 33-36

### Purpose:
Verify that of two grids equally close to square, the one with more columns is used (Req. 19).

### Assertion expectation:
`layout_compute(2, 100, 100)` succeeds with `cols` 2 and `rows` 1.

## Test 5

### File residence:
`tests/test_layout.c`, lines 38-41

### Purpose:
Verify that an atlas of exactly 16383 x 16383 px can be made (Req. 26, 27).

### Assertion expectation:
`layout_compute(1, 16383, 16383)` returns 0.

## Test 6

### File residence:
`tests/test_layout.c`, lines 43-46

### Purpose:
Verify that an atlas wider than 16383 px cannot be made (Req. 26).

### Assertion expectation:
`layout_compute(1, 16384, 1)` does not return 0.

## Test 7

### File residence:
`tests/test_layout.c`, lines 48-51

### Purpose:
Verify that an atlas taller than 16383 px cannot be made (Req. 27).

### Assertion expectation:
`layout_compute(1, 1, 16384)` does not return 0.

## Test 8

### File residence:
`tests/test_layout.c`, lines 53-56

### Purpose:
Verify that the height of a resized image follows the aspect ratio (Req. 23).

### Assertion expectation:
`layout_scaled_height(200, 100, 60)` is 30.

## Test 9

### File residence:
`tests/test_layout.c`, lines 58-61

### Purpose:
Verify that the height of a resized image is rounded to the nearest pixel (Req. 24).

### Assertion expectation:
`layout_scaled_height(3, 2, 4)` is 3, from 2.67.

## Test 10

### File residence:
`tests/test_layout.c`, lines 63-66

### Purpose:
Verify that the height of a resized image is never less than 1 px (Req. 25).

### Assertion expectation:
`layout_scaled_height(1000, 1, 10)` is 1.

## Test 11

### File residence:
`tests/test_atlas.c`, lines 97-104

### Purpose:
Verify that images are put in alphabetical order by file name, ignoring case (Req. 7).

### Assertion expectation:
`atlas_sort` turns date, Banana, apple, cherry into apple, Banana, cherry, date.

## Test 12

### File residence:
`tests/test_atlas.c`, lines 106-113

### Purpose:
Verify that the resolution shared by the images is found (Req. 16).

### Assertion expectation:
`atlas_inspect` of the four 100 x 100 fixtures returns 0 with width 100 and height 100.

## Test 13

### File residence:
`tests/test_atlas.c`, lines 115-123

### Purpose:
Verify that an image of another resolution is named to the user (Req. 9).

### Assertion expectation:
The message of `atlas_inspect` for all five fixtures contains `odd_50x50.png`.

## Test 14

### File residence:
`tests/test_atlas.c`, lines 125-132

### Purpose:
Verify that an empty input list cannot make an atlas (Req. 12).

### Assertion expectation:
`atlas_inspect` of 0 images returns -1.

## Test 15

### File residence:
`tests/test_atlas.c`, lines 134-137

### Purpose:
Verify that the atlas is saved as a WebP image of the size of its grid (Req. 17, 30).

### Assertion expectation:
The file written for four 100 x 100 fixtures decodes as WebP, 200 x 200 px.

## Test 16

### File residence:
`tests/test_atlas.c`, lines 139-142

### Purpose:
Verify that the first image in atlas order is drawn in the top left cell (Req. 14, 15).

### Assertion expectation:
Pixel (50, 50) of the 200 x 200 atlas has the red of `apple.png`, within 24 a channel.

## Test 17

### File residence:
`tests/test_atlas.c`, lines 144-147

### Purpose:
Verify that the second image in atlas order is drawn to the right of the first (Req. 15).

### Assertion expectation:
Pixel (150, 50) of the 200 x 200 atlas has the green of `Banana.png`, within 24 a channel.

## Test 18

### File residence:
`tests/test_atlas.c`, lines 149-152

### Purpose:
Verify that the image after a full row is drawn first in the next row (Req. 15).

### Assertion expectation:
Pixel (50, 150) of the 200 x 200 atlas has the blue of `cherry.png`, within 24 a channel.

## Test 19

### File residence:
`tests/test_atlas.c`, lines 154-157

### Purpose:
Verify that the last image in atlas order is drawn in the last cell (Req. 15).

### Assertion expectation:
Pixel (150, 150) of the 200 x 200 atlas has the yellow of `date.png`, within 24 a channel.

## Test 20

### File residence:
`tests/test_atlas.c`, lines 159-162

### Purpose:
Verify that images resized to a width of 60 make an atlas of resized cells (Req. 13, 21).

### Assertion expectation:
The file written for four fixtures at tile size 60 x 60 decodes as 120 x 120 px.

## Test 21

### File residence:
`tests/test_atlas.c`, lines 164-167

### Purpose:
Verify that a resized image is drawn at the tile size, to the edge of its cell (Req. 21).

### Assertion expectation:
Pixel (115, 115) of the 120 x 120 atlas has the yellow of `date.png`, within 24 a channel.

## Test 22

### File residence:
`tests/test_atlas.c`, lines 169-174

### Purpose:
Verify that a cell without an image is fully transparent (Req. 20).

### Assertion expectation:
Pixel (150, 150) of the atlas of three fixtures has alpha 0.

## Test 23

### File residence:
`tests/test_atlas.c`, lines 176-179

### Purpose:
Verify that no atlas is created from images of different resolutions (Req. 8).

### Assertion expectation:
`atlas_build` of all five fixtures returns -1.

## Test 24

### File residence:
`tests/test_atlas.c`, lines 181-186

### Purpose:
Verify that no output file is written when the atlas could not be created (Req. 42).

### Assertion expectation:
After the failed `atlas_build`, `test_atlas_never_written.webp` does not exist.

## Test 25

### File residence:
`tests/test_cli.c`, lines 52-55

### Purpose:
Verify that `atlas-maker` takes every image in the input folder into its input list at once (Req. 1).

### Assertion expectation:
`atlas-maker` on a folder of the four 100 x 100 fixtures and a `notes.txt` prints `Images: 4`.

## Test 26

### File residence:
`tests/test_cli.c`, lines 57-62

### Purpose:
Verify that `atlas-maker` saves the atlas in the output folder that the user chose (Req. 29, 30).

### Assertion expectation:
After `atlas-maker`, `test_cli_out\atlas.webp`, deleted before it ran, exists.

## Test 27

### File residence:
`tests/test_cli.c`, lines 64-67

### Purpose:
Verify that `atlas-maker` shows the columns and rows of the grid (Req. 34).

### Assertion expectation:
`atlas-maker` on a folder of the four 100 x 100 fixtures prints `Grid: 2 x 2`.

## Test 28

### File residence:
`tests/test_cli.c`, lines 69-72

### Purpose:
Verify that `atlas-maker` shows the tile size (Req. 35).

### Assertion expectation:
`atlas-maker` on a folder of the four 100 x 100 fixtures prints `Tile size: 100 x 100 px`.

## Test 29

### File residence:
`tests/test_cli.c`, lines 74-77

### Purpose:
Verify that `atlas-maker` shows the width and height of the atlas (Req. 36).

### Assertion expectation:
`atlas-maker` on a folder of the four 100 x 100 fixtures prints `Atlas: 200 x 200 px`.

## Test 30

### File residence:
`tests/test_cli.c`, lines 79-82

### Purpose:
Verify that `atlas-maker` shows the width and height of the atlas it created (Req. 39).

### Assertion expectation:
`atlas-maker` on a folder of the four 100 x 100 fixtures prints `Saved 200 x 200 px atlas`.

## Test 31

### File residence:
`tests/test_cli.c`, lines 84-90

### Purpose:
Verify that `atlas-maker` shows where the atlas was saved (Req. 40).

### Assertion expectation:
`atlas-maker` on a folder of the four 100 x 100 fixtures prints the full path of `test_cli_out\atlas.webp`.

## Test 32

### File residence:
`tests/test_cli.c`, lines 92-95

### Purpose:
Verify that `atlas-maker` names an image of another resolution to the user (Req. 9).

### Assertion expectation:
`atlas-maker` on `tests/data` prints `odd_50x50.png`.

## Test 33

### File residence:
`tests/test_cli.c`, lines 97-100

### Purpose:
Verify that `atlas-maker` says why an input folder without images makes no atlas (Req. 12, 41).

### Assertion expectation:
`atlas-maker` on an empty folder prints `No PNG images`.

## Test 34

### File residence:
`tests/test_cli.c`, lines 102-105

### Purpose:
Verify that `atlas-maker` says so when the atlas would be too large to create (Req. 28).

### Assertion expectation:
`atlas-maker` on a folder of the 16384 x 1 fixture prints `too large`.

## Test 35

### File residence:
`tests/test_cli.c`, lines 132-150

### Purpose:
Verify that `atlas-maker`, started without folders, opens the one window of the app (Req. 0).

### Assertion expectation:
A window titled `Atlas Maker` of the started program is found within 10 seconds.

## Test 36

### File residence:
`tests/test_gui.c`, lines 150-154

### Purpose:
Verify that "Add PNGs..." adds every image the user chose in its dialog, several at once (Req. 1, 43).

### Assertion expectation:
After four fixtures are chosen with "Add PNGs...", the list of the window holds 4 lines.

## Test 37

### File residence:
`tests/test_gui.c`, lines 156-162

### Purpose:
Verify that images can be added to an input list that already holds images (Req. 2).

### Assertion expectation:
After two fixtures are added and then a third, the list of the window holds 3 lines.

## Test 38

### File residence:
`tests/test_gui.c`, lines 164-170

### Purpose:
Verify that an image already in the input list is not added a second time (Req. 3).

### Assertion expectation:
After `date.png` and `Banana.png` are added and then `date.png` again, the list holds 2 lines.

## Test 39

### File residence:
`tests/test_gui.c`, lines 172-177

### Purpose:
Verify that the list of the window shows an image by its file name (Req. 6, 44).

### Assertion expectation:
After `cherry.png` is added by its whole path, the first line of the list reads `cherry.png`.

## Test 40

### File residence:
`tests/test_gui.c`, lines 179-183

### Purpose:
Verify that the list of the window is kept in atlas order (Req. 7).

### Assertion expectation:
After date, Banana, apple and cherry are added in that order, the first line reads `apple.png`.

## Test 41

### File residence:
`tests/test_gui.c`, lines 185-190

### Purpose:
Verify that a left-click on an image in the list selects it (Req. 45).

### Assertion expectation:
After a left-click on the second line of the list, the list reports that line as selected.

## Test 42

### File residence:
`tests/test_gui.c`, lines 192-198

### Purpose:
Verify that "Remove" takes the selected image out of the input list (Req. 4, 46).

### Assertion expectation:
With four fixtures listed and `apple.png` selected, after "Remove" the first line reads `Banana.png`.

## Test 43

### File residence:
`tests/test_gui.c`, lines 200-205

### Purpose:
Verify that "Clear" removes every image from the input list (Req. 5, 47).

### Assertion expectation:
With four fixtures listed, after "Clear" the list of the window holds 0 lines.

## Test 44

### File residence:
`tests/test_gui.c`, lines 207-212

### Purpose:
Verify that the window names an image whose resolution differs from that of the others (Req. 9).

### Assertion expectation:
With `cherry.png` and `odd_50x50.png` listed, the window shows `odd_50x50.png is 50 x 50 px`.

## Test 45

### File residence:
`tests/test_gui.c`, lines 214-218

### Purpose:
Verify that ticking "Resize each image to width:" lets the user enter the width of the tiles (Req. 21, 48).

### Assertion expectation:
With four fixtures, the box ticked and `60` typed in the width field, the window shows `60 x 60 px tiles`.

## Test 46

### File residence:
`tests/test_gui.c`, lines 220-224

### Purpose:
Verify that a width below 1 is not accepted (Req. 22).

### Assertion expectation:
With the box ticked and `0` typed in the width field, the window shows `Enter a width from 1 to 16383 px.`

## Test 47

### File residence:
`tests/test_gui.c`, lines 226-230

### Purpose:
Verify that a width above 16383 is not accepted (Req. 22).

### Assertion expectation:
With the box ticked and `16384` typed in the width field, the window shows `Enter a width from 1 to 16383 px.`

## Test 48

### File residence:
`tests/test_gui.c`, lines 232-237

### Purpose:
Prevent the window from asking for a width when an image is too wide for any atlas (Req. 28).

### Assertion expectation:
With the 16384 x 1 fixture listed and the box not ticked, the window shows `Too large`.

## Test 49

### File residence:
`tests/test_gui.c`, lines 239-244

### Purpose:
Verify that "Browse..." lets the user choose the output file, which the window then shows (Req. 29, 49).

### Assertion expectation:
After `test_gui_out.webp` is chosen with "Browse...", a field of the window shows `test_gui_out.webp`.

## Test 50

### File residence:
`tests/test_gui.c`, lines 246-250

### Purpose:
Verify that the window shows the columns and rows of the grid before the atlas is created (Req. 34).

### Assertion expectation:
With four fixtures listed, the window shows `2 x 2 grid`.

## Test 51

### File residence:
`tests/test_gui.c`, lines 252-256

### Purpose:
Verify that the window shows the tile size before the atlas is created (Req. 35).

### Assertion expectation:
With four fixtures listed, the window shows `100 x 100 px tiles`.

## Test 52

### File residence:
`tests/test_gui.c`, lines 258-262

### Purpose:
Verify that the window shows the width and height of the atlas before it is created (Req. 36).

### Assertion expectation:
With four fixtures listed, the window shows `= 200 x 200 px`.

## Test 53

### File residence:
`tests/test_gui.c`, lines 264-269

### Purpose:
Verify that "Create atlas" is not usable while the input list is empty (Req. 12, 37).

### Assertion expectation:
With an output file chosen and no image listed, the button "Create atlas" is disabled.

## Test 54

### File residence:
`tests/test_gui.c`, lines 271-275

### Purpose:
Verify that "Create atlas" is not usable while no output file is chosen (Req. 38).

### Assertion expectation:
With four fixtures listed and no output file chosen, the button "Create atlas" is disabled.

## Test 55

### File residence:
`tests/test_gui.c`, lines 277-282

### Purpose:
Verify that "Create atlas" saves the atlas to the output file that the user chose (Req. 30, 50).

### Assertion expectation:
With four fixtures and `test_gui_out.webp` chosen, after "Create atlas" that file, deleted before, exists.

## Test 56

### File residence:
`tests/test_gui.c`, lines 284-288

### Purpose:
Verify that the window shows the width and height of the atlas it created (Req. 39).

### Assertion expectation:
After "Create atlas" with four fixtures, the window shows `Saved 200 x 200 px atlas`.

## Test 57

### File residence:
`tests/test_gui.c`, lines 290-294

### Purpose:
Verify that the window shows where the atlas was saved (Req. 40).

### Assertion expectation:
After "Create atlas", the window shows `atlas to test_gui_out.webp`.

## Test 58

### File residence:
`tests/test_gui.c`, lines 296-300

### Purpose:
Verify that the window says why when the atlas could not be created (Req. 41).

### Assertion expectation:
With an output file in a folder that does not exist, the error dialog reads `Could not write` and its path.

## Test 59

### File residence:
`tests/test_rules.c`, lines 105-108

### Purpose:
Enforce that the code has no comments (Rule 10).

### Assertion expectation:
No code file under `src`, `res`, `tests` or `tools` has a comment outside quotes.

## Test 60

### File residence:
`tests/test_rules.c`, lines 110-113

### Purpose:
Enforce that no function is over 60 lines of code (Rule 11).

### Assertion expectation:
In no code file under `src`, `res`, `tests` or `tools` do over 60 lines that are not blank end at a `}` in column 1.
