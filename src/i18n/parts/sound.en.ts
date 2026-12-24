export const SOUND_EN = {
  "sound.errBrokenCode": "This sound code is incomplete or was changed on the way. Ask for the link again.",
  "sound.errNotACode":
    "Studio can't read this. Paste a Studio sound link, or the text of an equalizer file with lines like “Filter 1: ON PK Fc 250 Hz Gain -1.0 dB Q 1.41”.",
  "sound.errTooLarge": "This text is too long to be a sound. Studio reads up to 128 KB.",
  "sound.errOnlyOtherFilters":
    "This file only has filter types the earbuds don't know, such as low-pass or notch. Studio reads peak and shelf filters.",
} as const;
