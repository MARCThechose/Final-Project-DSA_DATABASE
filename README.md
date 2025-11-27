# Container Inventory System

A simple C++ desktop application for managing container inventory using ImGui and GLFW.

## Overview

This application manages container data using a binary search tree for storage and search, with undo functionality via a stack. Data is persisted to a `.cvm` file.

## Dependencies

- GLFW 3.3+
- Dear ImGui
- OpenGL 3.3+
- CMake 3.10+

## Project Structure

```
├── src/
│   ├── InventoryData.h      # Data structures
│   ├── InventoryManager.h   # Inventory management
│   ├── main.cpp             # Main application GUI
│   └── Application.cpp      # Application entry point
├── external/
│   ├── glfw/                # Window management
│   └── imgui/               # GUI library
├── data.cvm                 # Container data file
└── CMakeLists.txt           # Build configuration
```

## Build Instructions

```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

## Data File

The application creates and updates `data.cvm` automatically. Format: `barcode|origin|contents`

## Usage

Run the built executable. Add containers, search by barcode, undo actions, and view all items in a table. Press ESC to exit.