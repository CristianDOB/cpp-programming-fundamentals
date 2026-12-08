# C++ Programming Fundamentals

Notes and exercises from the **Microsoft: C++ Programming Fundamentals** course.

## Prerequisites

- **Compiler:** `g++` (GCC)
- **Debugger (optional):** `gdb`

Check if `g++` is installed:

```bash
g++ --version
```

## How to Compile and Run

### Basic compilation

Compile a `.cpp` file into an executable and run it:

```bash
g++ modules/01-hello-world/hello_world.cpp -o modules/01-hello-world/hello_world.out
./modules/01-hello-world/hello_world.out
```

### Recommended compilation (with warnings and C++ standard)

```bash
g++ -std=c++17 -Wall -Wextra modules/01-hello-world/hello_world.cpp -o modules/01-hello-world/hello_world.out
```

Compile and run in a single command:

```bash
g++ -std=c++17 -Wall -Wextra modules/01-hello-world/hello_world.cpp -o modules/01-hello-world/hello_world.out && ./modules/01-hello-world/hello_world.out
```

### Compile with debug symbols (for `gdb` / VS Code debugging)

```bash
g++ -std=c++17 -Wall -Wextra -g modules/01-hello-world/hello_world.cpp -o modules/01-hello-world/hello_world.out
```

### Compile multiple `.cpp` files

```bash
g++ -std=c++17 -Wall -Wextra main.cpp helper.cpp -o app.out
./app.out
```

## Command Flags Explained

| Flag / Argument | Description |
| :--- | :--- |
| `g++` | GNU C++ compiler. |
| `-std=c++17` | Sets the C++ language standard to C++17 (you can also use `c++20`). |
| `-Wall` | Enables most common compiler warnings. |
| `-Wextra` | Enables additional helpful warnings not covered by `-Wall`. |
| `-g` | Includes debugging information for `gdb` and VS Code. |
| `-O2` | Enables compiler optimizations (useful for release builds, not debugging). |
| `-o <file>` | Specifies the output executable name (defaults to `a.out` if omitted). |
| `&&` | Runs the second command only if the compilation succeeds. |
| `./<file>` | Executes the compiled binary in the current path. |

> **Note:** Compiled `*.out` binaries are ignored by `.gitignore` and will not be tracked by Git.

## Running in VS Code

1. Open any `.cpp` file.
2. Click the **Play (Run C/C++ File)** button in the top-right corner, or press `F5` to debug.
3. If prompted for a compiler configuration, select **`C/C++: g++ build and debug active file`**.
