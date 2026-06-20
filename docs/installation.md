# Installation

NekoCurX is currently distributed as source code and requires compiling locally via CMake.

## Prerequisites

- **C++20 Compiler**: GCC 10+, Clang 10+, or MSVC 19.29+.
- **CMake**: Version 3.20 or newer.

NekoCurX is written natively in standard C++ and requires **zero external library dependencies** (no libpng, no Qt, no GTK).

## Building from Source

1. Clone the repository:
   ```bash
   git clone https://github.com/nekocurx/nekocurx.git
   cd nekocurx
   ```

2. Generate the build files:
   ```bash
   cmake -B build
   ```

3. Compile the toolkit:
   ```bash
   cmake --build build
   ```

4. Verify the executable:
   ```bash
   ./build/nkx --help
   ```

## Adding to PATH (Optional)

If you intend to use `nkx` frequently, you can copy the binary to your local bin directory:

```bash
cp ./build/nkx ~/.local/bin/nkx
```

Ensure `~/.local/bin` is in your shell's `$PATH`.
