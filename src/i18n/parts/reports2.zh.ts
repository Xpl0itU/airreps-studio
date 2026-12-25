import type { REPORTS2_EN } from "./reports2.en";

export const REPORTS2_ZH: Record<keyof typeof REPORTS2_EN, string> = {
  "reports2.known.label": "这个问题已有解答",
  "reports2.known.notHelped": "没有帮助？请点“仍要发送”，告诉我们具体情况。",
  "reports2.known.solved": "已解决",
  "reports2.known.sendAnyway": "仍要发送",
  "reports2.known.solvedToast": "没有发送反馈",
  "reports2.known.issue": "在 GitHub 上了解更多",
  "reports2.goTo.connect": "前往连接",
  "reports2.goTo.firmware": "打开固件页面",
  "reports2.goTo.device": "打开设备页面",

  "reports2.known.useComputer": "请在电脑上用 Chrome 或 Edge 打开 Studio，或在安卓手机上用 Chrome 打开。",
  "reports2.known.pairFirst": "打开这台设备的蓝牙设置，在那里连接耳机，状态需显示为“已连接”。",
  "reports2.known.otherChip":
    "仍然不行？那么它们很可能是正品 AirPods，或使用了 Studio 无法通信的芯片，这在非常便宜的复刻版中很常见。",

  "reports2.known.iphoneBrowser.title": "在 iPhone 或 iPad 上，这个浏览器无法连接",
  "reports2.known.iphoneBrowser.body": "Safari、Chrome 和 Firefox 在这些设备上无法使用蓝牙，与你的耳机无关。",
  "reports2.known.iphoneBrowser.bluefy":
    "只有 iPhone？可以试试 App Store 里的免费浏览器 Bluefy。有些用户可以连接，有些不行。",

  "reports2.known.bluetoothOff.title": "你的浏览器无法使用蓝牙",
  "reports2.known.bluetoothOff.body": "这台设备的蓝牙已关闭，或者浏览器没有使用蓝牙的权限，与你的耳机无关。",
  "reports2.known.bluetoothOff.turnOn": "请确认蓝牙已打开。",
  "reports2.known.bluetoothOff.allow":
    "打开这台设备的隐私设置，允许浏览器使用蓝牙。在安卓上，这项权限叫“附近的设备”。",

  "reports2.known.browserOff.title": "这个浏览器关闭了蓝牙功能",
  "reports2.known.browserOff.body": "浏览器对所有网站都屏蔽了蓝牙。Brave 默认就是这样，需要手动开启。",
  "reports2.known.browserOff.turnOn": "使用 Brave 时，前往连接页面，Studio 会说明如何开启。",
  "reports2.known.browserOff.other": "使用其他浏览器时，请改用 Chrome 或 Edge 打开 Studio。",

  "reports2.known.iphoneConnection.title": "从 iPhone 或 iPad 连接经常失败",
  "reports2.known.iphoneConnection.body": "很多用户在 Bluefy 中遇到这个问题，我们仍在查找原因。",
  "reports2.known.iphoneConnection.caseFirst":
    "把两只耳机都放进充电盒，保持盒盖打开，然后立即连接。有一位用户这样做后可以连接。",

  "reports2.known.browser.title": "这个浏览器无法连接耳机",
  "reports2.known.browser.body": "Firefox、Safari 和其他一些浏览器没有 Studio 可用的蓝牙连接方式。",

  "reports2.known.noList.title": "你的浏览器没有显示列表",
  "reports2.known.noList.body": "它自行结束了搜索，所以没有可选的设备。例如，安卓上的 Yandex 浏览器就会这样。",
  "reports2.known.noList.chrome": "请在 Chrome 或 Edge 中打开 Studio 并连接。",
  "reports2.known.noList.permission":
    "已经在用 Chrome 或 Edge？请打开地址栏旁的网站设置，确认蓝牙和串口没有被屏蔽，然后重新加载页面。",

  "reports2.known.oldBridge.title": "这台 Mac 上的蓝牙桥接是旧版本",
  "reports2.known.oldBridge.body": "旧版本可能会打开错误的蓝牙通道，这样耳机就不会应答。",
  "reports2.known.oldBridge.step": "前往连接页面，Studio 会说明如何更换蓝牙桥接。",

  "reports2.known.bridgeEmpty.title": "蓝牙桥接没有在这台 Mac 上找到耳机",
  "reports2.known.bridgeEmpty.body": "它只能看到已连接到这台 Mac 的耳机。",
  "reports2.known.bridgeEmpty.settings":
    "打开“系统设置”中的“蓝牙”，在那里连接耳机，状态需显示为“已连接”。",

  "reports2.known.bridgeSilent.body": "蓝牙桥接已连上你的耳机，但 Studio 没有收到能识别的应答。",
  "reports2.known.bridgeSilent.takeOut": "把两只耳机都从充电盒中取出，然后重新连接。",

  "reports2.known.mac.title": "在 Mac 上，请通过蓝牙桥接连接",
  "reports2.known.mac.body":
    "对于许多耳机，macOS 会阻止浏览器打开正确的蓝牙通道，于是耳机不在列表里，或者始终不应答。蓝牙桥接是在你的 Mac 上运行的小工具，可以绕过这个限制。",
  "reports2.known.mac.step": "前往连接页面，Studio 会说明如何启动蓝牙桥接。",

  "reports2.known.silent.title": "连接已打开，但没有任何应答",
  "reports2.known.silent.body": "你选择的条目在很多蓝牙耳机上都有，包括 Studio 无法通信的耳机。",
  "reports2.known.silent.otherEntry": "列表里有两个相同的名称？请重新连接，并选择另一个条目。",

  "reports2.known.le.title": "请不要使用低功耗蓝牙 (BLE) 连接",
  "reports2.known.le.body":
    "在 Windows、Linux 和安卓上，我们收到的反馈中没有一次通过低功耗蓝牙连接成功，而普通连接可以。",
  "reports2.known.le.connect": "前往连接页面，点击“连接耳机”，并在列表中选择你的耳机。",

  "reports2.known.notInList.title": "列表里没有你的耳机？",
  "reports2.known.notInList.body": "列表只显示已在这台设备的蓝牙设置中连接的耳机。",
  "reports2.known.notInList.otherPhone": "耳机连着另一部手机或电脑？请先在那里断开。",

  "reports2.known.oneEarbud.title": "只有一只耳机在应答",
  "reports2.known.oneEarbud.body": "升级固件和许多设置都需要两只耳机。Studio 目前联系不上另一只。",
  "reports2.known.oneEarbud.takeOut": "把两只耳机都从充电盒中取出，稍等片刻，Studio 会分别显示两只的电量。",
  "reports2.known.oneEarbud.case": "仍然只有一只？把两只都放进充电盒，合上盒盖 10 秒，然后重新取出。",
  "reports2.known.oneEarbud.lost": "另一只丢失或损坏了？那么 Studio 无法为这一只升级固件。",

  "reports2.known.refused.title": "是你的 iPhone 连接不上吗？",
  "reports2.known.refused.body":
    "Studio 本身现在已连接。iOS 26 和 27 的 iPhone 会拒绝这类复刻耳机的某些固件版本，重新配对或重置都无法改变。",
  "reports2.known.refused.firmware":
    "打开固件页面，Studio 只会列出与你的版本完全匹配的固件。如果其中没有针对这个问题的，说明你的版本暂时没有修复。",

  "reports2.known.appleMode.title": "你的耳机关闭了 Apple 模式",
  "reports2.known.appleMode.body":
    "这时 iPhone 可能会把型号和序列号显示为“未知”，并缺少实时翻译等功能。",
  "reports2.known.appleMode.check":
    "打开设备页面并运行 iPhone 检查，它会说明 Studio 能否为你的版本开启 Apple 模式。",

  "reports2.known.iphoneUpdate.title": "升级固件需要电脑或安卓手机",
  "reports2.known.iphoneUpdate.body": "Studio 不会从 iPhone 或 iPad 升级耳机固件，因为连接可能在升级途中中断。",

  "reports2.model.label": "是哪一款耳机？",
  "reports2.model.unsure": "我不确定",

  "reports2.shot.add": "添加截图或照片",
  "reports2.shot.drop": "把图片拖放到这里",
  "reports2.shot.paste": "也可以粘贴图片，或拖放到这里。",

  "reports2.failed.inboxFull": "我们的收件箱今天已满，这不是你的问题。请明天再试。",
  "reports2.failed.dailyLimit": "你的网络今天发送的反馈已达到上限，明天可以继续发送。",
  "reports2.failed.keepCopy":
    "请现在就复制或下载这份反馈，关闭此页面后它就不在了。你可以把副本发到 AirReps Discord 或 r/AirReps，副本不含你的联系方式。",
  "reports2.stopped.nothing": "已停止，没有发送任何内容。",
  "reports2.stopped.maybe": "已停止。反馈可能已经送达，如果再次发送，我们可能会收到两份。",

  "reports2.sent.remembered":
    "这个浏览器会记住这份反馈。想知道处理结果，请再次打开“反馈问题”，然后选择“你的反馈”。Studio 会不时向我们的服务器查询是否有新消息，只发送反馈编号及其密钥。",
  "reports2.sent.noScreenshot": "反馈已送达，但服务器没有空间保存图片。请保留图片，以便我们需要时向你索取。",
  "reports2.sent.noDump": "反馈已送达，但服务器没有空间保存启动数据。",

  "reports2.mine.title": "你的反馈",
  "reports2.mine.open": "查看处理结果",
  "reports2.mine.news": "有新消息",
  "reports2.mine.new": "新消息",
  "reports2.mine.newsButton": "反馈问题。你发送过的一份反馈有新消息。",
  "reports2.mine.intro": "最近 {days} 天内从这个浏览器发送的反馈。",
  "reports2.mine.checking": "正在查询新消息…",
  "reports2.mine.checkFailed": "无法连接到反馈服务器，以下是 Studio 上次得知的状态。",
  "reports2.mine.empty": "这个列表里没有反馈。",
  "reports2.mine.sentOn": "发送于 {date}",
  "reports2.mine.remove": "从列表中移除 {id}",
  "reports2.mine.removed": "已从列表中移除 {id}",
  "reports2.mine.undo": "撤销",
  "reports2.mine.moreDetails": "补充更多信息",

  "reports2.ask.model": "是哪一款耳机？店铺里的商品名称最有帮助。",
  "reports2.ask.phone": "你用的是哪款手机或电脑？用的是哪个浏览器？",
  "reports2.ask.steps": "你一步一步做了什么，随后发生了什么？",
  "reports2.ask.newest": "请重新加载此页面，使用最新版的 Studio。问题还会出现吗？",
  "reports2.ask.screenshot": "能添加一张截图，或拍下你看到的画面吗？",
  "reports2.more.about": "关于你的反馈 {id}",
  "reports2.more.label": "你的回答",
  "reports2.more.hint": "几个字就够，用你自己的语言写就可以。",
  "reports2.more.need": "请先写下你的回答，几个字就够。",

  "reports2.state.received": "已收到",
  "reports2.state.receivedBody": "我们已收到你的反馈。",
  "reports2.state.looking": "正在查看",
  "reports2.state.lookingBody": "我们正在调查这个问题。",
  "reports2.state.needsAnswer": "需要更多信息",
  "reports2.state.needsAnswerBody": "我们需要你提供更多信息才能继续。",
  "reports2.state.answered": "你已补充信息",
  "reports2.state.answeredBody": "补充的信息在这个列表里显示为单独的一份反馈。",
  "reports2.state.fixed": "已修复",
  "reports2.state.fixedHereBody": "已在 Studio {version} 中修复，你使用的就是该版本或更新的版本。如果问题仍然存在，请发送新的反馈。",
  "reports2.state.fixedLaterBody": "已在 Studio {version} 中修复。该版本发布后，重新加载此页面即可使用。",
  "reports2.state.closed": "已关闭",
  "reports2.state.closedBody": "我们已处理完这份反馈。如果问题仍然存在，请发送新的反馈。",
  "reports2.state.gone": "已删除",
  "reports2.state.goneBody": "服务器上已没有这份反馈。",
};
