# Troubleshooting

If you encounter issues while using NekoCurX to convert or install themes, please consult this guide.

## Common Issues

### 1. `Error: Missing install.inf`
**Symptom**: `nkx theme "./MyTheme"` fails immediately.
**Cause**: The Windows theme directory you downloaded does not contain an `install.inf` file. NekoCurX relies on this file to understand how to map specific cursors to their correct Linux identifiers.
**Solution**: Ensure you extracted the entire theme directory correctly. If the creator did not include an `install.inf`, the folder cannot be automatically mapped into a theme.

### 2. `Warning: Cursor file not found: arrow.cur`
**Symptom**: The theme builds, but prints warnings about missing files.
**Cause**: The `install.inf` metadata references a cursor file (like `arrow.cur`) that does not physically exist in the directory.
**Solution**: This is a bug in the original Windows theme itself. NekoCurX will gracefully skip the missing file and continue building the rest of the theme. Your OS will automatically fall back to the system default for the missing cursor.

### 3. `Failed to copy theme: Permission denied`
**Symptom**: `nkx install ./dist/Theme` fails with a permission error.
**Cause**: The target directory `~/.local/share/icons/` has incorrect permissions.
**Solution**: NekoCurX installs themes into the user's local directory, not system-wide. Ensure you own your `.local` directory structure:
```bash
sudo chown -R $USER:$USER ~/.local/share/icons
```

### 4. `Warning: Unsupported file extension`
**Symptom**: The CLI prints a warning that a file type is unsupported.
**Cause**: NekoCurX currently only supports `.cur` and `.ani` payloads.
**Solution**: If the Windows theme attempts to use `.png` directly or `.ico` files as cursors, they will be skipped.

## Checking the Environment
If you suspect an internal build problem, you can run the diagnostic command:
```bash
nkx doctor
```
