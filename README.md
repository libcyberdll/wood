# Wood

A colored, recursive directory tree viewer for files and directories, written in C.

## Build

Requires GCC.

- **Windows CMD:** run `build.bat`.
- **Git Bash (Windows) or Linux/WSL:** run `./build.sh`.

The Windows build produces `wood.exe`; the Linux build produces `wood`.

## Usage

```text
wood [OPTIONS] [DIRECTORY]
```

If no directory is given, the current directory is used. When running the Windows build through CMD, you can also provide a Windows path, such as `C:\Users\Name`.

| Option | Description |
| --- | --- |
| `-a`, `--all` | Include hidden entries (names beginning with `.`). |
| `-L NUM`, `--level NUM` | Limit directory depth. `0` shows only the root; `1` shows its immediate entries. |
| `--color=WHEN` | Set color mode: `auto`, `always`, or `never`. |
| `-h`, `--help` | Show help. |

Entries are sorted alphabetically. Directories are marked with a trailing `/`.

## Colors

- **Yellow:** directories
- **Green:** executable files
- **Red:** archives
- **Magenta:** images and videos
- **Cyan:** audio files and detected symbolic links

Color is automatic in interactive terminals. Set `NO_COLOR` to disable automatic colors.
