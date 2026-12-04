# so_long

## About

**so_long** is a small 2D game developed as part of the 42 School curriculum.

The goal of the project is to create a simple game using the MiniLibX graphics library, while learning about window management, textures, events, and basic game mechanics.

The player must collect all collectibles on the map and reach the exit to complete the game.

## Gameplay

- Move the player through the map.
- Collect all collectibles.
- Reach the exit to finish the game.
- Avoid walls and obstacles.
- The number of movements is displayed in the terminal.

## Controls

| Key | Action |
|---|---|
| `W` or `↑` | Move up |
| `A` or `←` | Move left |
| `S` or `↓` | Move down |
| `D` or `→` | Move right |
| `ESC` | Quit the game |

## Map Rules

The map must follow these rules:

- `1` represents a wall.
- `0` represents an empty space.
- `P` represents the player.
- `C` represents a collectible.
- `E` represents the exit.
- `X` represents the ennemy.

A valid map must:
- Be rectangular.
- Be surrounded by walls.
- Contain exactly one player.
- Contain exactly one exit.
- Contain at least one collectible.
- Have a valid path allowing the player to collect everything and reach the exit.

## Compilation

Clone the repository:

```bash
git clone <repository_url>
cd so_long
```

Compile the project:

```bash
make
```

## Usage

Run the game with a valid `.ber` map:

```bash
./so_long maps/map.ber
```

## Technologies

- C
- MiniLibX
- Makefile
- X11

## Project Objectives

- Learn graphical programming in C.
- Understand window and image management.
- Handle keyboard events.
- Parse and validate maps.
- Implement pathfinding to validate maps.
- Manage memory and prevent memory leaks.

## Author

me

