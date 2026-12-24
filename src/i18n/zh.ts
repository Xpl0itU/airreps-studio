import { CONNECT2_ZH } from "./parts/connect2.zh";
import { CONTROLS2_ZH } from "./parts/controls2.zh";
import { DEVICE_ZH } from "./parts/device.zh";
import { FIRMWARE2_ZH } from "./parts/firmware2.zh";
import { HELP_ZH } from "./parts/help.zh";
import { HOME_ZH } from "./parts/home.zh";
import { OFFLINE_ZH } from "./parts/offline.zh";
import { REPORT_ZH } from "./parts/report.zh";
import { REPORTS2_ZH } from "./parts/reports2.zh";
import { SETUPS_ZH } from "./parts/setups.zh";
import { SHELL_ZH } from "./parts/shell.zh";
import { SOUND_ZH } from "./parts/sound.zh";
import type { MessageKey } from "./en";

export const ZH: Record<MessageKey, string> = {
  // Common / shared
  "common.left": "左耳",
  "common.right": "右耳",
  "common.case": "充电仓",
  "common.headphones": "耳机",
  "common.center": "中置",
  "common.primary": "主耳",
  "common.partner": "副耳",
  "common.headset": "头戴耳机",
  "common.copy": "复制",
  "common.copied": "已复制",
  "common.cancel": "取消",
  "common.close": "关闭",
  "common.refresh": "刷新",
  "common.recheck": "重新检测",
  "common.checking": "检测中…",
  "common.connecting": "连接中…",
  "common.saving": "保存中…",
  "common.reading": "读取中…",
  "common.reset": "重置",
  "common.save": "保存",
  "common.restore": "恢复",
  "common.dismiss": "忽略",
  "common.write": "写入",
  "common.read": "读取",
  "common.clear": "清除",
  "common.all": "全部",
  "common.on": "开",
  "common.off": "关闭",
  "common.active": "当前生效",
  "common.unknown": "未知",
  "common.notReported": "未上报",
  "common.supported": "支持",
  "common.notSupported": "不支持",
  "common.startOver": "重新开始",
  "common.clipboardBlocked": "剪贴板权限被阻止",
  "common.paste": "粘贴",

  // Chipset display names
  "chipset.tigerbuilder": "悦虎 (TigerBuilder)",
  "chipset.huilian": "慧联 (Huilian)",
  "chipset.hr": "洛达 HR (BullSuper)",
  "chipset.tbFull": "悦虎 (TigerBuilder) · YFY",
  "chipset.hlFull": "慧联 (Huilian) · StarFun",
  "chipset.hrFull": "洛达 HR (BullSuper)",
  "chipset.bluetrum": "中科蓝讯 (Bluetrum)",
  "chipset.btFull": "中科蓝讯 (Bluetrum) · SPP",

  // Header & navigation
  "header.homeAria": "AirReps Studio 首页",
  "header.studioTools": "离线工具",
  "header.demoMode": "演示模式",
  "header.connected": "已连接",
  "header.compatibleModels": "支持机型",
  "header.modelsShort": "机型",
  "header.languageAria": "切换语言",

  // Tabs
  "tabs.sectionsAria": "功能标签",
  "tabs.controls": "控制",
  "tabs.eq": "均衡器 (EQ)",
  "tabs.identity": "设备信息",
  "tabs.firmware": "固件刷机",
  "tabs.lab": "高级实验室",
  "tabs.labShort": "高级",
  "tabs.eqShort": "均衡器",
  "tabs.labTitle": "高级实验室：固件提取、NVKEY 读写、蓝牙数据包控制台",
  "tabs.fotaLockHint": "请先完成或取消当前固件刷写",
  "tabs.needsDeviceTitle": "请先连接耳机以使用「{tab}」",
  "tabs.needsDeviceBody":
    "在上方连接耳机即可解锁实时控制；均衡器 (EQ) 与固件刷机页面支持离线浏览。",

  // Footer
  "footer.disclaimer":
    "AirReps Studio · 由 AirReps 社区开发，与 Apple、Airoha、FlyCC、StarFun、BullSuper 或中科蓝讯 (Bluetrum) 无隶属关系。",
  "footer.sourceOnGithub": "GitHub 源码",
  "footer.version": "版本 {version}",

  // Connect Panel (Home)
  "connect.supportedChipsetsAria": "支持的方案芯片",
  "connect.supports": "支持方案",
  "connect.headlineTop": "你的 AirReps 耳机，",
  "connect.headlineAccent": "全部功能一键解锁。",
  "connect.subtitle":
    "浏览器直连刷入固件、10 段参量均衡器 (EQ) 调音、调节降噪与手势、修复 iOS 弹窗 —— 无需安装 App。",
  "connect.connectEarbuds": "连接耳机",
  "connect.browseFirmware": "浏览固件库",
  "connect.readyInBrowser": "当前浏览器已就绪 · 零安装，蓝牙直连耳机",
  "connect.readyInBleBrowser":
    "已就绪 (Web Bluetooth BLE) · 支持安卓 Chrome/Edge 及 iOS Bluefy 直连（悦虎；慧联的 BLE 连接尚未经过测试）",
  "connect.unsupportedBrowser":
    "请在电脑或安卓端使用 Chrome / Edge（或 iOS 端使用 Bluefy 浏览器）打开以连接耳机。均衡器 (EQ) 与固件库支持任意浏览器访问。",
  "connect.iosBluefyTitle": "没有电脑？可在 iPhone / iPad 上尝试 Bluefy",
  "connect.couldntConnect": "连接失败",
  "connect.connectingBle": "正在通过 BLE 连接…",
  "connect.tryBle": "尝试 BLE 连接 (Beta)",
  "connect.connectBle": "通过 BLE 连接 (Beta)",
  "connect.connectingBridge": "正在通过桥接连接…",
  "connect.connectBridge": "通过 macOS 蓝牙桥接连接",
  "connect.bridgeDetectedReady": "macOS 蓝牙桥接 v{version} 运行中 · 可直接连接",
  "connect.bridgeTitle": "启动 AirReps macOS 蓝牙桥接",
  "connect.copiedCmd": "已复制命令",
  "connect.copyCmd": "复制命令",
  "connect.retryBridge": "重试 macOS 蓝牙桥接",
  "connect.chooseBridgeAria": "从 macOS 蓝牙桥接选择耳机",
  "connect.chooseBridgeTitle": "选择 macOS 蓝牙桥接发现的耳机",
  "connect.pillarsAria": "核心功能",
  "connect.pillar1Title": "固件刷机与 iOS 弹窗",
  "connect.pillar1Body":
    "刷入 Ultra 等社区固件、修复原生 iOS 弹窗，双耳版本保持同步。",
  "connect.pillar2Title": "10 段参量均衡器 (EQ)",
  "connect.pillar2Body":
    "实时拖拽频响曲线调音，内置精选预设、分享码导入及慧联音效配置。",
  "connect.pillar3Title": "主动降噪、空间音频与手势",
  "connect.pillar3Body":
    "精细调节降噪、抗风噪、听力辅助 (助听)、头部追踪、按压灵敏度与点头接听。",
  "connect.pillar4Title": "设备信息、改名与 QC 质检卡",
  "connect.pillar4Body":
    "核验芯片方案与固件版本、同步修复双耳蓝牙名称、实时查看电量并导出 QC 质检卡。",
  "connect.beforeYouConnect": "连接前准备",
  "connect.cantFindBuds": "找不到耳机？",
  "connect.helpBody":
    "在浏览器弹窗中选择已配对的耳机，系统会自动识别悦虎 (TigerBuilder)、慧联 (Huilian)、洛达 HR (BullSuper) 和中科蓝讯 (Bluetrum)。若为悦虎耳机可仅筛选悦虎设备。",
  "connect.helpMac":
    "macOS 上老款 AB1562AE 若无法打开 RFCOMM 通道 1，可改用 BLE GATT (Beta) 或 macOS 蓝牙桥接。",
  "connect.filterTbOnly": "只显示悦虎 (TigerBuilder)",
  "connect.bleTipMac":
    "macOS BLE 提示：先在系统蓝牙中断开耳机（或开盖进入配对状态），即可在 Chrome BLE 列表中看到设备。",
  "connect.step1Title": "先与电脑蓝牙配对",
  "connect.step1Body": "在系统蓝牙设置中连接好耳机。",
  "connect.step2Title": "取出左右双耳",
  "connect.step2Body": "保持双耳唤醒且主副耳已互联。",
  "connect.step3Title": "关闭手机配套 App",
  "connect.step3Body": "彻底退出手机上的 FlyCC、StarFun 或 BullSuper。",

  // 连接排查指引（按平台与连接方式给出下一步，见 lib/connectGuidance.ts）
  "guide.pickerTitle": "列表里没有你的耳机？",
  "guide.whatToTry": "可以这样排查",
  "guide.otherOptions": "其他可尝试的方法",
  "guide.details": "技术细节",
  "guide.tryAgain": "重试",
  "guide.connectSerial": "连接耳机（串口）",
  "guide.stepBudsOut": "将左右耳机都从充电盒中取出，保持唤醒且彼此互联。",
  "guide.stepCloseApps":
    "关闭手机上的 FlyCC / StarFun / BullSuper，或暂时关闭手机蓝牙。同一时间只能有一个应用与耳机通信。",
  "guide.phoneCloseApps":
    "关闭本手机上的 FlyCC、StarFun 和 BullSuper，但请保持手机蓝牙开启。同一时间只能有一个应用与耳机通信。",
  "guide.genericSummary":
    "连接在 Studio 与耳机建立通信之前就失败了，耳机未被做任何改动。",
  "guide.handshakeSummary":
    "连接已打开，但耳机没有以悦虎、慧联、洛达 HR 或中科蓝讯协议应答，因此未做任何改动。",
  "guide.handshakeWrongDevice": "确认选中的是你的耳机，而不是其他蓝牙设备。",
  "guide.tryOtherEntry":
    "列表里有多个同名耳机条目？请改选另一个，只有其中一个是控制通道。",
  "guide.standardEntrySummary":
    "你打开的是标准串口条目，但那里没有任何应答。慧联、HR 和 Bluetrum 耳机使用该条目，悦虎 (TigerBuilder) 耳机则有自己的条目。耳机上没有任何改动。",
  "guide.standardEntryTb":
    "是悦虎 (TigerBuilder) 耳机？请点击“只显示悦虎 (TigerBuilder)”，并在该列表中选择你的耳机。",
  "guide.unknownChip":
    "仍然没有反应？那么它们很可能是正品 AirPods，或使用了 Studio 无法通信的芯片（在非常便宜的仿品中很常见）。",
  "guide.tbListSummary":
    "此列表只显示带有悦虎 (TigerBuilder) 控制通道的耳机。耳机上没有任何改动。",
  "guide.tbListEmpty":
    "已连接但不在列表里？那么它们很可能不是悦虎 (TigerBuilder) 耳机。慧联、HR 和 Bluetrum 耳机只会出现在“连接耳机”的列表中。",
  "guide.unsupportedSummary": "当前浏览器无法连接耳机。",
  "guide.useChromeEdge": "请在电脑或安卓手机上使用 Chrome 或 Edge 打开 Studio。",
  // 浏览器有此接口，但在列表打开之前就结束了请求
  "guide.noListTitle": "浏览器没有显示设备列表",
  "guide.noListSummary": "浏览器立即结束了搜索，因此没有设备可选。这不是耳机的问题，耳机未被做任何改动。",
  "guide.noListChromeAndroid":
    "请使用 Google Chrome 打开 Studio。部分安卓浏览器（例如 Yandex 浏览器）不会显示这个列表。",
  "guide.noListChrome":
    "请使用 Google Chrome 或 Microsoft Edge 打开 Studio。部分其他浏览器不会显示这个列表。",
  "guide.noListSettings":
    "已经在使用 Chrome 或 Edge？请点击地址栏旁的图标打开网站设置，确认本页面的蓝牙和串行端口未被屏蔽，然后重新加载页面。",
  // macOS：浏览器侧的任何失败都引导到蓝牙桥接
  "guide.macPickerTitle": "列表里没有耳机？请使用 macOS 蓝牙桥接",
  "guide.macPickerSummary":
    "在 Mac 上，Chrome 的列表经常不显示已配对的耳机，而且 macOS 会阻止浏览器在慧联及老款悦虎 (AB1562AE) 耳机上打开正确的蓝牙通道。蓝牙桥接是在本机运行的小工具，可以同时绕过这两个问题。",
  "guide.macPortSummary":
    "macOS 不允许浏览器打开耳机的蓝牙通道。这是 macOS 在慧联及老款悦虎 (AB1562AE) 耳机上的已知限制。蓝牙桥接是在本机运行的小工具，可以绕过它。",
  "guide.macHandshakeSummary":
    "端口已打开，但耳机始终没有应答，因此未做任何改动。在 Mac 上这通常是因为 macOS 给了浏览器错误的蓝牙通道。蓝牙桥接是在本机运行的小工具，会打开正确的通道。",
  "guide.macBleSummary":
    "低功耗蓝牙 (BLE) 没有找到或连上耳机。在 Mac 上蓝牙桥接更可靠：它是一个小工具，直接与已连接到 macOS 的耳机通信。",
  "guide.macGenericSummary":
    "在 Mac 上，最可靠的连接方式是蓝牙桥接，一个在本机运行的小工具。",
  "guide.macBtPermission":
    "如果列表提示蓝牙已关闭或未获授权，请打开“系统设置 → 隐私与安全性 → 蓝牙”，为浏览器打开开关，然后退出并重新打开浏览器。",
  "guide.macBleAlt":
    "不方便用终端？可以试试“通过 BLE 连接 (Beta)”：先在 macOS 蓝牙设置中断开耳机（或开盖进入配对模式），耳机才会出现在 BLE 列表中。支持悦虎；慧联的 BLE 连接尚未经过测试，不支持洛达 HR 和中科蓝讯 (Bluetrum)。",
  "guide.bridgeWhy":
    "macOS 会阻止浏览器在慧联及老款悦虎 (AB1562AE) 耳机上打开正确的蓝牙通道。蓝牙桥接是只在本机 (127.0.0.1) 运行的小工具，负责把蓝牙数据转交给本页面。",
  "guide.bridgeReady":
    "macOS 蓝牙桥接 (v{version}) 已在本机运行，直接通过它连接即可。",
  "guide.bridgeUpdateTitle": "请更新 macOS 蓝牙桥接",
  "guide.bridgeOutdated":
    "这台 Mac 上运行的蓝牙桥接是旧版本 (v{version})。旧版本可能会打开错误的蓝牙通道，v{latest} 已修复。",
  "guide.bridgeUpdateStep":
    "在运行它的终端窗口按 Ctrl+C 停止，然后粘贴并运行以下命令：",
  "guide.bridgeStep1":
    "在 macOS 蓝牙设置中连接耳机，并将左右耳机都从充电盒中取出。",
  "guide.bridgeStep2":
    "打开“终端”（按 ⌘ 空格，输入 Terminal 后回车），粘贴并运行以下命令：",
  "guide.bridgeStep3":
    "保持该终端窗口开着。如果 macOS 询问是否允许“终端”使用蓝牙，请选择“允许”。",
  "guide.bridgeStep4": "回到本页面，点击“通过 macOS 蓝牙桥接连接”。",
  "guide.bridgeNoDevicesSummary":
    "蓝牙桥接正在运行，但没有发现已连接到这台 Mac 的耳机。",
  "guide.bridgeNoDevicesStep":
    "打开“系统设置 → 蓝牙”，在那里连接耳机，状态需显示为“已连接”。",
  "guide.bridgeOtherChipStep":
    "已显示“已连接”却仍找不到？那么耳机很可能使用了 Studio 不支持的芯片，这在很便宜的复刻版中很常见。",
  "guide.bridgeFailedSummary":
    "蓝牙桥接未能与耳机建立可用的连接，耳机未被做任何改动。",
  "guide.bridgeRestartStep":
    "在终端窗口按 Ctrl+C 停止桥接，重新运行命令后再重试。",
  // Windows / Linux（Web Serial 串口）
  "guide.winPickerSummary":
    "这个列表只显示已在 Windows 中配对并连接的耳机。你的耳机未被做任何改动。",
  "guide.winPair":
    "打开 Windows“设置 → 蓝牙和其他设备”，在那里配对耳机。将左右耳机取出充电盒，等到状态显示为“已连接”。",
  "guide.winRepair":
    "仍然是空的（“未找到兼容设备”）？在 Windows 蓝牙设置中选择“删除设备”，重新配对耳机，然后关闭并重新打开浏览器。",
  "guide.linuxPickerSummary":
    "这个列表只显示已在本机系统蓝牙设置中配对并连接的耳机。你的耳机未被做任何改动。",
  "guide.linuxPair":
    "在系统蓝牙设置中配对耳机，将左右耳机取出充电盒，等到状态显示为“已连接”。",
  "guide.linuxRepair":
    "仍然是空的？在蓝牙设置中移除耳机，重新配对，然后关闭并重新打开浏览器。",
  // Android Chrome（Web Serial 串口）：列表只包含手机已连接的耳机
  "guide.androidPickerSummary":
    "这个列表只显示已在这部手机的蓝牙设置中连接的耳机。你的耳机未被做任何改动。",
  "guide.androidPair":
    "打开 Android 的蓝牙设置，在那里配对耳机。将左右耳机取出充电盒，等到状态显示为“已连接”。",
  "guide.androidRepair":
    "仍然是空的？在 Android 蓝牙设置中取消保存（忘记）耳机，重新配对，然后关闭并重新打开浏览器。",
  "guide.androidOtherChip":
    "Android 蓝牙设置中已显示“已连接”，列表却仍是空的？那么它们可能是正品 AirPods，或使用了 Studio 不支持的芯片，这在很便宜的复刻版中很常见。",
  "guide.androidBleConnectSummary":
    "BLE 连接没有完成，耳机未被做任何改动。在 Android 上，使用“连接耳机”最可靠。",
  "guide.androidPortBusy":
    "关闭其他可能占用耳机的程序：其他的 Studio 标签页或浏览器，以及这部手机上的 FlyCC / StarFun / BullSuper。",
  "guide.androidSerialAlt":
    "“连接耳机（串口）”更快也更稳定。请先在 Android 的蓝牙设置中连接耳机。",
  "guide.pickEntry":
    "回到这里点击“连接耳机”，选择以你耳机蓝牙名称显示的条目。如果同一名称出现两次，它们是两个不同的通道：悦虎 (TigerBuilder) 耳机请选择以 0099-aabbccddeeff 结尾的那一个，慧联 (Huilian) 和洛达 HR 耳机请选择另一个。",
  "guide.bleAlt":
    "或者使用“通过 BLE 连接 (Beta)”。它支持悦虎耳机（慧联的 BLE 连接尚未经过测试），且不需要串口。洛达 HR 和中科蓝讯 (Bluetrum) 耳机无法使用此方式。",
  "guide.portOpenSummary":
    "浏览器找到了耳机，但无法打开它的蓝牙串口。耳机未被做任何改动。",
  "guide.portBusy":
    "关闭其他可能占用耳机的程序：本机上其他的 Studio 标签页或浏览器，以及手机上的 FlyCC / StarFun / BullSuper。",
  // 低功耗蓝牙 (Web Bluetooth)
  "guide.blePickerSummary":
    "BLE 列表会显示附近所有的蓝牙设备。显示为“未知或不受支持的设备”的条目是没有广播名称的设备，无法分辨它们是什么。",
  "guide.bleStepName":
    "找到以你耳机蓝牙名称显示的条目。列表打开期间会持续扫描，请稍等几秒。",
  "guide.bleStepPairingMode":
    "没有出现？让耳机进入配对模式（左右耳机放入充电盒并打开盒盖），然后重新打开列表。如果仍未出现，请在本机蓝牙设置中断开耳机后再试一次。",
  "guide.bleStepChipsets":
    "BLE (Beta) 支持悦虎耳机。慧联耳机的 BLE 连接尚未在实机上测试。洛达 HR (BullSuper) 和中科蓝讯 (Bluetrum) 耳机无法通过 BLE 连接：请在电脑或安卓手机的 Chrome 或 Edge 中使用“连接耳机（串口）”。",
  "guide.serialAlt": "耳机与这台电脑配对后，“连接耳机（串口）”更快也更稳定。",
  "guide.androidPerms":
    "打开蓝牙和定位，并在 Android 询问时允许浏览器查找附近设备。",
  "guide.androidBuds":
    "将左右耳机从充电盒中取出，并关闭这部手机上的 FlyCC / StarFun。",
  "guide.iosBluefy":
    "在 iPhone 和 iPad 上只有 Bluefy 浏览器可以使用蓝牙，Safari 和 Chrome 都不行。",
  "guide.iosNoSystemLink":
    "此页面无法使用 iPhone 自身与耳机的连接。Bluefy 必须另外通过低功耗蓝牙 (BLE) 连接耳机。",
  "guide.iosCaseFirst":
    "点“连接”之前，先把左右耳机都放入充电盒并保持盒盖打开。此时以及取出后的短时间内，Bluefy 通常能找到它们。",
  "guide.iosTakeOutNext":
    "仍然不行？请把左右耳机都从充电盒中取出，然后立即重试。几分钟后通常就找不到它们了。",
  "guide.iosPickName":
    "在 Bluefy 的列表中选择显示耳机名称的那一行，不要选“Unknown”（未知）行、Sonos 音箱、手机或正品 AirPods。",
  "guide.iosHrComputer": "洛达 HR (BullSuper) 耳机需要使用装有 Chrome 或 Edge 的电脑。",
  "guide.iosFirmwareComputer":
    "iPhone 和 iPad 上禁止更新固件（低功耗蓝牙传输可能在中途卡住）。请在电脑上使用 Chrome 或 Edge 更新固件。",
  "guide.iosUseComputer":
    "仍然无法连接？iPhone 支持仍处于实验阶段，并非对所有人都有效。在电脑上使用 Chrome 或 Edge 是最可靠的方式。",
  "guide.iosNoBtBrowsers":
    "iPhone 和 iPad 上的 Safari、Chrome 和 Firefox 都完全无法使用蓝牙，只有 Bluefy 可以。",
  "guide.iosNothingFoundSummary":
    "Bluefy 关闭了列表，没有找到可用的耳机。耳机通常只有在打开的充电盒中，以及取出后的短时间内才会出现。",
  "connect.iosPrepTitle": "在 iPhone 或 iPad 上连接之前",
  "connect.findBuds": "查找我的耳机",
  "connect.filteredHint": "列表只显示看起来像耳机的设备。",
  "connect.showAllDevices": "显示全部设备",
  "connect.filteredMissed":
    "刚才的列表只显示看起来像耳机的设备。如果没有你的耳机，请打开完整列表，选择不是音箱、手机或正品 AirPods 的那一行。",
  "connect.iosGetBluefy": "获取 Bluefy（免费）",
  "connect.iosBluefyBody":
    "iPhone 上的 Safari 和 Chrome 无法使用蓝牙。请安装 Bluefy，然后在其中打开此链接以使用控制与均衡器（悦虎耳机可通过 BLE 连接；慧联耳机的 BLE 连接尚未在实机上测试）。固件更新需要在电脑上使用 Chrome 或 Edge。",
  "connect.iosCopyLink": "复制链接",
  "connect.iosTileBudsTitle": "耳机放入充电盒",
  "connect.iosTileBudsBody": "左右耳都放入，盒盖打开",
  "connect.iosTileGenuineTitle": "收起正品 AirPods",
  "connect.iosTileGenuineBody": "把正品 AirPods 放回充电盒",
  "connect.iosTileTakeOutTitle": "仍然不行？",
  "connect.iosTileTakeOutBody": "取出耳机后立即重试",
  "connect.iosTilePickTitle": "选对那一行",
  "connect.iosTilePickBody": "不是 Sonos、手机或正品 AirPods",
  "connect.iosWhy": "为什么要这样做？",
  "connect.step1AndroidTitle": "打开蓝牙",
  "connect.step1AndroidBody": "Android 询问时，允许“附近的设备”和位置权限。",
  "connect.step1AndroidPairTitle": "先与这部手机配对",
  "connect.step1AndroidPairBody": "先在 Android 的蓝牙设置中连接好耳机。",
  "connect.step3AndroidBody": "彻底退出这部手机上的 FlyCC、StarFun 或 BullSuper。",
  "tabs.mobileNavAria": "Studio 功能分区",
  "guide.bleUnavailableSummary": "浏览器无法使用蓝牙，因此没有显示设备列表。",
  "guide.btOn": "确认蓝牙已打开。",
  "guide.btPermission":
    "在本设备的系统设置中允许浏览器使用蓝牙（Android 为“附近设备”权限），并检查浏览器中本页面的网站设置。",
  "guide.bleConnectSummary":
    "已选中耳机，但 BLE 连接没有完成。耳机未被做任何改动。",
  "guide.bleKeepClose": "保持耳机唤醒并靠近本设备，然后重试。",
  "guide.bleNoServiceSummary":
    "你选择的设备没有提供悦虎或慧联的控制服务。它可能是其他蓝牙设备，或是无法通过 BLE 连接的洛达 HR (BullSuper) 或中科蓝讯 (Bluetrum) 耳机。",
  // Brave：默认禁用 Web Bluetooth
  "guide.braveTitle": "Brave 默认关闭了 Web Bluetooth",
  "guide.braveSummary":
    "Brave 出厂即禁用 Web Bluetooth API，因此设备列表无法打开。你的耳机没有问题。开启方法：",
  "guide.braveProactiveSummary":
    "Brave 出厂即禁用 Web Bluetooth API，本页面目前无法使用蓝牙。请在连接前先开启：",
  "guide.braveStep1":
    "打开新标签页并访问 {flag}（Brave 不允许网页直接链接到该地址，请使用“复制地址”）。",
  "guide.braveStep2":
    "将“Web Bluetooth API”设为 Enabled，然后点击 Relaunch 重启浏览器。",
  "guide.braveStep3": "回到本页面重新连接。",
  "guide.braveAltSerial":
    "也可以跳过以上步骤：“连接耳机（串口）”在 Brave 中无需任何设置即可使用。",
  "guide.braveAltBridge":
    "或者使用“通过 macOS 蓝牙桥接连接”，它不需要 Web Bluetooth。",
  "guide.braveAltOther":
    "或者改用 Chrome 或 Edge 打开 Studio，它们默认开启 Web Bluetooth。",
  "guide.braveCopy": "复制地址",
  "guide.braveCopied": "已复制地址",
  "guide.bleOffTitle": "当前浏览器关闭了 Web Bluetooth",
  "guide.bleOffSummary":
    "当前浏览器禁用了 Web Bluetooth API，因此设备列表无法打开。你的耳机没有问题。",

  // Device Hero
  "hero.demoSimulated": "演示模式 · 模拟耳机数据",
  "hero.bluetoothSpp": "蓝牙 SPP",
  "hero.unpatched86510": "865.10 原版未修补",
  "hero.fw": "固件",
  "hero.chip": "芯片",
  "hero.sdk": "SDK",
  "hero.model": "型号",
  "hero.huilianUnknownModel": "慧联耳机（{code}）",
  "hero.huilianUnknownModelNoCode": "慧联耳机",
  "hero.huilianUnknownNote":
    "Studio 还无法识别这个型号代码，因此不会显示具体型号，也不会为它提供固件库中的固件。请提交一份问题报告，以便我们添加。",
  "hero.hrUnknownModel": "HR 耳机（{code}）",
  "hero.hrUnknownModelNoCode": "HR 耳机",
  "hero.hrUnknownNote":
    "Studio 还无法识别这个 HR 主板配置，因此不会显示具体型号，也不会为它提供固件库中的固件。请提交一份问题报告，以便我们添加。",
  "hero.built": "编译",
  "hero.mac": "MAC",
  "hero.showCompat": "查看支持机型",
  "hero.readingBattery": "正在读取电量…",
  "hero.batteryNotReported": "暂未上报电量",
  "hero.updated": "更新于 {age} · {detail}",
  "hero.mayBeStale": "数据可能已过期",
  "hero.sourceCheck": "设备查询",
  "hero.sourceEvent": "实时推送",
  "hero.sourceRace": "单耳查询",
  "hero.sourceUnavailable": "未上报",
  "hero.lowBattery": "低电量 · {items}",
  "hero.lrGap": "左右耳电量差 {gap}%",
  "hero.bothLinked": "双耳已互联，修改将同步写入左右耳。",
  "hero.singleUnitConnected": "单机头戴式耳机已连接。",
  "hero.partnerNotLinked":
    "副耳未连接，设置仅作用于主耳，请取出双耳。",
  "hero.stopChime": "停止发声",
  "hero.findMyBuds": "查找耳机",
  "hero.findMyBudsHint":
    "让耳机播放提示音。部分型号（例如 S705 固件）会接受命令但不发声。",
  "hero.shareQcCard": "导出 QC 质检卡",
  "hero.refreshBattery": "刷新电量",
  "hero.disconnectFotaWarn": "请先取消固件刷写再断开连接",
  "hero.exitDemo": "退出演示",
  "hero.disconnect": "断开连接",

  // Models Drawer
  "models.title": "支持机型列表",
  "models.intro":
    "连接时 AirReps Studio 会自动识别芯片方案；未通过协议握手的耳机绝不会被写入任何数据。",
  "models.statusSupported": "已支持",
  "models.statusBeta": "测试版",
  "models.statusPlanned": "即将支持",
  "models.capPopup": "iOS 弹窗",
  "models.capSerial": "序列号读写",
  "models.capEq": "10 段均衡器",
  "models.capEqSome": "10 段均衡器（部分固件）",
  "models.capMultipoint": "一拖二",
  "models.capAnc": "降噪控制",
  "models.capStem": "耳柄手势",
  "models.capFota": "固件刷机 (FOTA)",
  "models.capFindMe": "查找耳机",
  "models.groupTbBlurb":
    "洛达 RACE 协议悦虎 (YFY) 固件 · 需响应 0x2100 设置通道",
  "models.groupHlBlurb":
    "SPP 0x1101 上运行 StarFun 0xC0 协议 · 需通过 LFSR 安全握手",
  "models.groupHrBlurb":
    "SPP 0x1101 上运行 BullSuper AT 协议 · 支持序列号、降噪与传感器控制",
  "models.groupBtBlurb":
    "SPP 0x1101 上运行中科蓝讯调试协议 · 实时 EQ、降噪增益微调、通话麦克风与双耳 OTA",
  "models.footerNote":
    "有其他机型需要适配？机型数据均配置在 models.ts 中，欢迎附上固件版本和高级实验室的数据包日志前往 GitHub 提交 PR。",

  // QC Card Modal
  "qc.title": "导出 QC 质检卡",
  "qc.copySpecs": "复制参数文本",
  "qc.copyImage": "复制图片",
  "qc.downloadPng": "下载 PNG 图片",
  "qc.desc":
    "实时通过蓝牙读取的耳机硬件快照，可直接发给客户、工厂质检或 AirReps 社区验机。",
  "qc.demoNotice":
    "演示模式数据会在卡片上显著标明「模拟数据」，无法冒充真实质检结果。",
  "qc.savedToast": "QC 质检卡已保存",
  "qc.imageCopied": "图片已复制",
  "qc.imageCopiedBody": "可直接粘贴发送。",
  "qc.useDownloadInstead": "请改用「下载 PNG 图片」。",
  "qc.specsCopied": "参数已复制",
  "qc.specsCopiedBody": "已按验机格式排版。",

  // Controls Tab
  "controls.ancOff": "关闭",
  "controls.ancOn": "主动降噪",
  "controls.ancFull": "主动降噪 (ANC)",
  "controls.transparency": "通透模式",
  "controls.adaptive": "自适应音频",
  "controls.wind": "抗风噪",
  "controls.windHint": "抗风噪模式（不开启主动降噪）",

  "controls.popupTitle": "iOS 弹窗",
  "controls.popupEyebrowYfy": "写入固件保存 · 设置项 3",
  "controls.popupEyebrowHl": "StarFun 0xC0 · 指令 0x60",
  "controls.popupNearbyLabel": "附近 iPhone 显示效果",
  "controls.popupOnHeadline": "iOS 弹窗已开启。",
  "controls.popupOffHeadline": "iOS 弹窗已关闭。",
  "controls.popupOnDesc":
    "在 iPhone 附近打开充电仓盖时，会像正品一样弹出“AirPods Pro”连接卡片。",
  "controls.popupOffDesc":
    "耳机保持静默，开盖时附近 iPhone 不会弹出连接卡片。",
  "controls.popupShow": "显示弹窗",
  "controls.popupShowDesc": "开盖弹出 iOS 连接卡片",
  "controls.popupHide": "隐藏弹窗",
  "controls.popupHideDesc": "开盖不弹窗",
  "controls.popupBullet1": "直接保存在耳机内部",
  "controls.popupBullet2": "重启或重新配对后依然生效",
  "controls.popupBullet3": "每次修改均会回读校验",
  "controls.popupTurnedOn": "iOS 弹窗已开启",
  "controls.popupTurnedOff": "iOS 弹窗已关闭",
  "controls.popupIgnoredToast": "耳机忽略了弹窗写入",
  "controls.popupIgnoredToastBody":
    "原版 865.10 固件不会保存弹窗标志位，请前往「固件刷机」刷入修补版固件。",
  "controls.popupRejectedTitle": "耳机忽略了此次写入。",
  "controls.popupUnpatchedTitle": "原版 865.10 固件无法保存弹窗开关。",
  "controls.popupUnpatchedBody":
    "原厂 V310.1.865.10 虽会响应指令但不会持久化弹窗标志。请刷入社区修补版 865.10 (Ultra) 或回退至 865.8。",
  "controls.openFirmwareUpdater": "前往固件刷机",

  "controls.noiseControl": "噪声控制",
  "controls.noiseControlMode": "噪声控制模式",
  "controls.ancNotSwitched": "耳机未切换至「{label}」",
  "controls.ancNotSwitchedInEar":
    "请至少佩戴一只耳机（或先关闭下方「入耳检测」）再切换降噪模式。",
  "controls.ancNotSwitchedKept": "耳机保持了原有噪声控制模式。",
  "controls.adaptiveAnc": "自适应降噪",
  "controls.adaptiveAncDesc": "根据周围环境噪音自动调整降噪深度。",
  "controls.vividTransparency": "增强通透",
  "controls.vividTransparencyDesc": "更明亮、更自然的环境人声通透效果。",
  "controls.windNoise": "抗风噪模式",
  "controls.windNoiseDesc": "抑制外部麦克风采集的风声轰鸣。",
  "controls.conversationAwareness": "对话感知",
  "controls.conversationAwarenessDesc":
    "检测到你开口说话时自动降低媒体音量。iPhone 有自己的开关，可能不会显示你在这里所做的更改。",
  "controls.conversationAwarenessHlDesc":
    "说话时自动降低媒体音量并增强对方人声。",
  "controls.conversationAwarenessHrDesc": "检测到说话时自动压低媒体音量。",
  "controls.conversationAwarenessFailed": "耳机未应用对话感知设置",
  "controls.conversationAwarenessKept": "当前固件保持对话感知状态未变。",
  "controls.personalizedVolume": "个性化音量",
  "controls.personalizedVolumeDesc": "根据环境噪音智能微调媒体音量。",
  "controls.loudSoundReduction": "高音量降低",
  "controls.loudSoundReductionDesc": "自动柔化周围突发的刺耳巨响。",
  "controls.windSensitivity": "抗风噪灵敏度 · 设置项 22",
  "controls.windSensLow": "低",
  "controls.windSensMedium": "中",
  "controls.windSensHigh": "高",
  "controls.ancScene": "降噪场景 · 设置项 8",
  "controls.ancSceneNotChanged": "耳机未切换降噪场景",
  "controls.ancSceneNotChangedBody":
    "请佩戴双耳并开启主动降噪 (ANC) 后重试，或当前固件已锁定场景。",
  "controls.ancSceneHint": "对应 FlyCC 中不同使用环境的降噪预设。",
  "controls.ancSceneDefault": "默认",
  "controls.ancSceneDeep": "深度",
  "controls.ancSceneBalanced": "均衡",
  "controls.ancSceneMild": "轻度",
  "controls.ancSceneIndoor": "室内",
  "controls.ancSceneOutdoor": "室外",

  "controls.multipoint": "一拖二 / 多设备连接",
  "controls.multipointDesc":
    "允许耳机同时连接两台设备（如手机和电脑）。音频抢占方式取决于固件和系统，不同于苹果原厂 iCloud 无缝切换。",
  "controls.empCaptionOn": "一拖二已开启 · 最多同时连接两台设备",
  "controls.empCaptionOff": "一拖二已关闭 · 仅连接单台设备",
  "controls.empCaptionUnknown": "当前固件未上报一拖二状态",
  "controls.empCaptionBuiltIn": "一拖二已内置 · 始终开启（2–3 台设备）",
  "controls.empAlwaysOn": "始终开启",
  "controls.empOnBadge": "已开启",
  "controls.empOffBadge": "已关闭",
  "controls.empBuiltInNotice":
    "该固件（865.10 / S865 / ULTRA 版本）内置一拖二并始终开启。设置项 36 在此固件上没有开关，因此返回 0xFF，耳机会自动保持 2–3 台设备连接与 iCloud 互联。无需任何设置，直接在第二台设备的蓝牙设置中配对即可。",
  "controls.switchingSetup": "一键配置一拖二切换",
  "controls.switchingSetupDesc":
    "一键执行：{steps}。固件不支持的项会自动跳过。",
  "controls.switchingStepMultipoint": "开启一拖二",
  "controls.switchingStepSmartEmp": "设为智能抢占 (Smart EMP)",
  "controls.setUpSwitching": "一键配置",
  "controls.switchingConfirmed":
    "已生效：耳机已开启一拖二并设为智能抢占 (Smart EMP)。",
  "controls.switchingUnconfirmed":
    "已设为智能抢占 (Smart EMP)。当前固件不上报一拖二总开关状态，请以设备蓝牙列表为准。",
  "controls.empUnknownNotice":
    "该固件对设置项 36 返回 0xFF，未暴露一拖二开关状态。单独开启 Smart EMP 无法确认是否已连两台设备，请在手机/电脑蓝牙设置中查看。",
  "controls.switchingMode": "多设备切换模式",
  "controls.smartEmp": "智能抢占 (Smart EMP)",
  "controls.normalEmp": "普通模式 (Normal EMP)",
  "controls.smartEmpHint":
    "智能抢占 (Smart EMP)：哪台已连设备开始播放，耳机自动切过去。",
  "controls.normalEmpHint":
    "普通模式 (Normal EMP)：需当前播放设备暂停后，才会切换到另一台设备。",
  "controls.empUnknownSuffix": " 仅在固件支持一拖二时生效。",
  "controls.empSmartSuffix": " 此选项本身不代表当前已连接两台设备。",
  "controls.empNoMode": "当前固件未提供切换模式设置（设置项 21）。",
  "controls.icloudConnect": "iCloud 无缝切换",

  "controls.stemRemapperTitle": "耳柄操控与手势自定义",
  "controls.stemRemapperDesc":
    "自定义左右耳柄的按压/轻点动作，修改即时写入耳机，重启不丢失。",
  "controls.remapCaveat":
    "部分固件会忽略这些映射，改用 iOS/macOS 蓝牙设置中的按压设置。如果更改无效，请在那里设置。",
  "controls.gesture": "手势动作",
  "controls.leftBud": "左耳",
  "controls.rightBud": "右耳",
  "controls.doubleTap": "双击 / 轻点两下",
  "controls.doubleTapDesc": "连续轻点耳柄两次",
  "controls.pressHold": "长按耳柄",
  "controls.pressHoldDesc": "捏住耳柄保持不动",
  "controls.tripleTap": "三击 / 轻点三下",
  "controls.tripleTapDesc": "快速轻点耳柄三次",
  "controls.fiveTaps": "五击快捷操作",
  "controls.fiveTapsDesc": "连续轻点五次快捷键",
  "controls.badgeHold": "长按",
  "controls.actVoiceControl": "语音助手 (Siri)",
  "controls.actPlayPause": "播放 / 暂停",
  "controls.actNextTrack": "下一曲",
  "controls.actPrevTrack": "上一曲",
  "controls.actAncTrans": "主动降噪 ↔ 通透模式",
  "controls.actAncOffTrans": "主动降噪 → 关闭 → 通透模式",
  "controls.actOffTransAdaptive": "关闭 → 通透模式 → 自适应音频",
  "controls.actCycleAll4": "四模式循环切换",
  "controls.actToggleGameMode": "开关低延迟 / 游戏模式",

  "controls.spatialAndFeatures": "空间音频与常用功能",
  "controls.sensorsAndFeatures": "传感器与功能开关",
  "controls.spatialHeadTracking": "空间音频 · 头部追踪",
  "controls.spatialAudio": "空间音频",
  "controls.htHeadTracked": "头部追踪",
  "controls.htFixed": "固定空间",
  "controls.htBothBudsHint":
    "请先佩戴好双耳。耳机未入耳时，固件会忽略空间音频切换。",
  "controls.htNotSwitched": "空间音频未切换至「{label}」",
  "controls.htNotSwitchedBody":
    "耳机仍保持「{kept}」。请将双耳都戴入耳中后重试；耳机未入耳时固件会忽略空间音频切换。",
  "controls.headGestures": "头部手势 (点头/摇头)",
  "controls.headGesturesDesc": "点头接听来电，摇头拒接。",
  "controls.headGesturesHrDesc": "来电时点头或摇头控制接听/拒接。",
  "controls.gameMode": "低延迟 / 游戏模式",
  "controls.gameModeDesc": "降低蓝牙音频传输延迟。",
  "controls.inEarDetection": "入耳检测",
  "controls.inEarDetectionDesc": "摘下耳机自动暂停播放。",
  "controls.heySiri": "嘿 Siri（语音唤醒）",
  "controls.heySiriDesc": "支持在耳机端语音唤醒助手（与 FlyCC 的“语音唤醒”相同）。",
  "controls.voiceWake": "语音唤醒",
  "controls.voiceWakeDesc": "耳机端“嘿 Siri”语音唤醒。",
  "controls.caseChime": "充电仓提示音",
  "controls.caseChimeDesc":
    "开盖或充电时充电仓发声。修改后请将双耳放入充电仓一次，以同步至充电仓扬声器。",
  "controls.autoSwitchLr": "左右耳自适应切换",
  "controls.autoSwitchLrDesc": "左右任意一只耳机均可作为主耳使用。",
  "controls.touchOnlyWhenWorn": "仅佩戴时响应触控",
  "controls.touchOnlyWhenWornDesc": "摘下耳机时屏蔽耳柄按压，防止误触。",
  "controls.answerCallsWith": "接听来电手势",
  "controls.nodAccepts": "点头接听",
  "controls.shakeAccepts": "摇头接听",
  "controls.otherMotionDeclines": "相反动作将用于拒接来电。",
  "controls.headTrackingGyros": "头部追踪陀螺仪校准",
  "controls.calibrate": "校准中心",
  "controls.syncBothBuds": "同步双耳陀螺仪",
  "controls.gyroHint":
    "将双耳平放静止后点击校准，可解决空间音频偏移问题。",
  "controls.gyroCalibrated": "陀螺仪校准完成",
  "controls.gyroCalibratedBody": "空间音频中心点已重置。",
  "controls.gyrosSynced": "双耳陀螺仪已同步",
  "controls.gyrosSyncedBody": "左右耳已对齐同一中心参考。",

  "controls.pressSensTiming": "按压力度与响应速度",
  "controls.pressSensDesc":
    "调节捏按耳柄所需的力度。数值越高越灵敏，轻按即可触发；数值越低需要越用力按压。默认 75%。松开滑块后自动保存，无需点击应用。",
  "controls.pressSaved": "{side}按压灵敏度已保存 · {value}%",
  "controls.pressResetDone": "{side}按压灵敏度已重置为 {value}%",
  "controls.pressNotApplied": "{side}按压灵敏度未改变",
  "controls.pressNotAppliedBody": "耳机仍上报 {value}%。请确认双耳均已连接后重试。",
  "controls.pressResetBtn": "重置（{value}%）",
  "controls.pressResetTitle": "将{side}重置为默认 {value}%",
  "controls.pressDefaultMark": "默认（{value}%）",
  "controls.leftStem": "左耳柄",
  "controls.rightStem": "右耳柄",
  "controls.light": "轻按",
  "controls.firm": "重按",
  "controls.sensitive": "灵敏",
  "controls.pressSpeed": "连按速度 · 设置项 19",
  "controls.pressSpeedHint": "调整双击与三击识别的时间间隔。",
  "controls.pressHoldDuration": "长按触发时长",
  "controls.speedDefault": "默认",
  "controls.speedSlow": "较慢",
  "controls.speedSlowest": "最慢",
  "controls.holdDefault": "默认",
  "controls.holdShorter": "较短",
  "controls.holdShortest": "最短",
  "controls.huilianHandshakeNote":
    "慧联 (Huilian) 指令仅在通过 StarFun LFSR 握手校验后才会发送，每项修改均需耳机应答确认。",
  "controls.hrUpdateFailed": "洛达 HR 设置更新失败",

  // Extras (Hearing Assistance, YfyExtras, HrExtras)
  "extras.hearingTitle": "听力辅助 (助听)",
  "extras.hearingDesc":
    "自定义通透模式：按左右耳分别放大环境人声与细微声音，需在通透模式下生效。",
  "extras.hearingSplitLr": "左右耳独立调节",
  "extras.hearingReading": "正在读取听力辅助设置…",
  "extras.hearingPutBothIn": "请佩戴双耳以实时试听调节效果。",
  "extras.hearingSwitchTrans": "切换至通透模式",
  "extras.hearingCustomTrans": "自定义通透模式",
  "extras.hearingCustomTransDesc": "开启听力辅助 (助听) 增强功能。",
  "extras.hearingConvBoost": "对话增强",
  "extras.hearingConvBoostDesc": "聚焦并增强正前方说话者的人声。",
  "extras.hearingTuningProfile": "声音风格",
  "extras.hearingStrength": "增强力度",
  "extras.hearingBalanced": "均衡",
  "extras.hearingVocalRange": "人声突出",
  "extras.hearingBrightness": "明亮清晰",
  "extras.hearingSoft": "柔和",
  "extras.hearingMid": "适中",
  "extras.hearingStrong": "强效",
  "extras.hearingAmplification": "环境音放大",
  "extras.hearingBalance": "左右平衡",
  "extras.hearingTone": "音色明暗",
  "extras.hearingAmbientNr": "环境降噪",
  "extras.hearingSofter": "更轻柔",
  "extras.hearingLouder": "更响亮",
  "extras.hearingDarker": "更柔和",
  "extras.hearingBrighter": "更明亮",
  "extras.hearingMax": "最大",
  "extras.callAndInEarTitle": "通话挂断与入耳灵敏度",
  "extras.inEarSensTitle": "入耳检测灵敏度",
  "extras.callControlTitle": "通话控制",
  "extras.earAdaptTitle": "左右耳自适应",
  "extras.endCallGesture": "挂断通话手势 · 设置项 26",
  "extras.inEarSensorSens": "入耳光感/压感灵敏度 · 设置项 31 & 32",
  "extras.maxControlsTitle": "AirPods Max 专属控制",
  "extras.hrNoiseStrengthTitle": "降噪与通透强度调节",
  "extras.hrAncStrength": "主动降噪 (ANC) 深度",
  "extras.hrTransLevel": "通透模式音量",
  "extras.hrAudioExtrasTitle": "音效与扩展功能",
  "extras.hrStemPressTitle": "耳柄手势与按压灵敏度",
  "extras.endCallOnce": "按一下",
  "extras.endCallTwice": "按两下",
  "extras.endCallOnceHint": "单击即可挂断当前通话",
  "extras.endCallTwiceHint": "双击即可挂断当前通话",
  "extras.endCallOnceDesc": "通话中按一下耳柄即可挂断。",
  "extras.endCallTwiceDesc": "通话中按两下耳柄挂断，防止误触挂机。",
  "extras.endCallAria": "挂断通话手势",
  "extras.lrAdaptTitle": "左右耳自适应",
  "extras.lrAdaptDesc": "左右耳机互换佩戴时自动调整声道。",
  "extras.headDetection": "佩戴检测",
  "extras.leftBud": "左耳",
  "extras.rightBud": "右耳",
  "extras.inEarSensDesc": "调节佩戴检测的光感阈值。数值越高越灵敏。默认 {value}%。",
  "extras.inEarSliderAria": "{side}入耳灵敏度",
  "extras.lessSensitive": "较不灵敏（0%）",
  "extras.moreSensitive": "更灵敏（100%）",
  "extras.inEarSaved": "{side}入耳灵敏度已保存 · {value}%",
  "extras.inEarResetDone": "{side}入耳灵敏度已重置为 {value}%",
  "extras.crownEyebrow": "数码表冠 · 设置项 24",
  "extras.crownAria": "数码表冠音量方向",
  "extras.crownBackToFront": "从后往前",
  "extras.crownFrontToBack": "从前往后",
  "extras.crownDesc": "旋转此方向时增大音量。",
  "extras.ancBtnEyebrow": "降噪按钮循环 · 设置项 25",
  "extras.ancBtnAria": "降噪按钮循环模式",
  "extras.ancBtnDesc": "按下降噪按钮时依次切换的模式。",
  "extras.maxStyleEyebrow": "头戴外观 · 设置项 27",
  "extras.maxStyleAria": "AirPods Max 外观颜色",
  "extras.hrKeepOneMode": "请至少保留一种模式",
  "extras.hrKeepOneModeBody": "BullSuper 要求耳柄循环中至少包含一种降噪控制模式。",
  "extras.hrStrengthDesc": "微调降噪深度与通透音量。每个滑块在对应模式开启时生效。",
  "extras.hrGentle": "轻柔",
  "extras.hrMaximum": "最强",
  "extras.hrSubtle": "轻微",
  "extras.hrFullPassThrough": "完全通透",
  "extras.hrGestureOff": "请先开启上方的头部手势，再选择点头或摇头。",
  "extras.hrDoubleTapAction": "双击动作",
  "extras.hrHoldAction": "长按动作",
  "extras.hrStemActionAria": "{side}耳柄动作",
  "extras.hrCycleModes": "耳柄循环包含的模式",
  "extras.hrCycleDesc": "长按耳柄将在勾选的模式间循环切换。至少需保留一种。",
  "extras.hrTapSens": "触控灵敏度",
  "extras.hrPressSens": "按压灵敏度",
  "extras.hrSensAria": "{side}灵敏度",
  "extras.hrSensDesc": "数值越高越灵敏（轻按即可触发）。若调整未立即生效，请将耳机放回充电仓后再取出。",
  "extras.infoProduct": "产品",
  "extras.infoMaker": "厂商",
  "extras.infoEarbudHw": "耳机硬件",
  "extras.infoCaseHw": "充电仓硬件",
  "extras.infoCaseFw": "充电仓固件",
  "extras.infoForm": "形态",
  "extras.infoDeviceId": "设备 ID",
  "extras.infoMade": "生产日期",
  "extras.infoFwUpdates": "固件升级",
  "extras.infoRecovery": "恢复模式",
  "extras.infoRecoveryVal": "固件升级未完成 — 请打开固件页",
  "extras.infoWarning": "警告",
  "extras.infoVersionMismatch": "左右耳固件版本不一致",
  "extras.infoSingleBud": "仅连接了一只耳机 — 请取出双耳",
  "extras.infoCharging": "充电中 {sides}",
  "extras.hlNeedsConnection": "需要连接慧联 (Huilian) 耳机。",
  "extras.hearingNotSaved": "听力辅助设置未保存",
  "extras.hearingSwitchedTrans": "已切换至通透模式",
  "extras.hearingEarA": "耳机 A（主耳）",
  "extras.hearingEarB": "耳机 B（副耳）",
  "extras.hearingVoiceBoost": "人声增强",
  "extras.hearingVoiceBoostAria": "{ear}人声增强",

  // Pro DSP Controls
  "dsp.eyebrow": "专业 DSP · 实时调校",
  "dsp.title": "通透增益、蓝牙延迟与声学工具",
  "dsp.gainTitle": "主动降噪 (ANC) 与通透增益微调",
  "dsp.gainDesc":
    "运行时叠加微调，不影响出厂单机声学校准。调低通透增益（−2 至 −4 dB）可减少底噪，调高（+2 至 +4 dB）可增强环境声。",
  "dsp.transGain": "通透模式增益",
  "dsp.ancGain": "主动降噪 (ANC) 增益微调",
  "dsp.applyAndSave": "应用并保存",
  "dsp.reset0db": "重置为 0 dB",
  "dsp.gainSaved": "ANC / 通透增益已保存",
  "dsp.gainFailed": "增益更新失败",
  "dsp.latencyTitle": "A2DP 音频延迟微调",
  "dsp.latencyDesc":
    "按 5 ms 硬件步进调节（NVKEY 0xE440）。可将低延迟 / 游戏模式降至 80 ms（对比零售 AirPods Pro 3 约 125 ms），传输距离影响极小。",
  "dsp.latencyUnsupported": "当前固件未开放 NVKEY 0xE440。",
  "dsp.presetStock": "原厂默认 (140 / 100 ms)",
  "dsp.presetLowLatency": "低延迟 (120 / 80 ms)",
  "dsp.presetUltraGaming": "极限电竞 (100 / 70 ms)",
  "dsp.normalLatency": "常规模式延迟",
  "dsp.gameLatency": "低延迟 / 游戏模式延迟",
  "dsp.saveLatency": "保存延迟设置",
  "dsp.stockLatencyBtn": "恢复默认 140/100 ms",
  "dsp.latencySaved": "双耳 A2DP 延迟已更新",
  "dsp.latencySavedBody":
    "常规 {normal} ms · 游戏模式 {game} ms（下次播放/暂停或切换游戏模式时生效）。",
  "dsp.latencyFailed": "延迟更新失败",
  "dsp.chimeTitle": "全局提示音音量",
  "dsp.chimeDesc":
    "调整双耳连接、切换降噪与低电量等全部提示音的响度（NVKEY 0xE084，原厂默认 13/15）。可降低固件过响的提示音，立即生效，无需重新刷机。",
  "dsp.chimeHowTo": "拖动滑块后点击保存。切换一次降噪模式即可试听新音量。",
  "dsp.chimeQuiet": "最小 (0)",
  "dsp.chimeLoud": "最大 (15)",
  "dsp.chimeUnsupported": "当前固件未上报该参数。",
  "dsp.chimeLevel": "提示音档位",
  "dsp.saveChimeLevel": "保存提示音音量",
  "dsp.stock13": "恢复默认 (13)",
  "dsp.chimeSaved": "提示音音量已更新",
  "dsp.chimeSavedBody": "双耳全局提示音音量已设为 {level}/{max}。",
  "dsp.chimeFailed": "提示音音量更新失败",
  "dsp.fitTitle": "耳塞贴合度测试与环境传感器",
  "dsp.fitDesc":
    "运行洛达内置声学气密性检测（请保持佩戴双耳），或读取实时环境噪声与风噪检测数据。",
  "dsp.testingSeal": "正在检测贴合度…",
  "dsp.runFitTest": "运行耳塞贴合度测试",
  "dsp.fitExperimental":
    "实验性功能：在部分 AB1571AM 固件上，此命令会导致蓝牙断开，并可能写入贴合度测试设置。仅在你能重新配对时运行。",
  "dsp.fitRunAnyway": "仍然运行",
  "dsp.fitCancel": "取消",
  "dsp.readAmbientWind": "读取环境音 / 风噪",
  "dsp.goodSeal": "贴合良好",
  "dsp.adjustFit": "建议调整耳塞",
  "dsp.notDetected": "未检测到",
  "dsp.fitComplete": "耳塞贴合度测试完成",
  "dsp.fitStopped": "耳塞贴合度测试已中止",
  "dsp.envUnavailable": "环境传感器暂不可用",
  "dsp.envUnavailableBody":
    "请佩戴双耳并切换至主动降噪 (ANC) 或通透模式后再读取实时环境与风噪数据。",
  "dsp.envFailed": "读取环境传感器失败",
  "dsp.envLevel": "环境等级 {level}",
  "dsp.ambientDb": "环境声 {db} dB",
  "dsp.windDetected": "检测到风噪",
  "dsp.calmNoWind": "环境平稳（无风噪）",

  // Identity Tab
  "identity.passportEyebrow": "设备档案",
  "identity.chipset": "芯片方案",
  "identity.firmware": "固件版本",
  "identity.sdk": "SDK 版本",
  "identity.built": "编译日期",
  "identity.btAddress": "蓝牙 MAC",
  "identity.battery": "当前电量",
  "identity.demoData": "演示数据",
  "identity.btNameTitle": "蓝牙名称",
  "identity.storedName": "当前存储名称",
  "identity.outOfSync": "双耳名称不一致",
  "identity.outOfSyncTitle": "耳机内部多处蓝牙名称副本不一致。",
  "identity.notSet": "未设置（使用固件默认名）",
  "identity.anotherCopyReads": "另一份副本显示为",
  "identity.newName": "新蓝牙名称",
  "identity.bytesUnit": "字节",
  "identity.rename": "修改名称",
  "identity.reapply": "重新同步",
  "identity.nameControlErr": "蓝牙名称不能包含换行符或控制字符。",
  "identity.nameTooLong": "名称超出 {max} {unit}上限。",
  "identity.unitByte": "字节",
  "identity.unitChar": "字符",
  "identity.verifiedReadBack": "回读校验通过：",
  "identity.savedPrefix": "已保存。",
  "identity.forgetRepairHint":
    "请在手机/电脑上忽略设备并重新配对，以显示新名称。",
  "identity.nameMismatchNotice":
    "耳机内部存储的多份蓝牙名称不一致，iPhone 或 Mac 可能仍显示旧名称。",
  "identity.reapplyHint": "点击「重新同步」将该名称统一写入所有副本。",
  "identity.saveAllCopiesHint": "保存时将同步写入所有副本。",
  "identity.nameHelp": "手机和电脑蓝牙列表中显示的设备名称。",
  "identity.nameHelpBytes":
    "1–{max} 字节；中文与表情符号每个占 2–4 字节。",
  "identity.nameHelpChars": "1–{max} 个字符。",
  "identity.renameFailed": "改名失败",
  "identity.renameRefused": "耳机拒绝写入新名称。",
  "identity.hrReadbackDiffTitle": "耳机回读的名称与写入值不一致",
  "identity.hrReadbackDiffBody": "当前存储名称为「{name}」。",
  "identity.driftNotice": "上次固件升级重置了耳机身份信息",
  "identity.driftCalled": "—— 原名称为",
  "identity.driftNow": "，现显示为",
  "identity.driftSerialWas": "原序列号为",
  "identity.keepNew": "保留新值",
  "identity.serialNumber": "序列号 (SN)",
  "identity.serialNumbers": "序列号 (SN)",
  "identity.currentSerial": "当前序列号",
  "identity.currentCaseSerial": "当前充电仓序列号",
  "identity.newSerial": "新序列号",
  "identity.serialAsciiErr":
    "仅支持标准 ASCII 可打印字符（不可包含中文或表情）。",
  "identity.serialTooLong": "长度超限：最多 {max} 个字符。",
  "identity.serialTooShort": "长度不足：至少 {min} 个字符。",
  "identity.serialHelpYfy":
    "{min} 到 {max} 位字母和数字。许多型号只会把前 10 位发给 iPhone。写入时会同步到左右双耳并自动回读验证。",
  "identity.serialStoredTooLong":
    "当前序列号有 {count} 个字符，而固件最多只接受 {max} 个，因此 iPhone 收不到型号和序列号。请在下方写入一个 10 位的序列号，将双耳放回充电仓并合盖约 10 秒，再重新连接 iPhone。",
  "identity.serialHelpHr":
    "仅限 ASCII 字符，最长 {max} 位。每次写入后均会自动回读校验。",
  "identity.serialSynced": "已同步写入副耳。",
  "identity.serialNotSynced": "副耳未确认，请取出双耳后重新写入。",
  "identity.serialIosHint":
    "在 iPhone 上忽略此设备并重新配对即可刷新关于本机中的序列号。",
  "identity.serialLeftHw": "左耳硬件序列号",
  "identity.serialRightHw": "右耳硬件序列号",
  "identity.modelNumber": "型号代码",
  "identity.serialBackupWarn": "修改前请务必记录原机序列号，方便日后恢复：",
  "identity.caseSerialBackupWarn": "修改前请先记录原机充电仓序列号：",
  "identity.serialWriteFailed": "序列号写入失败",
  "identity.serialRestoreFailed": "序列号恢复失败",
  "identity.hlSerialReadOnly":
    "慧联 (Huilian) 固件在 StarFun 协议下序列号为只读，仅用于核验与生成 QC 质检卡。",
  "identity.chip": "主控芯片",
  "identity.productModel": "产品型号",
  "identity.productType": "产品形态",
  "identity.manufacturer": "方案商 / 厂商",
  "identity.earbudHw": "耳机硬件版本",
  "identity.caseHw": "充电仓硬件版本",
  "identity.caseFw": "充电仓固件版本",
  "identity.otaVersion": "OTA 版本标识",
  "identity.caseSerialLabel": "充电仓序列号 (AT+SN=)",
  "identity.leftBudSerialLabel": "左耳序列号 (AT+SNL=)",
  "identity.rightBudSerialLabel": "右耳序列号 (AT+SNR=)",
  "identity.hrSerialVerified":
    "{label} 回读校验成功：{val}。在 iOS 上重新配对即可刷新显示。",
  "identity.hrSerialMismatch":
    "{label} 回读结果为 {actual}（预期 {expected}）。请确认双耳在仓外后重试。",
  "identity.copiedToast": "已复制 {label}",

  // iPhone identity check (Pro 3 V7 TB / S865 and Pro 2 V5.3 TB / S705)
  "identity.check.title": "iPhone 身份检查",
  "identity.check.eyebrow": "NVKEY 0xFB00 – 0xFB24",
  "identity.check.intro":
    "iPhone 上这副耳机的型号和序列号显示为“未知”，或者少了某些功能？只有当身份记录已存储、并且 Apple 模式已开启时，耳机才会向 iOS 报告自己的信息。本检查会从左右耳分别读取这些记录并告诉你结果，不会改动任何内容。",
  "identity.check.run": "开始检查",
  "identity.check.rerun": "重新检查",
  "identity.check.hint": "只需几秒钟。请把两只耳机都从充电仓中取出。",
  "identity.check.failed": "身份检查失败",
  "identity.check.colRecord": "记录",
  "identity.check.colConnected": "当前连接的耳机",
  "identity.check.colPartner": "副耳",
  "identity.check.rec.mode": "Apple 模式开关",
  "identity.check.rec.serial": "序列号",
  "identity.check.rec.serialLeft": "左耳序列号",
  "identity.check.rec.serialRight": "右耳序列号",
  "identity.check.rec.model": "型号代码",
  "identity.check.rec.maker": "制造商名称",
  "identity.check.rec.build": "版本号 (Build)",
  "identity.check.rec.extra": "附加值（用途未知）",
  "identity.check.cellBytes": "{n} 字节",
  "identity.check.cellOneByte": "1 字节",
  "identity.check.cellStored": "已存储",
  "identity.check.cellMissing": "缺失",
  "identity.check.cellUnread": "未读到",
  "identity.check.cellModeOn": "开 · {hex}",
  "identity.check.cellModeOff": "关 · {hex}",
  "identity.check.cellNotChecked": "尚未检查",
  "identity.check.cellNotReached": "未连上",
  "identity.check.valuesHidden":
    "序列号和版本号只检查是否存在及其长度。本检查不会显示其内容，读取到的数据在蓝牙数据包控制台中会被遮盖，也绝不会写入问题反馈。",
  "identity.check.okTitle": "八条记录齐全，Apple 模式已开启",
  "identity.check.okBody":
    "两只耳机都具备 iOS 所需的全部信息，iPhone 应当能正常显示型号和序列号。",
  "identity.check.okGapsTitle": "iPhone 应当能收到型号和序列号",
  "identity.check.okGapsBody":
    "此 ULTRA 版本所需的记录均已存储，Apple 模式也已开启。其他记录如有缺失或过长，固件会改为发送默认值。",
  "identity.check.neededBody":
    "此 ULTRA 版本需要 Apple 模式开关、主序列号和型号代码。只要其中一条缺失或过长，耳机就不会把自己的信息发给 iPhone。iOS 会把型号和序列号显示为“未知”，并可能隐藏部分功能。",
  "identity.check.okStill": "如果仍然显示为“未知”，说明原因在别处，请告诉我们：",
  "identity.check.okOneTitle": "当前连接的耳机一切正常",
  "identity.check.okOneBody":
    "它存有全部八条记录，Apple 模式已开启。副耳有自己独立的一份记录，但这次没能连上，所以未检查。请把两只耳机都从充电仓中取出后重新检查。",
  "identity.check.missingTitle": "身份记录缺失",
  "identity.check.missingBody":
    "八条记录中只要缺少一条，耳机就不会把自己的信息发给 iPhone。iOS 会把型号和序列号显示为“未知”，并可能隐藏部分功能。",
  "identity.check.modeOffTitle": "Apple 模式已关闭",
  "identity.check.modeOffBody":
    "Apple 模式开关存储的值为 0。关闭状态下，耳机不会把自己的信息发给 iPhone。iOS 会把型号和序列号显示为“未知”，并可能隐藏部分功能。",
  "identity.check.budMissing": "{bud}：缺少 {list}",
  "identity.check.budTooLong": "{bud}：过长：{list}",
  "identity.check.cellTooLong": "{n} 字节，最多 {max}",
  "identity.check.tooLongTitle": "存储的记录过长",
  "identity.check.tooLongBody":
    "只要有一条记录超过固件允许的长度，耳机就会放弃全部八条记录，不会把自己的信息发给 iPhone。iOS 会把型号和序列号显示为“未知”，并可能隐藏部分功能。",
  "identity.check.tooLongFix":
    "解决办法：在本页的“序列号”一栏写入一个 10 位的主序列号，将双耳放回充电仓并合盖约 10 秒，再重新连接 iPhone。",
  "identity.check.budModeOff": "{bud}：Apple 模式已关闭",
  "identity.check.noRepair":
    "Studio 目前还没有一键修复的办法。请提交问题反馈，方便维护者收集类似案例。反馈会附带本次检查结果，不含任何序列号。",
  "identity.check.enableAppleModeBtn": "一键开启 Apple 模式 (0xFB00)",
  "identity.check.enablingAppleMode": "正在开启 Apple 模式…",
  "identity.check.enableAppleModeHint":
    "iPhone 所需的序列号与型号记录在两只耳机上均完好，仅 Apple 模式开关（0xFB00）已关闭或未存储。Studio 可将双耳 0xFB00 写为 1，不会修改序列号或自定义蓝牙名称。",
  "identity.check.enableAppleModeDoneTitle": "已在双耳开启 Apple 模式",
  "identity.check.enableAppleModeDoneBody":
    "已验证双耳 0xFB00 = 01。请将双耳放回充电仓并合盖约 10 秒，然后连接 iPhone。型号、序列号以及实时翻译等功能可能要过一会儿才会出现：有一位用户等了约 20 分钟并重新连接了一次。如果一直没有变化，请在 iPhone 上忽略此设备后重新配对。",
  "identity.check.enableAppleModeNeedsUltra":
    "一键开启 Apple 模式需要双耳运行 {firmware} 固件。请先刷入，再重新检查。",
  "identity.check.enableAppleModeNeedsPartner":
    "开启 Apple 模式前请取出双耳并确保两只耳机均已连接，然后重新检查。",
  "identity.check.enableAppleModeFailed": "开启 Apple 模式失败",
  "identity.check.inconclusiveTitle": "部分记录未能读取",
  "identity.check.inconclusiveBody":
    "有 {count} 次读取没有收到应答，因此暂时无法下结论。没有应答并不代表记录缺失。请把两只耳机都从充电仓中取出并靠近本设备，然后重新检查。",
  "identity.check.inconclusiveStill": "如果总是同样的记录读取失败，请告诉我们：",
  "identity.check.partnerNotChecked": "副耳没能连上，因此只检查了当前连接的耳机。",

  // Advanced Lab Tab
  "lab.title": "高级实验室",
  "lab.subtitle":
    "面向固件开发者与工厂调试：Flash 固件提取、底层 NVKEY 读写与实时蓝牙数据包监控（此处写入无安全拦截）。",
  "lab.backToControls": "返回控制页",
  "lab.dumperTitle": "固件提取器 (SPI Flash Dumper)",
  "lab.readOnly": "只读安全",
  "lab.dumperDesc":
    "将耳机 Flash 指定区域直接导出为 .bin 文件到本地电脑。纯只读操作，不会修改耳机任何字节。",
  "lab.dumperNeedsYfy":
    "固件提取依赖洛达 RACE 协议，仅支持悦虎 (TigerBuilder) / Airoha 耳机。",
  "lab.dumperConnectFirst": "请先连接悦虎 (TigerBuilder) / Airoha 耳机。",
  "lab.dumpPreset.rofs-chimes": "提示音与语音包分区 (ROFS)",
  "lab.dumpPreset.rofs-chimesDesc":
    "0x46F000 · 192 KB（约 5 秒）—— 提取全部 MP3 提示音与语音提示",
  "lab.dumpPreset.nvdm-config": "NVDM 配置 / 序列号与降噪备份",
  "lab.dumpPreset.nvdm-configDesc":
    "0x7E0000 · 128 KB（约 4 秒）—— 备份序列号、ANC、EQ 与全部参数",
  "lab.dumpPreset.bootloader": "引导程序与分区表 (Bootloader)",
  "lab.dumpPreset.bootloaderDesc":
    "0x000000 · 80 KB（约 3 秒）—— 提取分区布局与 FOTA 引导",
  "lab.dumpPreset.full-8mb": "完整 8 MB Flash 镜像",
  "lab.dumpPreset.full-8mbDesc":
    "0x000000 · 8 MB（约 2–4 分钟）—— 完整固件备份，适合逆向与改包",
  "lab.dumpPreset.full-4mb": "完整 4 MB Flash 镜像",
  "lab.dumpPreset.full-4mbDesc":
    "0x000000 · 4 MB（约 1–2 分钟）—— 完整 4 MB 固件备份",
  "lab.dumpPreset.full-2mb": "完整 2 MB Flash 镜像",
  "lab.dumpPreset.full-2mbDesc":
    "0x000000 · 2 MB（约 35–60 秒）—— 完整 AB1562F 2 MB 固件备份",
  "lab.dumpPreset.custom": "自定义地址区间",
  "lab.dumpPreset.customDesc":
    "按 256 字节对齐的十六进制起始地址与长度只读提取（上限 16 MB）。",
  "lab.dumpCustomStart": "起始地址（十六进制）",
  "lab.dumpCustomLength": "读取长度（十六进制字节）",
  "lab.dumpCustomSummary": "区间 {start} – {end} · {size}（{pages} 页）",
  "lab.dumpSavePartial": "保存已提取部分（{size} · {read}/{total} 页）",
  "lab.dumpPartialHint":
    "中断前已读取 {read}/{total} 页。可点击下方按钮保存已提取的部分 .bin 文件，避免进度丢失。",
  "lab.dumpBtn": "提取 {size} 为 .bin",
  "lab.readingRegion": "正在读取「{label}」…",
  "lab.pagesProgress": "{read}/{total} 页",
  "lab.etaEstimating": "估算剩余时间…",
  "lab.etaSec": "剩余 {sec} 秒",
  "lab.etaMinSec": "剩余 {min} 分 {sec} 秒",
  "lab.cancelDump": "取消提取",
  "lab.dumpComplete": "固件提取完成",
  "lab.dumpCancelled": "已取消提取",
  "lab.dumpCancelledBody": "未对耳机执行任何写入操作。",
  "lab.savedInSec": "已保存 {size}，用时 {sec} 秒",
  "lab.downloadAgain": "重新下载",
  "lab.dumpSidesTitle": "选择要提取的芯片",
  "lab.dumpSidesDesc":
    "双芯片 H25：可选择左耳、右耳或双耳罩；提取经中继的一侧需两只耳罩均已连接。",
  "lab.dumpSideLeft": "左耳芯片",
  "lab.dumpSideRight": "右耳芯片",
  "lab.dumpSideAgent": "直连（已连接）",
  "lab.dumpSideRelay": "经中继",
  "lab.dumpSideChecking": "正在确认侧别…",
  "lab.dumpSideUnknown": "侧别未确认",
  "lab.dumpSideUnresolved": "无法确认左右耳。请重新连接两只耳罩后重试。",
  "lab.dumpRetrySide": "重试侧别探测",
  "lab.dumpSelectAtLeastOne": "至少选择一颗芯片。",
  "lab.dumpSideNotLinked": "{side}尚未连接。请重新连接两只耳罩，或取消勾选该侧。",
  "lab.dumpDoneBoth": "已提取所选芯片，用时 {sec} 秒",
  "lab.nvkeyTitle": "NVKEY 底层读写器",
  "lab.nvkeyAirohaOnly":
    "NVKEY 为洛达 RACE 专属机制，{chip} 耳机不开放此接口。",
  "lab.qkSerial": "序列号",
  "lab.qkFwVersion": "固件版本",
  "lab.qkAacCodec": "AAC 编码",
  "lab.f204Notice":
    "0xF204 是 AAC 编码开关，不是一拖二（多点连接）设置。关闭后耳机会退回到 SBC 编码，音质会变差，直到重新开启。读取是安全的。修改前请先记下当前值：这里的每次写入都需要在“写入”按钮上进行两步确认。",
  "lab.qkBtName": "蓝牙名称",
  "lab.qkModel": "型号",
  "lab.emptyBytes": "（空：0 字节）",
  "lab.bytesCount": "{n} 字节",
  "lab.hexCopied": "已复制十六进制数据",
  "lab.writeValue": "写入数值",
  "lab.hexInvalid": "十六进制必须为成对的 0–9 / a–f 字符",
  "lab.relayPartner": "同步中继至副耳",
  "lab.clickAgainWrite": "再次点击确认写入 {key}",
  "lab.wroteBytes": "已向 {key} 写入 {n} 字节",
  "lab.relayedPartner": "已同步中继至副耳。",
  "lab.primaryOnly": "仅写入主耳。",
  "lab.relayNoPartner": "已开启中继，但没有连接副耳。只有当前连接的耳机写入了新值。",
  "lab.relayMismatch": "副耳回读的值与写入的不同，说明它没有接受这次写入。只有当前连接的耳机写入了新值。",
  "lab.relayUnreadable": "无法回读副耳，因此 Studio 无法确认副耳是否接受了这次写入。",
  "lab.relayFailed": "副耳没有接受中继写入。只有当前连接的耳机写入了新值。",
  "lab.identityKeyNotice":
    "0xFB00–0xFB24 是 iPhone 身份记录：序列号、型号以及苹果模式开关。这里写错值可能导致耳机无法再以 AirPods 身份配对，而且很难恢复。请先读取该键并记下当前值。这些键的“同步中继至副耳”默认关闭；如果新值的长度不同，需要手动输入键名确认。请不要手动写入 0xFB00。",
  "lab.identityReadFirst": "请先读取 {key}：身份键必须先读取才能写入。",
  "lab.identityLengthChange": "新值为 {to} 字节，但 {key} 原来是 {from} 字节。请输入 {key} 以确认长度变化。",
  "lab.identityTypeKey": "输入 {key} 以确认",
  "lab.nvkeyRejected": "耳机拒绝写入 {key}",
  "lab.liveTransTitle": "865.10 实时翻译标志位研究",
  "lab.liveTransBody":
    "865.10 新增了扩展标志字节（设置项 {settingId}，当前值 {hex}）以及 0xFC08/0xFC0C 等 NVKEY。具体功能仍在验证中，写入前请先读取备份原始字节。",
  "lab.consoleTitle": "蓝牙数据包控制台",
  "lab.consoleEyebrow": "共 {count} 帧 · 最新在底部",
  "lab.pause": "暂停滚动",
  "lab.resume": "恢复滚动",
  "lab.copyLog": "复制日志",
  "lab.clearLog": "清空日志",
  "lab.copiedFrames": "已复制 {n} 条数据包",
  "lab.consoleEmpty": "应用与耳机通信时，原始数据包将实时显示在此。",
  "lab.consolePaused": "已暂停刷新，后台仍在持续抓包。",

  // Huilian firmware dump: resume after a disconnect
  "huilianDump.partialBadge": "已保留部分转储",
  "huilianDump.partialTitle": "转储在 {percent}% 处中断",
  "huilianDump.partialBody":
    "{region}转储被中断。已读取的 {bytes} 会保留在此页面中，直到关闭页面。请把耳机放回充电盒片刻以唤醒，重新连接后继续。",
  "huilianDump.regionFull": "完整闪存",
  "huilianDump.regionToneEq": "TONE + EQ2P ",
  "huilianDump.resume": "继续转储",
  "huilianDump.startOver": "重新开始",
  "huilianDump.resumedAt":
    "已从 {percent}% 处继续。中断前的最后一块已重新读取并核对一致。",
  "huilianDump.discardedIdentity":
    "已丢弃来自另一台设备的部分转储，本次从头开始。",
  "huilianDump.discardedLayout":
    "分区表或闪存大小与部分转储时不同，已丢弃部分转储，本次从头开始。",
  "huilianDump.discardedVerify":
    "中断前的最后一块重新读取后不一致，已丢弃部分转储，本次从头开始。",
  "huilianDump.discardedNoIdentity":
    "这副耳机未报告蓝牙地址或序列号，无法匹配部分转储，本次从头开始。",
  "huilianDump.noResumeHint":
    "这副耳机未报告蓝牙地址或序列号，中断的转储无法继续。",

  // Huilian FOTA Card
  "huilianFota.eyebrow": "慧联 (Huilian) StarFun OTA · 55 AA 协议",
  "huilianFota.title": "慧联固件刷写器",
  "huilianFota.discretionBadge": "谨慎操作",
  "huilianFota.bannerTitle": "风险提示 · 实验性慧联刷机功能",
  "huilianFota.bannerBody":
    "慧联 OTA 刷机风险高于悦虎 / 洛达 FOTA。StarFun 采用逐耳顺序刷写机制：第一只耳机刷完重启后，需重新连接并使用同一个 .up 文件刷写另一只耳机（除非固件支持双耳同步）。刷错 .up 固件、写入索引时断连或耳机没电均可能导致变砖。",
  "huilianFota.bannerTip":
    "刷机前请断开其他手机/电脑连接（关闭一拖二），双耳保持在仓外，且切勿关闭本页面。",
  "huilianFota.step1": "1 · 选择慧联 .up 固件包",
  "huilianFota.officialServer": "StarFun 官方 OTA 服务器",
  "huilianFota.checkOfficial": "检查官方固件更新",
  "huilianFota.updateAvailable": "发现官方新固件",
  "huilianFota.alreadyLatest": "已是最新 StarFun 官方版本",
  "huilianFota.downloading": "正在下载{pct}",
  "huilianFota.downloadLoad": "下载并加载 {name}",
  "huilianFota.dropTitle": "拖入慧联 StarFun .up 固件文件",
  "huilianFota.dropDesc":
    "纯本地校验：CONFIG 文件头、分区表 (FIRM / OTAP)、CRC-16/CCITT 与 SHA-256，不会上传任何文件。",
  "huilianFota.chooseUp": "选择 .up 文件",
  "huilianFota.useDemoUp": "加载演示用 .up 包",
  "huilianFota.parsing": "正在解析分区并校验 CRC-16 / SHA-256…",
  "huilianFota.validImage": "有效的慧联 .up 固件（{magic} 文件头）",
  "huilianFota.copySha256": "复制 SHA-256",
  "huilianFota.shaCopied": "已复制 SHA-256",
  "huilianFota.imageVersion": "固件版本",
  "huilianFota.fileSize": "文件大小",
  "huilianFota.otaPayload": "OTA 有效载荷",
  "huilianFota.transferChunks": "传输分片",
  "huilianFota.colPartition": "分区",
  "huilianFota.colOffset": "偏移",
  "huilianFota.colLength": "长度",
  "huilianFota.colCrc": "CRC",
  "huilianFota.step2": "2 · 刷前安全检查",
  "huilianFota.recheckEarbuds": "重新检测耳机",
  "huilianFota.versionMismatch":
    "左右耳固件版本不一致 (C012 = 0x01)。若刚刷完第一只耳机属正常现象，请使用同一个 .up 文件完成另一只耳机刷写。",
  "huilianFota.checkBothTitle": "双耳已在仓外且已连接",
  "huilianFota.connectFirst": "请先连接慧联 (Huilian) 耳机。",
  "huilianFota.singleBudReported":
    "检测到单耳状态 (C012 = 0x02)，请将左右双耳都取出。",
  "huilianFota.bothDetected": "已检测到左右双耳。",
  "huilianFota.onlyOneBud": "仅检测到单只耳机，请取出双耳。",
  "huilianFota.checkBatteryTitle": "双耳电量 ≥ {min}% 且未处于充电状态",
  "huilianFota.readingBattery": "正在读取耳机实时电量…",
  "huilianFota.chargingActive":
    "检测到充电标志位（左耳 {l}% · 右耳 {r}%），请将双耳拿出充电仓。",
  "huilianFota.batteryUnknown":
    "左耳 {l} · 右耳 {r}，请将双耳从充电仓取出。",
  "huilianFota.batteryLow":
    "左耳 {l}% · 右耳 {r}%，刷机前请将双耳充至 {min}% 以上。",
  "huilianFota.checkOtaTitle": "耳机确认支持 OTA 升级 (C013)",
  "huilianFota.checkImageTitle": "慧联 .up 固件包校验通过",
  "huilianFota.chooseUpHint": "请选择慧联 .up 固件文件。",
  "huilianFota.validationFailed": "所选文件校验失败。",
  "huilianFota.ackPrefix": "风险确认：",
  "huilianFota.ackBody":
    "我已了解慧联 OTA 刷机属实验性功能且风险高于悦虎 FOTA，刷错包或中断可能导致变砖；刷机全程我将保持双耳在仓外，并在需要时重连刷写第二只耳机。",
  "huilianFota.step3": "3 · 开始刷入固件",
  "huilianFota.flashBtn": "刷入慧联固件（谨慎操作）",
  "huilianFota.stepPreflight": "检查",
  "huilianFota.stepPrepare": "准备",
  "huilianFota.stepTransfer": "传输",
  "huilianFota.stepVerify": "校验",
  "huilianFota.stepReboot": "重启",
  "huilianFota.abortTransfer": "中止传输",
  "huilianFota.secondBudNotice":
    "单耳刷写已完成（{side}）。待其重启后请重新连接，并用同一份 .up 文件刷写另一只耳机。",
  "huilianFota.flashAnother": "刷写另一只耳机 / 其他固件",

  // HR FOTA Card
  "hrFota.eyebrow": "洛达 HR (BullSuper) · 双耳 FOTA",
  "hrFota.title": "刷入洛达 HR 固件",
  "hrFota.loadDemoBins": "加载演示 L+R 固件",
  "hrFota.backupSavedTitle": "已保存刷机前 HR 设备备份",
  "hrFota.backupSavedHint": "若升级后蓝牙名或序列号被重置，可一键恢复。",
  "hrFota.step1": "1 · 选择 HR 固件包",
  "hrFota.modeDual": "左右双文件 (.bin)",
  "hrFota.modeSingle": "单文件 (.bin)",
  "hrFota.leftBin": "左耳固件 (.bin)",
  "hrFota.rightBin": "右耳固件 (.bin)",
  "hrFota.unifiedBin": "通用 HR 固件 (.bin)",
  "hrFota.chooseBin": "选择 .bin",
  "hrFota.dropBinDual": "拖入洛达 HR .bin 文件（支持同时拖入左右耳两个文件）。",
  "hrFota.dropBinSingle": "拖入洛达 HR .bin 文件。",
  "hrFota.shaValid": "SHA-256 校验通过",
  "hrFota.shaBad": "SHA-256 校验失败",
  "hrFota.swappedWarn": "文件名疑似左右放反 (L / R)。",
  "hrFota.autoMapHint": "系统会通过 RACE 自动将左右耳固件路由至主/副耳。",
  "hrFota.swapLr": "互换左 ↔ 右",
  "hrFota.officialServer": "BullSuper 官方 OTA 服务器",
  "hrFota.officialFound": "已获取官方固件",
  "hrFota.noOfficial": "官方服务器暂无对应固件包",
  "hrFota.downloadOfficialLr": "下载并加载官方 L + R .bin",
  "hrFota.downloadOfficialSingle": "下载并加载官方 .bin",
  "hrFota.copyDirectUrl": "复制直链地址",
  "hrFota.openRawJson": "查看原始 JSON",
  "hrFota.step2": "2 · 打开洛达 RACE OTA 通道",
  "hrFota.raceDesc":
    "BullSuper 日常控制走 SPP 0x1101，刷机则需打开耳机的洛达 RACE 通道 (0099-aabbccddeeff)。请取出双耳后点击下方按钮连接。",
  "hrFota.openDemoRace": "打开演示 RACE 通道",
  "hrFota.openRaceSpp": "打开 RACE OTA (SPP)",
  "hrFota.raceViaBle": "通过 BLE 打开 RACE",
  "hrFota.macBridge": "macOS 蓝牙桥接",
  "hrFota.raceLive": "RACE 通道已就绪",
  "hrFota.checkRaceLinked": "双耳已在 RACE OTA 通道互联",
  "hrFota.openRaceAbove": "请先在上方打开 RACE OTA 通道。",
  "hrFota.partnerNotAnswering":
    "副耳无响应 —— 请将双耳取出充电仓后点击「重新检测」。",
  "hrFota.checkSides": "已识别左右耳主副角色",
  "hrFota.sidesAuto": "打开 RACE 通道后将自动识别。",
  "hrFota.sidesConfirmed":
    "当前主耳为{side} —— L/R 固件包将自动精准路由至对应耳机。",
  "hrFota.sidesBlocked":
    "无法确认主耳声道，为防刷错已锁定双文件刷机。",
  "hrFota.checkBattery": "双耳电量 ≥ {min}%",
  "hrFota.batteryNotReported": "暂未读取到电量。",
  "hrFota.checkPkgs": "HR 固件包校验通过且芯片匹配",
  "hrFota.chooseBothBins": "请同时选择左耳与右耳 .bin 文件。",
  "hrFota.chooseSingleBin": "请选择 HR .bin 固件文件。",
  "hrFota.pkgsPassed": "SHA-256 校验通过 · 防跨方案（悦虎）误刷保护已通过。",
  // Flash safety gates (HR flash card)
  "hrFota.batteryUnknownBlocks":
    "未读取到电量。双耳都报告电量之前无法刷机。",
  "hrFota.checkBoard": "固件包与当前主板匹配",
  "hrFota.boardWaiting": "请先载入固件包。",
  "hrFota.boardViaCatalog": "固件库中 {board} 的版本，SHA-256 一致。",
  "hrFota.boardViaVendor": "由厂商升级服务器为 {board} 选定。",
  "hrFota.boardViaDemo": "模拟耳机上的演示固件包。",
  "hrFota.boardTwoBoards":
    "两个文件是固件库中不同主板的版本，请载入配套的一对。",
  "hrFota.boardNotHr":
    "此文件是固件库中其他产品的版本，不是 HR 固件，不能在这里刷入。",
  "hrFota.boardOtherFamily":
    "此文件是固件库中另一条 HR 主板系列的版本，不适用于这副耳机，不能在这里刷入。",
  "hrFota.protocolUnconfirmed":
    "暂不支持为这款 HR 主板更新固件：Studio 尚未确认它的更新协议。读取信息和各项设置仍可正常使用。",
  "hrFota.protocolUnconfirmedShort": "暂不支持更新",
  "hrFota.boardNeedsConfirm": "尚未确认适用于当前主板，请阅读下方警告。",
  "hrFota.boardConfirmedByYou": "Studio 未能验证。你已输入 {token} 确认。",
  "hrFota.boardConfirmTitle": "Studio 无法确认此文件适用于你的耳机",
  "hrFota.boardOtherBoard":
    "这是固件库中主板 {pkgBoard} 的版本，但你的耳机报告的是 {board}，两者是不同的主板。",
  "hrFota.boardOtherBoardUnknown":
    "这是固件库中主板 {pkgBoard} 的版本，而你的耳机没有报告自己的主板型号。",
  "hrFota.boardUnlisted":
    "此文件不是固件库中适用于你的主板（{board}）的版本，Studio 也无法读出 HR 文件是为哪块主板编译的。",
  "hrFota.boardNothingKnown":
    "耳机没有报告主板型号，此文件也不在固件库中，无法确认两者对应。",
  "hrFota.boardConfirmRisk":
    "刷入其他主板的固件可能导致耳机无法开机。只有在你确定这个文件就是这款机型的固件时才继续，例如救回因升级失败而读不出版本的耳机。",
  "hrFota.boardConfirmPrompt": "如仍要继续，请输入 {token}",
  "hrFota.boardConfirmInputLabel": "主板确认",
  "hrFota.ackBody":
    "我已了解刷入 HR 固件的风险。刷机前系统会自动备份名称、序列号与 EQ 设置，刷机完成重启前我将保持双耳在仓外。",
  "hrFota.step3": "3 · 刷入固件",
  "hrFota.flashBtn": "刷入固件并重启双耳",
  "hrFota.stepVerify": "校验",
  "hrFota.stepErase": "擦除",
  "hrFota.stepWrite": "写入",
  "hrFota.stepIntegrity": "完整性",
  "hrFota.stepCommit": "生效",

  // Firmware Tab (full dictionary ready for FirmwareTab.tsx)
  "firmware.installedEyebrow": "当前设备",
  "firmware.currentFirmware": "已安装固件",
  "firmware.chip": "芯片",
  "firmware.product": "产品",
  "firmware.protocol": "协议",
  "firmware.hardware": "硬件版本",
  "firmware.otaVersion": "OTA 版本",
  "firmware.project": "项目代号",
  "firmware.sdk": "SDK 版本",
  "firmware.build": "编译信息",
  "firmware.flyccFeed": "FlyCC 源",
  "firmware.officialFlyccOta": "FlyCC 官方 OTA",
  "firmware.checkOfficialUpdate": "检查官方固件更新",
  "firmware.officialCheckHint":
    "实时查询 FlyCC 官方服务器匹配 {project} 的固件（支持 Pro 3、Pro 2 V5.3/V5.2、AirPods 4、AirPods Max）。",
  "firmware.officialNewerIosHint":
    "这副 Max 无法与较新的 iPhone 配对？厂商的 152.6.230.5 增加了对新版 iOS 的支持。点击“检查官方固件更新”即可获取。",
  "firmware.officialUpdateAvailable": "发现官方新固件",
  "firmware.officialServerChecked": "已完成官方服务器检查",
  "firmware.officialShownAs": "更新后，此版本在这里会显示为 {version}。",
  "firmware.upToDate": "已是最新",
  "firmware.pkgDualLr": "双耳独立 L+R 包",
  "firmware.pkgSingleRofs": "单机头戴固件包",
  "firmware.pkgUnifiedTws": "TWS 通用固件包",
  "firmware.downloadOfficialLr": "下载并加载官方 L + R .bin",
  "firmware.downloadOfficialSingle": "下载并加载官方 .bin",
  "firmware.downloading": "正在下载 {label}{pct}",
  "firmware.onBudSha256": "耳机端 SHA-256 校验",
  "firmware.verifySha256": "校验 SHA-256",
  "firmware.reverify": "重新校验",
  "firmware.hashingFlash": "正在计算 Flash 哈希…",
  "firmware.verifyHint":
    "通过 RACE 0x0431 直接读取双耳 CM4 与 ROFS 分区哈希，核验是否已刷入最新社区固件。",
  "firmware.statusLatest": "已是最新 · 社区最新版固件",
  "firmware.statusOutdated": "有可用更新 · 当前为旧版社区固件",
  "firmware.statusStock": "已校验 · 官方原厂固件",
  "firmware.statusTester": "已校验 · 测试版固件",
  "firmware.statusUnrecognized": "自定义或未收录固件",
  "firmware.statusUnsupported": "当前固件不支持端侧 SHA-256 校验",
  "firmware.bothBudsMatch": "双耳哈希完全一致",
  "firmware.partnerMismatch": "副耳哈希不一致",
  "firmware.loadLatest": "加载最新版 {code}",
  "firmware.partitionDigests": "分区 SHA-256 摘要",
  "firmware.bleWarning":
    "当前通过 BLE GATT (Beta) 连接。设置、均衡器与 SHA-256 校验均支持 BLE；如需刷入完整 1.6 MB 固件，请优先使用标准蓝牙 RFCOMM 连接。",
  "firmware.offlineHint":
    "连接耳机后可读取当前固件版本；离线状态下也可浏览与本地解析校验固件包。",
  "firmware.unpatchedTitle": "当前为原厂 865.10 固件，iOS 弹窗开关无法保存。",
  "firmware.unpatchedBody":
    "可在下方一键加载推荐的 865.10.ULTRA 固件修复 iOS 弹窗；写入前会自动校验 SHA-256 与目标芯片。",
  "firmware.catalogEyebrow": "固件库",
  "firmware.catalogMatchedEyebrow": "固件库 · 已匹配 {target}",
  "firmware.catalogTitle": "官方与社区精选固件",
  "firmware.allModels": "全部机型",
  "firmware.forMyBuds": "适配我的耳机 ({target})",
  "firmware.noMatchingBuilds":
    "固件库暂未收录匹配 {target} 的固件。其他方案或机型的固件已自动隐藏，防止误刷。",
  "firmware.recommended": "推荐版本",
  "firmware.officialStockRevert": "官方原厂 / 回退版本",
  "firmware.testerBuilds": "实验版 · 招募测试者",
  "firmware.otherCommunityMods": "其他社区改包",
  "firmware.badgeOfficial": "官方原版",
  "firmware.badgeCommunityMod": "社区优化版",
  "firmware.badgeMod": "改包",
  "firmware.badgeBeta": "实验性测试版",
  // Catalog advisories (what to know before choosing a build)
  "firmware.advisoryIcloudBeta":
    "尚未在真机上确认。同一 iCloud Connect 模块面向 AirPods Max V3 (H25) 的版本已暂停提供，等待验证。刷入该版本后，有一副头戴式耳机的按键、降噪和佩戴检测没有反应。后来一份社区报告查明，原因是每次刷写 Max 后都会出现的入盒状态重置，把耳机放入 Smart Case 这一步即可解决。在用 H25 按这一步重新测试之前，该版本仍不提供。",
  "firmware.advisoryEmulationOnly": "仅在模拟器中验证过，尚未在真机上确认。",
  "firmware.advisoryArcadeChimes":
    "此版本早于提示音修复，之后没有重新构建：提示音开头没有前置静音，音量比原厂约高 7 dB。",
  "firmware.advisoryPatchedFallback":
    "ULTRA 出现问题时的备用版本：只有弹窗解锁和名称修复，不含 iCloud Connect 配对模块。",
  "firmware.advisoryChimesAndNameOnly":
    "只包含新的提示音和默认名称修复，没有其他改动。不包含 iCloud Connect：版本号里的“ULTRA”只表示这是社区版本。",
  "firmware.advisoryChimesOnly":
    "只包含新的提示音，没有其他改动。不包含 iCloud Connect：版本号里的“ULTRA”只表示这是社区版本。",
  "firmware.advisoryNameFixOnly":
    "只包含默认名称修复，没有其他改动。不包含 iCloud Connect，也不含新的提示音：版本号里的“ULTRA”只表示这是社区版本。",
  "firmware.advisoryPreviousRelease":
    "上一个版本，保留以便回退。上方的推荐版本更新。刷入任一版本都会把耳机名称和设置恢复为默认值，配对信息会保留。",
  "firmware.advisoryTester":
    "实验版：尚未有人在真机上运行过，只做过离线检查。欢迎帮忙测试。",
  "firmware.advisoryTesterOne":
    "实验版：目前有一位用户在真实耳机上刷入，反馈一切正常。欢迎帮忙确认。",
  "firmware.advisoryTesterMax":
    "实验版：尚未有人在真机上运行过，只做过离线检查。Max 一旦刷机失败将无法恢复，请仅在能承担风险时测试。",
  "firmware.advisoryTesterMaxFew":
    "实验版：目前只有两副真实头戴耳机在使用，都已能重新与 iOS 27 配对，但都无法在 iPhone 与 Mac 之间自动切换。Max 一旦刷机失败将无法恢复，请仅在能承担风险时测试。",
  "firmware.advisoryTesterRough":
    "实验版：目前只有三副真实耳机在使用。两位用户在刚更新后都遇到过异常，例如两只耳机播放不同步、降噪模式混乱或 Studio 无法连接，重置后恢复正常。",
  "firmware.advisoryBeforeFlash": "刷入此版本前请注意",
  "firmware.whatsNew": "本版更新内容",
  "firmware.auditionChimes": "试听提示音",
  "firmware.details": "查看详情",
  "firmware.detailsWithChimes": "查看详情与 {n} 段提示音试听",
  "firmware.useCustomUploader": "手动选择本地文件",
  "firmware.loadAndVerify": "一键加载并校验",
  "firmware.loadedGoToFlash": "已加载并校验 · 去刷机",
  "firmware.loadingPct": "加载中{pct}",
  "firmware.forOtherModel": "仅限 {model}",
  "firmware.vendorMirror": "原厂镜像直链",
  "firmware.showingMatchedOnly":
    "仅显示匹配 {project} 的固件（已自动隐藏 {count} 个其他机型固件以防跨型号误刷）。",
  "firmware.prNote":
    "社区固件通过 Pull Request 提交至 src/lib/models.ts，并附带版本号、目标芯片与 SHA-256。",
  "firmware.openPrs": "查看 PR",
  "firmware.eyebrowMax": "单机 FOTA（AirPods Max）",
  "firmware.eyebrowAb1562": "双耳 AB1562 TWS FOTA",
  "firmware.eyebrowTws": "双耳 TWS FOTA",
  "firmware.updateFirmware": "刷入固件",
  "firmware.stepPackage": "1 · 固件包",
  "firmware.dropOrPickTitle": "从上方固件库一键加载，或拖入本地 .bin 文件",
  "firmware.dropOrPickDesc":
    "纯本地校验：SHA-256、目标芯片与分区搬移表，文件不会上传到任何服务器。",
  "firmware.chooseFile": "选择本地文件",
  "firmware.useDemoPkg": "加载演示固件包",
  "firmware.fromCatalog": "来自 AirReps 固件库",
  "firmware.dualLrPaired": "已配对 L + R 双文件",
  "firmware.removePackage": "移除固件包",
  "firmware.hashingParsing": "正在解析并计算 SHA-256…",
  "firmware.shaMismatch": "SHA-256 校验失败：文件已损坏或被篡改",
  "firmware.shaCatalogMismatch": "与固件库记录的 SHA-256 不一致",
  "firmware.shaVerifiedCatalog": "SHA-256 校验通过 · 与固件库完全一致",
  "firmware.shaVerified": "SHA-256 校验通过",
  "firmware.version": "版本",
  "firmware.targetChip": "目标芯片",
  "firmware.board": "板级型号",
  "firmware.compression": "压缩方式",
  "firmware.regionHashes": "分区哈希数",
  "firmware.colSource": "源偏移",
  "firmware.colLength": "长度",
  "firmware.colDestination": "目标地址",
  "firmware.nvdmWarning":
    "此固件包含 NVDM 配置结构变更，刷机后部分耳机设置可能会恢复出厂。",
  "firmware.stepPreflight": "2 · 刷前安全检查",
  "firmware.checkMaxReady": "头戴式耳机已就绪 (AirPods Max)",
  "firmware.checkBothBudsLinked": "双耳已在仓外且主副耳已互联",
  "firmware.connectFirst": "请先连接耳机。",
  "firmware.needsTbConnection": "需要连接悦虎 (TigerBuilder / FlyCC) 耳机。",
  "firmware.singleUnitActive": "单机洛达 FOTA 模式已就绪。",
  "firmware.partnerRelayUp": "副耳中继正常。",
  "firmware.partnerNotAnswering": "另一只耳机无响应。两只耳机都必须连接：请将两只耳机都从充电盒中取出，等待 Studio 显示两只耳机的电量。",
  "firmware.budsInCase":
    "至少有一只耳机仍在充电盒中充电。请将左右耳机都取出，更新完成前不要放回。放在盒中耳机会休眠，更新会中断。",
  "firmware.checkBatteryMax": "电量 ≥ {min}%",
  "firmware.checkBatteryBoth": "双耳电量均 ≥ {min}%",
  "firmware.batteryNoReading": "尚未读取到耳机电量，刷机前需确认双耳电量。",
  "firmware.refreshBattery": "刷新电量",
  "firmware.checkChipAb1562": "目标芯片匹配 (AB1562)",
  "firmware.checkChipMax": "目标芯片匹配 (Airoha FOTA)",
  "firmware.checkChipAb1571": "目标芯片匹配 (AB1571)",
  "firmware.noChipTag": "固件包未标注芯片型号",
  "firmware.choosePackage": "请先选择固件包。",
  "firmware.checkProjectMatches": "机型 / 项目代号匹配 ({project})",
  "firmware.checkProjectValid": "机型 / 项目代号有效",
  "firmware.packageVerified": "固件包已通过校验。",
  "firmware.projectMismatch": "项目代号不匹配 —— 已阻止跨型号刷机。",
  "firmware.checkShaCatalog": "SHA-256 与固件库一致",
  "firmware.checkSha": "SHA-256 校验通过",
  "firmware.ackText":
    "我已了解刷入固件（尤其是社区改包）存在一定风险。刷机完成前我会保持双耳在仓外且不关闭此页面。",
  "firmware.testerAck": "我了解这是尚未在真机上测试过的实验版，愿意作为测试者刷入。",
  "firmware.testerAckOne": "我了解这是目前只有一副真实耳机在使用的实验版，愿意作为测试者刷入。",
  "firmware.testerAckMax":
    "我了解这是尚未在真机上测试过的实验版，且 Max 刷机失败后无法恢复，愿意作为测试者刷入。",
  "firmware.testerAckMaxFew":
    "我了解这是目前只有两副真实头戴耳机在使用的实验版，且 Max 刷机失败后无法恢复，愿意作为测试者刷入。",
  "firmware.testerVersionChange":
    "你的耳机运行 {from}。更新后会显示 {to}，并使用该版本的默认降噪调校。官方没有提供 {from} 的固件，无法刷回，请先备份自己的调校数据。",
  "firmware.testerVersionChangeLink": "备份方法",
  "firmware.testerAckRough":
    "我了解这是目前只有三副真实耳机在使用的实验版，更新后可能需要重置一两次，愿意作为测试者刷入。",
  "firmware.testerDone":
    "感谢测试！无论成功与否，请告诉我们结果：哪些正常、哪些不正常，以及你的手机系统版本。",
  "firmware.testerSendResult": "提交测试结果",
  "appleModeHint.title": "iPhone 可能隐藏了部分功能",
  "appleModeHint.body":
    "这副耳机的 Apple 模式已关闭。iPhone 可能会把型号和序列号显示为“未知”，并缺少实时翻译等功能。可在“iPhone 身份检查”中开启。",
  "appleModeHint.open": "打开检查",
  "testerResult.title": "你安装了测试版：{build}",
  "testerResult.body":
    "试用过了吗？无论好坏，请告诉我们结果：哪些正常、哪些不正常，以及你的手机和系统版本。提交之前，此提醒会一直保留。",
  "firmware.stepFlash": "3 · 刷入固件",
  "firmware.flashRebootHeadset": "刷入固件并重启头戴耳机",
  "firmware.flashRebootBoth": "刷入固件并重启双耳",
  "firmware.flashFirmware": "刷入固件",
  "firmware.stepVerify": "校验",
  "firmware.stepErase": "擦除",
  "firmware.stepWrite": "写入",
  "firmware.stepIntegrity": "完整性",
  "firmware.stepCommit": "生效",
  "firmware.pageWrites": "已写入 {written}/{total} 页",
  "firmware.stagedNotice": "双耳均已写入并校验通过，点击下方按钮立即生效并重启。",
  "firmware.discard": "放弃更新",
  "firmware.commitReboot": "生效并重启",

  // Flash safety gates (TigerBuilder flash card)
  "firmware.checkProjectConfirmed": "机型 / 项目代号已确认",
  "firmware.projectNeedsDevice": "请先连接耳机，以便将其机型与固件包比对。",
  "firmware.projectMatchDetail": "固件包与耳机均为 {project}。",
  "firmware.projectUnknownDevice":
    "耳机没有报告自身机型，无法确认这个 {project} 固件包与它匹配。请查看下方的恢复步骤。",
  "firmware.recoveryActive":
    "恢复模式：已根据你输入的确认按 {project} 刷写。耳机没有报告机型。",
  "firmware.recoveryTitle": "耳机没有报告自身机型",
  "firmware.recoveryBody":
    "Studio 只会把固件包刷入它对应的机型，而这副耳机没有报告自己是哪个机型。更新中断或刷错固件后可能出现这种情况。此固件包适用于 {project}{model}。使用同款芯片的机型会接受彼此的固件包，一旦刷错，通常无法在本应用内撤销。",
  "firmware.recoveryPrompt":
    "只有在你要恢复的正是这一机型时才继续。请输入 {project} 以确认：",
  "firmware.recoveryInputLabel": "要恢复的耳机的机型代号",
  "firmware.checkSideLayout": "左 / 右固件与设备匹配",
  "firmware.sideLayoutPair": "已加载左右两份固件，将分别写入各自一侧。",
  "firmware.sideLayoutSingle": "单份固件，不区分左右。",
  "firmware.gateSideSpecificLeft":
    "此文件只适用于左耳。若同时写入双耳，右耳会被刷入错误的固件。请改为从固件库或官方下载加载成对的左右固件。",
  "firmware.gateSideSpecificRight":
    "此文件只适用于右耳。若同时写入双耳，左耳会被刷入错误的固件。请改为从固件库或官方下载加载成对的左右固件。",
  "firmware.gateDualCupNeedsPair":
    "这款头戴式耳机的两个耳罩各有一颗独立芯片，使用不同的固件。单份固件只会更新其中一个耳罩。请从固件库或官方下载加载成对的左右固件。",
  "firmware.gateDualCupNeedsPartner":
    "另一侧耳罩没有响应。两侧必须都已互联，才能各自写入对应的固件。",
  "firmware.gatePairNeedsPartner":
    "已加载成对的左右固件，但另一侧没有响应。两侧必须都已互联，才能各自写入对应的固件。",
  "firmware.checkTesterVersion": "设备正在运行 {version}（此实验版对应的版本）",
  "firmware.gateTesterVersion":
    "此实验版只能刷入正在运行 {version} 的设备。请先安装该版本的官方固件或上方的社区版，再重新连接。",
  "firmware.gateTesterVersionMax":
    "此实验版仅适用于 {version}，而这副耳机正在运行 {current}。请只使用与你的版本对应的实验版，不要仅为了测试而更换其他版本。",
  "firmware.gateTesterUnread": "Studio 无法读取此设备的固件版本。请重新连接后再试。",
  "firmware.gateWithheldBuild":
    "此版本尚未在真机上确认，因此不能通过本应用刷入。请改用对应机型的官方固件或提示音包。",
  "firmware.gateBleIos":
    "无法在 iPhone 或 iPad 上更新固件。通过蓝牙 LE 更新可能在中途卡住，之后耳机可能无法再连接 Studio，需要重置耳机。请在电脑上使用 Chrome 或 Edge 打开 Studio 进行更新。设置、均衡器等其他标签页在这里仍可使用。",
  "firmware.checkTransport": "适合刷机的连接方式",
  "firmware.transportBleIosDetail": "不能在 iPhone 或 iPad 上刷机，请使用电脑。",

  // After a flash (post-flash checklist on the three flash cards)
  "postFlash.title": "更新完成后：接下来会发生什么",
  "postFlash.maxSmartCaseTitle": "AirPods Max：还需要一步",
  "postFlash.maxSmartCase":
    "请把 AirPods Max 放入 Smart Case 几秒钟，然后再取出。在此之前，按键、降噪和佩戴检测可能没有反应。",
  "postFlash.yfyReconnect":
    "耳机会自动重启。等待约 15 秒后重新连接 Studio。",
  "postFlash.yfyReconnectHeadset":
    "头戴式耳机会自动重启。等待约 15 秒后重新连接 Studio。",
  "postFlash.yfyCheckVersion": "确认本页显示的是刚刷入的版本。",
  "postFlash.yfyShownVersion":
    "之后本页会显示版本 {version}。即使与更新前相同，或与文件名不一致，也是正确的：该机型只上报纯数字版本号，不含 ULTRA 等名称。",
  "postFlash.yfyChimePack":
    "提示音包不会改变版本号，本页显示的版本保持不变。请通过听新的提示音来确认。",
  "postFlash.yfyCase":
    "如果两只耳机没有一起恢复连接，请把它们都放回充电仓并合盖 5 秒。",
  "postFlash.yfyIdentity":
    "更新可能会把蓝牙名称和序列号重置为默认值。如果出现这种情况，请在重新连接后打开「{tab}」页：如果 Studio 在更新前成功保存了原来的值，那里会提供一键{restore}；没有出现该选项时，请在该页重新填写。",
  "postFlash.yfySettings":
    "更新还会重置嘿 Siri（FlyCC 中的「语音唤醒」）、手势、降噪模式、提示音音量和自定义 EQ 等设置。如果之前导出过备份，可用下方的「{backup}」恢复，否则请在「{tab}」页重新设置。",
  "postFlash.yfySettingsSaved":
    "更新还会重置嘿 Siri（FlyCC 中的「语音唤醒」）、手势、降噪模式和 EQ 等设置。Studio 已在更新前保存了您的设置：重新连接后，「{controls}」和「{firmware}」页会列出被重置的项目，并提供「{restore}」。",
  "postFlash.hrReconnect": "两只耳机会自动重启。请重新连接 Studio 并确认版本号。",
  "postFlash.hrRestore":
    "如果蓝牙名称、序列号、充电仓图标或 EQ 开关被重置，请在本卡片顶部的「{banner}」提示中点击「{restore}」。",
  "postFlash.huilianCase":
    "两只耳机都更新完成后，请把它们放回充电仓并合盖 5 秒。",
  "postFlash.huilianReconnect": "重新连接 Studio，并确认两只耳机的版本号。",
  "postFlash.repair":
    "何时需要忽略设备并重新配对：如果手机或电脑无法重新连接、仍显示旧名称，或某项功能不见了，请在其蓝牙设置中忽略此设备，然后重新配对。重新配对后，之前在手机上为它开启的选项会恢复默认，请重新开启。",

  // Firmware tab toasts and flash status (TigerBuilder flash card and catalog loader)
  "firmware.toastChimeFailed": "无法播放该提示音",
  "firmware.toastVerificationFailed": "校验失败",
  "firmware.dlLeftBud": "左耳 (.bin)",
  "firmware.dlRightBud": "右耳 (.bin)",
  "firmware.errOfficialMissingSide": "官方下载缺少左耳或右耳文件。",
  "firmware.errOfficialRightSha": "右耳官方固件未通过 SHA-256 校验。",
  "firmware.toastOfficialPairLoaded": "已加载官方 {version} 左右固件",
  "firmware.toastOfficialPairBody":
    "左耳和右耳的 FlyCC 固件均已通过 SHA-256 校验。",
  "firmware.toastOfficialLoaded": "已加载官方 {version}",
  "firmware.toastOfficialSingleBody": "主系统固件已校验，可进行单机刷写。",
  "firmware.maxOverrideTitle": "测试版本：官方 {project} {version}",
  "firmware.maxOverrideBadge": "测试",
  "firmware.maxOverrideIntro":
    "厂商没有把你的版本（{current}）列为 {version} 的升级来源，所以常规检查不会提供更新。{version} 是厂商自己的原版固件，更新说明称它适配了新的 iOS 系统。Studio 只向测试者提供，并且要先确认耳机的闪存布局与固件包一致。",
  "firmware.maxOverrideStep1": "1. 检查闪存布局（只读）",
  "firmware.maxOverrideStep1Body": "读取启动配置、固件头和升级分区，不写入任何内容。",
  "firmware.maxOverrideRunCheck": "检查闪存布局",
  "firmware.maxOverrideChecking": "正在读取布局…",
  "firmware.maxOverridePassed": "布局与固件包一致",
  "firmware.maxOverrideFailed": "布局不一致：请不要刷写",
  "firmware.maxOverrideSendReport": "发送布局报告",
  "firmware.maxOverrideReportHint":
    "刷写前请先发送报告，并把报告编号（AR-…）告诉我们。报告包含这次检查的结果，不含序列号或蓝牙地址。",
  "firmware.maxOverrideStep2": "2. 确认",
  "firmware.maxOverrideOptIn":
    "厂商没有把我的版本（{current}）列入这次更新。我明白这是测试版本，并且 Max 刷写失败后无法恢复。",
  "firmware.maxOverrideStep3": "3. 下载官方固件包",
  "firmware.maxOverrideDownload": "下载官方 {version}",
  "firmware.maxOverrideLoaded": "已载入官方 {version}（测试版本）",
  "firmware.maxOverrideLoadedBody": "SHA-256 与厂商文件一致。擦除任何内容之前会再检查一次布局。",
  "firmware.maxOverrideCheckRunning": "请等 iPhone 身份检查结束后再检查布局。",
  "firmware.maxCandidateTitle": "{project} {version} —— iOS 27 配对修复版",
  "firmware.maxCandidateBadge": "iOS 27 修复 · 布局校验",
  "firmware.maxCandidateIntro":
    "基于厂商官方 {version} 并应用厂商同款单字节 iOS 27 配对修复（已在 5 台真机 H23 上验证可用）。刷写完成后，请在 iPhone 和 Mac 蓝牙设置中忽略此设备，然后先配对 iPhone，再配对 Mac，以便在两者之间切换。如果 Mac 找不到耳机，请暂时关闭 iPhone 的蓝牙。并非每副耳机的 iPhone 弹窗都能恢复。当前版本为 {current}；擦除前 Studio 会严格校验闪存布局。",
  "firmware.maxCandidateStep3": "3. 下载 iOS 27 修复版",
  "firmware.maxCandidateOptIn":
    "我的耳机当前为 {current}。我明白刷写会重置设置、刷完后需在 iPhone/Mac 忽略并重新配对，且 Max 刷写失败后无法恢复。",
  "firmware.maxCandidateDownload": "下载 {version}（iOS 27 修复版）",
  "firmware.maxCandidateLoaded": "已载入 {version}（iOS 27 修复版）",
  "firmware.maxCandidateLoadedBody": "SHA-256 与校验后的 iOS 27 修复包一致。擦除任何内容之前会再检查一次布局。",
  "firmware.checkMaxLayout": "闪存布局与 {version} 一致（测试版本）",
  "firmware.maxLayoutNeedsTester": "你的版本不在厂商这个固件包的升级列表里。请通过上方的测试步骤安装。",
  "firmware.maxLayoutNeedsCheck": "请先运行上方的布局检查。",
  "firmware.maxLayoutCheckHeaderIdentity": "固件头与这台耳机及版本一致",
  "firmware.maxLayoutCheckHeaderRecords": "分区记录与固件包一致",
  "firmware.maxLayoutCheckExtTable": "次级分区表一致",
  "firmware.maxLayoutCheckBootConfig": "启动配置能容纳固件包的每个写入位置",
  "firmware.maxLayoutCheckFotaPartition": "升级分区能容纳固件包",
  "firmware.maxLayoutNeedsOptIn": "请勾选上方的确认项。",
  "firmware.maxLayoutReady": "布局检查已通过。擦除之前 Studio 会再检查一次。",
  "firmware.toastOfficialBody": "官方 FlyCC 固件已通过 SHA-256 校验。",
  "firmware.toastDownloadShaFailed": "下载的固件未通过 SHA-256 校验。",
  "firmware.toastOfficialDownloadFailed": "官方固件下载失败",
  "firmware.toastHashCopied": "已复制 {label} 的 SHA-256",
  "firmware.toastShaCopied": "已复制 SHA-256",
  "firmware.toastIncompatibleTitle": "已拦截不兼容的固件",
  "firmware.toastIncompatibleHr":
    "此 HR 补丁只适用于 {target}，不适用于{connected}。",
  "firmware.toastIncompatibleHuilian":
    "此慧联固件只适用于 {target}，不适用于{connected}。",
  "firmware.toastIncompatibleOther": "此固件适用于其他机型或芯片方案。",
  "firmware.yourEarbuds": "你的耳机",
  "firmware.errCatalogRightSha":
    "固件库中的右耳固件未通过 SHA-256 校验，请勿刷入。",
  "firmware.toastPairLoadedVerified": "{version} 左右固件已加载并校验",
  "firmware.toastPairCatalogBody":
    "左耳和右耳的 SHA-256 均与 AirReps 固件库一致。",
  "firmware.toastLeftMismatch":
    "下载的左耳固件与固件库中的哈希不一致，请勿刷入。",
  "firmware.toastLoadedVerified": "{version} 已加载并校验",
  "firmware.toastHuilianLoadedBody":
    "SHA-256、CRC-16 和 product_mode 均已校验，已载入上方的慧联刷机卡片。",
  "firmware.toastHuilianLoadedOffline":
    "SHA-256、CRC-16 和 product_mode 均已校验。请连接慧联耳机后刷入。",
  "firmware.toastHuilianMismatch":
    "下载的慧联 .up 固件与固件库中的哈希或 product_mode 不一致，请勿刷入。",
  "firmware.toastHrLoadedBody":
    "SHA-256 和 HR 板型均已校验，已载入下方的 HR 刷机卡片。",
  "firmware.toastCatalogMatchBody": "SHA-256 与 AirReps 固件库一致。",
  "firmware.toastCatalogMismatch":
    "下载的固件与固件库中的哈希不一致，请勿刷入。",
  "firmware.toastLoadFailed": "固件加载失败",
  "firmware.errLoadHttp": "无法加载固件（HTTP {status}）。",
  "firmware.statusStarting": "正在开始…",
  "firmware.identityCheckRunningTitle": "身份检查仍在进行",
  "firmware.identityCheckRunningBody": "请等几秒钟，待 iPhone 身份检查完成后再开始升级。",
  "firmware.statusDisconnectedBeforeCommit":
    "耳机在更新生效前断开了连接。没有写入任何更改，当前固件仍在运行。请重新连接后再次开始更新。",
  "firmware.statusCommittingHeadset":
    "头戴式耳机校验通过，正在自动生效并重启…",
  "firmware.statusCommittingBoth": "双耳校验通过，正在自动生效并重启…",
  "firmware.statusDoneFirmwareHeadset":
    "固件已安装，正在重启。请等待约 15 秒，待头戴式耳机重新连接。",
  "firmware.statusDoneFirmwareBuds":
    "固件已安装，正在重启。请等待约 15 秒，待耳机重新连接。",
  "firmware.statusSavingSettings": "正在保存您的设置，以便更新后恢复…",
  "firmware.statusDoneChimeHeadset":
    "ROFS 提示音包已安装，正在重启。请等待约 15 秒，待头戴式耳机重新连接。",
  "firmware.statusDoneChimeBuds":
    "ROFS 提示音包已安装，正在重启。请等待约 15 秒，待耳机重新连接。",
  "firmware.statusRofsNote":
    "注意：仅含 ROFS 的提示音包不会改变耳机报告的系统固件版本 (0x1C07)，请核对 ROFS 哈希 (0x0431) 或通过听新的提示音来确认。",
  "firmware.continueHint": "已写入的部分通常会保留。重新开始同一个更新，Studio 会尽可能从中断处继续。",
  "firmware.statusCancelled": "更新已取消。没有写入任何更改，当前固件仍在运行。",
  "firmware.statusCommitted": "固件已生效。请将双耳放回充电仓并合盖 5 秒。",
  "firmware.statusCommittedChime":
    "ROFS 提示音包已生效。请将双耳放回充电仓并合盖 5 秒。耳机报告的系统固件版本 (0x1C07) 不会改变，这是正常现象。",
  "firmware.toastFirmwareInstalled": "固件已安装",
  "firmware.toastChimeInstalled": "提示音包已安装",
  "firmware.toastRofsBody": "ROFS 已校验，正在重启。系统版本号保持不变。",
  "firmware.toastHeadsetBody": "头戴式耳机已校验，正在重启进入新固件。",
  "firmware.toastBudsBody": "双耳已校验，正在重启进入新固件。",
  "firmware.toastFirmwareCommitted": "固件已生效",
  "firmware.toastChimeCommitted": "提示音包已生效",
  "firmware.toastWillReboot": "耳机即将重启。",
  "firmware.toastStagedDiscarded": "已放弃暂存的更新",
  "firmware.batteryLevel": "{label} {value}",
  "firmware.batteryReadAt": "{levels} · 读取于 {time}",
  "firmware.batteryMissingDetail":
    "{levels}。{buds}没有报告电量，无法通过检查。请把双耳都从充电仓中取出。",
  "firmware.batteryLowDetail": "{levels}。请将{buds}充电至至少 {min}%。",
  "firmware.batteryNeedVerified": "{levels}。刷机前双耳都需要有确认过的电量读数。",
  "firmware.listAnd": "和",

  // Pre-flash settings backup & restore
  "postFlashRestore.title": "恢复您的设置",
  "postFlashRestore.resetList": "固件更新重置了：{items}。",
  "postFlashRestore.heySiriNote":
    "嘿 Siri（FlyCC 中的「语音唤醒」）已重新关闭。通过耳机麦克风录音的应用可能需要开启它。",
  "postFlashRestore.unsupported": "此固件不支持以下项目，因此未恢复：{items}。",
  "postFlashRestore.restoreBtn": "恢复您的设置",
  "postFlashRestore.dismissBtn": "保留新的默认值",
  "postFlashRestore.restoreDone": "设置已恢复",
  "postFlashRestore.restorePartial": "部分设置未能恢复",
  "postFlashRestore.restoreFailed": "恢复设置失败",
  "postFlashRestore.offerChanged": "已保存的设置已更改（例如在另一个 Studio 标签页中）。未写入任何内容，请重新查看此提示。",
  "postFlashRestore.listSep": "、",
  "postFlashRestore.nameItem": "名称（「{name}」）",
  "postFlashRestore.group.heySiri": "嘿 Siri（语音唤醒）",
  "postFlashRestore.group.inEarDetection": "入耳检测",
  "postFlashRestore.group.popup": "iOS 弹窗",
  "postFlashRestore.group.gestures": "耳柄手势",
  "postFlashRestore.group.noiseControl": "降噪模式",
  "postFlashRestore.group.eq": "EQ 预设",
  "postFlashRestore.group.gameMode": "游戏模式",
  "postFlashRestore.group.windNoise": "抗风噪",
  "postFlashRestore.group.pressFeel": "按压灵敏度与时长",
  "postFlashRestore.group.spatial": "空间音频",
  "postFlashRestore.group.caseChime": "充电盒提示音",
  "postFlashRestore.group.endCall": "挂断手势",
  "postFlashRestore.group.touchWhileWorn": "仅佩戴时响应触控",
  "postFlashRestore.group.inEarSensitivity": "入耳传感器灵敏度",
  "postFlashRestore.group.leftRightAdapt": "左右耳自动切换",
  "postFlashRestore.group.conversationAwareness": "对话感知",
  "postFlashRestore.group.headGestures": "头部手势",
  "postFlashRestore.group.multipoint": "多点连接",

  "backup.eyebrow": "刷机前备份 · JSON 快照",
  "backup.title": "配置备份与恢复",
  "backup.desc":
    "刷机前一键导出充电仓提示音、手势、A2DP 延迟、提示音量、降噪增益、蓝牙名称和自定义 EQ 槽位，刷机重置 NVDM 后可一键恢复。",
  "backup.exportBtn": "导出备份 JSON",
  "backup.loadBtn": "加载备份",
  "backup.exportSuccess": "配置备份已下载",
  "backup.exportFailed": "导出配置备份失败",
  "backup.restoreFailed": "恢复配置失败",
  "backup.loadedMeta":
    "{settings} 项控制设置 · {dsp} 项 DSP 参数 · {eqSlots} 个自定义 EQ 槽位",
  "backup.restoreNameOption": "同时恢复蓝牙名称（「{name}」）",
  "backup.restoreBtn": "恢复到耳机",
  "backup.restoreSummaryToast":
    "已恢复 {restored} 项设置（{unchanged} 项原本一致）",
  "backup.restoreReportLine":
    "已恢复 {restored} · 无需改动 {unchanged} · 已跳过 {skipped}",
  "backup.fileTooLarge": "备份文件过大（JSON 备份上限为 256 KB）。",

  // Bluetrum (AirPods Pro 3 SE): hero, controls, identity
  "bt.capEq": "参量均衡器",
  "bt.capDrc": "4 段 DRC",
  "bt.capAnc": "降噪 / 通透",
  "bt.capAec": "通话麦克风 (AEC)",
  "bt.capFot": "双耳 OTA",
  "bt.twsLinked": "两只耳机已互联",
  "bt.twsNotLinked": "另一只耳机未互联",
  "bt.twsSourceFot": "由 FOT 连接状态上报",
  "bt.twsSourceEq": "根据 EQ1* TWS 握手推断",
  "bt.batteryNotOverSpp": "中科蓝讯 SPP 通道不上报电量，请查看充电仓指示灯或手机。",
  "bt.batteryNotOverSppShort": "中科蓝讯 SPP 不上报",
  "bt.ancFailed": "无法切换降噪模式",
  "bt.ancNoReadback": "中科蓝讯不支持读取当前模式，此处显示的是本次会话最后应用的模式。",
  "bt.ancRamNote":
    "仅在内存 (RAM) 中实时生效。Studio 从不设置保存标志，闪存中的出厂降噪校准永远不会被覆盖。耳机重启后恢复其默认设置。",
  "bt.ancUnsupported": "这款耳机没有应答 ANC? 探测，因此不提供降噪控制。",
  "bt.trimEyebrow": "降噪 · FF / FB 数字增益",
  "bt.trimTitle": "增益微调",
  "bt.trimFf": "前馈 (FF) 麦克风",
  "bt.trimFb": "反馈 (FB) 麦克风",
  "bt.trimDesc": "在出厂校准基础上以 0.2 dB 为步进微调降噪麦克风（−6.0 至 +6.0 dB），仅在内存中实时生效。",
  "bt.trimNeedsMode": "开启降噪或通透模式后即可微调增益。",
  "bt.trimResetAria": "将 {label} 重置为 0 dB",
  "bt.aecTitle": "通话麦克风 (SCO / AEC)",
  "bt.aecDesc": "调节通话时使用的麦克风与回声消除。修改实时生效，并会从耳机读回确认。",
  "bt.aecAnalog": "模拟增益",
  "bt.aecAnalogDesc": "麦克风前置放大步进 (0–31)。",
  "bt.aecDigital": "数字增益",
  "bt.aecDigitalDesc": "麦克风数字增益步进 (0–63)。",
  "bt.aecPost": "后级增益",
  "bt.aecPostDesc": "降噪之后的增益 (0–15)。",
  "bt.aecEcho": "回声抑制等级",
  "bt.aecEchoDesc": "回声抑制强度 (0–31)。",
  "bt.aecFarOffset": "远端偏移",
  "bt.aecFarOffsetDesc": "远端信号的延迟对齐 (0–255)。",
  "bt.aecNoise": "噪声阈值",
  "bt.aecNoiseDesc": "噪声抑制阈值 (0–65535)。",
  "bt.aecUnsaved": "未应用",
  "bt.aecRevert": "还原",
  "bt.aecApply": "应用",
  "bt.aecApplied": "通话麦克风设置已应用",
  "bt.aecWriteFailed": "无法应用通话麦克风设置",
  "bt.aecReadFailed": "无法读取通话麦克风设置",
  "bt.aecRamNote": "仅写入内存 (RAM)：耳机重启后会恢复其已存储的通话设置。",
  "bt.aecUnsupported": "这款耳机没有返回通话麦克风参数 (aec?)，因此不提供通话麦克风调节。",
  "bt.controlsHandshakeNote":
    "此页面上的所有中科蓝讯控制项都只写入内存 (RAM)，并在固件支持时通过 TWS 同步，不会改动闪存。",
  "bt.idTelemetryTitle": "硬件信息",
  "bt.idVersionCode": "版本代码",
  "bt.idSilicon": "芯片",
  "bt.idEqProtocol": "EQ 协议",
  "bt.idBands": "{n} 段",
  "bt.idAncEq": "降噪 EQ",
  "bt.idDrc": "动态范围控制",
  "bt.idDualBudOta": "双耳 OTA",
  "bt.idSingleBudOta": "仅单耳",
  "bt.idTwsLink": "TWS 互联",
  "bt.idCapabilities": "已验证的功能",
  "bt.idNotExposedEyebrow": "设计上只读",
  "bt.idNotExposedTitle": "中科蓝讯 SPP 未开放",
  "bt.idNoSerial": "序列号",
  "bt.idNoRename": "蓝牙名称（改名）",
  "bt.idNoPopup": "iPhone 弹窗样式",
  "bt.idNotExposedBody":
    "中科蓝讯调试 SPP 协议没有这些功能的命令，因此 Studio 无法在该芯片上读取或修改它们。可读取的信息已列在硬件信息卡片中。",
  "bt.idDocsLink": "中科蓝讯协议说明",

  // Bluetrum FOT (dual-bud OTA)
  "btFota.eyebrow": "中科蓝讯 FOT · 双耳 OTA",
  "btFota.title": "更新中科蓝讯固件",
  "btFota.statusEyebrow": "耳机",
  "btFota.installed": "当前版本",
  "btFota.dualBudOta": "双耳 OTA",
  "btFota.bothLinked": "两只耳机已互联",
  "btFota.recheckFailed": "无法重新检测耳机",
  "btFota.riskTitle": "刷机前请阅读",
  "btFota.riskNoRollback": "目前还没有公开的原厂 .fot 回滚包，刷入错误的固件包无法直接撤销。",
  "btFota.riskWriteOnly": "中科蓝讯 OTA 只能写入：无法无线导出固件，因此 Studio 无法先备份当前固件。",
  "btFota.riskKeepLinked": "在耳机重启完成前，请保持两只耳机在仓外、互联并靠近这台电脑。",
  "btFota.step1": "1 · 固件包 (.fot)",
  "btFota.dropTitle": "将中科蓝讯 .fot 文件拖到这里",
  "btFota.dropDesc": "在本地校验头部 CRC-16 和 MAC 表，并计算 SHA-256 指纹，不会上传任何内容。",
  "btFota.chooseFile": "选择 .fot 文件",
  "btFota.loadDemo": "加载演示固件包",
  "btFota.tooLarge": "该文件超过中科蓝讯 .fot 的 8 MB 上限。",
  "btFota.valid": "有效",
  "btFota.invalid": "无效",
  "btFota.clear": "移除固件包",
  "btFota.chipMagic": "芯片标识",
  "btFota.headerCrc": "头部 CRC-16",
  "btFota.crcOk": "匹配",
  "btFota.crcBad": "不匹配",
  "btFota.macTable": "MAC 保留表",
  "btFota.macOk": "{n} 条 · 校验通过",
  "btFota.macBad": "校验失败",
  "btFota.macDisabled": "未使用",
  "btFota.payload": "固件数据",
  "btFota.step2": "2 · 刷写两只耳机",
  "btFota.ack":
    "我了解中科蓝讯目前没有公开的原厂回滚包，也无法备份固件，刷入此固件包的风险由我自行承担。在耳机重启完成前，我会保持两只耳机互联。",
  "btFota.blockNoPackage": "请加载 .fot 固件包。",
  "btFota.blockInvalid": "固件包未通过校验。",
  "btFota.blockNoFot": "耳机没有应答 FOT 信息查询。请重新检测后再试。",
  "btFota.blockTws": "两只耳机必须通过 TWS 互联。",
  "btFota.blockAck": "请勾选上方的确认项。",
  "btFota.flashBtn": "刷写并重启两只耳机",
  "btFota.cancel": "取消传输",
  "btFota.starting": "正在开始…",
  "btFota.keepOpen": "请保持此标签页打开且耳机互联。传输结束前页面导航已锁定。",
  "btFota.doneReboot": "两只耳机均已验证，正在重启。",
  "btFota.doneNoReboot": "传输已完成，但耳机没有确认重启。",
  "btFota.doneRebootTitle": "固件已刷入，两只耳机正在重启",
  "btFota.doneNoRebootTitle": "传输已完成，但未收到重启确认",
  "btFota.failedTitle": "中科蓝讯固件更新失败",

  // Battery history
  "battHist.toggle": "历史",
  "battHist.title": "电量历史",
  "battHist.range24h": "24 小时",
  "battHist.range7d": "7 天",
  "battHist.rangeAria": "历史范围",
  "battHist.empty": "暂无记录。耳机上报电量时会记录在这里。",
  "battHist.charging": "正在充电。耳机使用电池后会显示耗电估算。",
  "battHist.noEstimate": "放电数据不足，暂时无法估算。",
  "battHist.drainShort": "约 {rate}%/小时 · 剩余约 {time}",
  "battHist.drainLong": "每小时约消耗 {rate}%，先耗尽的一只耳机大约还能用 {time}。",
  "battHist.estimateNote": "根据最近一次放电粗略估算，以耗电较快的耳机为准。",
  "battHist.durHM": "{h} 小时 {m} 分钟",
  "battHist.durH": "{h} 小时",
  "battHist.durM": "{m} 分钟",
  "battHist.chartAria": "电量随时间变化",
  "battHist.chargingLegend": "充电中",
  "battHist.now": "现在",
  "battHist.time": "时间",
  "battHist.clear": "清除历史",
  "battHist.passiveNote": "共 {n} 条记录，仅保存在本设备。数据来自耳机已上报的电量，不产生额外蓝牙通信。",

  // First-run capabilities overview
  "setup.eyebrow": "快速上手",
  "setup.title": "你的 {model} 能做什么",
  "setup.intro": "根据 Studio 在这副耳机上检测到的功能。点选功能即可直接跳转。",
  "setup.dismiss": "知道了",
  "setup.dismissAria": "隐藏此概览",
  "setup.reopen": "我的耳机能做什么？",
  "setup.optional": "可选",
  "setup.deviceCard": "上方",
  "setup.notOnThisPair": "这副耳机不支持：{items}",
  "setup.cap.noise": "降噪控制",
  "setup.cap.noiseDesc": "切换降噪、通透等模式。",
  "setup.cap.popup": "iPhone 弹窗",
  "setup.cap.popupDesc": "打开充电盒时显示或隐藏连接动画。",
  "setup.cap.gestures": "触控操作",
  "setup.cap.gesturesDesc": "设置每只耳机的轻点和按压功能。",
  "setup.cap.inEar": "入耳检测",
  "setup.cap.inEarDesc": "取下耳机时自动暂停播放。",
  "setup.cap.eq": "自定义 EQ",
  "setup.cap.eqDesc": "使用预设或自定义曲线调整音色。",
  "setup.cap.findMe": "查找耳机",
  "setup.cap.findMeDesc": "播放提示音以找到丢失的耳机。",
  "setup.cap.battery": "电量与历史",
  "setup.cap.batteryDesc": "每只耳机和充电盒的电量，以及随时间的耗电估算。",
  "setup.cap.identity": "设备信息",
  "setup.cap.identityDesc": "这副耳机的固件、芯片和身份信息。",
  "setup.cap.firmware": "固件更新",
  "setup.cap.firmwareDesc": "检查并安装此型号的固件。",
  "setup.cap.personalSound": "个性化你的声音",
  "setup.cap.personalSoundDesc": "最后一步：在均衡器标签中按你的耳朵调校 EQ。",

  // A section crashed or could not be loaded
  "crash.title": "此部分出现故障",
  "crash.body": "耳机没有问题，是页面出了故障。请重试，或打开其他部分。",
  "crash.missingTitle": "无法加载此部分",
  "crash.missingBody": "您已离线，或此页面打开期间 Studio 已更新。请重试，或重新加载页面。",
  "crash.reloadDisconnects": "重新加载会断开与耳机的连接。",
  "crash.retry": "重试",
  "crash.reload": "重新加载页面",
  ...REPORT_ZH,
  ...SHELL_ZH,
  ...HOME_ZH,
  ...CONTROLS2_ZH,
  ...SOUND_ZH,
  ...FIRMWARE2_ZH,
  ...CONNECT2_ZH,
  ...HELP_ZH,
  ...DEVICE_ZH,
  ...SETUPS_ZH,
  ...OFFLINE_ZH,
  ...REPORTS2_ZH,
};
