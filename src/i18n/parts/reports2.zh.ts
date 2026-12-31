import type { REPORTS2_EN } from "./reports2.en";

export const REPORTS2_ZH: Record<keyof typeof REPORTS2_EN, string> = {
  "reports2.known.label": "这个问题已有答案",
  "reports2.known.notHelped": "没有帮助？请点按“仍要发送”，告诉我们发生了什么。",
  "reports2.known.solved": "问题解决了",
  "reports2.known.sendAnyway": "仍要发送",
  "reports2.known.solvedToast": "没有发送反馈",
  "reports2.known.issue": "在 GitHub 上了解更多",
  "reports2.goTo.connect": "打开“主页”",
  "reports2.goTo.device": "打开“设备”",

  "reports2.known.useComputer": "请在电脑上用 Chrome 或 Edge 打开 Studio，或在安卓手机上用 Chrome 打开。",
  "reports2.known.pairFirst": "请打开这台设备的蓝牙设置，在那里连接耳机。状态必须显示为“已连接”。",
  "reports2.known.otherChip": "还是不行？它们很可能是正品 AirPods，或者使用了 Studio 不支持的芯片。这在非常便宜的复刻耳机中很常见。使用恒玄 BES 或瑞昱 Realtek 芯片的耳机有自己的 App：BES 用 iPhone 上的 HBluetooth，Realtek 用安卓上的 KKX。",

  "reports2.known.iphoneBrowser.title": "这个浏览器在 iPhone 或 iPad 上无法连接",
  "reports2.known.iphoneBrowser.body": "Safari、Chrome 和 Firefox 在那里无法使用蓝牙。这与你的耳机无关。",
  "reports2.known.iphoneBrowser.bluefy": "只有 iPhone？请试试 App Store 里的免费浏览器 Bluefy。有些用户可以连接，有些不行。",

  "reports2.known.bluetoothOff.title": "你的浏览器无法使用蓝牙",
  "reports2.known.bluetoothOff.body": "这台设备的蓝牙已关闭，或者浏览器没有使用蓝牙的权限。这与你的耳机无关。",
  "reports2.known.bluetoothOff.allow": "请打开这台设备的隐私设置，允许浏览器使用蓝牙。在安卓上，这项权限叫“附近的设备”。",

  "reports2.known.browserOff.title": "这个浏览器关闭了蓝牙",
  "reports2.known.browserOff.body": "浏览器对所有网站都禁用了蓝牙。Brave 默认就是这样，需要你来更改。",
  "reports2.known.browserOff.turnOn": "如果使用 Brave，请点按下面的按钮。Studio 会告诉你怎样开启。",
  "reports2.known.browserOff.other": "如果是其他浏览器，请用 Chrome 或 Edge 打开 Studio。",

  "reports2.known.iphoneConnection.title": "从 iPhone 或 iPad 连接经常会失败",
  "reports2.known.iphoneConnection.body": "很多用户在 Bluefy 中遇到这个问题。我们还在查找原因。",
  "reports2.known.iphoneConnection.caseFirst": "请把两只耳机放入充电盒，保持盒盖打开，然后立即连接。这帮到了一位用户。",

  "reports2.known.browser.title": "这个浏览器无法连接耳机",
  "reports2.known.browser.body": "Safari、大多数版本的 Firefox 和其他一些浏览器没有 Studio 可以使用的蓝牙连接。",

  "reports2.known.noList.title": "你的浏览器没有显示列表",
  "reports2.known.noList.body": "它自行结束了搜索，所以没有设备可选。例如，安卓上的 Yandex 浏览器就会这样。",
  "reports2.known.noList.chrome": "请在 Chrome 或 Edge 中打开 Studio，并在那里连接。",
  "reports2.known.noList.permission":
    "已经在使用 Chrome 或 Edge？请点按地址栏旁的图标，打开网站设置，确认蓝牙和串口没有被禁用。然后重新加载本页。",

  "reports2.known.oldBridge.title": "这台 Mac 上的 Bridge 是旧版本",
  "reports2.known.oldBridge.body": "旧版本可能会打开错误的蓝牙通道，或者找不到耳机却不说明原因。",
  "reports2.known.oldBridge.step": "请点按下面的按钮。Studio 会告诉你怎样更换 Bridge。",

  "reports2.known.bridgeEmpty.title": "Bridge 没有在这台 Mac 上找到耳机",
  "reports2.known.bridgeEmpty.body": "它只能看到已连接到这台 Mac 的耳机。",

  "reports2.known.bridgeSilent.body": "Bridge 已连上你的耳机，但 Studio 没有收到回应，或看不懂回应。",
  "reports2.known.bridgeSilent.takeOut": "请将两只耳机从充电盒中取出，然后重新连接。",

  "reports2.known.mac.title": "在 Mac 上，请用 Bridge 连接",
  "reports2.known.mac.body":
    "对于许多耳机，macOS 不让浏览器打开正确的蓝牙通道。于是列表里没有它们，或者它们始终不回应。Bridge 是你 Mac 上的小型辅助程序，可以绕过这个限制。",
  "reports2.known.mac.step": "请点按下面的按钮。Studio 会告诉你怎样启动 Bridge。",

  "reports2.known.silent.title": "连接已打开，但没有回应",
  "reports2.known.silent.body": "你选择的条目在很多蓝牙耳机上都有，包括 Studio 不支持的耳机。",
  "reports2.known.silent.otherEntry": "这个名称在列表里出现了两次？请重新连接，然后选择另一个条目。",

  "reports2.known.le.title": "请不要用低功耗蓝牙连接",
  "reports2.known.le.body": "在 Windows、Linux 和安卓上，我们收到的反馈中，没有一次低功耗蓝牙连接成功。普通连接可以。",
  "reports2.known.le.connect": "请点按下面的按钮，再点按“连接耳机”，然后在列表中选择它们。",

  "reports2.known.notInList.title": "列表里没有你的耳机？",
  "reports2.known.notInList.body": "列表只显示已在这台设备的蓝牙设置中连接的耳机。",
  "reports2.known.notInList.otherPhone": "耳机连着另一部手机或电脑？请先在那里断开连接。",

  "reports2.known.oneEarbud.title": "只有一只耳机有回应",
  "reports2.known.oneEarbud.body": "更新和许多设置都需要两只耳机。Studio 现在联系不上另一只。",
  "reports2.known.oneEarbud.takeOut": "请将两只耳机从充电盒中取出，稍等片刻。Studio 会分别显示两只的电量。",
  "reports2.known.oneEarbud.case": "还是只有一只？请把两只都放入充电盒，合上盒盖 10 秒。然后重新取出。",
  "reports2.known.oneEarbud.lost": "另一只丢了或坏了？那么 Studio 无法更新这一只。",

  "reports2.known.refused.title": "是你的 iPhone 连接不上吗？",
  "reports2.known.refused.body":
    "Studio 本身现在已连接。使用较新 iOS 版本的 iPhone 会拒绝这种复刻耳机的某些固件版本。重新配对或重置都无法改变这一点。",
  "reports2.known.refused.lookUp": "Studio 可以告诉你，你的准确版本现在有什么办法：修复、测试版、厂商的更新，或者暂时没有。",

  "reports2.known.appleMode.title": "你耳机上的 Apple 模式已关闭",
  "reports2.known.appleMode.body": "iPhone 可能会把型号和序列号显示为“未知”，并缺少实时翻译等功能。",
  "reports2.known.appleMode.check": "请打开“设备”，运行 iPhone 检查。它会告诉你，Studio 能否为你的版本开启 Apple 模式。",

  "reports2.known.iphoneUpdate.title": "更新需要电脑或安卓手机",
  "reports2.known.iphoneUpdate.body": "Studio 不会从 iPhone 或 iPad 更新耳机。那里的连接可能会在更新中途断开。",

  "reports2.model.label": "是哪一款耳机？",
  "reports2.model.choose": "请选择你的耳机",
  "reports2.model.unsure": "我不确定",
  "reports2.model.unlisted": "不在此列表中",
  "reports2.model.need": "请选择你的耳机，或选“我不确定”。",
  "reports2.model.shopName": "商店里叫什么名字？",
  "reports2.model.otherBrand":
    "Studio 只能连接使用特定芯片的 AirPods 复刻耳机。其他品牌的耳机，请使用厂家自己的 App。",

  "reports2.shot.add": "添加截图或照片",
  "reports2.shot.drop": "把图片拖到这里",
  "reports2.shot.paste": "你也可以粘贴图片，或把它拖到这里。",

  "reports2.failed.inboxFull": "我们的收件箱今天已满。这不是你的问题。请明天再试。",
  "reports2.failed.dailyLimit": "你的网络今天发送的反馈已达到上限。你明天可以继续发送。",
  "reports2.failed.keepCopy":
    "请现在复制或下载这份反馈。关闭本页后，它就不在了。你可以把副本发到 AirReps Discord 或 r/AirReps。副本不含你的联系方式。",
  "reports2.stopped.nothing": "已停止。没有发送任何内容。",
  "reports2.stopped.maybe": "已停止。反馈可能已经送达。如果再次发送，我们可能会收到两份。",

  "reports2.sent.remembered":
    "这个浏览器会记住这份反馈。想看处理结果，请再次打开“反馈问题”，然后选择“你的反馈”。Studio 会不时向我们的服务器查询新消息。它只发送反馈的编号和密钥。",
  "reports2.sent.noScreenshot": "反馈已送达，但服务器没有空间保存图片。请保留图片，我们可能会向你要。",
  "reports2.sent.noDump": "反馈已送达，但服务器没有空间保存启动数据。",
  "reports2.sent.noMeasurement": "反馈已送达，但服务器没有空间保存测试记录。请把它保存为文件，我们可能会向你要。",
  "reports2.measurement.label": "附上双设备测试的记录",
  "reports2.measurement.hint": "一个 {size} 的文本文件：耳机发送的内容和你记下的情况。行数：{n}。其中没有名称、地址或序列号。",
  "reports2.measurement.show": "查看记录",
  "reports2.measurement.aria": "将要发送的记录",

  "reports2.mine.title": "你的反馈",
  "reports2.mine.open": "看看处理结果",
  "reports2.mine.news": "有新消息",
  "reports2.mine.new": "新消息",
  "reports2.mine.newsButton": "反馈问题。你发送的一份反馈有新消息。",
  "reports2.mine.intro": "最近 {days} 天内从这个浏览器发送的反馈。",
  "reports2.mine.checking": "正在查询新消息…",
  "reports2.mine.checkFailed": "Studio 无法连接反馈服务器。这是上次已知的状态。",
  "reports2.mine.empty": "列表里没有反馈。",
  "reports2.mine.sentOn": "发送于 {date}",
  "reports2.mine.remove": "从列表中移除 {id}",
  "reports2.mine.removed": "已从列表中移除：{id}",
  "reports2.mine.moreDetails": "补充更多信息",

  "reports2.ask.model": "是哪一款耳机？商店里的商品名称最有帮助。",
  "reports2.ask.phone": "你用的是哪款手机或电脑？用的是哪个浏览器？",
  "reports2.ask.steps": "你一步一步做了什么？然后发生了什么？",
  "reports2.ask.newest": "请重新加载本页，使用最新版的 Studio。问题还会出现吗？",
  "reports2.ask.screenshot": "你能添加一张截图，或你所看到画面的照片吗？",
  "reports2.ask.firmware":
    "针对你这个版本的修复只能用它的固件来制作。能把固件发给我们吗？如果耳机还没有连接，请关闭此窗口并连接耳机。然后补充信息，并勾选“附带这副耳机的固件”。",
  "reports2.more.about": "关于你的反馈 {id}",
  "reports2.more.label": "你的回答",
  "reports2.more.hint": "几个字就够。你可以用自己的语言写。",
  "reports2.more.need": "请先写下你的回答。几个字就够。",

  "reports2.state.received": "已收到",
  "reports2.state.receivedBody": "我们已收到你的反馈。",
  "reports2.state.looking": "正在查看",
  "reports2.state.lookingBody": "我们正在查找原因。",
  "reports2.state.needsAnswer": "需要更多信息",
  "reports2.state.needsAnswerBody": "我们需要你补充更多信息，才能继续。",
  "reports2.state.answered": "你已补充信息",
  "reports2.state.answeredBody": "补充的信息在列表里是单独的一份反馈。",
  "reports2.state.fixed": "已修复",
  "reports2.state.fixedHereBody": "已在 Studio {version} 中修复。你使用的是该版本或更新的版本。如果问题还会出现，请发送新的反馈。",
  "reports2.state.fixedLaterBody": "已在 Studio {version} 中修复。该版本发布后，重新加载本页即可使用。",
  "reports2.state.closed": "已关闭",
  "reports2.state.closedBody": "我们已处理完这份反馈。如果问题还在，请发送新的反馈。",
  "reports2.state.gone": "已删除",
  "reports2.state.goneBody": "服务器上已没有这份反馈。",
};
