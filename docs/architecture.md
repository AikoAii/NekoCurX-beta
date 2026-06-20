# Architecture

NekoCurX relies on explicit layer separation to remain format-agnostic and maintainable.

## Domains
1. **Core**: Internal representation models (`Image`, `CursorFrame`, `Cursor`). These never encode file format specifics.
2. **IO**: High-performance binary reading/writing (`BufferReader`, `file.hpp`). Handles endianness safely.
3. **Parser**: Translates binary data formats into Core models.
4. **Writer**: Translates Core models into binary data formats.
5. **CLI**: Thin wrapper routing commands (`nkx inspect`, `nkx convert`) to the underlying services without holding business logic.

## Principles
- **No Global State**: Deterministic and testable.
- **Zero-Copy Parsers**: `BufferReader` operates on `std::span`.
