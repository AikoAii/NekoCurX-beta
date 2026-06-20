# Architecture

NekoCurX relies on explicit layer separation to remain format-agnostic and maintainable.

## Core Pipeline (Theme Conversion)

The primary data-flow of NekoCurX follows this exact sequential pipeline:

```text
Theme Folder -> Theme Scanner -> INF Parser -> Theme Mapper -> ANI/CUR Parsers -> Internal Models -> XCursor Writer -> Theme Builder -> Output Theme -> Theme Installer
```

## Domains

1. **Core**: Internal representation models (`Image`, `CursorFrame`, `Cursor`). These never encode file format specifics. They act as the universal bridge between Parsers and Writers.
2. **IO**: High-performance binary reading/writing (`BufferReader`, `file.hpp`). Handles endianness safely.
3. **Parser**: Translates binary data formats into Core models (e.g., `ANIParser`, `CURParser`).
4. **Writer**: Translates Core models into physical binary files (e.g., `XCursorWriter`).
5. **Theme**: Orchestrates the overarching conversion pipeline. Contains the `INFParser` (metadata), `Mapper` (alias translation), `ThemeBuilder` (directory layout construction), and `ThemeInstaller` (OS deployment).
6. **CLI**: Thin wrapper routing terminal commands (`nkx theme`, `nkx install`) to the underlying services without holding business logic itself.

## Principles

- **No Global State**: Deterministic and testable at every layer.
- **Zero-Copy Parsers**: `BufferReader` operates directly on `std::span` whenever possible to minimize memory allocations.
- **Graceful Degradation**: Unknown cursors or missing files trigger silent skips or warnings, ensuring a partial theme is still successfully built rather than crashing entirely.
