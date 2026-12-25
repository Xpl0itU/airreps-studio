import type { SHELL_EN } from "./shell.en";

export const SHELL_ZH: Record<keyof typeof SHELL_EN, string> = {
  "common.back": "返回",
  "common.unknownChoice": "自定义（{value}）",
  "session.connectFirst": "请先连接耳机",
  "session.updateRunning": "正在更新固件",
  "session.updateRunningBody": "请先完成或取消更新，再更改其他设置。",
  "session.writeFailed": "操作未成功",
  "tabs.home": "主页",
  "tabs.sound": "声音",
  "tabs.device": "设备",
  "nav.leaveTitle": "再按一次返回键离开",
  "nav.leaveBody": "离开会断开与耳机的连接。",
  "header.demo": "演示",
  "header.openHome": "{device}：打开主页",
  "header.more": "更多",
  "header.battery": "左耳 {left}，右耳 {right}，充电盒 {case}",
  "header.disconnect": "断开连接",
  "header.leaveDemo": "退出演示",
  "bar.eq": "你仍可以在这里试听音效。",
  "bar.firmware": "你可以先浏览。连接后即可查看适合你耳机的版本。",
  "bar.lab": "连接耳机后才能使用实验室。",
};
