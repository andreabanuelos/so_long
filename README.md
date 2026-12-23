# so_long

![42](https://img.shields.io/badge/42-Urduliz-000000)
![C](https://img.shields.io/badge/C-99-A8B9CC)
![MiniLibX](https://img.shields.io/badge/graphics-MiniLibX-555555)

A small **2D top-down game** made with MiniLibX, the 42 graphics library.
Collect every star, then reach the exit — in as few moves as you can.

<p align="center"><img src="docs/map.png" alt="A so_long map" width="760"></p>
<p align="center"><sub>One of the included maps, drawn with the game's own sprites.</sub></p>

## Features

- Loads the map from a `.ber` file and checks it: rectangular, closed by walls,
  exactly one player and one exit, at least one collectible, only valid characters.
- **Flood fill** path check: the game refuses maps where a collectible or the exit can't be reached.
- `W` `A` `S` `D` to move, `Esc` or the window's close button to quit (all memory freed).
- The move counter is printed in the terminal.

## Map format

```
1111111
1P0C0E1
1111111
```

| Char | Meaning |
| --- | --- |
| `1` | wall |
| `0` | floor |
| `P` | player start |
| `C` | collectible |
| `E` | exit |

## Build and run (Linux)

The game uses the Linux version of MiniLibX, which is not included in this repo:

```bash
sudo apt install libx11-dev libxext-dev zlib1g-dev
git clone https://github.com/42Paris/minilibx-linux.git
make
./so_long maps/map.ber
```

Compiled with `-Wall -Wextra -Werror` and written following the 42 Norm.
