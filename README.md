# ohbobidft — terminal diary

ohbobidft is a command-line diary. It keeps one entry for each day. An entry has a title and free text.
The app has an interactive terminal user interface (TUI) viewer that shows entries in a grid.

## Requirements

- A C11 compiler. The project builds with GCC 14.
- GNU Make.
- Linux. The app uses `termios`, `poll`, and `ioctl`.
- An editor for the entry text. See [Editor](#editor).

## Build and install

1. Clone the repository and go to its directory.

   ```sh
   git clone https://github.com/lstbob/bobisdft.git
   cd bobisdft
   ```

2. Build the binary.

   ```sh
   make
   ```

3. Install the binary to `~/.local/bin`. The default value of `PREFIX` is `~/.local`.

   ```sh
   make install
   ```

4. Optional. Install the binary system-wide.

   Caution: The system-wide install needs `sudo` privileges.

   ```sh
   make install PREFIX=/usr/local   # system-wide; needs sudo
   ```

### Add the binary to PATH

Make sure that `~/.local/bin` is in `PATH`. Add this line to `~/.zshrc` or `~/.bashrc`:

```sh
export PATH="$HOME/.local/bin:$PATH"
```

Run this command to check the installation:

```sh
ohbobidft --version
```

Run `make uninstall` to remove the binary.

### Launcher

A separate `ohbobi` shell script runs the app family. That script is not in this repository.

- `ohbobi p ...` runs `ohbobispft ...`.
- `ohbobi d ...` runs `ohbobidft ...`.

Both forms take the same arguments. The `--help` text uses the `ohbobi p` / `ohbobi d` form.

## Usage

### Create an entry

```sh
ohbobidft ne
ohbobidft ne -d 2026-06-17
```

Without `-d DATE`, the app asks for a date. The default date is tomorrow. Then the app asks for a title, and then opens your editor to write the entry text.

Create seven entries in a row, starting today:

```sh
ohbobidft ne -w
```

For each day, the app asks for a title. An empty title cancels that day. The app then goes to the next day. When all seven days are done, the app reports the result:

```text
Weekly entries complete: N days written, M days kept existing.
```

### View entries

Start the viewer with either command:

```sh
ohbobidft
ohbobidft se
```

Start the viewer at a specific date:

```sh
ohbobidft se -d 2026-06-17
```

The viewer starts in the daily view. The views are daily, weekly, and monthly. The diary has no yearly view.

- Weekly view: 7 columns with the entry titles for each day.
- Monthly view: a calendar. Days with an entry are highlighted.

Use these keys in the viewer:

| Key | Action |
|---|---|
| `i` | Next view |
| `n` | Next period (day, week, or month) |
| `N` | Previous period (day, week, or month) |
| `←` / `→` | Previous or next day (daily view) or week (weekly view) |
| `e` | Edit the entry of the selected date. Create it if it does not exist. |
| `q` or `Esc` | Quit |

The footer label for `e` is `[e]entry`.

`Ctrl+C` also restores the terminal.

The viewer needs an interactive terminal. If stdin is not a terminal, the app prints `error: the viewer needs an interactive terminal` and exits with code 1.

### Edit an entry

```sh
ohbobidft ee
ohbobidft ee -d 2026-06-17
```

The app opens the entry for the date in your editor. If no entry exists for that date, the app prints `No entry for <date>` and exits with code 1.

### Date formats

Use one of these formats for `-d` and for the date prompt:

- `2026-06-17`
- `June 17, 2026`
- `17 Jun 2026`
- `today`
- `tomorrow`
- `next monday` (any weekday, full or 3-letter name, for example `next mon`)

Follow these rules:

- The year must be from 2020 to 2099.
- Text after the date makes the date invalid.
- If the `-d` value is invalid, the app prints `error: could not parse date '<value>'` and exits with code 1.

### Exit codes

| Code | Meaning |
|---|---|
| 0 | Success |
| 1 | Error, cancelled save, or nothing to edit |

## Configuration

### Editor

The app uses the first of these that is set or found:

1. `$VISUAL`
2. `$EDITOR`
3. `nvim` or `vim` from `PATH`
4. `vi`

The editor value can have arguments. For example:

```sh
export EDITOR="code --wait"
```

The app writes the entry text to a temporary file. The app uses `$TMPDIR` only when it is an absolute path. Otherwise the app uses `/tmp`. The file has mode 0600. The app deletes the file after the editor closes. The text can be 1 MiB at most.

### Data directory

The app uses the first of these paths that applies:

1. `BOBISDFT_DATA_DIR`, if set.
2. `$XDG_DATA_HOME/bobisdft`, if `XDG_DATA_HOME` is an absolute path. The XDG Base Directory specification (XDG) defines this location.
3. `~/.local/share/bobisdft`.

The app creates missing directories with mode 0700. The app refuses a data directory that another user owns. The `--help` text prints the data directory on its last line.

### Migration from version 0.1.0

Version 0.1.0 kept the files in `data/` below the current working directory. Run this command in the directory that contains `data`:

```sh
mkdir -p ~/.local/share/bobisdft && mv data/*.bobisd ~/.local/share/bobisdft/
```

## Security

The app treats every file in the data directory as untrusted input.

- Files are written atomically. The app writes a temporary file with mode 0600, calls `fsync`, and then renames the file. A crash does not leave a half-written entry.
- New files have mode 0600. The data directory has mode 0700.
- The loader does not follow symbolic links (`O_NOFOLLOW`). It accepts only regular files. It rejects files larger than the header plus 1 MiB.
- The loader checks the magic number, the version, and the checksum.
- The loader checks the date, the match between the stored date and the file name, and the exact content length.
- The app removes terminal control characters (ESC, C0 and C1 controls, DEL) from titles and text when it saves and when it loads. A file cannot change your terminal with escape sequences. Tab and newline stay.
- The XOR-8 checksum (a one-byte check value made with the exclusive OR operation) finds accidental damage only. It does not protect against a person who can write to the data directory.

Report a security problem with a private GitHub security advisory. Do not open a public issue:

`https://github.com/lstbob/bobisdft/security/advisories/new`

## File format

An entry file is a binary file with the extension `.bobisd`. All integers are little-endian. The layout is the same as the plan file, without the scope byte.

| Offset | Size | Field |
|---|---|---|
| 0 | 4 | magic `0x44494152` |
| 4 | 1 | version `1` |
| 5 | 1 | checksum: XOR of bytes 6 to the end |
| 6 | 12 | year, month, day (3 × int32) |
| 18 | 128 | title, NUL-padded |
| 146 | 4 | content length (uint32) |
| 150 | n | content |

The file name is `YYYY-MM-DD.bobisd`.

## Development

### Tests

Run the unit tests for every module:

```sh
make test
```

Run the same tests with AddressSanitizer (ASan) and UndefinedBehaviorSanitizer (UBSan):

```sh
make test-asan
```

Caution: The storage tests set `BOBISDFT_DATA_DIR=data`. They use the `data` directory inside the repository and delete their files. Do not keep your entries in that directory.

### Build hardening

The Makefile uses these flags:

- Warnings: `-Wall -Wextra -Wpedantic -Werror -Wformat=2 -Wshadow -Wvla`
- Fortify source, level 2: `_FORTIFY_SOURCE=2`
- Stack protector: `-fstack-protector-strong`
- Position-independent executable (PIE)
- Full RELRO (relocation data is read-only after the program loads): `-z relro -z now`

### Project structure

```
├── main.c              Command-line entry point
├── core/               Dates, entries, storage, input, editor
│   ├── include/
│   ├── src/
│   └── tests/
└── renderer/           Terminal UI (raw mode, keys, grids)
    ├── include/
    ├── src/
    └── tests/
```

## Sources

- XDG Base Directory Specification: https://specifications.freedesktop.org/basedir-spec/latest/ (data directory order).
- GitHub documentation, "Privately reporting a security vulnerability": https://docs.github.com/en/code-security/security-advisories/guidance-on-reporting-and-writing-information-about-vulnerabilities/privately-reporting-a-security-vulnerability
- All other content comes from the source code of this repository (version 0.2.0).
