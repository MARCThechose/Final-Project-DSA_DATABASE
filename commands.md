# Build and Run Instructions

The requested features using a Tree, Queue, and Stack have been implemented.

- **Tree:** A client-side BST cache is now active.
- **Queue:** The search function now uses a BFS with a queue.
- **Stack:** An "Undo" button has been added to the inventory section for add/delete operations.

Please follow these steps to build and test the new features.

1.  **Navigate to the build directory (if it exists, otherwise create it):**
    ```bash
    mkdir -p build
    cd build
    ```

2.  **Configure the project with CMake:**
    ```bash
    cmake ..
    ```

3.  **Re-build the application:**
    ```bash
    cmake --build . --config Release
    ```

4.  **Run the executable:**
    ```bash
    ./ContainerInventorySystem
    ```





You can now test the search functionality (which uses the Tree and Queue) and the new "Undo" button (which uses the Stack).