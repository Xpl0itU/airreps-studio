import type { OFFLINE_EN } from "./offline.en";

export const OFFLINE_ZH: Record<keyof typeof OFFLINE_EN, string> = {
  "boot.starting": "Studio 正在启动",
  "boot.slowTitle": "加载时间比平时长",
  "boot.slowBody": "Studio 仍在加载。您的网络可能较慢。",
  "boot.failedTitle": "Studio 无法启动",
  "boot.failedBody": "页面有一部分没有加载成功。请检查网络连接，然后重试。没有向您的耳机发送任何内容。",
  "boot.oldTitle": "此浏览器版本太旧，无法运行 Studio",
  "boot.oldBody": "请更新浏览器，或用最新版 Chrome 或 Edge 打开此页面。",
  "boot.countdown": "Studio 将在 {s} 秒后自动重试。",
  "boot.retry": "重试",
  "boot.copy": "复制详细信息",
  "boot.copied": "已复制",
  "offline.title": "您已离线",
  "offline.savedTitle": "您已离线，正在使用已保存的版本 {version}",
  "offline.noAnswerTitle": "Studio 服务器没有响应。这是已保存的版本 {version}",
  "offline.body": "设置和音效仍可使用。下载固件和提交问题报告需要联网。",
  "offline.updateReady": "Studio 有新版本了",
  "offline.updateReload": "重新加载",
  "offline.install": "安装 Studio",
  "offline.resetTitle": "Studio 已重置",
  "offline.resetBody": "已删除页面的保存副本。您的音效和设置仍然保留。",
};
