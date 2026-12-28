[![GitHub last commit](https://img.shields.io/github/last-commit/cnordenb/atlas-maker)](#)
[![language](https://img.shields.io/badge/language-C-555555)](#)
[![license](https://img.shields.io/badge/license-MIT-007FFF)](LICENSE)
[![testing](https://img.shields.io/badge/testing-yes-C3FF00)](documentation/TESTS.md)
[![maintainable](https://img.shields.io/badge/maintainable-yes-00FF72)](documentation/MAINTAINER.md)

# Atlas Maker

A Windows app that packs PNG images of one resolution into a single atlas, saved as lossy WebP at quality 90.

![screenshot of Atlas Maker](image.png)

## But why?
Smaller website is faster for your users and easier on the planet.

## Usage

Double-click `atlas-maker.exe` to open the window.

1. **Add PNGs...** (repeat to add more). The list shows the atlas order: alphabetical by file name, ignoring case,
   placed left to right and row by row. **Remove** and **Clear** edit the list.
2. All images must share one resolution; otherwise the app names the file that differs.
3. Optionally tick **Resize each image to width** and enter a width. The height follows the original aspect ratio,
   so four 100 x 100 images resized to 60 make a 120 x 120 atlas.
4. **Browse...** for the output file, then **Create atlas**.

The grid is the one whose atlas is closest to square (four 100 x 100 images make 200 x 200). Ties go to fewer
empty cells, then to the wider grid. Empty cells are transparent. WebP limits an atlas to 16383 x 16383 px.

### From the command line

Given two folders, the same program makes the atlas without the window:

```
atlas-maker [input_directory] [output_directory]
```

Windows finds `atlas-maker` by that name only when the folder that holds `atlas-maker.exe` is in the `PATH`.
Otherwise it answers that `'atlas-maker' is not recognized`: write the file's whole path instead, such as
`C:\tools\atlas-maker.exe`, or `.\atlas-maker` in its own folder.

For example, `atlas-maker "C:\Users\me\Pictures\png_files" "C:\Users\me\Pictures\webp_atlas"` packs every PNG image
in `png_files` into `webp_atlas\atlas.webp`, and prints the grid, the tile size, the size of the atlas and where it
was saved. The output folder is created if it is not there, and an `atlas.webp` already in it is replaced. The images
are not resized. When no atlas can be made, `atlas-maker` prints why and ends with code 1.

Do not end a folder in quotes with `\`: Windows reads `\"` as a quote mark, not as the end of the folder.

Atlas Maker is a single file, `atlas-maker.exe`, which needs only what ships with Windows 10 and 11. On Windows 10,
and on Windows 11 before version 24H2, a console window shows for a moment when it is double-clicked.

## Compilation

1. Install [MinGW-w64](https://www.mingw-w64.org/).
2. Add gcc to PATH in system environment variables.
3. In the project's folder, make the build program (the first time only):  
   `gcc -o build.exe tools/build.c`
4. Run it: `.\build.exe`. It downloads libwebp (the first time only), compiles the code, runs the tests and leaves
   the binary at `build\atlas-maker.exe`.
5. To run it as `atlas-maker` from any folder, add the project's `build` folder to PATH too, and open a new
   terminal.

## Contributing

Anyone is welcome to open an [issue](https://github.com/cnordenb/atlas-maker/issues) to submit a bug report or suggest a new feature. Alternatively, you may fork or copy the repository and take it in any direction you wish.

If you wish to contribute work into this repository, please consult [CONTRIBUTING.md](.github/CONTRIBUTING.md) before any commits or pull requests.

## Maintaining

To keep Atlas Maker working and up to date, see [MAINTAINER.md](documentation/MAINTAINER.md).

## Acknowledgements

Development of Atlas Maker was accelerated with Claude Opus 5.5 and Claude Fable 5.2.
