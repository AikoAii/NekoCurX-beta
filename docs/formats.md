# Supported Formats

## XCursor (Linux)
- **Header**: Magic bytes `Xcur`, header size, version, and Table of Contents (TOC) size.
- **TOC**: Specifies chunk types (e.g., Image chunks), subtypes (Nominal size), and byte offsets.
- **Image Chunks**: Dimensions, hotspot coordinates, animation delay, and ARGB pixels stored sequentially.

## Windows Cursors
*(To be implemented)*
- **CUR**: Static cursors utilizing DIB headers.
- **ANI**: Animated cursors utilizing RIFF containers.
