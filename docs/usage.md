# Usage Guide

`nkx` is the primary command-line interface for NekoCurX. 

## Commands

### `inspect`
Inspects the metadata of a cursor file.

```bash
nkx inspect cursor.cur
```
**Example Output:**
```
Inspecting cursor.cur...
Format: CUR
Frames: 1
Dimensions: 32x32
Animated: No
```

### `convert`
Converts a cursor file from one format to another.

```bash
nkx convert input.cur -o output.xcursor
```
Currently, NekoCurX automatically detects the input format via magic bytes and routes it appropriately. The output format is explicitly determined by the extension (though currently, only XCursor output is supported).

**Example Output:**
```
Successfully converted input.cur to output.xcursor
```

### `doctor`
Runs an environment check.

```bash
nkx doctor
```
