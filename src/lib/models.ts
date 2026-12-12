/**
 * Supported AirReps hardware models & community firmware catalog metadata.
 * Covers TigerBuilder / Airoha YFY, Huilian (StarFun), and HR (Airoha RACE).
 */

export type ChipsetFamily = "airoha-yfy" | "huilian" | "airoha-hr";

export interface AirRepsModelSpec {
  id: string;
  name: string;
  category: "pro" | "standard" | "max";
  chipset: ChipsetFamily;
  chipLabel: string;
  chipIcon: string;
  image: string;
  iconSvg: string;
  yfyProject?: string;
  status: "supported" | "beta" | "planned";
  capabilities: {
    popup: boolean;
    serial: boolean;
    eq10Band: boolean;
    empMultipoint: boolean;
    ancControls: boolean;
    stemRemap: boolean;
    fota: boolean;
    findMe: boolean;
    liveTranslationNote: string;
  };
}

export const SUPPORTED_MODELS: AirRepsModelSpec[] = [
  {
    id: "pro3-v7-tb",
    name: "AirPods Pro 3 V7 TB",
    category: "pro",
    chipset: "airoha-yfy",
    chipLabel: "Airoha AB1571AM · YFY",
    chipIcon: "./chips/flycc.png",
    image: "./buds/airpods-pro-3.png",
    iconSvg: "./buds/airpods-pro.svg",
    yfyProject: "S865",
    status: "supported",
    capabilities: {
      popup: true,
      serial: true,
      eq10Band: true,
      empMultipoint: true,
      ancControls: true,
      stemRemap: true,
      fota: true,
      findMe: true,
      liveTranslationNote:
        "V310.1.865.8 supports popup natively; V310.1.865.10.ULTRA restores popup and upgrades all 16 chimes to 48 kHz Hi-Fi MP3.",
    },
  },
  {
    id: "pro3-v7-huilian",
    name: "AirPods Pro 3 V7 / V6 Huilian",
    category: "pro",
    chipset: "huilian",
    chipLabel: "Huilian 377H3 · StarFun SPP",
    chipIcon: "./chips/starfun.png",
    image: "./buds/airpods-pro-3.png",
    iconSvg: "./buds/airpods-pro.svg",
    status: "supported",
    capabilities: {
      popup: true,
      serial: true,
      eq10Band: true,
      empMultipoint: false,
      ancControls: true,
      stemRemap: true,
      fota: true,
      findMe: false,
      liveTranslationNote:
        "Full StarFun 0xC0 parity over Web Serial SPP (0x1101): popup, ANC/Adaptive, Spatial Audio, 3×3 Hearing Assistance, stem remapper, SLEQ flash 10-band EQ, and experimental .up OTA flashing.",
    },
  },
  {
    id: "pro2-v53-tb",
    name: "AirPods Pro 2 V5.3 TB",
    category: "pro",
    chipset: "airoha-yfy",
    chipLabel: "Airoha AB1571AM · YFY",
    chipIcon: "./chips/flycc.png",
    image: "./buds/airpods-pro-2.png",
    iconSvg: "./buds/airpods-pro.svg",
    yfyProject: "S705",
    status: "supported",
    capabilities: {
      popup: true,
      serial: true,
      eq10Band: true,
      empMultipoint: true,
      ancControls: true,
      stemRemap: true,
      fota: true,
      findMe: true,
      liveTranslationNote:
        "Shares the exact FlyCC YFY 0x2100 settings, stem remapper, EMP multipoint, and 10-band RACE PEQ stack.",
    },
  },
  {
    id: "pro2-v54-huilian",
    name: "AirPods Pro 2 V5.4 / V5.3 Huilian",
    category: "pro",
    chipset: "huilian",
    chipLabel: "Huilian 277 / 377 · StarFun SPP",
    chipIcon: "./chips/starfun.png",
    image: "./buds/airpods-pro-2.png",
    iconSvg: "./buds/airpods-pro.svg",
    status: "supported",
    capabilities: {
      popup: true,
      serial: true,
      eq10Band: true,
      empMultipoint: false,
      ancControls: true,
      stemRemap: true,
      fota: true,
      findMe: false,
      liveTranslationNote:
        "Full StarFun 0xC0 parity: ANC, Spatial Audio, 3×3 Hearing Assistance, popup toggle, rename, gestures, SLEQ flash 10-band EQ, and experimental .up OTA flashing.",
    },
  },
  {
    id: "pro2-v52-tb",
    name: "AirPods Pro 2 V5.2 TB",
    category: "pro",
    chipset: "airoha-yfy",
    chipLabel: "Airoha AB1562AE · YFY",
    chipIcon: "./chips/flycc.png",
    image: "./buds/airpods-pro-2.png",
    iconSvg: "./buds/airpods-pro.svg",
    status: "beta",
    capabilities: {
      popup: true,
      serial: true,
      eq10Band: true,
      empMultipoint: true,
      ancControls: true,
      stemRemap: true,
      fota: false,
      findMe: true,
      liveTranslationNote:
        "YFY 0x2100 toggles, EMP multipoint, stem remapper, and 10-band EQ work over RACE. AB1562AE FOTA is gated read-only for safety.",
    },
  },
  {
    id: "pro2-v53-hr",
    name: "AirPods Pro 2 V5.3 / V5.2 HR",
    category: "pro",
    chipset: "airoha-hr",
    chipLabel: "Airoha AB1562AE · BullSuper SPP",
    chipIcon: "./chips/bullsuper.png",
    image: "./buds/airpods-pro-2.png",
    iconSvg: "./buds/airpods-pro.svg",
    status: "supported",
    capabilities: {
      popup: true,
      serial: true,
      eq10Band: false,
      empMultipoint: false,
      ancControls: true,
      stemRemap: true,
      fota: false,
      findMe: false,
      liveTranslationNote:
        "Full BullSuper AT-over-SPP parity: ANC & Transparency strength, built-in EQ presets, stem remapper + 4-mode ANC cycle, per-bud press sensitivity, Game Mode, Voice Wake, iOS popup, Head Gestures, and Case/L/R serials.",
    },
  },
  {
    id: "airpods4-v3-tb",
    name: "AirPods 4 V3 / V2 TB",
    category: "standard",
    chipset: "airoha-yfy",
    chipLabel: "Airoha AB1571AM / 1562E · YFY",
    chipIcon: "./chips/flycc.png",
    image: "./buds/airpods-4.png",
    iconSvg: "./buds/airpods.svg",
    status: "beta",
    capabilities: {
      popup: true,
      serial: true,
      eq10Band: true,
      empMultipoint: true,
      ancControls: true,
      stemRemap: true,
      fota: false,
      findMe: true,
      liveTranslationNote:
        "Full FlyCC YFY settings, ANC (V3 TB), EMP multipoint, stem remapper, and 10-band parametric EQ.",
    },
  },
  {
    id: "airpods4-v2-huilian",
    name: "AirPods 4 V2 / Gen 5.1 Huilian",
    category: "standard",
    chipset: "huilian",
    chipLabel: "Huilian 277 / 377 · StarFun SPP",
    chipIcon: "./chips/starfun.png",
    image: "./buds/airpods-4.png",
    iconSvg: "./buds/airpods.svg",
    status: "supported",
    capabilities: {
      popup: true,
      serial: true,
      eq10Band: true,
      empMultipoint: false,
      ancControls: true,
      stemRemap: true,
      fota: true,
      findMe: false,
      liveTranslationNote:
        "Full StarFun Huilian parity: popup, rename, gestures, SLEQ flash custom EQ, and experimental .up OTA flashing.",
    },
  },
  {
    id: "max-v3-tb",
    name: "AirPods Max V3 / V2 TB",
    category: "max",
    chipset: "airoha-yfy",
    chipLabel: "Airoha AB1562AE / 1561M · YFY",
    chipIcon: "./chips/flycc.png",
    image: "./buds/airpods-max.svg",
    iconSvg: "./buds/airpods-max.svg",
    status: "beta",
    capabilities: {
      popup: false,
      serial: true,
      eq10Band: true,
      empMultipoint: true,
      ancControls: true,
      stemRemap: false,
      fota: false,
      findMe: false,
      liveTranslationNote:
        "Full FlyCC YFY AirPods Max support: ANC, Digital Crown direction (setting 24), ANC button cycle (setting 25), Headset Style (setting 27), EMP multipoint, and 10-band EQ.",
    },
  },
];

export interface ChimePreview {
  label: string;
  url: string;
}

export interface CommunityFirmwareEntry {
  id: string;
  modelId: string;
  version: string;
  chip: string;
  channel: "official" | "community-mod";
  recommended?: boolean;
  notes: string;
  sha256?: string;
  bundledUrl?: string;
  officialUrl?: string;
  chimePreviews?: ChimePreview[];
  features: string[];
  /** Grouped "What's new" list shown under the card. */
  releaseNotes?: { title: string; items: string[] }[];
}

export const COMMUNITY_FIRMWARES: CommunityFirmwareEntry[] = [
  {
    id: "s705-705.59-ultra",
    modelId: "pro2-v53-tb",
    version: "V310.1.705.59.ULTRA (AirPods Pro Chimes + Directional Volume Click + Popup Fix)",
    chip: "AB1571AM_Earbuds",
    channel: "community-mod",
    recommended: true,
    notes:
      "Built specifically from official Pro 2 V5.3 TB (S705) 705.59: keeps all Pro 2 ANC/acoustic drivers untouched while upgrading 14 chimes to 48 kHz AirPods Pro tones, adding directional up/down volume clicks, fixing the \"cc ultimate\" default name, and making the iOS popup default ON.",
    sha256: "0b0af489c5905c3f1fd1d3514c2b39b96dc791ba02d734d95c7a3a7e3e2c43cb",
    bundledUrl: "./firmware/V310.1.705.59_ultra_fota.bin",
    chimePreviews: [
      { label: "Connect", url: "./chimes/ultra/YFY_NT_Connect_or_InEar.mp3" },
      { label: "Disconnect", url: "./chimes/ultra/YFY_NT_Disconnected.mp3" },
      { label: "ANC On", url: "./chimes/ultra/YFY_NT_Noise_Anc_On.mp3" },
      { label: "ANC Off", url: "./chimes/ultra/YFY_NT_Noise_Anc_Off.mp3" },
      { label: "Transparency", url: "./chimes/ultra/YFY_NT_Noise_Trans.mp3" },
      { label: "Adaptive", url: "./chimes/ultra/YFY_NT_Noise_Adaptive.mp3" },
      { label: "Low Battery", url: "./chimes/ultra/YFY_NT_Low_Bat.mp3" },
      { label: "Find My", url: "./chimes/ultra/Doorbell.mp3" },
      { label: "Volume click", url: "./chimes/ultra/YFY_NT_Slide_normal.mp3" },
      { label: "Volume max", url: "./chimes/ultra/YFY_NT_Slide_max.mp3" },
      { label: "Volume min", url: "./chimes/ultra/YFY_NT_Slide_min.mp3" },
    ],
    features: [
      "Pro 2 V5.3 TB (S705) native",
      "AirPods Pro 48 kHz chimes",
      "Directional up/down volume clicks",
      "Default name fixed (AirPods Pro)",
      "Popup defaults ON",
    ],
    releaseNotes: [
      {
        title: "Sound",
        items: [
          "14 chimes upgraded to 48 kHz AirPods Pro tones (connect, disconnect, ANC on/off, Adaptive, Transparency, low battery, mic mute, error, Find My), level-matched and silence-trimmed.",
          "Directional stem volume clicks: +1 semitone when swiping up, -1 semitone when swiping down, with distinct max and min clicks.",
          "Stock Pro 2 V5.3 TB DSP and ANC calibration remain 100% bit-identical to official 705.59.",
        ],
      },
      {
        title: "iPhone & Identity",
        items: [
          "Default Bluetooth name fixed from \"cc ultimate\" to \"AirPods Pro\" across all 4 firmware locations.",
          "iOS popup defaults ON on fresh/reset buds while preserving the FlyCC/Studio toggle.",
        ],
      },
      {
        title: "Install",
        items: [
          "Targets S705 (AirPods Pro 2 V5.3 TB) only — Studio blocks flashing onto Pro 3 V7 TB (S865) and vice versa.",
          "Both buds are SHA-256 verified and reboot automatically into V310.1.705.59.ULTRA.",
        ],
      },
    ],
  },
  {
    id: "s705-705.59-official",
    modelId: "pro2-v53-tb",
    version: "V310.1.705.59.CC (Official Stock)",
    chip: "AB1571AM_Earbuds",
    channel: "official",
    notes:
      "Untouched official FlyCC/CloudCC release for AirPods Pro 2 V5.3 TB (S705). Keep as a one-click stock revert.",
    sha256: "65fed16752268def939662fa419bb23eb45925d910f79778bae5c8b106a7613e",
    bundledUrl: "./firmware/V310.1.705.59_fota.bin",
    officialUrl:
      "http://twsfota.198509.xyz/tws_fota_bin/AB157x/S705/AB1571AM/V310.1.705.59_fota/V310.1.705.59_fota.bin",
    features: [
      "Untouched FlyCC S705 build",
      "One-click stock revert",
      "SHA-256 verified",
    ],
  },
  {
    id: "s865-865.10-ultra",
    modelId: "pro3-v7-tb",
    version: "V310.1.865.10.ULTRA (Popup + AirPods Pro Chimes + Volume Click)",
    chip: "AB1571AM_Earbuds",
    channel: "community-mod",
    recommended: true,
    notes:
      "The firmware these buds deserve: official 865.10 with the popup restore patch, a genuine-sounding AirPods Pro chime set at 48 kHz replacing the crunchy 32 kbps stock tones, and a deep AirPods-style volume click.",
    sha256: "e0d462bad165bbe4322a975311887e2a336498eda4b916526abaedb722fbdd1c",
    bundledUrl: "./firmware/V310.1.865.10_ultra_fota.bin",
    chimePreviews: [
      { label: "Connect", url: "./chimes/ultra/YFY_NT_Connect_or_InEar.mp3" },
      { label: "Disconnect", url: "./chimes/ultra/YFY_NT_Disconnected.mp3" },
      { label: "ANC On", url: "./chimes/ultra/YFY_NT_Noise_Anc_On.mp3" },
      { label: "ANC Off", url: "./chimes/ultra/YFY_NT_Noise_Anc_Off.mp3" },
      { label: "Transparency", url: "./chimes/ultra/YFY_NT_Noise_Trans.mp3" },
      { label: "Adaptive", url: "./chimes/ultra/YFY_NT_Noise_Adaptive.mp3" },
      { label: "Low Battery", url: "./chimes/ultra/YFY_NT_Low_Bat.mp3" },
      { label: "Find My", url: "./chimes/ultra/Doorbell.mp3" },
      { label: "Volume click", url: "./chimes/ultra/YFY_NT_Slide_normal.mp3" },
      { label: "Volume max", url: "./chimes/ultra/YFY_NT_Slide_max.mp3" },
      { label: "Volume min", url: "./chimes/ultra/YFY_NT_Slide_min.mp3" },
    ],
    features: [
      "AirPods Pro chime set",
      "Deep volume click",
      "Popup toggle restored",
      "No idle hiss",
      "Both buds in one pass",
    ],
    releaseNotes: [
      {
        title: "Sound",
        items: [
          "New chime set that sounds like real AirPods Pro: connect, disconnect, ANC on/off, Adaptive, Transparency, low battery, mic mute, error and Find My.",
          "Every chime re-encoded at 48 kHz / 64–96 kbps (stock is 32 kbps) and level-matched to the stock loudness, so nothing is suddenly louder.",
          "Leading and trailing silence trimmed, so chimes fire the moment you insert a bud or switch modes.",
          "No more digital buzz or hiss in silence: the background noise heard on 865.8 when nothing is playing is gone.",
          "New deep volume click on stem swipes, closer to real AirPods Pro: a neutral click while adjusting, a slightly higher click at max volume and a lower one at min.",
        ],
      },
      {
        title: "iPhone",
        items: [
          "Popup card restored on iOS 26 (12-byte patch at 0x263B0C; NVKEY 0xFC04 check).",
        ],
      },
      {
        title: "Install",
        items: [
          "Installs on both buds in one go (~9 min): Studio writes the first bud, then writes the second bud through the first, the same relay update FlyCC uses.",
          "Fixes updates that finished but never installed: the second bud used to stay empty, fail its check and silently refuse the install.",
          "Both buds are read back and SHA-256 verified before install; lost writes are repaired automatically, and Studio won't install unless both buds pass.",
          "Buds reboot into the new firmware on their own within seconds. No case reset needed.",
          "Name and serial are remembered before the update; if the buds come back as \"cc ultimate\", Studio offers a one-tap restore.",
        ],
      },
    ],
  },
  {
    id: "s865-865.10-patched",
    modelId: "pro3-v7-tb",
    version: "V310.1.865.10.PATCH (Stock Chimes + Popup)",
    chip: "AB1571AM_Earbuds",
    channel: "community-mod",
    notes:
      "Minimal 12-byte patch on top of official 865.10: restores the NVKEY 0xFC04 == 0x7A popup check at 0x263B0C while keeping stock chimes untouched.",
    sha256: "340d45e1445f44c7f8537672da9949fe87525f98564338346bb95bf0b878247f",
    bundledUrl: "./firmware/V310.1.865.10_popup_patched_fota.bin",
    features: [
      "Minimal 12-byte patch",
      "Popup toggle restored",
      "Stock ROFS chimes",
    ],
  },
  {
    id: "s865-865.10-arcade",
    modelId: "pro3-v7-tb",
    version: "V310.1.865.10.ARCADE (Popup + 8-Bit Meme Chimes)",
    chip: "AB1571AM_Earbuds",
    channel: "community-mod",
    notes:
      "Fun 8-bit retro arcade sound pack (coin connect, power-up ANC, retro disconnect) with popup restored.",
    sha256: "f9fed47ecb69d2b93a9e52e6a720b143e81b9d8251a19b9e782211c18e5d98cd",
    bundledUrl: "./firmware/V310.1.865.10_arcade_fota.bin",
    chimePreviews: [
      {
        label: "Coin Connect",
        url: "./chimes/arcade/YFY_NT_Connect_or_InEar.mp3",
      },
      { label: "Power-Up ANC", url: "./chimes/arcade/YFY_NT_Noise_Anc_On.mp3" },
      { label: "Transparency", url: "./chimes/arcade/YFY_NT_Noise_Trans.mp3" },
      { label: "Low Battery", url: "./chimes/arcade/YFY_NT_Low_Bat.mp3" },
    ],
    features: [
      "Popup toggle restored",
      "Retro 8-bit sound pack",
      "Audition before flashing",
    ],
  },
  {
    id: "s865-865.10-official",
    modelId: "pro3-v7-tb",
    version: "V310.1.865.10.CC (Official Stock)",
    chip: "AB1571AM_Earbuds",
    channel: "official",
    notes:
      "Untouched official FlyCC/CloudCC release for Pro 3 V7 TB (S865). Note: stock 865.10 ignores popup writes until patched.",
    sha256: "501929cdaa99ecb82fff7d6f1c1aef5aee372d15c0bd63cc085697d2c9ecd89b",
    bundledUrl: "./firmware/V310.1.865.10_fota.bin",
    officialUrl:
      "http://twsfota.198509.xyz/tws_fota_bin/AB157x/S865/AB1571AM/V310.1.865.10_fota/V310.1.865.10_fota.bin",
    features: [
      "Untouched FlyCC build",
      "One-click in-app load",
      "SHA-256 verified",
    ],
  },
];
