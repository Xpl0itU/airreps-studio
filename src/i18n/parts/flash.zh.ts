import type { FLASH_EN } from "./flash.en";

export const FLASH_ZH: Record<keyof typeof FLASH_EN, string> = {
  // Progress. One line per earbud: a sentence is never put together from parts.
  "flash.checkingFile": "正在检查固件文件…",
  "flash.prepare.left": "正在准备左耳…",
  "flash.prepare.right": "正在准备右耳…",
  "flash.prepare.first": "正在准备第一只耳机…",
  "flash.prepare.second": "正在准备第二只耳机…",
  "flash.prepare.both": "正在准备耳机…",
  "flash.prepare.headset": "正在准备头戴耳机…",
  "flash.prepare.connected": "正在准备已连接的耳机…",
  "flash.scan.left": "正在检查左耳上已有的内容（{percent}%）…",
  "flash.scan.right": "正在检查右耳上已有的内容（{percent}%）…",
  "flash.scan.first": "正在检查第一只耳机上已有的内容（{percent}%）…",
  "flash.scan.second": "正在检查第二只耳机上已有的内容（{percent}%）…",
  "flash.resume.left": "左耳上已有此更新的 {percent}%，从中断处继续…",
  "flash.resume.right": "右耳上已有此更新的 {percent}%，从中断处继续…",
  "flash.resume.first": "第一只耳机上已有此更新的 {percent}%，从中断处继续…",
  "flash.resume.second": "第二只耳机上已有此更新的 {percent}%，从中断处继续…",
  "flash.resume.both": "耳机上已有此更新的 {percent}%，从中断处继续…",
  "flash.resume.headset": "头戴耳机上已有此更新的 {percent}%，从中断处继续…",
  "flash.again.left": "左耳上已有的部分无法继续使用，正在重新写入全部内容…",
  "flash.again.right": "右耳上已有的部分无法继续使用，正在重新写入全部内容…",
  "flash.again.first": "第一只耳机上已有的部分无法继续使用，正在重新写入全部内容…",
  "flash.again.second": "第二只耳机上已有的部分无法继续使用，正在重新写入全部内容…",
  "flash.again.both": "耳机上已有的部分无法继续使用，正在重新写入全部内容…",
  "flash.again.headset": "头戴耳机上已有的部分无法继续使用，正在重新写入全部内容…",
  "flash.clear.left": "正在腾出左耳机的存储空间（{done}/{total}）…",
  "flash.clear.right": "正在腾出右耳机的存储空间（{done}/{total}）…",
  "flash.clear.first": "正在腾出第一只耳机的存储空间（{done}/{total}）…",
  "flash.clear.second": "正在腾出第二只耳机的存储空间（{done}/{total}）…",
  "flash.clear.both": "正在腾出两只耳机的存储空间（{done}/{total}）…",
  "flash.clear.headset": "正在腾出头戴耳机的存储空间（{done}/{total}）…",
  "flash.write.left": "正在将更新写入左耳（{done}/{total}）…",
  "flash.write.right": "正在将更新写入右耳（{done}/{total}）…",
  "flash.write.first": "正在将更新写入第一只耳机（{done}/{total}）…",
  "flash.write.second": "正在将更新写入第二只耳机（{done}/{total}）…",
  "flash.write.headset": "正在将更新写入头戴耳机（{done}/{total}）…",
  "flash.write.both": "正在将更新写入双耳（{done}/{total}）…",
  "flash.write.connected": "正在将更新写入已连接的耳机（{done}/{total}）…",
  "flash.busy.left": "左耳正忙，正在重试（第 {attempt} 次，共 {attempts} 次）…",
  "flash.busy.right": "右耳正忙，正在重试（第 {attempt} 次，共 {attempts} 次）…",
  "flash.busy.first": "第一只耳机正忙，正在重试（第 {attempt} 次，共 {attempts} 次）…",
  "flash.busy.second": "第二只耳机正忙，正在重试（第 {attempt} 次，共 {attempts} 次）…",
  "flash.busy.both": "耳机正忙，正在重试（第 {attempt} 次，共 {attempts} 次）…",
  "flash.busy.headset": "头戴耳机正忙，正在重试（第 {attempt} 次，共 {attempts} 次）…",
  "flash.readBack.left": "正在将左耳的内容与固件文件比对…",
  "flash.readBack.right": "正在将右耳的内容与固件文件比对…",
  "flash.readBack.first": "正在将第一只耳机的内容与固件文件比对…",
  "flash.readBack.second": "正在将第二只耳机的内容与固件文件比对…",
  "flash.verify.left": "左耳正在校验收到的更新…",
  "flash.verify.right": "右耳正在校验收到的更新…",
  "flash.verify.first": "第一只耳机正在校验收到的更新…",
  "flash.verify.second": "第二只耳机正在校验收到的更新…",
  "flash.verify.both": "双耳正在校验收到的更新…",
  "flash.verify.headset": "头戴耳机正在校验收到的更新…",
  "flash.verify.connected": "已连接的耳机正在校验收到的更新…",
  "flash.away.left":
    "左耳失去了连接。请将两只耳机都从充电盒中取出并放在一起。正在等待它恢复连接…",
  "flash.away.right":
    "右耳失去了连接。请将两只耳机都从充电盒中取出并放在一起。正在等待它恢复连接…",
  "flash.away.second":
    "第二只耳机失去了连接。请将两只耳机都从充电盒中取出并放在一起。正在等待它恢复连接…",
  "flash.away.headset": "头戴耳机的一侧失去了连接。请让头戴耳机靠近此设备。正在等待它恢复连接…",
  "flash.ready.both": "更新已写入双耳并通过校验，可以安装。",
  "flash.ready.headset": "更新已写入头戴耳机并通过校验，可以安装。",
  "flash.installing.both": "正在安装。耳机会自动重启，请勿将其放入充电盒。",
  "flash.installing.headset": "正在安装。头戴耳机会自动重启。",
  "flash.installingFor":
    "正在安装，已进行 {seconds} 秒。耳机会自行完成安装并重启，请勿将其放入充电盒。",
  "flash.done.both": "耳机已接受更新并重启。",
  "flash.done.headset": "头戴耳机已接受更新并重启。",
  "flash.doneUnconfirmed.both": "更新已发送，耳机已断开连接并开始重启。请重新连接以查看版本。",
  "flash.doneUnconfirmed.headset":
    "更新已发送，头戴耳机已断开连接并开始重启。请重新连接以查看版本。",

  // Stopped before the install: nothing changed for the owner
  "flash.cancelled": "更新已取消。没有安装任何内容。",
  "flash.linkDropped": "更新过程中蓝牙连接断开。没有安装任何内容。请重新连接并再次开始同一个更新。",
  "flash.noAnswer.left":
    "左耳停止响应。没有安装任何内容。请将两只耳机都从充电盒中取出，重新连接并再次开始同一个更新。",
  "flash.noAnswer.right":
    "右耳停止响应。没有安装任何内容。请将两只耳机都从充电盒中取出，重新连接并再次开始同一个更新。",
  "flash.noAnswer.first":
    "第一只耳机停止响应。没有安装任何内容。请将两只耳机都从充电盒中取出，重新连接并再次开始同一个更新。",
  "flash.noAnswer.second":
    "第二只耳机停止响应。没有安装任何内容。请将两只耳机都从充电盒中取出，重新连接并再次开始同一个更新。",
  "flash.noAnswer.both":
    "耳机停止响应。没有安装任何内容。请将两只耳机放入充电盒 5 秒后取出，重新连接并再次开始同一个更新。",
  "flash.noAnswer.headset":
    "头戴耳机停止响应。没有安装任何内容。请重新连接并再次开始同一个更新。",
  "flash.refused.left":
    "左耳拒绝了更新中的一个步骤。没有安装任何内容。请将两只耳机放入充电盒 5 秒后取出，重新连接并再次开始。",
  "flash.refused.right":
    "右耳拒绝了更新中的一个步骤。没有安装任何内容。请将两只耳机放入充电盒 5 秒后取出，重新连接并再次开始。",
  "flash.refused.first":
    "第一只耳机拒绝了更新中的一个步骤。没有安装任何内容。请将两只耳机放入充电盒 5 秒后取出，重新连接并再次开始。",
  "flash.refused.second":
    "第二只耳机拒绝了更新中的一个步骤。没有安装任何内容。请将两只耳机放入充电盒 5 秒后取出，重新连接并再次开始。",
  "flash.refused.both":
    "耳机拒绝了更新中的一个步骤。没有安装任何内容。请将两只耳机放入充电盒 5 秒后取出，重新连接并再次开始。",
  "flash.refused.headset":
    "头戴耳机拒绝了更新中的一个步骤。没有安装任何内容。请重新连接并再次开始。",
  "flash.checkFailed.left":
    "左耳上的更新未通过校验。没有安装任何内容。请将两只耳机放入充电盒 5 秒后取出，重新连接并再次开始。",
  "flash.checkFailed.right":
    "右耳上的更新未通过校验。没有安装任何内容。请将两只耳机放入充电盒 5 秒后取出，重新连接并再次开始。",
  "flash.checkFailed.first":
    "第一只耳机上的更新未通过校验。没有安装任何内容。请将两只耳机放入充电盒 5 秒后取出，重新连接并再次开始。",
  "flash.checkFailed.second":
    "第二只耳机上的更新未通过校验。没有安装任何内容。请将两只耳机放入充电盒 5 秒后取出，重新连接并再次开始。",
  "flash.checkFailed.headset":
    "头戴耳机上的更新未通过校验。没有安装任何内容。请重新连接并再次开始。",
  "flash.gone.left":
    "左耳失去了连接且没有恢复。没有安装任何内容。请将两只耳机都从充电盒中取出，等到 Studio 显示双耳电量后再次开始同一个更新。",
  "flash.gone.right":
    "右耳失去了连接且没有恢复。没有安装任何内容。请将两只耳机都从充电盒中取出，等到 Studio 显示双耳电量后再次开始同一个更新。",
  "flash.gone.second":
    "第二只耳机失去了连接且没有恢复。没有安装任何内容。请将两只耳机都从充电盒中取出，等到 Studio 显示双耳电量后再次开始同一个更新。",
  "flash.gone.headset":
    "头戴耳机的一侧失去了连接且没有恢复。没有安装任何内容。请重新连接并再次开始同一个更新。",
  "flash.buildRefused":
    "耳机上的固件内容完整，但耳机不接受此固件。没有安装任何内容。请选择其他版本。",
  "flash.notReady":
    "耳机未能进入安装准备状态。没有安装任何内容。请将两只耳机放入充电盒 5 秒后取出，重新连接并再次开始。",
  "flash.swapped":
    "更新过程中两只耳机互换了主副角色，因此 Studio 已停止。没有安装任何内容。请将两只耳机都从充电盒中取出，重新连接并再次开始更新。",
  "flash.unsure":
    "Studio 无法确认当前连接的仍是同一只耳机，因此已停止。没有安装任何内容。请将两只耳机都从充电盒中取出，重新连接并再次开始更新。",
  "flash.swapped.headset":
    "更新过程中头戴耳机的两侧互换了主副角色，因此 Studio 已停止。没有安装任何内容。请重新连接并再次开始更新。",
  "flash.unsure.headset":
    "Studio 无法确认当前连接的仍是头戴耳机的同一侧，因此已停止。没有安装任何内容。请重新连接并再次开始更新。",

  // Never started
  "flash.cancelledEarly": "更新已取消。没有写入任何内容。",
  "flash.needBoth":
    "两只耳机都必须处于连接状态。请将它们从充电盒中取出，等到 Studio 显示双耳电量。没有写入任何内容。",
  "flash.needBoth.headset": "头戴耳机的一侧没有回应，而更新需要两侧都在线。没有写入任何内容。请重新连接后再试。",
  "flash.sideUnknown":
    "Studio 无法读取当前连接的是哪一只耳机，因此无法判断哪个文件对应哪一侧。没有写入任何内容。请将两只耳机都从充电盒中取出，重新连接后再试。",
  "flash.sideChanged":
    "当前连接的耳机不是之前检查过的那一只。没有写入任何内容。请重新连接并再次开始更新。",
  "flash.sideUnknown.headset":
    "Studio 无法读取当前连接的是头戴耳机的哪一侧，因此无法判断哪个文件对应哪一侧。没有写入任何内容。请重新连接后再试。",
  "flash.sideChanged.headset":
    "当前连接的头戴耳机一侧不是之前检查过的那一侧。没有写入任何内容。请重新连接并再次开始更新。",
  // Where the two are updated one after the other, the second answers after the first is written.
  "flash.badReply.both":
    "Studio 无法识别耳机的回复，因此已停止。没有安装任何内容。请重新连接后再试。",
  "flash.badReply.headset":
    "Studio 无法识别头戴耳机的回复，因此已停止。没有安装任何内容。请重新连接后再试。",
  "flash.batteryUnknown.both":
    "无法读取电量。没有写入任何内容。请将两只耳机都从充电盒中取出，刷新电量后再试。",
  "flash.batteryUnknown.headset":
    "无法读取电量。没有写入任何内容。请唤醒头戴耳机，刷新电量后再试。",
  "flash.batteryLow.both":
    "电量过低（{lowest}%）。没有写入任何内容。请将两只耳机都充到 {needed}% 以上再开始。",
  "flash.batteryLow.headset":
    "电量过低（{lowest}%）。没有写入任何内容。请将头戴耳机充到 {needed}% 以上再开始。",
  "flash.file.tooSmall": "此文件太小，不可能是这款耳机的固件。",
  "flash.file.withdrawn":
    "此 iCloud Connect 测试版因有用户反馈设备问题已被撤回。请从固件列表中选择当前版本。",
  "flash.file.damaged": "固件文件已损坏或不完整。没有写入任何内容。请重新下载。",
  "flash.file.wrongChip":
    "此固件适用于其他芯片的耳机。没有写入任何内容。请选择适合你机型的版本。",
  "flash.file.tooBig.both":
    "此固件超出了这款耳机的容量。没有安装任何内容。请选择适合你机型的版本。",
  "flash.file.tooBig.headset":
    "此固件超出了这款头戴耳机的容量。没有安装任何内容。请选择适合你机型的版本。",
  "flash.file.needsPair": "这款头戴耳机需要左右两个文件。没有写入任何内容。",
  "flash.file.notAPair": "这两个文件不是同一版本的左右文件。没有写入任何内容。",
  "flash.model.bothUnknown":
    "耳机和此文件都没有说明型号，因此 Studio 无法确认两者是否匹配。没有写入任何内容。",
  "flash.model.deviceUnknown":
    "耳机没有报告型号，因此 Studio 无法确认这个适用于 {file} 的文件是否适合它。没有写入任何内容。",
  "flash.model.fileUnknown":
    "此文件没有说明适用的型号，因此 Studio 无法确认它是否适合你的耳机（{device}）。没有写入任何内容。",
  "flash.model.wrong":
    "此固件适用于其他型号（{file}），而你的耳机是 {device}。安装后耳机可能无法使用。",
  "flash.model.wipesSounds":
    "安装此文件会清除这副耳机上的提示音和所有其他声音，而 Studio 目前还无法恢复它们。没有写入任何内容。",
  "flash.maxLayout.checking": "正在检查此更新是否适合这款头戴耳机，暂不写入任何内容…",
  "flash.maxLayout.failed": "这款头戴耳机未通过 {version} 的检查。没有写入任何内容。",
  "flash.maxLayout.wrongRoute": "此更新所需的检查无法在这款头戴耳机上运行。没有写入任何内容。",

  // The install itself
  "flash.commit.notSent":
    "安装开始之前连接已断开。没有安装任何内容，当前固件仍在运行。请重新连接并再次开始同一个更新。",
  "flash.commit.unknown":
    "启动安装时连接断开。Studio 无法判断安装是否已开始。请重新连接并先查看已安装的版本，再进行其他操作。",
  "flash.commit.oneOnly":
    "只有一只耳机收到安装指令后连接就断开了。两只耳机现在可能运行不同的固件。请将它们从充电盒中取出，重新连接并再次运行更新。",
  "flash.commit.oneUnknown":
    "向第一只耳机发送安装指令时连接断开。Studio 无法判断安装是否已开始，另一只耳机没有收到指令。两只耳机现在可能运行不同的固件。请将它们从充电盒中取出，重新连接并再次运行更新。",
  "flash.commit.notPassedOn":
    "已连接的耳机无法联系另一只耳机来启动安装。没有安装任何内容，当前固件仍在运行。请将两只耳机都从充电盒中取出，重新连接并再次运行更新。",
  "flash.commit.refused.both":
    "耳机拒绝安装此更新。原有固件未被改动。请重新连接并再次开始同一个更新。",
  "flash.commit.refused.headset":
    "头戴耳机拒绝安装此更新。原有固件未被改动。请重新连接并再次开始同一个更新。",
  "flash.commit.refusedLater":
    "耳机拒绝安装此更新：等待时间过长，或两只耳机之间失去了联系。原有固件未被改动。请再次开始同一个更新。",
  "flash.commit.refusedOne":
    "其中一只耳机拒绝安装此更新。两只耳机现在可能运行不同的固件。请将它们从充电盒中取出，重新连接并再次运行更新。",
  "flash.commit.refusedOneBattery":
    "其中一只耳机因电量过低拒绝安装此更新。另一只可能已经安装，因此两只耳机现在可能运行不同的固件。请为两只耳机充电，重新连接并再次运行更新。",
  "flash.commit.oneOnly.headset":
    "头戴耳机只有一侧收到安装指令后连接就断开了。两侧现在可能运行不同的固件。请重新连接并再次运行更新。",
  "flash.commit.oneUnknown.headset":
    "向头戴耳机的第一侧发送安装指令时连接断开。Studio 无法判断安装是否已开始，另一侧没有收到指令。两侧现在可能运行不同的固件。请重新连接并再次运行更新。",
  "flash.commit.notPassedOn.headset":
    "头戴耳机已连接的一侧无法联系另一侧来启动安装。没有安装任何内容，当前固件仍在运行。请重新连接并再次运行更新。",
  "flash.commit.refusedOne.headset":
    "头戴耳机的一侧拒绝安装此更新。两侧现在可能运行不同的固件。请重新连接并再次运行更新。",
  "flash.commit.refusedOneBattery.headset":
    "头戴耳机的一侧因电量过低拒绝安装此更新。另一侧可能已经安装，因此两侧现在可能运行不同的固件。请为头戴耳机充电，重新连接并再次运行更新。",
  "flash.commit.batteryLow.both":
    "电量过低，耳机拒绝安装此更新。请为两只耳机充电后再次开始同一个更新。",
  "flash.commit.batteryLow.headset":
    "电量过低，头戴耳机拒绝安装此更新。请充电后再次开始同一个更新。",
  "flash.commit.noRestart.both":
    "耳机已接受更新，但 10 分钟内没有重启。请将两只耳机都从充电盒中取出，重新连接并先查看已安装的版本，再进行其他操作。",
  "flash.commit.noRestart.headset":
    "头戴耳机已接受更新，但 10 分钟内没有重启。请重新连接并先查看已安装的版本，再进行其他操作。",
  "flash.commit.noRestartUnconfirmed.both":
    "安装已启动，但耳机在 10 分钟内没有重启，也没有任何确认。请将两只耳机都从充电盒中取出，重新连接并先查看已安装的版本，再进行其他操作。",
  "flash.commit.noRestartUnconfirmed.headset":
    "安装已启动，但头戴耳机在 10 分钟内没有重启，也没有任何确认。请重新连接并先查看已安装的版本，再进行其他操作。",
  "flash.commit.stuck":
    "安装在 10 分钟内没有开始。Studio 无法判断它是否已启动。请将两只耳机都从充电盒中取出，重新连接并先查看已安装的版本，再进行其他操作。",
  "flash.commit.stuck.headset":
    "安装在 10 分钟内没有开始。Studio 无法判断它是否已启动。请重新连接并先查看已安装的版本，再进行其他操作。",

  // HR earbuds: does this file belong on this board?
  "flash.hr.notSupported":
    "Studio 暂时无法更新这款 HR 主板，因为还不清楚它的更新方式。没有写入任何内容。各项设置仍可正常使用。",
  "flash.hr.notFirmware": "Studio 无法识别此文件为这款耳机的固件。没有写入任何内容。",
  "flash.hr.notHr": "此文件是 {build}，并非为 HR 耳机制作，无法安装到这款耳机上。",
  "flash.hr.tigerBuilder":
    "这是悦虎 (TigerBuilder) 固件（{file}），并非为 HR 耳机制作，安装后耳机将无法使用。",
  "flash.hr.otherChip":
    "此固件适用于 {fileChip} 芯片，而你的耳机使用 {earbudChip}。请选择适合你机型的版本。",
  "flash.hr.otherFamily":
    "此文件是 {build}，适用于主板 {fileBoard}。你的耳机使用另一类主板（{earbudBoard}），因此无法安装。",
  "flash.hr.twoBoards":
    "这两个文件适用于不同的主板（{first} 和 {second}）。请选择适用于同一主板的两个文件。",
  "flash.hr.otherBoard": "此文件适用于主板 {fileBoard}，而你的耳机报告的是 {earbudBoard}。",
  "flash.hr.boardNotReported": "此文件适用于主板 {fileBoard}，而你的耳机没有报告主板型号。",
  "flash.hr.unlisted":
    "Studio 不认识此文件，因此无法确认它是否适用于你的主板（{earbudBoard}）。",
  "flash.hr.nothingKnown":
    "你的耳机没有报告主板型号，Studio 也不认识此文件，无法证明两者匹配。",
  "flash.hr.needsConfirmation":
    "Studio 无法确认此文件适合你的耳机，而错误的文件可能导致耳机无法使用。没有写入任何内容。请先输入主板确认内容。",

  // Huilian earbuds: one earbud per pass, and no room for a second copy
  "flash.earbud.left": "左耳",
  "flash.earbud.right": "右耳",
  "flash.earbud.both": "双耳",
  "flash.earbud.connected": "已连接的耳机",
  "flash.hl.checking": "正在检查固件文件和耳机…",
  "flash.hl.restarting.left": "更新已写入左耳并通过校验，正在重启它…",
  "flash.hl.restarting.right": "更新已写入右耳并通过校验，正在重启它…",
  "flash.hl.restarting.connected": "更新已写入已连接的耳机并通过校验，正在重启它…",
  "flash.hl.restarting.both": "更新已写入双耳并通过校验，正在重启…",
  "flash.hl.done.left": "更新已写入左耳，它正在重启。待它恢复后重新连接，然后在右耳上安装同一个文件。",
  "flash.hl.done.right": "更新已写入右耳，它正在重启。待它恢复后重新连接，然后在左耳上安装同一个文件。",
  "flash.hl.done.connected": "更新已写入已连接的耳机，它正在重启。待它恢复后重新连接，然后在另一只耳机上安装同一个文件。",
  "flash.hl.done.both": "更新已写入双耳，它们正在重启。请将两只耳机放入充电盒并合上盖子 5 秒。",
  "flash.hl.doneUnconfirmed.left": "更新已写入左耳并通过校验，但重启未得到确认。请重新连接并检查版本，然后在右耳上安装同一个文件。",
  "flash.hl.doneUnconfirmed.right": "更新已写入右耳并通过校验，但重启未得到确认。请重新连接并检查版本，然后在左耳上安装同一个文件。",
  "flash.hl.doneUnconfirmed.connected": "更新已写入已连接的耳机并通过校验，但重启未得到确认。请重新连接并检查版本，然后在另一只耳机上安装同一个文件。",
  "flash.hl.doneUnconfirmed.both": "更新已写入双耳并通过校验，但重启未得到确认。请重新连接并检查版本。",

  // Huilian earbuds: why an update did not start or stopped
  "flash.hl.partway.left": "更新中途停止。在更新完成之前，左耳可能无法正常启动。请不要将耳机放回充电盒，重新连接后再次安装同一个文件。",
  "flash.hl.partway.right": "更新中途停止。在更新完成之前，右耳可能无法正常启动。请不要将耳机放回充电盒，重新连接后再次安装同一个文件。",
  "flash.hl.partway.connected": "更新中途停止。在更新完成之前，已连接的耳机可能无法正常启动。请不要将耳机放回充电盒，重新连接后再次安装同一个文件。",
  "flash.hl.partway.both": "更新中途停止。在更新完成之前，耳机可能无法正常启动。请不要将耳机放回充电盒，重新连接后再次安装同一个文件。",
  "flash.hl.checkFailed.left": "左耳上的内容未通过校验。在更新完成之前，它可能无法正常启动。请不要将耳机放回充电盒，重新连接后再次安装同一个文件。",
  "flash.hl.checkFailed.right": "右耳上的内容未通过校验。在更新完成之前，它可能无法正常启动。请不要将耳机放回充电盒，重新连接后再次安装同一个文件。",
  "flash.hl.checkFailed.connected": "已连接的耳机上的内容未通过校验。在更新完成之前，它可能无法正常启动。请不要将耳机放回充电盒，重新连接后再次安装同一个文件。",
  "flash.hl.checkFailed.both": "耳机上的内容未通过校验。在更新完成之前，耳机可能无法正常启动。请不要将耳机放回充电盒，重新连接后再次安装同一个文件。",
  "flash.hl.notRestarted.left": "更新已写入左耳并通过校验，但 Studio 无法重启它。请将它放入充电盒并合上盖子 5 秒，然后重新连接并检查版本。",
  "flash.hl.notRestarted.right": "更新已写入右耳并通过校验，但 Studio 无法重启它。请将它放入充电盒并合上盖子 5 秒，然后重新连接并检查版本。",
  "flash.hl.notRestarted.connected":
    "更新已写入已连接的耳机并通过校验，但 Studio 无法重启它。请将它放入充电盒并合上盖子 5 秒，然后重新连接并检查版本。",
  "flash.hl.notRestarted.both": "更新已写入双耳并通过校验，但 Studio 无法重启它们。请将两只耳机放入充电盒并合上盖子 5 秒，然后重新连接并检查版本。",
  "flash.hl.otherDevice": "耳机还连接着另一部手机或电脑，因此不接受更新。没有写入任何内容。请在那台设备上断开耳机，然后重试。",
  "flash.hl.finishLow":
    "电量过低，无法完成更新：当前 {lowest}%，至少需要 {needed}%。这次没有写入任何内容。耳机只能在充电盒中充电，而更新被中断的那只放回去之后可能无法再启动。如果你给它们充电，充好后请将两只都取出，重新连接并再次安装同一个文件。如果那只耳机不再响应，请发送问题报告。",
  "flash.hl.otherLow.left":
    "响应的是左耳，但更新被中断的是右耳。没有写入任何内容。更新左耳至少需要 {needed}% 的电量，而当前最低电量为 {lowest}%。请将左耳放入充电盒，只留右耳在外面，重新连接后再次开始。",
  "flash.hl.otherLow.right":
    "响应的是右耳，但更新被中断的是左耳。没有写入任何内容。更新右耳至少需要 {needed}% 的电量，而当前最低电量为 {lowest}%。请将右耳放入充电盒，只留左耳在外面，重新连接后再次开始。",
  "flash.hl.otherLow.connected":
    "之前有一次更新中断了，但当前连接的耳机似乎不是等待继续更新的那只。没有写入任何内容。更新当前连接的耳机至少需要 {needed}% 的电量，而当前最低电量为 {lowest}%。请将当前连接的耳机放入充电盒，只留另一只在外面，重新连接后再次开始。",
  "flash.hl.missing.left": "左耳未连接。没有写入任何内容。请将两只耳机都从充电盒中取出，等待 Studio 显示两侧电量。",
  "flash.hl.missing.right": "右耳未连接。没有写入任何内容。请将两只耳机都从充电盒中取出，等待 Studio 显示两侧电量。",
  "flash.hl.missing.both": "两只耳机都没有报告电量。没有写入任何内容。请将两只耳机都从充电盒中取出，等待 Studio 显示两侧电量。",
  "flash.hl.inCase": "有耳机仍在充电盒中充电。没有写入任何内容。请将两只耳机都取出，然后重新开始。",
  "flash.hl.noUpdates": "这副耳机报告不支持通过蓝牙更新。没有写入任何内容。",
  "flash.hl.noUpdateReply": "耳机没有说明是否支持通过蓝牙更新，因此更新没有开始。没有写入任何内容。请重新连接后重试。",
  "flash.hl.notAnUpFile": "这不是适用于 Huilian 耳机的固件文件。请选择以 .up 结尾的文件。",

  // Huilian earbuds: does this file belong on these earbuds?
  "flash.hl.layout.ok": "耳机的存储布局与此文件相符。",
  "flash.hl.layout.other": "此文件适用于存储布局不同的耳机，安装后会导致你的耳机无法使用。请选择适合你型号的版本。",
  "flash.hl.layoutUnreadable":
    "Studio 无法读取耳机的存储布局，因此无法确认此文件是否合适。没有写入任何内容。请不要将耳机放回充电盒，重新连接后重试。如果问题持续出现，请发送问题报告。",
  "flash.hl.model.ok": "此文件适用于你的型号（{model}）。",
  "flash.hl.chip.ok": "此文件适用于你耳机中的芯片（{chip}）。",
  "flash.hl.chip.notReported": "此文件适用于 {chip} 芯片。你的耳机没有报告所用的芯片。",
  "flash.hl.chip.other": "此文件适用于 {chip} 芯片。你的耳机只报告了产品代码 {earbudChip}。",
  "flash.hl.file.ok": "文件完整，没有损坏。",
  "flash.hl.version.ok": "你耳机上的固件（{version}）可以安装此更新。",
  "flash.hl.version.tooOld": "你耳机上的固件（{version}）过旧，无法安装此更新。没有写入任何内容。",
  "flash.hl.version.unknown": "Studio 无法判断你耳机上的固件能否安装此更新。没有写入任何内容。",

  // Huilian earbuds: the EQ calibration the factory stored on them
  "flash.hl.eq.saving": "正在读取耳机的 EQ 校准数据，以便在更新中保留…",
  "flash.hl.eq.interrupted": "无法保留 EQ 校准数据，因为耳机仍在等待完成之前中断的更新。将使用文件中自带的校准数据。",
  "flash.hl.eq.notOnEarbuds": "Studio 没有在耳机上找到 EQ 校准数据，因此无法保留。将使用文件中自带的校准数据。",
  "flash.hl.eq.notInFile": "此文件中没有存放 EQ 校准数据的位置，因此无法保留你耳机上的校准数据。",
  "flash.hl.eq.noFit": "你耳机的 EQ 校准数据无法放入此文件。没有写入任何内容。请选择不保留校准数据后再安装，或选择其他版本。",
  "flash.hl.eq.unreadable": "无法正确读取耳机上的 EQ 校准数据。没有写入任何内容。请重试，或选择不保留校准数据后再安装。",

  // Reading firmware from the earbuds. This never writes.
  "flash.read.layout": "正在读取耳机的存储布局…",
  "flash.read.layoutDone": "已读取存储布局。",
  "flash.read.sounds": "正在读取语音提示和 EQ 校准数据…",
  "flash.read.everything": "正在读取完整固件…",
  "flash.read.cancelled": "读取已取消，耳机上的内容没有改变。",
  "flash.read.linkDropped": "Studio 读取时蓝牙连接断开。耳机上的内容没有改变。请重新连接后重试。",
  "flash.read.noAnswer": "Studio 读取时耳机停止响应。耳机上的内容没有改变。请重新连接后重试。",
  "flash.read.badReply": "耳机发来的数据 Studio 无法识别，因此已停止读取。耳机上的内容没有改变。请重新连接后重试。",
  "flash.read.noSounds": "耳机没有列出单独存放语音提示和 EQ 的区域。请改为读取完整固件。",
  "flash.read.refused": "耳机拒绝读取这一部分。耳机上的内容没有改变。",
  "flash.read.end": "这副耳机只有 {size} 存储空间，没有更多内容可读。",
  "flash.read.part.chimes": "提示音和语音提示",
  "flash.read.part.chimesDesc": "{address} · {size}，约 {time} 秒。耳机自身播放的全部声音。",
  "flash.read.part.settings": "设置和 ANC",
  "flash.read.part.settingsDesc": "{address} · {size}，约 {time} 秒。序列号、ANC、EQ 及其他设置。",
  "flash.read.part.boot": "引导程序和分区表",
  "flash.read.part.bootDesc": "{address} · {size}，约 {time} 秒。存储布局以及启动耳机的部分。",
  "flash.read.part.full": "完整的 {size} 存储内容",
  "flash.read.part.fullDesc": "{address} · {size}，约 {time} 分钟。固件的完整副本。",
  "flash.read.range.start": "起始地址必须是十六进制数，例如 0x1A6000。",
  "flash.read.range.length": "长度必须是大于零的十六进制数，例如 0x5A000。",
  "flash.read.range.startStep": "起始地址必须以 256 字节为单位，因此末尾两位必须是 00。",
  "flash.read.range.lengthStep": "长度必须以 256 字节为单位，因此末尾两位必须是 00。",
  "flash.read.range.tooLong": "范围必须在前 {size} 之内结束。",

  // Bluetrum earbuds
  "flash.bt.checkingLink": "正在检查两只耳机是否都已连接…",
  "flash.bt.writing": "正在将更新写入双耳（{percent}%）…",
  "flash.bt.done": "双耳已校验更新，正在重启。",
  "flash.bt.notAFotFile": "这不是适用于 Bluetrum 耳机的固件文件。请选择以 .fot 结尾的文件。",
  "flash.bt.sameVersion": "你的耳机上已经是此版本，无需安装。",
  "flash.bt.wrongFile": "耳机拒绝了此文件，因为它不适用于这副耳机。请选择适合你型号的文件。",
  "flash.bt.badFile": "耳机拒绝了此文件，因为无法使用其中的内容。请选择其他文件。",
  "flash.bt.damaged": "更新的一部分在传输中损坏，因此耳机停止了更新。请将两只耳机都从充电盒中取出，重新连接后再次安装同一个文件。",
  "flash.bt.partnerLost": "两只耳机之间失去了联系，因此更新已停止。请将两只耳机都从充电盒中取出，重新连接后再次安装同一个文件。",
  "flash.bt.paused": "耳机暂停了更新。请重新连接后再次开始。",
  "flash.bt.stopped": "耳机停止了更新。请将两只耳机都从充电盒中取出，重新连接后再次安装同一个文件。",
  "flash.bt.cancelled": "更新中途被停止。要完成更新，请将两只耳机都从充电盒中取出，重新连接后再次安装同一个文件。",
  "flash.bt.linkDropped": "更新过程中蓝牙连接断开。请将两只耳机都从充电盒中取出，重新连接后再次安装同一个文件。",
  "flash.bt.noAnswer": "更新过程中耳机停止响应。请将两只耳机都从充电盒中取出，重新连接后再次安装同一个文件。",
  "flash.bt.unsure": "全部内容已发送，但耳机没有确认更新。请先重新连接并检查已安装的版本，再进行其他操作。",

  // Which build is installed?
  "flash.installed.latest": "已安装推荐的固件：{version}。",
  "flash.installed.older": "已安装社区固件：{version}。推荐的版本是 {latest}。",
  "flash.installed.community": "已安装社区固件：{version}。",
  "flash.installed.stock": "已安装原厂固件：{version}。",
  "flash.installed.stockUpdate": "已安装原厂固件：{version}。推荐的社区版本是 {latest}。",
  "flash.installed.tester": "已安装测试版本：{version}。",
  "flash.installed.testerBack": "已安装测试版本：{version}。如需恢复，请安装 {latest}。",
  "flash.installed.testerNewer": "已安装测试版本：{version}。有更新的测试版本：{newer}。",
  "flash.installed.testerNewerBack": "已安装测试版本：{version}。有更新的测试版本：{newer}。如需恢复，请安装 {latest}。",
  "flash.installed.otherChimes": "固件是 {version}，但提示音不是它自带的，可能是自定义提示音包。",
  "flash.installed.unknownBuild": "耳机上的固件不是 Studio 已知的 {model} 版本。",
  "flash.installed.notListed": "Studio 没有此型号的版本列表，因此无法判断已安装的是哪个版本。",
  "flash.installed.noAnswer": "耳机没有响应此检查，因此 Studio 无法判断已安装的是哪个版本。并非所有版本都支持此检查。",
  "flash.installed.bothMatch": "两只耳机的固件相同。",
  "flash.installed.differ": "另一只耳机的固件不同。请重新安装更新，使两只耳机保持一致。",
  "flash.installed.oneChecked": "只检查了已连接的耳机。",

  // Official updates over the internet
  "flash.online.unreachable": "Studio 无法连接更新服务器。请检查网络连接后重试。",
  "flash.online.interrupted": "下载中断了。请检查网络连接后重试。",
  "flash.online.busy": "更新服务器收到的请求过多。请等待一分钟后重试。",
  "flash.online.checkFailed": "更新服务器目前无法提供此耳机的信息。请稍后重试，或从固件列表中选择版本。",
  "flash.online.downloadFailed": "无法下载固件，请稍后重试。",

  // Settings backups: reading a file
  "flash.backup.otherFile": "这不是 Studio 的设置备份。请选择文件名以“airreps-settings”开头的文件。",
  "flash.backup.incomplete": "此备份文件已损坏或不完整。请重新下载或导出，然后载入新文件。",
  "flash.backup.otherFamily": "此备份来自另一类耳机，不适用于当前耳机。",
  "flash.backup.damaged": "此备份文件已损坏，Studio 没有使用其中的任何内容。请选择其他文件，或重新保存备份。",
  "flash.backup.notRead": "耳机没有响应，Studio 无法读取设置。请将双耳都留在充电盒外，然后重试。",

  "flash.soundsNotSaved": "更新前耳机没有及时响应，Studio 未能保存你的全部声音。请在“声音”页面重新保存缺少的声音。",

  // A saved name or serial number that may belong to other earbuds of the same model
  "flash.whose.name": "这副耳机原来的名称是“{name}”吗？",
  "flash.whose.serial": "这副耳机原来的序列号是 {serial} 吗？",
  "flash.whose.why": "这是 Studio 在上次更新之前保存的，但它无法自行判断这是否是同一副耳机。",
  "flash.whose.yes": "是，同一副",
  "flash.whose.no": "不是，另一副",

  // Restoring settings: what each item is called
  "flash.setting.popupEnabled": "iPhone 弹窗",
  "flash.setting.caseChime": "充电盒提示音",
  "flash.setting.inEarDetection": "摘下时暂停",
  "flash.setting.heySiri": "嘿 Siri",
  "flash.setting.gameMode": "游戏模式",
  "flash.setting.windNoiseReduction": "抗风噪",
  "flash.setting.windSensitivity": "抗风噪强度",
  "flash.setting.conversationAwareness": "对话感知",
  "flash.setting.touchWhileWorn": "仅佩戴时响应按压",
  "flash.setting.inEarSensitivityL": "左耳佩戴检测灵敏度",
  "flash.setting.inEarSensitivityR": "右耳佩戴检测灵敏度",
  "flash.setting.leftRightAdapt": "任一耳机均可作主耳",
  "flash.setting.adaptiveAnc": "自适应降噪",
  "flash.setting.vividTransparency": "增强通透",
  "flash.setting.headTracking": "空间音频",
  "flash.setting.headGestures": "用头部动作接听",
  "flash.setting.headGestureAcceptShake": "接听方式（点头或摇头）",
  "flash.setting.pressSensitivityL": "左耳按压力度",
  "flash.setting.pressSensitivityR": "右耳按压力度",
  "flash.setting.pressSpeed": "连按速度与长按时长",
  "flash.setting.endCall": "挂断通话",
  "flash.setting.doubleTapL": "左耳按两下",
  "flash.setting.doubleTapR": "右耳按两下",
  "flash.setting.pressL": "左耳长按",
  "flash.setting.pressR": "右耳长按",
  "flash.setting.tripleTapL": "左耳按三下",
  "flash.setting.tripleTapR": "右耳按三下",
  "flash.setting.fiveTapL": "左耳按五下",
  "flash.setting.fiveTapR": "右耳按五下",
  "flash.setting.ancFilter": "降噪类型",
  "flash.setting.ancMode": "降噪模式",
  "flash.setting.empEnabled": "同时连接两台设备",
  "flash.setting.empMode": "设备间切换",
  "flash.setting.activeSound": "之前使用的声音",
  "flash.setting.slot": "槽位 {slot} 中的声音",
  "flash.setting.sounds": "你保存的声音",
  "flash.setting.latency": "声音延迟",
  "flash.setting.chimeVolume": "提示音音量",
  "flash.setting.ancGain": "降噪与通透的精细强度",
  "flash.setting.expert": "专家音频设置",
  "flash.setting.bluetoothName": "蓝牙名称",

  // Restoring settings: why something is not back
  "flash.restore.line": "{item}：{reason}",
  "flash.restore.notOffered": "耳机上的固件没有此设置。",
  "flash.restore.notKept": "耳机没有保留或没有确认备份中的值。请再次恢复，或自行设置。",
  "flash.restore.unconfirmed": "耳机没有确认。请将双耳都留在充电盒外，然后再次恢复。",
  "flash.restore.oneEarbud": "仅保存到了已连接的耳机。请将双耳都从充电盒中取出，然后再次恢复。",
  "flash.restore.otherChip": "此备份来自使用其他芯片的耳机，这部分不适用于当前耳机。",
  "flash.restore.slotUsed": "该槽位现在保存着另一个声音，Studio 没有替换它。",
  "flash.restore.earlierSlot": "Studio 在恢复上一个声音时停下了。请再次恢复。",
  "flash.restore.soundGone": "无法恢复，耳机会继续使用当前的声音。",
  "flash.restore.notInBackup": "制作备份时耳机没有响应，因此备份中的声音不完整。请在“声音”页面重新保存缺少的声音。",
  "flash.restore.disconnected": "耳机在恢复完成前断开了连接。请重新连接，然后再次恢复。",
  "postFlashRestore.savedList": "Studio 在之前的更新前保存了以下内容，而耳机现在报告的内容不同：{items}。",
};
