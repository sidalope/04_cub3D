*This project has been created as part of the 42 curriculum by aoneil, abisiani.*

# cub3D
#### A RayCaster with miniLibX

<br>

## Description

cub3D is a ray-casting project written in C using MiniLibX. It renders a
first-person 3D view from a `.cub` scene file.


## Instructions

Requirements (Linux, as listed in MiniLibX's README):

```sh
sudo apt-get install gcc make xorg libxext-dev libbsd-dev
```

Build the project (this also builds libft and MiniLibX):

```sh
make
```

Run it with a .cub scene file (detailed below):

```sh
./cub3D tests/maps/valid/subject_map.cub
```

Clean build files:

```sh
make clean
make fclean
make re
```

### Controls

| Key | Action |
|-----|--------|
| `W` `S` | Move forward / back |
| `A` `D` | Move left / right |
| `←` `→` | Turn left / right |
| `Esc` or the window's close button | Quit |

### Errors

If the arguments, the scene file or a texture are invalid, the program prints
`Error` followed by an explanation on stderr, and exits with status 1.


## Scene file format (.cub)

A `.cub` file describes a level. It has two parts: first six **configuration elements**, then a **map**, which must come last.

For example:
```
NO tests/textures/wolfenstein/grey_stone.xpm
SO tests/textures/wolfenstein/red_brick.xpm
WE tests/textures/wolfenstein/wood.xpm
EA tests/textures/wolfenstein/mossy.xpm

F 220,100,0
C 225,30,0

        1111111111111
        1000000000001
111111111011000001111
100000000011000001
11110111111111N01
11111111 11111111
```

### Elements

| Identifier | Meaning | Value |
|------------|---------|-------|
| `NO` | North wall texture | Path to an `.xpm` file |
| `SO` | South wall texture | Path to an `.xpm` file |
| `WE` | West wall texture | Path to an `.xpm` file |
| `EA` | East wall texture | Path to an `.xpm` file |
| `F` | Floor colour | `R,G,B` |
| `C` | Ceiling colour | `R,G,B` |

- Each identifier appears exactly once, in any order, before the map.
- Identifiers are upper case and must be followed by at least one space or tab, then the value.
- A line may start and end with spaces or tabs. Anything else after the value makes the line invalid.
- Blank lines are allowed between elements.

**Textures**
- One path per line, with no spaces in it, ending in `.xpm`.
- The path is relative to the directory you run `./cub3D` from, not to the `.cub` file.
- The file must be readable and a valid XPM (see [Texture files](#texture-files-xpm)).

**Colours**
- Three whole numbers from 0 to 255, separated by commas.
- Spaces or tabs may follow a comma, but not come before it.
- No `+` or `-` sign, and no leading zeros (`0` is fine, `007` is not).

| Valid | Invalid |
|-------|---------|
| `F 220,100,0` | `F 220 ,100,0` (space before a comma) |
| `F 220, 100, 0` | `F 220,100` (only two numbers) |
| `F    220,100,0` (several spaces) | `F 220,100,0,5` (four numbers) |
| | `F220,100,0` (no space after `F`) |

### Map

| Character | Meaning |
|-----------|---------|
| `1` | Wall |
| `0` | Empty floor |
| `N` `E` `S` `W` | Player start, facing north, east, south or west |
| space | Outside the map |

- The map is the last thing in the file. Blank lines may separate it from the elements.
- The map ends at the first blank line. Only blank lines may follow it.
- There is exactly one player start.
- The map is at least 3 rows by 3 columns.
- Tabs are not allowed in the map. Use spaces for the area outside it.
- Rows can have different lengths, and the map can be any shape. Shorter rows are treated as if padded with spaces.
- The map must be closed by walls: no empty floor (`0`) or player cell may touch a space or the edge of the map.


## Texture files (.xpm)

Textures are XPM3 images. cub3D checks each one before loading it, and accepts this format:

```c
/* XPM */
static char *example_xpm[] = {
"4 4 2 1",
"# c #202020",
". c #C0C0C0",
"####",
"#..#",
"#..#",
"####"
};
```

- Lines before the first `"` are ignored (here `/* XPM */` and `static char ...`).
- Each quoted string is on its own line, with no other lines between them (no comment lines such as `/* pixels */`).
- **Header** (first quoted string): `"<width> <height> <colours> <chars per pixel>"`.
  Four positive whole numbers, each at most 10000, and nothing else.
- **Colour lines**: exactly `<colours>` of them, each `"<key> c <colour>"`, where `<key>` is `<chars per pixel>` characters long.
  Use hex colours (`#RRGGBB`). Colour names shorter than four letters (e.g. `red`) are rejected, and names MiniLibX doesn't know are drawn black.
- **Pixel rows**: exactly `<height>` rows, each exactly `<width>` × `<chars per pixel>` characters between the quotes. Rows should only use keys defined in the colour lines.
- Nothing may follow the last row except the closing `};` (on the same line or the next).
- The pixel rows are built with keys, which in turn correspond to their colours. The pixel rows define an image drawn in keys where every key is represented by a pixel of its colour. See examples in `tests/textures/` for clarifications.


## Resources
- [Markdown guide](https://www.markdownguide.org/cheat-sheet/)
- [minilibx docs](https://harm-smits.github.io/42docs/libs/minilibx)
- [minilibx intro guide](https://gontjarow.github.io/MiniLibX/)
- [Lode's Computer Graphics Tutorial: Raycasting](https://lodev.org/cgtutor/raycasting.html)
- [Example maps and textures for testing](https://github.com/mcombeau/cub3D/tree/main/maps)


### AI usage
AI was used for:
- Drafting and updating README
- Collating MiniLibX documentation
- Project planning and tracking progress
- Writing test maps and invalid XPM files in `tests/`, the test scripts `tests/test_all.sh` and `tests/test_valgrind.sh`, and the valgrind suppression file `tests/mlx.supp`
