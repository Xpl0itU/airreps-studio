import type { SHELL_EN } from "./shell.en";

export const SHELL_ZH: Record<keyof typeof SHELL_EN, string> = {
  "common.back": "返回",
  "tabs.home": "主页",
  "tabs.sound": "声音",
  "tabs.device": "设备",
  "nav.leaveTitle": "再按一次返回键离开",
  "nav.leaveBody": "离开会断开与耳机的连接。",
  "header.demo": "演示",
  "header.openHome": "{device}：打开主页",
  "header.help": "帮助",
  "header.more": "更多",
  "header.battery": "左耳 {left}，右耳 {right}，充电盒 {case}",
  "header.disconnect": "断开连接",
  "header.leaveDemo": "退出演示",
  "header.notConnected": "未连接",
  "bar.eq": "您仍可以在这里试听音效。",
  "bar.firmware": "您可以先浏览。连接后即可查看适合您耳机的版本。",
  "bar.lab": "连接耳机后才能使用实验室。",
};
