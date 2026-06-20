# Supported Formats

## XCursor (Linux)
- **Header**: Magic bytes `Xcur`, header size, version, and Table of Contents (TOC) size.
- **TOC**: Specifies chunk types (e.g., Image chunks), subtypes (Nominal size), and byte offsets.
- **Image Chunks**: Dimensions, hotspot coordinates, animation delay, and ARGB pixels stored sequentially.

## Windows Cursors
- **CUR**: Supported. Extracts metadata and decodes 32-bit Device Independent Bitmap (DIB) XOR bitmasks. (PNG payload not yet supported).
- **ANI**: Supported. Fully decodes RIFF/ACON containers, extracts embedded `icon` payloads (routing them to the `CURParser`), and applies `seq` (Sequence) and `rate` configuration for accurate animation playback.
