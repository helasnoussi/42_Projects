
*This project has been created as part of the 42 curriculum by helsnous, mapodevi*

# cub3D

A minimal 3D engine in C based on **raycasting** (inspired by Wolfenstein 3D), built as part of the 42 curriculum.

## 🧾 Description

`cub3D` is a small first-person 3D engine written in C using the raycasting technique.
The goal of this graphic design project is to create a 3D game similar to Wolfenstein 3D and other 3D games from this era. Like so_long, it is a project to improve our skills in windows, colors, events, fill shapes, etc.. by using miniLibX (mlx) (but in 3D this time !!). From a 2D map, the program renders a pseudo-3D environment, supports player movement, camera rotation, textured walls, and configurable floor/ceiling colors.

Our program will take a map with the .cub extension as an argument and display its content (with walls, floor, etc..) in a window. It must be able to set the floor and ceiling colors to two different ones.

With the help of mlx, it should display the map in a window and follow those rules :

    The left and right arrow keys of the keyboard must allow you to look left and right in the maze.
    The WASD keys must allow you to move the point of view through the maze.
    Pressing ESC must close the window and quit the program cleanly.
    Clicking on the red cross on the window’s frame must close the window and quit the program cleanly.

The program should not start if the map doesn't follow those rules :

    It must be composed of 6 possible characters : 0 for an empty space, 1 for a wall, and N,S,E or W for the player’s start position and spawning orientation (so, 3 characters are needed for the map to work).
    The map must be closed/surrounded by walls, if not the program must return an error.
    Except for the map content, each type of element can be separated by one or more empty lines.
    Except for the map content which always has to be the last, each type of element can be set in any order in the file.
    Except for the map, each type of information from an element can be separated by one or more spaces.
    The map must be parsed as it looks in the file. Spaces are a valid part of the map and are up to you to handle. You must be able to parse any kind of map, as long as it respects the rules of the map.
    Except for the map, each element must begin with its type identifier (composed by one or two characters), followed by its specific information in a strict order.

## Instructions

This section contains the relevant information for installation, compilation, and execution.

### Installation

```bash
git clone <repo-url> cub3D
cd cub3D
```

### Compilation

```bash
make clean
make fclean
make re
```

### Execution

```bash
./cub3D <maps/[map_name].cub>
```

## Program Behavior
The program will display a window with the contents of the map, and you'll be able to navigate in the game with WASD and left and right arrow keys.

## Resources

### Classic references

- Lode Vandevenne, [*Raycasting Tutorial*](https://lodev.org/cgtutor/raycasting.html)
- [@ShreddedNerd](https://www.youtube.com/@ShreddedNerd): Make Your Own Raycaster
- Harm-Smits, [*42 MiniLibX docs*](https://harm-smits.github.io/42docs/libs/minilibx)

### AI usage disclosure

AI assistance was used for documentation and workflow support:

- drafting and refining README sections and wording
- helping break down tasks for team organization/planning
- suggesting non-project-specific explanations (e.g., Markdown usage)
