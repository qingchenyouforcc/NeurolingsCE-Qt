![NeurolingsCE-Qt](.images/NeurolingsCE-Qt-Banner.png)

# NeurolingsCE-Qt

简体中文 · [English](README_EN.md)　|　[下载最新版][latest] · [更新记录](CHANGELOG.md) · [反馈问题][issues]

让一只 Shimeji 在桌面上散步、攀爬、从窗口边缘跳下来。你可以用鼠标把它拎到别处，也可以把几只喜欢的桌宠保存成组合，下次一起召唤。

NeurolingsCE-Qt 是基于 [Shijima-Qt][upstream] 开发的桌宠引擎和管理器。**C++17 / Qt 6 版仍是主线**，Rust 版作为另一条路线并行开发。

## 下载与安装

[0.5.4 发布说明][release] · [全部版本][all] · [SHA-256 校验文件][sums]

> **正在使用 0.5.3？** 仓库更名后，旧版的更新检查会返回 404。请从下表手动升级一次，0.5.4 已修复更新地址。

| 系统 | 选择一个下载 | 启动方式 |
| --- | --- | --- |
| Windows x64 | [安装程序][setup] · [MSI][msi] · [便携版][win] | 一般选安装程序。便携版请完整解压后运行 `NeurolingsCE.exe`。 |
| macOS 13+ | [Apple 芯片][apple] · [Intel][intel] | 解压后将应用拖入“应用程序”。跟踪前台窗口需要辅助功能权限。 |
| Linux | [x86_64][linux] · [ARM64][arm] | 在文件属性中允许执行 AppImage，然后双击启动。 |

## 先召唤一只

1. **打开管理器**，双击内置的 **Default Mascot**。第一次试用无需下载素材。
2. **拖动桌宠**，松手看它落下。右键可以打开菜单。想把活动范围限制在一个窗口里，可以开启窗口模式。
3. **换个角色**，从商店安装，或下载下方合集。先解压合集，再把想要的 `.mascot` 文件拖进管理器。

| <img src="mascot_pack/Neuron/img/shime1.png" width="84" alt="Neuron"> | <img src="mascot_pack/Eviling/img/shime1.png" width="84" alt="Eviling"> | <img src="mascot_pack/Cerber/img/stand1.png" width="84" alt="Cerber"> | <img src="mascot_pack/Tuteling/img/shime1.png" width="84" alt="Tuteling"> | <img src="mascot_pack/Vedaling/img/shime1.png" width="84" alt="Vedaling"> | <img src="mascot_pack/Weuron/img/shime1.png" width="84" alt="Weuron"> |
| :---: | :---: | :---: | :---: | :---: | :---: |
| [Neuron](mascot_pack/Neuron.mascot) | [Eviling](mascot_pack/Eviling.mascot) | [Cerber](mascot_pack/Cerber.mascot) | [Tuteling](mascot_pack/Tuteling.mascot) | [Vedaling](mascot_pack/Vedaling.mascot) | [Weuron](mascot_pack/Weuron.mascot) |

[下载六只桌宠合集（ZIP）][pack]

手里有旧版 Shimeji-ee 的 ZIP？在 **制作** 页检查压缩包，勾选角色并选择输出目录。转换完成后，把生成的 `.mascot` 拖回管理器即可。

## 整理模板，保存组合

**分类**用来找桌宠。比如想把 Neuron 和 Weuron 放在一起，在 **全部桌宠** 中选中它们，点击 **整理 → 移至新分类**，输入分类名。之后就能按分类筛选。删除分类时，里面的桌宠会回到 **未分类**。

**组合**用来一起召唤。先让想要的几只桌宠出现在屏幕上，再到 **组合** 页保存。Windows 用户还可以在 **设置 → 启动** 中选择登录后静默恢复上次的组合，或始终启动指定组合。

## 用脚本控制桌宠

在包含 CLI 的程序目录中打开 PowerShell，依次列出模板、随机召唤一只桌宠、查看正在运行的桌宠。

```powershell
.\NeurolingsCE-cli.exe --mascot list
.\NeurolingsCE-cli.exe --summon random
.\NeurolingsCE-cli.exe --json --list
```

CLI 通过本地 IPC 控制程序。其他应用也可以使用 [HTTP API](src/docs/HTTP-API.md)（`127.0.0.1:32456`）。使用 Codex 时，可以让桌宠在任务结束时弹出气泡。管理器里的 Codex 页面需要手动连接独立会话，审批由你决定。

## 开发与交流

- [开发指南](docs/development.md)涵盖构建、打包、日志和 CLI。[源码导航](src/app/README.md)从启动流程和模块分工讲起。
- [Wiki][wiki] · [已知问题](docs/known-issues.md) · [桌宠控制技能](neurolingsce-skill/) · [陪伴技能](neurolingsce-companion/)
- 向 [Issues][issues] 报告问题时，请附上系统、程序版本和复现步骤。分享日志前请遮盖个人信息。
- 作者 [轻尘呦][author] · 项目交流与 NeuForge Center 开发群 **125081756** · NeuroEcho 文学社 **1063898428**

## 致谢与许可

项目基于 [Shijima-Qt][upstream]，使用 [libshijima][engine]、[libshimejifinder][finder]、[Qt 6][qt]、[ElaWidgetTools](ElaWidgetTools/) 和 [cpp-httplib][http]。感谢 [宅笙Zhai_Sheng][icon] 绘制图标。桌宠素材的作者信息见各自资源包。

本项目基于 [GNU General Public License v3.0](LICENSE) 开源。

### GPLv3 附加条款

在遵守 GPLv3 的基础上，任何再发布、修改版本或衍生作品还必须遵守以下要求：

- 保留原始版权声明、许可证声明以及相关归属信息。
- 不得冒充本项目的官方版本，或以任何可能造成混淆的方式表示其为官方发布版本。
- 未经项目权利人明确许可，不得使用本项目的商标、Logo、项目名称，或以这些标识暗示官方背书、认可或关联。

上游项目 Shijima-Qt 的 README 见 [Shijima-Qt_README.md](Shijima-Qt_README.md)。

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
