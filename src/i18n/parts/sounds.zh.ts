import type { SOUNDS_EN } from "./sounds.en";

export const SOUNDS_ZH: Record<keyof typeof SOUNDS_EN, string> = {
  "sounds.checking": "正在检查两只耳机的提示音…",
  "sounds.saving": "正在保存当前内容的副本：{percent}%",
  "sounds.writing": "正在把提示音写入第 {bud} 只耳机（共 2 只）…",
  "sounds.comparing": "正在把两只耳机的提示音与原版进行比对…",
  "sounds.done": "两只耳机的提示音都已完整恢复。",
  "sounds.err.stopped":
    "已停止。还没写完的那只耳机在重新开始之前不会有提示音。重新开始后，Studio 会继续写入缺少的部分。",
  "sounds.err.linkDropped": "蓝牙连接已断开。请重新连接并重新开始，Studio 会继续写入缺少的部分。",
  "sounds.err.silent":
    "已连接的耳机没有回应。请把两只耳机都从充电盒中取出，重新连接并重新开始，Studio 会继续写入缺少的部分。",
  "sounds.err.otherSilent":
    "另一只耳机没有回应。请把两只耳机都从充电盒中取出并放在一起，然后重新开始，Studio 会继续写入缺少的部分。",
  "sounds.err.needBoth": "此操作需要两只耳机。请把两只都从充电盒中取出，等到两只的电量都显示出来。",
  "sounds.err.refused":
    "耳机拒绝了其中一步，Studio 已停止。请重新连接并重新开始。如果再次出现，请发送报告。",
  "sounds.err.mismatch":
    "部分提示音没有正确写入。耳机可以使用，但可能没有提示音。请重新连接并重新开始。如果再次出现，请发送报告。",
  "sounds.err.inCase": "有一只耳机正在充电盒中充电。请把两只都取出。没有写入任何内容。",
  "sounds.err.batteryUnknown":
    "Studio 无法读取两只耳机的电量。请把两只都从充电盒中取出后重试。没有写入任何内容。",
  "sounds.err.batteryLow":
    "电量过低：{lowest}%。请把两只耳机都充到至少 {needed}%。没有写入任何内容。",
  "sounds.err.file": "提示音文件与 Studio 预期的不一致，因此没有使用。请刷新页面后重试。",
  "sounds.err.download": "无法下载提示音文件。请检查网络连接后重试。",
  "sounds.refuse.model":
    "Studio 只能为 S52 版本的耳机恢复提示音，而这副耳机报告的不是该版本。没有写入任何内容。",
  "sounds.refuse.layout": "这副耳机的存储布局与 Studio 预期的不同，因此不会写入。没有写入任何内容。",
  "sounds.refuse.update":
    "这副耳机报告有未完成的更新，或者 Studio 无法读取更新状态。没有写入任何内容。",
  "sounds.refuse.other":
    "这副耳机已经有一套提示音，但不是 Studio 认识的那一套，因此不会改动。没有写入任何内容。",
  "sounds.refuse.sides": "两只耳机报告的是同一侧，Studio 无法区分它们。没有写入任何内容。",
};
