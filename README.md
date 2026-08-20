# Conway's Game of Life 

A terminal-based implementation of John Conway's famous cellular automaton, written in C using the `ncurses` library. Watch patterns evolve, collide, and stabilize directly in your command line.

---

## Features

- **Smooth animation:** Utilizes `ncurses` for flicker-free rendering at high speeds.
- **Toroidal world (Wraparound):** The grid has no edges. Patterns exiting on the right reappear on the left, and those exiting at the bottom reappear at the top.
- **Interactive speed control:**
    - Press `A` or `a` to increase simulation speed (decrease delay).
    - Press `Z` or `z` to decrease simulation speed (increase delay).
- **Graceful exit:** Press `Spacebar` to quit the application cleanly.
- **Pattern friendly:** Designed to work seamlessly with external pattern files (`.cells`, `.rle`) placed in a dedicated `/patterns` directory.

---

## Dependencies & Compilation

This project requires the `ncurses` development library.

### On Debian/Ubuntu:

bash

```python
sudo apt-get install libncurses5-dev libncursesw5-dev
```

### On Fedora/RHEL:

bash

```python
sudo dnf install ncurses-devel
```

### On macOS (using Homebrew):

bash

```python
brew install ncurses
```

### Compile the program:

Navigate to the source code directory and run:

bash

```python
gcc life.c -o life -lncurses
```

_Note: If you installed ncurses manually to a non-standard path, you may need to specify include paths (e.g., `-I/usr/local/include`) and library paths._

---

## How to Run

The game reads initial configurations from standard input (`stdin`). You can launch it by redirecting one of the provided pattern files:

bash

```python
./life < ./patterns/glider_gun.cells
```

Alternatively, you can use pipes or here-doc strings to define custom starting grids:

bash

```python
echo "010\n001\n111" | ./life
```

### Controls (while running)

|Key|Action|
|---|---|
|`A` / `a`|Increase simulation speed|
|`Z` / `z`|Decrease simulation speed|
|`Spacebar`|Exit the program|

The current speed level is displayed below the main grid as `Speed: N`.

---

## Pattern Files

Patterns are stored as plain text files inside the `patterns/` directory. They follow a simple format:

- Each file represents a fixed-size grid matching your screen dimensions (`WIDTH` x `HEIGHT`).
- Use character `1` for an alive cell.
- Use character `0` for a dead cell.
- All other characters (including spaces and newlines) are ignored by the parser but help keep the file readable.

### Included starter patterns:

- **glider_gun.cells:** A classic Gosper Glider Gun that generates an endless stream of gliders.
- **pulsar.cells:** A highly stable oscillator with a period of 3.
- **diehard.cells:** A small methuselah pattern that takes many generations to stabilize or vanish.
- **acorn.cells:** Another famous methuselah known for producing complex behavior from just 7 cells.

You can easily create your own designs by creating a new text file within these bounds and piping it into the executable.

---

## Code Structure Overview

|File / Function|Purpose|
|---|---|
|`main()`|Entry point; delegates execution to `game_loop()`.|
|`game_loop()`|Initializes graphics via `graphics()`, loads the field, handles the main event loop, key polling, timing (`napms`), and cleanup (`endwin`).|
|`init_field()`|Reads raw bytes from `stdin` and populates the initial state array. Treats '1' as live ('0') and '0' as dead (' ').|
|`graphics()`|Configures the `ncurses` environment: disables cursor, echo, enables non-blocking input and arrow keys.|
|`draw()`|Renders the entire field onto the terminal using `mvaddch` and prints the status bar with current speed settings.|
|`count_neighbors()`|Calculates the number of living neighbors for any given cell. Implements toroidal wrapping logic using modulo arithmetic.|
|`update_field()`|Applies the four rules of Conway's Game of Life to generate the next generation based on neighbor counts. Uses a temporary buffer to prevent update-order bugs.|
|`change_delay()`|Adjusts the global frame delay variable based on user input, clamping values between `MIN_DELAY` and `MAX_DELAY`.|

---

## Customization

To change the size of the universe, edit the macros at the top of `life.c`:

```c
#define WIDTH 80      // Horizontal resolution
#define HEIGHT 25     // Vertical resolution
```

If you modify these values, ensure your pattern files match the new dimensions exactly, otherwise they will be truncated or misaligned during loading.

---

## License

Public domain / feel free to tinker.