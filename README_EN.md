![NeurolingsCE-Qt](.images/NeurolingsCE-Qt-Banner.png)

# NeurolingsCE-Qt

[简体中文](README.md) · English　|　[Download][latest] · [Changelog](CHANGELOG.md) · [Report an issue][issues]

Watch a Shimeji walk across your desktop, climb a window or tumble off its edge. Pick it up with the mouse, move it somewhere new, or save a few favorites as a group to bring them back together.

NeurolingsCE-Qt is a desktop mascot engine and manager based on [Shijima-Qt][upstream]. **C++17 and Qt 6 remain the main development track.** A Rust version is being developed in parallel.

## Download and install

[0.5.4 release notes][release] · [All releases][all] · [SHA-256 checksums][sums]

> **Using 0.5.3?** The repository rename left the old update address returning 404. Upgrade manually using the links below. Version 0.5.4 restores update checks.

| System | Choose one download | Getting started |
| --- | --- | --- |
| Windows x64 | [Setup][setup] · [MSI][msi] · [Portable ZIP][win] | Choose Setup for a standard install. For the portable edition, extract the entire ZIP and run `NeurolingsCE.exe`. |
| macOS 13+ | [Apple silicon][apple] · [Intel][intel] | Unzip and drag the app into Applications. Active window tracking requires Accessibility permission. |
| Linux | [x86_64][linux] · [ARM64][arm] | Allow execution in the AppImage file properties, then double-click it. |

## Meet your first mascot

1. **Open the manager** and double-click **Default Mascot**. It comes with the app.
2. **Drag the mascot** and let go to watch it fall. Right-click for more actions. Try windowed mode to keep it inside a single window.
3. **Add a character** from the store or download the collection below. Unzip the collection and drag individual `.mascot` files into the manager.

| <img src="mascot_pack/Neuron/img/shime1.png" width="84" alt="Neuron"> | <img src="mascot_pack/Eviling/img/shime1.png" width="84" alt="Eviling"> | <img src="mascot_pack/Cerber/img/stand1.png" width="84" alt="Cerber"> | <img src="mascot_pack/Tuteling/img/shime1.png" width="84" alt="Tuteling"> | <img src="mascot_pack/Vedaling/img/shime1.png" width="84" alt="Vedaling"> | <img src="mascot_pack/Weuron/img/shime1.png" width="84" alt="Weuron"> |
| :---: | :---: | :---: | :---: | :---: | :---: |
| [Neuron](mascot_pack/Neuron.mascot) | [Eviling](mascot_pack/Eviling.mascot) | [Cerber](mascot_pack/Cerber.mascot) | [Tuteling](mascot_pack/Tuteling.mascot) | [Vedaling](mascot_pack/Vedaling.mascot) | [Weuron](mascot_pack/Weuron.mascot) |

[Download all six mascots (ZIP)][pack]

Already have a Shimeji-ee ZIP? Open **Create**, inspect the archive, select the characters and choose an output folder. Drag the resulting `.mascot` files into the manager to import them.

## Organize your library and save a group

**Categories** help you find mascots. To file Neuron and Weuron together, select both under **All mascots**, choose **Organize → Move to new category** and enter a name. Use the category filter to find them later. Deleting the category returns both to **Uncategorized**.

**Combinations** bring mascots back together. Summon the ones you want, then save the group on the **Combinations** page. On Windows, use the startup settings to restore the last group or a saved favorite silently at sign-in.

## Control mascots from a script

Open PowerShell in the folder containing the CLI. These commands list installed templates, summon a random mascot and list running mascots.

```powershell
.\NeurolingsCE-cli.exe --mascot list
.\NeurolingsCE-cli.exe --summon random
.\NeurolingsCE-cli.exe --json --list
```

The CLI uses local IPC. Other programs can use the [HTTP API](src/docs/HTTP-API.md) at `127.0.0.1:32456`. Codex can send a speech bubble when a task finishes. The manager’s Codex page connects to a separate session when you request it. You decide which actions to approve.

## Development and community

- The [developer guide](docs/development-en.md) covers builds, packaging, logs and CLI commands. Start with the [source map](src/app/README.md) for application architecture.
- [Wiki][wiki] · [Known issues](docs/known-issues.md) · [Mascot control skill](neurolingsce-skill/) · [Companion skill](neurolingsce-companion/)
- Include your OS, app version and steps to reproduce when [reporting an issue][issues]. Redact personal information from logs.
- Maintainer [轻尘呦][author] · Project and NeuForge Center QQ group **125081756** · NeuroEcho literature group **1063898428**

## Credits and licensing

Built on [Shijima-Qt][upstream] with [libshijima][engine], [libshimejifinder][finder], [Qt 6][qt], [ElaWidgetTools](ElaWidgetTools/) and [cpp-httplib][http]. Thanks to [宅笙Zhai_Sheng][icon] for the app icon. Each mascot pack includes its own artist credits.

This project is open-sourced under the [GNU General Public License v3.0](LICENSE).

### GPLv3 Additional Terms

In addition to complying with GPLv3, any redistribution, modified version, or derivative work must also comply with the following requirements:

- Preserve the original copyright notices, license notices, and related attribution information.
- Do not impersonate the official version of this project, or represent a release in any way that could cause confusion with an official release.
- Do not use this project's trademarks, Logo, or project name, or use them to imply official endorsement, approval, or affiliation, without explicit permission from the project rights holders.

The upstream Shijima-Qt README is available at [Shijima-Qt_README.md](Shijima-Qt_README.md).

[latest]: https://github.com/qingchenyouforcc/NeurolingsCE-Qt/releases/latest
[issues]: https://github.com/qingchenyouforcc/NeurolingsCE-Qt/issues
[wiki]: https://github.com/qingchenyouforcc/NeurolingsCE-Qt/wiki
[release]: https://github.com/qingchenyouforcc/NeurolingsCE-Qt/releases/tag/0.5.4
[all]: https://github.com/qingchenyouforcc/NeurolingsCE-Qt/releases
[sums]: https://github.com/qingchenyouforcc/NeurolingsCE-Qt/releases/download/0.5.4/SHA256SUMS.txt
[setup]: https://github.com/qingchenyouforcc/NeurolingsCE-Qt/releases/download/0.5.4/NeurolingsCE_windows_x86_64_v0.5.4-setup.exe
[msi]: https://github.com/qingchenyouforcc/NeurolingsCE-Qt/releases/download/0.5.4/NeurolingsCE_windows_x86_64_v0.5.4.msi
[win]: https://github.com/qingchenyouforcc/NeurolingsCE-Qt/releases/download/0.5.4/NeurolingsCE_windows_x86_64_v0.5.4.zip
[apple]: https://github.com/qingchenyouforcc/NeurolingsCE-Qt/releases/download/0.5.4/NeurolingsCE_macos_arm64_v0.5.4.zip
[intel]: https://github.com/qingchenyouforcc/NeurolingsCE-Qt/releases/download/0.5.4/NeurolingsCE_macos_x86_64_v0.5.4.zip
[arm]: https://github.com/qingchenyouforcc/NeurolingsCE-Qt/releases/download/0.5.4/NeurolingsCE_linux_arm64_v0.5.4.AppImage
[linux]: https://github.com/qingchenyouforcc/NeurolingsCE-Qt/releases/download/0.5.4/NeurolingsCE_linux_x86_64_v0.5.4.AppImage
[pack]: https://github.com/qingchenyouforcc/NeurolingsCE-Qt/releases/download/0.5.4/NeurolingsCE_mascot_pack_v0.5.4.zip
[upstream]: https://github.com/pixelomer/Shijima-Qt
[engine]: https://github.com/pixelomer/libshijima
[finder]: https://github.com/pixelomer/libshimejifinder
[qt]: https://www.qt.io/
[http]: https://github.com/yhirose/cpp-httplib
[icon]: https://space.bilibili.com/49541366
[author]: https://space.bilibili.com/178381315
