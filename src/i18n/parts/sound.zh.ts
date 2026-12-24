import type { SOUND_EN } from "./sound.en";

export const SOUND_ZH: Record<keyof typeof SOUND_EN, string> = {
  "sound.errBrokenCode": "这个声音代码不完整，或在传递中被改动。请重新索取链接。",
  "sound.errNotACode":
    "Studio 读不懂这段内容。请粘贴 Studio 声音链接，或均衡器文件的文字，例如“Filter 1: ON PK Fc 250 Hz Gain -1.0 dB Q 1.41”。",
  "sound.errTooLarge": "这段文字太长，不像是一个声音。Studio 最多读取 128 KB。",
  "sound.errOnlyOtherFilters": "这个文件里只有耳机不支持的滤波器类型，例如低通或陷波。Studio 可以读取峰值和搁架滤波器。",
};
