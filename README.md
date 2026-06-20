# NekoCurX

NekoCurX is a modern, lightweight C++20 command-line toolkit for working with cursor files and cursor themes.

It is designed as a small, reliable, and maintainable systems tool built for correctness, simplicity, and high performance.

## Features
- **Format Agnostic**: Inspect and convert between cursor formats.
- **High Performance**: Memory-safe binary parsers with zero overhead.
- **Cross-Platform**: Support for XCursor (Linux) and Windows CUR (static cursors).
- **Minimal Dependencies**: Requires only a C++20 compiler and CMake.

## Quick Start
```bash
git clone https://github.com/nekocurx/nekocurx.git
cd nekocurx
cmake -B build -S .
cmake --build build
./build/nkx --help

# Inspect a Windows cursor
./build/nkx inspect cursor.cur

# Convert Windows to Linux
./build/nkx convert cursor.cur -o output.xcursor
```

## Documentation
- [Usage Guide](docs/usage.md)
- [Architecture](docs/architecture.md)
- [Formats](docs/formats.md)

## Contributing
Please refer to [CONTRIBUTING.md](CONTRIBUTING.md) for workflow and coding guidelines.