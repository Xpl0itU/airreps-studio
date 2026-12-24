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
  "flash.clear.left": "正在左耳上腾出空间（{done}/{total}）…",
  "flash.clear.right": "正在右耳上腾出空间（{done}/{total}）…",
  "flash.clear.first": "正在第一只耳机上腾出空间（{done}/{total}）…",
  "flash.clear.second": "正在第二只耳机上腾出空间（{done}/{total}）…",
  "flash.clear.both": "正在双耳上腾出空间（{done}/{total}）…",
  "flash.clear.headset": "正在头戴耳机上腾出空间（{done}/{total}）…",
  "flash.write.left": "正在将更新写入左耳（{done}/{total}）…",
  "flash.write.right": "正在将更新写入右耳（{done}/{total}）…",
  "flash.write.first": "正在将更新写入第一只耳机（{done}/{total}）…",
  "flash.write.second": "正在将更新写入第二只耳机（{done}/{total}）…",
  "flash.write.headset": "正在将更新写入头戴耳机（{done}/{total}）…",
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
  "flash.away.left":
    "左耳失去了连接。请将两只耳机都从充电仓中取出并放在一起。正在等待它恢复连接…",
  "flash.away.right":
    "右耳失去了连接。请将两只耳机都从充电仓中取出并放在一起。正在等待它恢复连接…",
  "flash.away.second":
    "第二只耳机失去了连接。请将两只耳机都从充电仓中取出并放在一起。正在等待它恢复连接…",
  "flash.ready.both": "更新已写入双耳并通过校验，可以安装。",
  "flash.ready.headset": "更新已写入头戴耳机并通过校验，可以安装。",
  "flash.installing.both": "正在安装。耳机会自动重启，请勿将其放入充电仓。",
  "flash.installing.headset": "正在安装。头戴耳机会自动重启。",
  "flash.installingFor":
    "已安装 {seconds} 秒。耳机会自行完成安装并重启，请勿将其放入充电仓。",
  "flash.done.both": "耳机已接受更新并重启。",
  "flash.done.headset": "头戴耳机已接受更新并重启。",
  "flash.doneUnconfirmed.both": "更新已发送，耳机已断开连接并开始重启。请重新连接以查看版本。",
  "flash.doneUnconfirmed.headset":
    "更新已发送，头戴耳机已断开连接并开始重启。请重新连接以查看版本。",

  // Stopped before the install: nothing changed for the owner
  "flash.cancelled": "更新已取消。没有安装任何内容。",
  "flash.linkDropped": "更新过程中蓝牙连接断开。没有安装任何内容。请重新连接并再次开始同一个更新。",
  "flash.noAnswer.left":
    "左耳停止响应。没有安装任何内容。请将两只耳机都从充电仓中取出，重新连接并再次开始同一个更新。",
  "flash.noAnswer.right":
    "右耳停止响应。没有安装任何内容。请将两只耳机都从充电仓中取出，重新连接并再次开始同一个更新。",
  "flash.noAnswer.first":
    "第一只耳机停止响应。没有安装任何内容。请将两只耳机都从充电仓中取出，重新连接并再次开始同一个更新。",
  "flash.noAnswer.second":
    "第二只耳机停止响应。没有安装任何内容。请将两只耳机都从充电仓中取出，重新连接并再次开始同一个更新。",
  "flash.noAnswer.both":
    "耳机停止响应。没有安装任何内容。请将两只耳机放入充电仓 5 秒后取出，重新连接并再次开始同一个更新。",
  "flash.noAnswer.headset":
    "头戴耳机停止响应。没有安装任何内容。请重新连接并再次开始同一个更新。",
  "flash.refused.left":
    "左耳拒绝了更新中的一个步骤。没有安装任何内容。请将两只耳机放入充电仓 5 秒后取出，重新连接并再次开始。",
  "flash.refused.right":
    "右耳拒绝了更新中的一个步骤。没有安装任何内容。请将两只耳机放入充电仓 5 秒后取出，重新连接并再次开始。",
  "flash.refused.first":
    "第一只耳机拒绝了更新中的一个步骤。没有安装任何内容。请将两只耳机放入充电仓 5 秒后取出，重新连接并再次开始。",
  "flash.refused.second":
    "第二只耳机拒绝了更新中的一个步骤。没有安装任何内容。请将两只耳机放入充电仓 5 秒后取出，重新连接并再次开始。",
  "flash.refused.both":
    "耳机拒绝了更新中的一个步骤。没有安装任何内容。请将两只耳机放入充电仓 5 秒后取出，重新连接并再次开始。",
  "flash.refused.headset":
    "头戴耳机拒绝了更新中的一个步骤。没有安装任何内容。请重新连接并再次开始。",
  "flash.checkFailed.left":
    "左耳上的更新未通过校验。没有安装任何内容。请将两只耳机放入充电仓 5 秒后取出，重新连接并再次开始。",
  "flash.checkFailed.right":
    "右耳上的更新未通过校验。没有安装任何内容。请将两只耳机放入充电仓 5 秒后取出，重新连接并再次开始。",
  "flash.checkFailed.first":
    "第一只耳机上的更新未通过校验。没有安装任何内容。请将两只耳机放入充电仓 5 秒后取出，重新连接并再次开始。",
  "flash.checkFailed.second":
    "第二只耳机上的更新未通过校验。没有安装任何内容。请将两只耳机放入充电仓 5 秒后取出，重新连接并再次开始。",
  "flash.checkFailed.headset":
    "头戴耳机上的更新未通过校验。没有安装任何内容。请重新连接并再次开始。",
  "flash.gone.left":
    "左耳失去了连接且没有恢复。没有安装任何内容。请将两只耳机都从充电仓中取出，等到 Studio 显示双耳电量后再次开始同一个更新。",
  "flash.gone.right":
    "右耳失去了连接且没有恢复。没有安装任何内容。请将两只耳机都从充电仓中取出，等到 Studio 显示双耳电量后再次开始同一个更新。",
  "flash.gone.second":
    "第二只耳机失去了连接且没有恢复。没有安装任何内容。请将两只耳机都从充电仓中取出，等到 Studio 显示双耳电量后再次开始同一个更新。",
  "flash.buildRefused":
    "耳机上的固件内容完整，但耳机不接受此固件。没有安装任何内容。请选择其他版本。",
  "flash.notReady":
    "耳机未能进入安装准备状态。没有安装任何内容。请将两只耳机放入充电仓 5 秒后取出，重新连接并再次开始。",
  "flash.swapped":
    "更新过程中两只耳机互换了主副角色，因此 Studio 已停止。没有安装任何内容。请将两只耳机都从充电仓中取出，重新连接并再次开始更新。",
  "flash.unsure":
    "Studio 无法确认当前连接的仍是同一只耳机，因此已停止。没有安装任何内容。请将两只耳机都从充电仓中取出，重新连接并再次开始更新。",

  // Never started
  "flash.needBoth":
    "两只耳机都必须处于连接状态。请将它们从充电仓中取出，等到 Studio 显示双耳电量。没有写入任何内容。",
  "flash.sideUnknown":
    "Studio 无法读取当前连接的是哪一只耳机，因此无法判断哪个文件对应哪一侧。没有写入任何内容。请将两只耳机都从充电仓中取出，重新连接后再试。",
  "flash.sideChanged":
    "当前连接的耳机不是之前检查过的那一只。没有写入任何内容。请重新连接并再次开始更新。",
  "flash.badReply.both":
    "Studio 无法识别耳机的回复，因此更新没有开始。没有写入任何内容。请重新连接后再试。",
  "flash.badReply.headset":
    "Studio 无法识别头戴耳机的回复，因此更新没有开始。没有写入任何内容。请重新连接后再试。",
  "flash.batteryUnknown.both":
    "无法读取电量。没有写入任何内容。请将两只耳机都从充电仓中取出，刷新电量后再试。",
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
    "此固件超出了这款耳机的容量。没有写入任何内容。请选择适合你机型的版本。",
  "flash.file.tooBig.headset":
    "此固件超出了这款头戴耳机的容量。没有写入任何内容。请选择适合你机型的版本。",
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
  "flash.maxLayout.checking": "正在检查此更新是否适合这款头戴耳机，暂不写入任何内容…",
  "flash.maxLayout.failed": "这款头戴耳机未通过 {version} 的检查。没有写入任何内容。",
  "flash.maxLayout.wrongRoute": "此更新所需的检查无法在这款头戴耳机上运行。没有写入任何内容。",

  // The install itself
  "flash.commit.notSent":
    "安装开始之前连接已断开。没有安装任何内容，当前固件仍在运行。请重新连接并再次开始同一个更新。",
  "flash.commit.unknown":
    "启动安装时连接断开。Studio 无法判断安装是否已开始。请重新连接并先查看已安装的版本，再进行其他操作。",
  "flash.commit.oneOnly":
    "只有一只耳机收到安装指令后连接就断开了。两只耳机现在可能运行不同的固件。请将它们从充电仓中取出，重新连接并再次运行更新。",
  "flash.commit.oneUnknown":
    "向第一只耳机发送安装指令时连接断开。Studio 无法判断安装是否已开始，另一只耳机没有收到指令。两只耳机现在可能运行不同的固件。请将它们从充电仓中取出，重新连接并再次运行更新。",
  "flash.commit.notPassedOn":
    "已连接的耳机无法联系另一只耳机来启动安装。没有安装任何内容，当前固件仍在运行。请将两只耳机都从充电仓中取出，重新连接并再次运行更新。",
  "flash.commit.refused.both":
    "耳机拒绝安装此更新。原有固件未被改动。请重新连接并再次开始同一个更新。",
  "flash.commit.refused.headset":
    "头戴耳机拒绝安装此更新。原有固件未被改动。请重新连接并再次开始同一个更新。",
  "flash.commit.refusedLater":
    "耳机拒绝安装此更新：等待时间过长，或两只耳机之间失去了联系。原有固件未被改动。请再次开始同一个更新。",
  "flash.commit.refusedOne":
    "其中一只耳机拒绝安装此更新。两只耳机现在可能运行不同的固件。请将它们从充电仓中取出，重新连接并再次运行更新。",
  "flash.commit.batteryLow.both":
    "电量过低，耳机拒绝安装此更新。请为两只耳机充电后再次开始同一个更新。",
  "flash.commit.batteryLow.headset":
    "电量过低，头戴耳机拒绝安装此更新。请充电后再次开始同一个更新。",
  "flash.commit.noRestart.both":
    "耳机已接受更新，但 10 分钟内没有重启。请将两只耳机都从充电仓中取出，重新连接并先查看已安装的版本，再进行其他操作。",
  "flash.commit.noRestart.headset":
    "头戴耳机已接受更新，但 10 分钟内没有重启。请重新连接并先查看已安装的版本，再进行其他操作。",
  "flash.commit.noRestartUnconfirmed.both":
    "安装已启动，但耳机在 10 分钟内没有重启，也没有任何确认。请将两只耳机都从充电仓中取出，重新连接并先查看已安装的版本，再进行其他操作。",
  "flash.commit.noRestartUnconfirmed.headset":
    "安装已启动，但头戴耳机在 10 分钟内没有重启，也没有任何确认。请重新连接并先查看已安装的版本，再进行其他操作。",
  "flash.commit.stuck":
    "安装在 10 分钟内没有开始。Studio 无法判断它是否已启动。请将两只耳机都从充电仓中取出，重新连接并先查看已安装的版本，再进行其他操作。",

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
};
