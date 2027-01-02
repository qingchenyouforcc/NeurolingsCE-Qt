# Developer guide

[Back to README](../README_EN.md)

## Logging and debugging

NeurolingsCE enables session logging by default. Each launch creates a separate log file covering important GUI/CLI startup events, HTTP API calls, Local IPC requests, mascot import/spawn/close flows, package processing, update checks, audio, platform window observation, and crash paths.

Log levels are:

- `debug`: detailed diagnostic information, including sampled or throttled high-frequency runtime state.
- `info`: normal lifecycle events, service start/stop events, user-visible operations, and success summaries.
- `warning`: recoverable problems, invalid input, skipped items, or business-level 4xx failures.
- `error`: failed operations, service errors, import failures, network/parse failures, and issues that need investigation.
- `critical`: crashes, Qt fatal messages, `std::terminate`, unhandled SEH exceptions, and other unrecoverable failures.

The default minimum level is `info`. To collect deeper diagnostics, set environment variables before starting the app:

```powershell
$env:NEUROLINGSCE_LOG_LEVEL="debug"
$env:NEUROLINGSCE_LOG_STDERR="1"
.\NeurolingsCE.exe
```

Supported `NEUROLINGSCE_LOG_LEVEL` values are `debug`, `info`, `warning`, `error`, and `critical`. `NEUROLINGSCE_LOG_STDERR=1` mirrors logs to stderr, which is useful when launching from a terminal or debugging the CLI.

Default Windows log directory:

```text
%LOCALAPPDATA%\NeurolingsCE\log\YYYY-MM-DD\neurolingsce-HH-mm-ss-zzz.log
```

Linux and macOS prefer Qt's `AppLocalDataLocation/log`; if that is unavailable, the app falls back to `.neurolingsce/log` under the user's home directory. If the preferred directory cannot be created, the app attempts to use `NeurolingsCE/log` under the system temp directory.

For troubleshooting:

1. Set `NEUROLINGSCE_LOG_LEVEL=debug`.
2. Restart NeurolingsCE or `NeurolingsCE-cli`.
3. Reproduce the issue.
4. Attach the newest session log. Logs include paths, IDs, command names, status codes, error summaries, and key counts, but they do not include full request bodies, image data, large XML/JSON payloads, or binary content.

## Building

### Prerequisites

- C++17 compiler (MSVC 2022 / GCC / Clang)
- Qt 6.8+ (Core, Gui, Widgets, Concurrent, LinguistTools)
- CMake 3.21+ (Windows/MSVC) or Make (Linux/macOS)

Initialize the remaining external submodules first (`libshimejifinder`, `cpp-httplib`, and `ElaWidgetTools`):

```bash
git submodule update --init --recursive
```

### Windows (MSVC + CMake)

For Ninja + MSVC on Windows, use the repository build entry so that configure
and build run under the same console code page. CMake derives
`msvc_deps_prefix` from the console output code page at configure time and
Ninja matches cl's `/showIncludes` output byte-wise; a code-page mismatch (for
example a UTF-8 PowerShell session) writes a mojibake prefix, Ninja records no
header dependencies, and stale objects are not rebuilt after header changes.

```bash
src\tools\build-windows-ninja.cmd build Release   # Debug / RelWithDebInfo work too
```

The script pins the console code page (936 on zh-CN systems), loads the MSVC
environment, configures with Ninja, and builds. Set
`NEUROLINGSCE_BUILD_CODEPAGE` to override the code page (for example a
non-zh-CN locale). The equivalent raw commands must run in the same `cmd`
session:

```bash
cmd /c "chcp 936 >nul && cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DQt6_DIR=D:/Qt/6.8.3/msvc2022_64/lib/cmake/Qt6 && cmake --build build --parallel"
```

You can also open the project directly in Visual Studio — `CMakeSettings.json` includes pre-configured `x64-Debug` and `x64-Release` profiles.

#### Quick Packaging For The Windows bin Directory

If you already built `out/build/x64-Release/bin` with Visual Studio/CMake, run:

```powershell
powershell -ExecutionPolicy Bypass -File .\src\tools\package-windows-bin.ps1
```

By default the script:

- reads `VERSION.txt` to generate the output folder name
- copies `out/build/x64-Release/bin` to `out/package/NeurolingsCE_windows_x86_64_v<version>`
- excludes `log/`, `shijima_stdout.txt`, and `shijima_stderr.txt`
- creates a zip archive for quick sharing or as MSI input

Common options:

```powershell
powershell -ExecutionPolicy Bypass -File .\src\tools\package-windows-bin.ps1 `
  -SourceDir out/build/x64-Release/bin `
  -OutputRoot out/package `
  -SkipVcRedist `
  -SkipZip
```

#### Windows MSI (WiX)

The repository now also includes a WiX-based MSI entrypoint. Recommended flow:

1. Run `package-windows-bin.ps1` to create a clean staged package directory
2. Run `installer/wix/build-msi.ps1` to build the MSI
3. If you want `vc_redist.x64.exe` chained into the install flow, run `installer/wix/build-bundle.ps1` to build the bootstrapper EXE

```powershell
powershell -ExecutionPolicy Bypass -File .\installer\wix\build-msi.ps1
```

```powershell
powershell -ExecutionPolicy Bypass -File .\installer\wix\build-bundle.ps1
```

If WiX is not installed yet, you can still generate the `.wxs` files first:

```powershell
powershell -ExecutionPolicy Bypass -File .\installer\wix\build-msi.ps1 -GenerateOnly
```

### Windows (MinGW Cross-Compilation via Docker)

```bash
docker build -t neurolingsce-dev dev-docker
docker run -e CONFIG=release --rm -v "$(pwd)":/work neurolingsce-dev bash -c 'mingw64-make -j$(nproc)'
```

### Linux

After installing Qt6 development dependencies:

```bash
CONFIG=release make -j$(nproc)
```

### macOS

Apple Silicon (arm64) and Intel (x86_64) are both supported. Qt6 can come from either Homebrew or MacPorts; Homebrew is the recommended path because it lines up best with the CMake-based build flow used on the other platforms.

1. Install dependencies (Homebrew, recommended):

```bash
brew install qt qttools libarchive cmake pkg-config
```

   Or with MacPorts:

```bash
sudo port install qt6-qtbase qt6-qtmultimedia qt6-qttools pkgconfig libarchive cmake
```

2. Build (CMake — preferred, matches the other platforms):

```bash
cmake -B build -G "Unix Makefiles" -DCMAKE_BUILD_TYPE=Release \
  -DQt6_DIR="$(brew --prefix qtbase)/lib/cmake/Qt6"
cmake --build build -j$(sysctl -n hw.ncpu)
```

   Find `NeurolingsCE` and `NeurolingsCE-cli` in `build/bin/`. After a Debug build, run `ctest --test-dir build -C Debug --output-on-failure` to test categories, screen boundaries and the Codex protocol.

   For MacPorts, set `Qt6_DIR=/opt/local/libexec/qt6/lib/cmake/Qt6` instead.

3. (Alternative) Top-level Makefile:

```bash
CONFIG=release make -j$(sysctl -n hw.ncpu)
```

   `common.mk` auto-detects Homebrew's `qtbase`, `qtmultimedia`, `qttools`, and `libarchive` on macOS, and falls back to `/opt/local/libexec/qt6` if MacPorts is the only Qt install. To point at a different Qt, override on the command line:

```bash
CONFIG=release make QT_MACOS_PATH=/your/Qt/lib \
  MOC=/your/Qt/libexec/moc RCC=/your/Qt/libexec/rcc \
  LRELEASE=/your/Qt/bin/lrelease -j$(sysctl -n hw.ncpu)
```

## Platform Notes

### Windows

Only x64 toolchain is supported. Tested on Windows 11; Windows 10 should also work. Window tracking works out of the box.

### Linux

Supports KDE Plasma 6 and GNOME 46 (Wayland / X11). On first run, a shell plugin is automatically installed to obtain foreground window information:
- **KDE** — Transparent to the user, no action needed.
- **GNOME** — Requires re-login after first run to restart the Shell. The application will prompt accordingly.
- **Other desktop environments** — Window tracking is not available.

### macOS

Requires Accessibility permission to obtain foreground window information. Minimum system version: macOS 13.

## HTTP API

A built-in HTTP REST API runs at `http://127.0.0.1:32456`, allowing external programs to control mascots.

See detailed documentation at [src/docs/HTTP-API.md](../src/docs/HTTP-API.md).

## CLI

The project now provides a dedicated console CLI binary, `NeurolingsCE-cli`.
Template-management commands run standalone; runtime mascot-control commands
auto-start the NeurolingsCE runtime when needed, then talk to it over local IPC.

- Global options: `--quiet`, `--json`, `--connect-timeout-ms`, `--read-timeout-ms`
- Document-style commands: `--help/-h`, `--summon/-s`, `--close`, `--close-all`, `--stop`, `--mascot/-m`, `--list/-l`, `--version/-v`
- `--summon` supports two forms:
  - `--summon mascot --name NAME [label]`
  - `--summon mascot --data-id ID [label]`
  - `--summon random [label]`
- `label` is a user-facing CLI label, not the runtime mascot ID, and only lasts for the current app run
- `--mascot/-m` supports template management:
  - `--mascot list`
  - `--mascot add ZIP`
  - `--mascot remove MASCOT`
- `--mascot/-m` does not require the main app to be running; it directly reads and writes the local template directory
- `--stop` closes all mascots and stops the NeurolingsCE runtime; if no runtime is running, it does not start one just to stop it
- Legacy commands remain supported: `list`, `list-loaded`, `spawn`, `alter`, `dismiss`, `dismiss-all`
- `--json` emits stable structured success payloads and error objects
- `--host` and `--port` are no longer supported; the CLI no longer uses HTTP
- On Windows, call `NeurolingsCE-cli.exe` so shells and agents can reliably read exit codes

See [src/docs/HTTP-API.md](../src/docs/HTTP-API.md) for command syntax.

## NeurolingsCE-Skill

The repository also includes a companion skill at `neurolingsce-skill/`. It teaches agents to control already-installed mascot templates through `NeurolingsCE-cli.exe`.

- Skill display name: `NeurolingsCE-Skill`
- Machine name: `neurolingsce-skill`
- Default behavior: call `NeurolingsCE-cli.exe` only; unless the user explicitly asks for it, do not start `NeurolingsCE.exe`, do not open the GUI, and do not start runtime mode
- Semantic rule: when a user says "generate a xxx mascot/desktop pet", interpret that as summoning an **installed template**, not generating mascot assets, images, sprites, XML, or ZIP packs
- If the requested template is missing, the agent should say that the template is not installed or not found, rather than creating a new mascot or substituting a different one

Helper scripts:

```powershell
python neurolingsce-skill/scripts/find_neurolingsce_cli.py
python neurolingsce-skill/scripts/summon_companion.py
```

- `find_neurolingsce_cli.py`: searches explicit paths, common build outputs, `PATH`, and common install locations for `NeurolingsCE-cli.exe`, then records the result in `neurolingsce-skill/cache/neurolingsce-cli-path.json`
- `summon_companion.py`: summons one random **non-default** installed mascot; if only the default template exists, it reports that no non-default template is available and does not create resources
