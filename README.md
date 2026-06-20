# NekoCurX

NekoCurX is a modern C++20 command-line tool that converts Windows cursor themes into Linux cursor themes and vice versa. It is built as a reliable, user-focused tool designed to solve real cursor theme migration workflows.

## Features

- **Automated Theme Conversion**: Convert entire Windows cursor directories (containing `.inf`, `.ani`, and `.cur` files) directly into X11-compatible Linux themes in a single command.
- **Animation Support**: Full support for extracting and transcoding Windows Animated Cursors (`.ani`) into Linux XCursor animations with precise timing.
- **Semantic Mapping**: Automatically maps standard Windows cursor roles (e.g., `pointer`, `busy`, `cross`) to their Linux XCursor equivalents (e.g., `left_ptr`, `wait`, `cross`).
- **Instant Deployment**: Includes a built-in installer to instantly deploy generated themes to your local `~/.local/share/icons/` directory.

## Installation

NekoCurX is built from source using CMake and a C++20 compatible compiler.

```bash
git clone https://github.com/nekocurx/nekocurx.git
cd nekocurx
cmake -B build
cmake --build build
```
See [installation.md](docs/installation.md) for full details.

## Quick Start

Convert and install a Windows theme:

```bash
# 1. Convert the theme (reads install.inf and outputs to ./dist)
./build/nkx theme "./Windows Theme"

# 2. Install the converted theme directly into your desktop environment
./build/nkx install "./dist/Windows Theme"
```

## Current Status

NekoCurX is currently fully capable of migrating standard Windows themes to Linux.

**Working**:
- Scanning Windows Theme directories
- Parsing `install.inf` mappings
- Decoding `.cur` static cursors
- Decoding `.ani` animated cursors
- X11 `index.theme` generation
- Local XDG deployment (`nkx install`)

**Planned**:
- Converting Linux themes back to Windows `.inf`/`.ani` format.
- XCursor symlink generation.

## Documentation

- [Installation](docs/installation.md)
- [Usage Guide](docs/usage.md)
- [Architecture](docs/architecture.md)
- [Formats](docs/formats.md)
- [Troubleshooting](docs/troubleshooting.md)