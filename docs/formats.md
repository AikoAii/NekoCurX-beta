# Supported Formats

## XCursor (Linux)
- **Header**: Magic bytes `Xcur`, header size, version, and Table of Contents (TOC) size.
- **TOC**: Specifies chunk types (e.g., Image chunks), subtypes (Nominal size), and byte offsets.
- **Image Chunks**: Dimensions, hotspot coordinates, animation delay, and ARGB pixels stored sequentially.
- **index.theme**: X11 metadata file generated automatically during theme construction.

## Windows Cursors
- **install.inf**: Supported. Parsed line-by-line to extract the semantic string mappings connecting logical cursor roles (e.g., `pointer`) to physical assets (e.g., `arrow.cur`).
- **CUR**: Supported. Extracts metadata and decodes 32-bit Device Independent Bitmap (DIB) XOR bitmasks. *(Note: PNG-compressed payloads are not yet supported)*.
- **ANI**: Supported. Fully decodes RIFF/ACON containers, extracts embedded `icon` payloads (routing them to the `CURParser`), and applies `seq` (Sequence) and `rate` configuration for accurate multi-frame animation playback.
