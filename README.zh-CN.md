# WinLink：指针与滚动调节、中英文切换

[English](README.md) · [构建与实现说明](docs/INPUT-CONTROLS.md) · [原项目](https://github.com/AG2M4N/WinLink)

这是基于 AG2M4N/WinLink 的独立修改版，主要用于在 Mac 上控制 Windows 时调整触控板与指针手感。原有的设备配对、文件、剪贴板、声音共享等功能继续保留。

## 新增功能

| 功能 | 行为 |
|---|---|
| 指针速度 | 在 Mac 端为每台已配对 Windows 独立设置，不改变 Mac 本机的指针速度 |
| 双指滚动速度 | 一个滑块同时调整上下和左右滚动，与指针速度独立 |
| 数值显示 | 拖动滑块实时显示倍率；范围 0.25×～3.00×，步长 0.05×，默认 1.00× |
| 滚动惯性 | 默认开启，保留 Mac 系统的自然减速，可按 Windows 设备关闭 |
| 恢复默认 | 仅重置当前 Windows 的两个倍率和惯性开关 |
| 自动保存 | 按设备 ID 保存，重启后恢复，修改显示名称不丢失设置 |
| 界面语言 | 在设置中选择简体中文或 English，立即生效并记住选择，菜单栏菜单同步切换 |

![Windows 独立速度与惯性设置](docs/screenshots/input-controls-zh.png)

## 双指缩放与滚动方向

在 Windows 卡片中启用“双指缩放”（默认开启），双指展开放大、合拢缩小。它通过 Windows 的 Ctrl 加滚轮操作实现，适用于支持该操作的浏览器、文档等应用，并不是向 Windows 发送原生精确触控板手势。缩放不受滚动速度滑块影响，非缩放手势不会触发放大缩小。

此版本同时修正 Mac 控制 Windows 时的横向滚动方向（含惯性），不改变纵向滚动方向或 Mac 本机操作。

## 快捷键模式

Mac 的“设备 → 键盘与鼠标”中新增 **Mac 模式 / Windows 模式** 按钮，选择后自动保存并应用。

| 功能 | Mac 模式 | Windows 模式 |
|---|---|---|
| 复制／粘贴 | ⌘C／⌘V | Control+C／Control+V |
| 正向切换应用 | ⌘Tab | Option+Tab |
| 反向切换应用 | ⌘ 加反引号／波浪号键（` / ~） | Option+Shift+Tab |

Mac 模式下按住 ⌘ 可以继续切换，松开后选定。Option 保持 Alt 的原有功能。切换模式可能短暂重连，不影响 Mac 本机快捷键。

## 使用方法

1. 在共享键鼠的 Mac 上安装此修改版；Windows 可以继续使用已兼容的现有客户端。
2. 配对两端。在 Mac 的“设备 → 键盘与鼠标”中启用“共享此 Mac 的键盘与鼠标”，把 Windows 屏幕拖到相邻位置。
3. 在对应 Windows 的卡片里调整“指针速度”和“双指滚动速度”。小于 1.00× 更慢，大于 1.00× 更快。
4. 松开滑块后保存并应用。引擎会短暂重新连接；拖动过程中只预览数值，不会逐次重启。
5. 按需要开关“滚动惯性”。惯性使用 macOS 原生的减速事件，横向和纵向都适用，不额外叠加第二段滚动。需要 Mac 系统中已开启触控板“使用惯性滚动”（可在辅助功能的指针控制／触控板选项中查找；路径随系统版本变化）。
6. 在“设置 → 语言”中选择简体中文或 English。

设备名称、文件名、路径、剪贴板原文不随语言切换改变；活动页中的技术日志保留原文，便于排障。

如果速度滑块是灰色，说明当前共享端使用的是未增强的 Deskflow 引擎。请安装包含增强引擎的此版本；只有界面文件而没有增强引擎时不会假装调节已生效。

## 构建与测试

桌面程序使用 Python 3.12。Mac 引擎基于 Deskflow **v1.27.0 / 081f6478e654a112168879e67a41ce7d7e4ae3af**，修改内容位于 `packaging/deskflow/`。详细编译命令见 [INPUT-CONTROLS.md](docs/INPUT-CONTROLS.md)。

```sh
python3 -m unittest discover -s tests -v
python3 -m compileall -q src
# 安装 playwright 并执行 playwright install chromium 后：
python3 tests/ui_smoke.py
```

`Input settings and languages` 工作流包含三系统 Python 检查、浏览器交互检查和 Mac 引擎编译。`Release` 工作流会在构建 Mac / Windows 引擎前应用补丁，并把修改后的完整 Deskflow 源码附在分发包内。

本次本地验证覆盖配置保存、设备隔离、默认值恢复、非法参数、普通／管理员启动参数、低速小幅移动、横纵滚动、惯性过滤、中英文往返切换及用户内容保护。真实 Windows 上的最终触控板手感还需要连接你的设备实测。

## 来源与许可证

- WinLink 原作者：[AG2M4N/WinLink](https://github.com/AG2M4N/WinLink)，保留 [GPL-3.0 许可证](LICENSE) 与原有声明。
- Deskflow：[deskflow/deskflow](https://github.com/deskflow/deskflow/tree/v1.27.0)，作为独立进程分发，遵循其 GPL-2.0-only 与 OpenSSL 例外。
- 修改版引擎的完整源码归档随构建分发；补丁及新增头文件同时保存在此仓库。
- 本修改版更新检查指向 `Mrships/WinLink`，避免更新后丢失新增功能。
