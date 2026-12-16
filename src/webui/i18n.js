// Embedded into index.html by app.py. No network, page reload or external scripts are needed.
// Translate UI text only. Device names, file names, clipboard content and diagnostic logs stay intact.
const WL_I18N = (() => {
  const zh = {
    "Screen edge resistance": "屏幕边缘阻尼",
    "Push farther past the edge to cross screens. Higher values require more outward movement; 0 turns resistance off. Moving back inside resets it. Applies in both directions.": "到达边缘后，继续向外拖移才能跨屏。数值越大，需要继续拖移的距离越长；0 为关闭。移回屏幕内即清零，双向生效。",
    "Input setting saved. Reconnecting if needed.": "输入设置已保存，连接将在需要时重新建立。",
    "Devices": "设备", "Files": "文件", "Clipboard": "剪贴板", "Sound": "声音", "Activity": "活动日志", "Settings": "设置",
    "Your computers and phones running WinLink.": "运行 WinLink 的电脑和手机。",
    "Keyboard and mouse": "键盘与鼠标", "Printers": "打印机", "Game controllers": "游戏控制器", "Different networks": "跨网络连接",
    "Send files and folders; they land in the other computer's Downloads.": "发送文件和文件夹，接收后保存在对方电脑的下载目录。",
    "Downloads": "下载目录", "Drop files or folders here": "将文件或文件夹拖到这里", "Choose files": "选择文件", "or": "或", "a folder": "选择文件夹",
    "Transfers": "传输任务", "Received files": "已接收文件", "Auto-clean": "自动清理", "Search": "搜索",
    "Copy on one computer, paste on the others.": "在一台电脑上复制，在其他电脑上粘贴。", "Clear history": "清空历史", "History": "历史记录",
    "History stays in memory only and is cleared when WinLink quits.": "历史记录仅保留在内存中，退出 WinLink 后清除。",
    "Play any device's sound on another one.": "将任意设备的声音播放到另一台设备。",
    "WinLink's log, live. Useful when something doesn't work.": "实时查看 WinLink 日志，帮助排查问题。",
    "All": "全部", "Info and up": "信息及以上", "Problems": "问题", "Filter": "筛选", "Pause": "暂停", "Resume": "继续",
    "Copy": "复制", "Log folder": "日志目录", "Detailed logging": "详细日志", "On this Mac": "在此 Mac 上", "On this computer": "在此电脑上",
    "Startup": "启动", "Folders": "目录", "Updates": "更新", "About": "关于", "Language": "语言", "Interface language": "界面语言",
    "Changes immediately and is remembered on this computer.": "立即切换，并在此电脑上保存语言选择。",
    "Pointer speed": "指针速度", "Two-finger scrolling speed": "双指滚动速度", "Restore defaults": "恢复默认",
    "Scroll inertia": "滚动惯性", "Keep macOS's natural deceleration after lifting your fingers. Requires scrolling with inertia enabled on the Mac.": "手指离开触控板后，保留 macOS 的自然减速效果。需先在 Mac 系统设置中启用滚动惯性。",
    "Pinch to zoom": "双指缩放", "Spread two fingers to zoom in; pinch to zoom out. Works in Windows apps supporting Control + mouse wheel. Independent of scrolling speed.": "双指展开放大、合拢缩小，适用于支持 Ctrl 加滚轮缩放的 Windows 应用，不受滚动速度影响。",
    "Only affects this Windows computer. Scrolling covers both directions. Release the slider to save and apply; the connection may briefly reconnect.": "仅影响这台 Windows。滚动速度同时作用于横向和纵向。松开滑块后保存并应用，连接可能短暂重连。",
    "Speed controls need the enhanced Deskflow engine included with this build. Install it on the sharing computer.": "速度调节需要此版本附带的增强版 Deskflow 引擎，请在共享键鼠的电脑上安装。",
    "Could not save the setting. Try again.": "设置保存失败，请重试。", "Speed saved. Reconnecting if needed.": "速度已保存，连接将在需要时重新建立。",
    "One keyboard and mouse for all your computers": "一套键鼠，控制多台电脑", "macOS needs your permission": "需要 macOS 授权",
    "Turn WinLink on under Privacy & Security › Accessibility so it can use the keyboard and mouse.": "请在“隐私与安全性 → 辅助功能”中允许 WinLink 使用键盘与鼠标。",
    "Open settings": "打开设置", "Get Deskflow": "获取 Deskflow", "Update Deskflow": "更新 Deskflow", "I've updated it": "我已更新", "I've installed it": "我已安装",
    "Drag a screen here to take it out.": "将屏幕拖到这里可移出布局。", "Connect another computer or an Android phone to place it here.": "连接另一台电脑或 Android 手机后，即可在这里排列屏幕。",
    "Arrange the screens the way they stand on your desk. Screens that touch are linked: the pointer moves across their shared edge. An Android phone placed here is used with this mouse and keyboard too (turn on WinLink in the phone's Accessibility settings).": "按照桌面上的实际位置排列屏幕。相邻屏幕通过共同边缘切换指针。放入布局的 Android 手机也可使用这套键鼠（需在手机辅助功能中启用 WinLink）。",
    "Swap Ctrl and ⌘ between Mac and PC": "在 Mac 与 PC 之间交换 Ctrl 和 ⌘",
    "Keyboard shortcut mode": "快捷键模式", "Mac mode": "Mac 模式", "Windows mode": "Windows 模式",
    "Choose the shortcuts used when controlling Windows. Your local Mac shortcuts stay unchanged.": "选择控制 Windows 时使用的快捷键规则，不改变 Mac 本机的快捷键。",
    "Windows mode: Control+C/V copies and pastes, Option+Tab switches apps, and Command acts as the Windows key.": "Windows 模式：Control+C/V 复制粘贴，Option+Tab 切换应用，Command 对应 Windows 键。",
    "Shortcut mode saved. Reconnecting if needed.": "快捷键模式已保存，连接将在需要时重新建立。",
    "On Windows: ⌘Tab switches apps forward; ⌘ plus the backtick/tilde key switches backward. Hold ⌘ to keep switching, then release it to select. Copy and paste still use ⌘C and ⌘V.": "控制 Windows 时，⌘Tab 正向切换应用，⌘ 加反引号／波浪号键反向切换。按住 ⌘ 可继续切换，松开后选定；复制粘贴仍使用 ⌘C 和 ⌘V。",
    "⌘C on this Mac is Ctrl+C on a PC (and Ctrl is the Windows key there). Off: every key stays as it is.": "此 Mac 上的 ⌘C 对应 PC 上的 Ctrl+C，Ctrl 对应 Windows 键。关闭后保持原始按键。",
    "Ctrl+C on this PC is ⌘C on a Mac (and the Windows key is Ctrl there). Off: every key stays as it is.": "此 PC 上的 Ctrl+C 对应 Mac 上的 ⌘C，Windows 键对应 Ctrl。关闭后保持原始按键。",
    "Let other computers control this one": "允许其他电脑控制此电脑", "When a paired computer shares its keyboard and mouse and places this one next to it.": "已配对的电脑共享键鼠并将此电脑放入相邻布局后生效。",
    "Work over admin windows": "控制管理员窗口", "Keeps the keyboard and mouse working while Task Manager or another administrator window is in front. Windows asks for permission each time WinLink starts it. (The sign-in and UAC screens stay off-limits.)": "让键鼠在任务管理器等管理员窗口中继续工作。WinLink 每次启动此功能时，Windows 都会请求授权；不支持登录界面和 UAC 安全桌面。",
    "Connected": "已连接", "Disconnected": "已断开", "Available": "可连接", "Offline": "离线", "Connecting…": "正在连接…", "Reconnecting…": "正在重连…", "Searching": "正在查找",
    "Drag to place": "拖动以排列", "Not touching": "屏幕未相邻", "Not available": "不可用", "Waiting…": "正在等待…", "Starting…": "正在启动…", "Starting": "正在启动",
    "Waiting for it to answer": "等待对方响应", "Place a computer next to this one to start.": "将另一台电脑排列在此屏幕旁即可开始。", "Waiting for the other computers to answer.": "等待其他电脑响应。",
    "Move the pointer off this screen's edge to reach the computers placed below.": "将指针移出屏幕边缘，即可进入下方排列的电脑。",
    "Not touching any screen: the pointer can't get there": "未与任何屏幕相邻，指针无法进入", "Turn on WinLink in the phone's Settings › Accessibility": "请在手机“设置 → 辅助功能”中启用 WinLink",
    "Update WinLink on the phone to use it here": "更新手机上的 WinLink 后即可使用",
    "Looking for your other computers…": "正在查找其他电脑…", "Open WinLink on them. They'll appear here on the same Wi‑Fi, or anywhere once “Connect from anywhere” is on.": "在其他设备上打开 WinLink。同一 Wi-Fi 下会自动显示，启用跨网络连接后也可远程发现。",
    "Connect": "连接", "Reconnect": "重新连接", "Disconnect": "断开连接", "Forget": "取消配对", "Allow": "允许", "Decline": "拒绝", "Send files": "发送文件",
    "Connect from anywhere": "跨网络连接", "Sign in": "登录", "Sign out": "退出登录", "Opening…": "正在打开…", "Connect a device to send files.": "连接设备后即可发送文件。",
    "Send to": "发送到", "Sends to": "发送到", "All devices": "所有设备", "No transfers yet.": "暂无传输任务。", "Cancel": "取消", "No files received yet.": "尚未接收文件。",
    "No files match.": "没有匹配的文件。", "Nothing matches.": "没有匹配的内容。", "Keep for": "保留时长", "day": "天", "days": "天", "Auto-clean received files": "自动清理接收文件",
    "Share clipboard": "共享剪贴板", "Things you copy (and receive) will show up here.": "复制和接收的内容将显示在这里。", "empty": "空", "Save": "保存", "Show": "显示", "Delete": "删除",
    "Text and pictures just appear on your other computers, with nothing to press. Files and folders travel only when you paste (or click Save here).": "文字和图片会自动同步到其他电脑。文件和文件夹在粘贴或点击此处保存时传输。",
    "Share sound": "共享声音", "Play on": "播放到", "Quality": "音质", "Latency": "延迟", "Playing here": "在此播放", "Volume": "音量", "Not playing": "未播放",
    "Auto": "自动", "Lossless": "无损", "CD quality": "CD 音质", "Data saver": "节省流量", "Lowest": "最低", "Low": "低", "Balanced": "均衡", "Smooth": "流畅",
    "Play it on another computer.": "将声音播放到另一台电脑。", "Nothing playing here. Share sound from another device and choose this one to play it here.": "当前没有播放。请在另一台设备上共享声音，并选择此电脑作为播放设备。",
    "Pick a printer below.": "请选择下方的打印机。", "Print here": "在此打印", "Print a file…": "打印文件…", "Share this computer's printers": "共享此电脑的打印机",
    "No printers from other computers": "没有来自其他电脑的打印机", "No printer connected to this computer.": "此电脑未连接打印机。", "No controllers from other computers": "没有来自其他电脑的游戏控制器",
    "Stop": "停止", "Install driver": "安装驱动", "Use here": "在此使用", "Share this computer's controllers": "共享此电脑的游戏控制器", "No controller connected to this computer.": "此电脑未连接游戏控制器。",
    "This computer can't read controllers.": "此电脑无法读取游戏控制器。", "Plug a controller into one computer and use it on another: games here see an Xbox controller.": "将手柄接入一台电脑，即可在另一台电脑使用；游戏会将其识别为 Xbox 控制器。",
    "Drop files on the notch": "将文件拖到刘海区域", "Drag files or folders to the top of the screen and drop them on a device.": "将文件或文件夹拖到屏幕顶部，再放到目标设备上。",
    '"Send to" in the right-click menu': "在右键菜单中显示“发送到”", '"Send with WinLink" in the right-click menu': "在右键菜单中显示“通过 WinLink 发送”",
    "Right-click files or folders in Explorer, choose Send to (on Windows 11: Show more options, then Send to), then WinLink and a device.": "在资源管理器中右键点击文件或文件夹，选择“发送到 → WinLink → 设备”；Windows 11 需先选择“显示更多选项”。",
    "Right-click files or folders: in Files, Scripts › WinLink › a device; in Dolphin, Send with WinLink; in Nemo, Send to a device with WinLink.": "右键点击文件或文件夹：Files 中选择“脚本 → WinLink → 设备”；Dolphin 中选择“通过 WinLink 发送”；Nemo 中选择“通过 WinLink 发送到设备”。",
    "Open at login": "登录时启动", "Show in the menu bar": "在菜单栏显示", "Show in the notification area": "在通知区域显示", "Show in the panel": "在面板显示",
    "Log files": "日志文件", "Kept for troubleshooting; the newest is shown on the Activity page.": "用于排查问题，最新日志显示在活动日志页面。", "Open": "打开",
    "New versions": "新版本", "Install updates automatically": "自动安装更新", "When a new version is out, WinLink installs it and restarts by itself, but only while no sound is playing and no files are moving.": "有新版本时自动安装并重启，仅在没有播放声音和传输文件时进行。",
    "A new version of WinLink": "WinLink 有新版本", "Update now": "立即更新", "What's new": "更新内容", "Release page": "发布页面", "Check now": "立即检查", "Checking for a new version…": "正在检查新版本…",
    "Version": "版本", "Paired with": "已配对设备", "No devices yet": "尚无设备", "Pairing": "配对", "Connections": "连接", "Network": "网络",
    "An X25519 key exchange, confirmed by the 4-digit code both devices show. A device that isn't paired gets nothing.": "通过 X25519 交换密钥，并在两端核对四位配对码。未配对设备无法访问内容。",
    "Each one proves it holds the pairing key, then everything is encrypted with ChaCha20‑Poly1305 and new keys. That's on Wi-Fi too, not only over Tailscale.": "每次连接均验证配对密钥，并使用新密钥和 ChaCha20-Poly1305 加密；Wi-Fi 和 Tailscale 连接均受保护。",
    "Nothing logged yet.": "暂无日志。", "just now": "刚刚", "None": "无", "This Mac": "此 Mac", "This PC": "此 PC", "This computer": "此电脑",
    "Waiting for": "等待", "to allow. It should show this code.": "允许连接，对方应显示此配对码。", "On": "位于", "its default printer": "默认打印机",
    "Your other computers and phones can print to it.": "其他电脑和手机可以使用它打印。",
    "· its default printer": "· 默认打印机", ". Your other computers and phones can print to it.": "。其他电脑和手机可以使用它打印。",
    "Wants to pair again. Only allow if you reinstalled WinLink on it.": "对方请求重新配对，仅在确实重新安装过 WinLink 时允许。", "Wants to reconnect.": "对方请求重新连接。",
    "Text, images and files copied here appear on your other computers, and theirs here. Files travel only when you paste them (⌘V in Finder).": "在这里复制的文字、图片和文件会同步到其他电脑，反之亦然。文件仅在粘贴时传输（访达中使用 ⌘V）。",
    "Text, images and files copied here appear on your other computers, and theirs here. Files travel only when you paste them.": "在这里复制的文字、图片和文件会同步到其他电脑，反之亦然。文件仅在粘贴时传输。",
    "Lossless on the same Wi‑Fi, CD quality over Tailscale.": "同一 Wi-Fi 下使用无损音质，通过 Tailscale 时使用 CD 音质。",
    "32-bit float, exactly what this computer plays. Most data (about 3 Mbit/s).": "32 位浮点音频，与此电脑播放的内容一致，流量较高（约 3 Mbit/s）。",
    "16-bit, half the data of lossless. Sounds the same to most ears.": "16 位音频，流量约为无损的一半，多数情况下听感相近。",
    "16-bit mono at half the sample rate: an eighth of the data, for weak links.": "16 位单声道、半采样率，流量约为八分之一，适合网络较弱时使用。",
    "As low as this network allows: starts around 40 ms on Wi‑Fi and only adds delay if sound breaks up. Changes apply instantly.": "根据网络状况尽量降低延迟：Wi-Fi 下约从 40 毫秒起，仅在声音断续时增加缓冲。更改立即生效。",
    "About 20 ms, for videos and games on good Wi‑Fi. May crackle on a busy network. Changes apply instantly.": "约 20 毫秒，适合良好 Wi-Fi 下的视频和游戏；网络繁忙时可能出现杂音。更改立即生效。",
    "About 50 ms. Lip-sync stays right for video. Changes apply instantly.": "约 50 毫秒，适合视频音画同步。更改立即生效。",
    "About 120 ms. A safe middle ground. Changes apply instantly.": "约 120 毫秒，兼顾稳定性与延迟。更改立即生效。",
    "About 300 ms. Never crackles, even on weak links; good for music. Changes apply instantly.": "约 300 毫秒，适合网络较弱时稳定播放音乐。更改立即生效。",
    "Playing": "正在播放", "Icon in the menu bar": "菜单栏图标", "Icon in the notification area": "通知区域图标", "Icon in the panel": "面板图标",
    "WinLink starts when you log in, without a window, in the menu bar, and reconnects to your devices.": "登录后在菜单栏启动 WinLink，不打开窗口，并自动重新连接设备。",
    "WinLink starts when you log in, without a window, in the tray, and reconnects to your devices.": "登录后在托盘启动 WinLink，不打开窗口，并自动重新连接设备。",
    "Open WinLink, see who's connected and share sound from the top of the screen.": "在屏幕顶部打开 WinLink、查看连接设备及共享声音。",
    "Keeps WinLink available when its window is closed.": "关闭窗口后仍可使用 WinLink。",
    "Off · connect your devices on any network, using Tailscale.": "已关闭；启用后可通过 Tailscale 跨网络连接设备。",
    "Sign in to Tailscale to finish. Use the same account everywhere.": "请登录 Tailscale 完成设置，所有设备使用同一账户。",
    "Waiting for approval in your Tailscale admin console.": "等待在 Tailscale 管理后台批准设备。", "Connecting to Tailscale…": "正在连接 Tailscale…",
    "Remove": "移除", "Remove from list": "从列表移除", "to": "发送到", "from": "来自",
    "Could not save the setting. Try again.": "设置保存失败，请重试。", "Something went wrong. Details are on the Activity page.": "操作失败，请在活动日志页面查看详情。",
    "Copied the log to the clipboard.": "日志已复制到剪贴板。", "Connect to another computer first.": "请先连接另一台电脑。", "That device isn't connected any more.": "该设备已断开连接。", "Nothing to send there.": "没有可发送的内容。",
    "Show in Finder": "在访达中显示", "Turn sharing off and on again to retry.": "关闭并重新开启共享以重试。",
  };
  const patterns = [
    [/^Wants to connect to this (Mac|PC)\. Check both show the same code\.$/, (_, kind) => `请求连接此 ${kind}，请核对两端配对码是否一致。`],
    [/^Share this (Mac|PC)'s sound$/, (_, kind) => `共享此 ${kind} 的声音`],
    [/^Off\. Turn it on to play this (Mac|PC)'s sound on another device\.$/, (_, kind) => `当前已关闭，启用后将此 ${kind} 的声音播放到其他设备。`],
    [/^On · signed in until (.+)$/, (_, date) => `已开启 · 登录有效期至 ${date}`],
    [/^On · (\d+) received files \((.+)\) · next goes to the Trash in (\d+) days$/, (_, n, size, days) => `已开启 · ${n} 个接收文件（${size}）· 下次清理在 ${days} 天后`],
    [/^(\d+) of (\d+) shared\. Choose which your other computers( and phones)? can (print to|use)\.$/, (_, a, b, phones) => `已共享 ${a} / ${b} 个，可选择允许其他电脑${phones ? '和手机' : ''}使用的设备。`],
    [/^In use here, from (.+)$/, (_, name) => `正在此处使用，来自 ${name}`],
    [/^Playing from (.+) · (.+) kHz (.+) · (\d+) ms behind( · via Tailscale)?$/, (_, name, rate, bits, ms, remote) => `正在播放 ${name} 的声音 · ${rate} kHz ${bits} · 延迟 ${ms} 毫秒${remote ? ' · 通过 Tailscale' : ''}`],
    [/^(from|to) (.+)$/, (_, dir, text) => `${dir === 'from' ? '来自' : '发送到'} ${text.replace(/(\d+) s ago/g, '$1 秒前').replace(/(\d+) min ago/g, '$1 分钟前')}`],
    [/^· (\d+) of (\d+) files$/, (_, a, b) => `· ${a} / ${b} 个文件`],
    [/^· Saved · (.+)$/, (_, size) => `· 已保存 · ${size}`],
    [/^· Cancelled on (.+) · removed$/, (_, name) => `· 已在 ${name} 取消 · 已移除`],
    [/^· (\d+)% · retrying: no response in time$/, (_, n) => `· ${n}% · 响应超时，正在重试`],
    [/^(\d+) connected$/, (_, n) => `已连接 ${n} 台设备`],
    [/^This (Mac|PC) · (.+)$/, (_, kind, name) => `此 ${kind} · ${name}`],
    [/^This (Mac|PC) is “(.+)”\.$/, (_, kind, name) => `此 ${kind} 的名称为“${name}”。`],
    [/^Share this (Mac|PC)'s keyboard and mouse$/, (_, kind) => `共享此 ${kind} 的键盘与鼠标`],
    [/^Following (.+)'s keyboard and mouse(.*)$/, (_, name, tail) => `正在使用 ${name} 的键盘与鼠标${tail}`],
    [/^(\d+) s ago$/, (_, n) => `${n} 秒前`], [/^(\d+) min ago$/, (_, n) => `${n} 分钟前`],
    [/^(\d+) of (\d+)(.*)$/, (_, a, b, tail) => `${a} / ${b}${tail === ' lines' ? ' 条日志' : tail}`],
    [/^(\d+) new lines waiting · paused$/, (_, n) => `${n} 条新日志等待显示 · 已暂停`],
    [/^Up to date \((.+)\)\.$/, (_, v) => `已是最新版本（${v}）。`],
    [/^This is WinLink (.+)\.$/, (_, v) => `当前版本为 WinLink ${v}。`],
    [/^Downloading WinLink (.+)… (\d+)%$/, (_, v, n) => `正在下载 WinLink ${v}… ${n}%`],
    [/^Installing WinLink (.+)\. WinLink restarts by itself in a moment\.$/, (_, v) => `正在安装 WinLink ${v}，稍后会自动重启。`],
    [/^WinLink (.+) is out\. This is (.+)\.( Download it from the release page\.)?$/, (_, latest, current, download) => `WinLink ${latest} 已发布，当前版本为 ${current}。${download ? '请前往发布页面下载。' : ''}`],
    [/^(.+) ms · Wi-Fi( through WinLink)?$/, (_, ms, relay) => `${ms} 毫秒 · Wi-Fi${relay ? '，通过 WinLink' : ''}`],
    [/^Show in (.+)$/, (_, where) => `在 ${where} 中显示`],
    [/^TCP (\d+) for connections; UDP 50556 and Bonjour to find devices nearby; Tailscale for other networks\. Same Wi-Fi is always used when it's there\.$/, (_, port) => `通过 TCP ${port} 连接，使用 UDP 50556 和 Bonjour 发现附近设备；跨网络使用 Tailscale。同一 Wi-Fi 可用时优先使用。`],
  ];
  let language = "en";
  try { if (localStorage.getItem("language") === "zh-CN") language = "zh-CN"; } catch {}
  const originals = new WeakMap(), attributes = new WeakMap();
  function translate(text) {
    text = String(text ?? "");
    if (language !== "zh-CN") return text;
    const trimmed = text.trim();
    let result = zh[trimmed];
    if (result === undefined) for (const [pattern, render] of patterns) {
      if (pattern.test(trimmed)) { result = trimmed.replace(pattern, render); break; }
    }
    return result === undefined ? text : text.replace(trimmed, result);
  }
  function localize(root) {
    if (!root) return;
    const walker = document.createTreeWalker(root, NodeFilter.SHOW_TEXT);
    while (walker.nextNode()) {
      const node = walker.currentNode;
      if (node.parentElement?.closest("script, style, [data-user-content], #logbox")) continue;
      const previous = originals.get(node);
      const source = previous && node.nodeValue === previous.rendered ? previous.source : node.nodeValue;
      const rendered = translate(source);
      if (node.nodeValue !== rendered) node.nodeValue = rendered;
      originals.set(node, {source, rendered});
    }
    for (const element of root.querySelectorAll("[title], [placeholder], [aria-label]")) {
      if (element.closest("[data-user-content], #logbox") || element.matches(".tile[title], [data-speed]")) continue;
      const saved = attributes.get(element) || {};
      for (const name of ["title", "placeholder", "aria-label"]) {
        if (!element.hasAttribute(name)) continue;
        const current = element.getAttribute(name), previous = saved[name];
        const source = previous && current === previous.rendered ? previous.source : current;
        const rendered = translate(source);
        element.setAttribute(name, rendered);
        saved[name] = {source, rendered};
      }
      attributes.set(element, saved);
    }
    document.documentElement.lang = language;
  }
  return {get language() { return language; }, setLanguage(value) { language = value === "zh-CN" ? value : "en"; }, translate, localize};
})();
