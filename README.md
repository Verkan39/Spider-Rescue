# Spider Rescue

Spider Rescue is a fast-paced 2D action game built in C++ using the SDL2 library. You play as Spider-Man, tasked with defending the city by shooting webs at falling hazards like bombs and drones. Don't let them reach the ground!

## Features

- **Dynamic Hazards**: Face multiple types of enemies, such as Bombs and Drones, each with their own unique behaviors and point values, implemented using Object-Oriented principles like inheritance and polymorphism.
- **Dynamic Difficulty**: The game gets progressively harder! The spawn rate of hazards increases the longer you survive.
- **Floating Visual Feedback**: Beautiful floating text animations appear whenever you score points or lose a life.
- **High Score Tracking**: The game tracks your "Max Score" across your current session, giving you a target to beat!
- **Cooldown Mechanic**: A 15-second penalty cooldown on the Game Over screen forces you to catch your breath before jumping into another round.

## Controls

- **Left / Right Arrow Keys**: Move your character left and right.
- **Spacebar**: Shoot a web.
- **R or Space**: Restart the game (available after the 15-second cooldown on the Game Over screen).

## Prerequisites

To build and run this game, you will need to install the following dependencies on your system:
- A C++ compiler (supporting C++17 or later)
- CMake
- SDL2 (`libsdl2-dev`)
- SDL2_image (`libsdl2-image-dev`)
- SDL2_ttf (`libsdl2-ttf-dev`)

### Installing Dependencies (Ubuntu/Debian)
```bash
sudo apt update
sudo apt install build-essential cmake libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev
```

## How to Build and Run

Follow these steps to compile and play the game:

1. **Navigate into the project directory**:
   ```bash
   cd "Spider Rescue"
   ```

2. **Create a build directory and run CMake**:
   ```bash
   mkdir build
   cd build
   cmake ..
   ```

3. **Compile the game**:
   ```bash
   cmake --build .
   ```

4. **Run the executable**:
   ```bash
   ./SpiderRescue
   ```

## Enjoy the game!
Can you beat your own high score? Good luck and have fun!
