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

export interface ActivePartitionFingerprint {
  /** Internal SPI flash offset (matches FOTA TLV 0x0012 mover destination address). */
  addr: number;
  /** Exact uncompressed partition length in bytes (matches FOTA TLV 0x0012 mover length). */
  length: number;
  /** Lowercase SHA-256 hex digest of the unpacked active partition (matches FOTA TLV 0x0014). */
  sha256: string;
}

export interface ActivePartitionMap {
  /** CM4 application partition (FOTA mover[1], 0x001CA000). */
  cm4: ActivePartitionFingerprint;
  /** ROFS chimes & voice prompts partition (FOTA mover[3], 0x0046F000). */
  rofs: ActivePartitionFingerprint;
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
  /** Active on-bud flash partition SHA-256 fingerprints verified via RACE 0x0431. */
  activePartitions?: ActivePartitionMap;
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
    version: "V310.1.705.59.ULTRA.v1.4.2 (AirPods Pro Chimes + Directional Clicks + Popup Fix)",
    chip: "AB1571AM_Earbuds",
    channel: "community-mod",
    recommended: true,
    notes:
      "Built specifically from official Pro 2 V5.3 TB (S705) 705.59: keeps all Pro 2 ANC/acoustic drivers and stock HFP/SCO Live Translation compatibility untouched while upgrading 14 chimes to 15% gentler (-1.5 dB), padded, zero-cutoff 48 kHz AirPods Pro tones, adding directional up/down volume clicks, fixing the \"cc ultimate\" default name, making the iOS popup default ON, and tagging both header and NVDM 0xFC06 as V310.1.705.59.ULTRA.v1.4.2.",
    sha256: "da5f9822342dba075cca62a5e8295303351ce73637cdb296438b2f357a89d945",
    activePartitions: {
      cm4: {
        addr: 0x001ca000,
        length: 0x00195000,
        sha256:
          "c6030816800958d4981ac7a381919b93347cca30aa7f2b496a824a26cbda9ee2",
      },
      rofs: {
        addr: 0x0046f000,
        length: 0x00032000,
        sha256:
          "82edc4e29cdc5e13b5419d78c64dd20b17e2e1d3b62404ca112987db7ab5395e",
      },
    },
    bundledUrl: "./firmware/V310.1.705.59_ultra_fota.bin?v=da5f9822",
    chimePreviews: [
      { label: "Connect", url: "./chimes/ultra/YFY_NT_Connect_or_InEar.mp3?v=82edc4e2" },
      { label: "Disconnect", url: "./chimes/ultra/YFY_NT_Disconnected.mp3?v=82edc4e2" },
      { label: "ANC On", url: "./chimes/ultra/YFY_NT_Noise_Anc_On.mp3?v=82edc4e2" },
      { label: "ANC Off", url: "./chimes/ultra/YFY_NT_Noise_Anc_Off.mp3?v=82edc4e2" },
      { label: "Transparency", url: "./chimes/ultra/YFY_NT_Noise_Trans.mp3?v=82edc4e2" },
      { label: "Adaptive", url: "./chimes/ultra/YFY_NT_Noise_Adaptive.mp3?v=82edc4e2" },
      { label: "Low Battery", url: "./chimes/ultra/YFY_NT_Low_Bat.mp3?v=82edc4e2" },
      { label: "Find My", url: "./chimes/ultra/Doorbell.mp3?v=82edc4e2" },
      { label: "Volume click", url: "./chimes/ultra/YFY_NT_Slide_normal.mp3?v=82edc4e2" },
      { label: "Volume max", url: "./chimes/ultra/YFY_NT_Slide_max.mp3?v=82edc4e2" },
      { label: "Volume min", url: "./chimes/ultra/YFY_NT_Slide_min.mp3?v=82edc4e2" },
    ],
    features: [
      "Pro 2 V5.3 TB (S705) native",
      "Padded zero-cutoff 48 kHz chimes",
      "Directional up/down volume clicks",
      "Default name fixed (AirPods Pro)",
      "Popup defaults ON",
    ],
    releaseNotes: [
      {
        title: "Sound",
        items: [
          "14 chimes upgraded to 48 kHz AirPods Pro tones (connect, disconnect, ANC on/off, Adaptive, Transparency, low battery, mic mute, error, Find My), tuned 15% gentler (-1.5 dB) on non-slider chimes with Airoha-safe leading DAC pre-roll, trailing DSP EOF padding, and smooth fade-outs so chimes never cut off early.",
          "Directional stem volume clicks: +1 semitone when swiping up, -1 semitone when swiping down, with distinct max and min clicks.",
          "Stock Pro 2 V5.3 TB DSP and ANC calibration remain 100% bit-identical to official 705.59.",
        ],
      },
      {
        title: "iPhone & Identity",
        items: [
          "Stock AACP capability packet kept intact (0x24 & 0x25 enabled, standard HFP/SCO mic transport preserved for Live Translation).",
          "Default Bluetooth name fixed from \"cc ultimate\" to \"AirPods Pro\" across all 4 firmware locations, with explicit V310.1.705.59.ULTRA.v1.4.2 revision tag in both FOTA header and NVDM 0xFC06.",
          "Popup card unlocked unconditionally (0xFC04 gate bypassed so NVDM resets never lock popup off) and defaults ON while preserving the FlyCC/Studio toggle.",
        ],
      },
      {
        title: "Install",
        items: [
          "Targets S705 (AirPods Pro 2 V5.3 TB) only — Studio blocks flashing onto Pro 3 V7 TB (S865) and vice versa.",
          "Both buds are SHA-256 verified and reboot automatically into V310.1.705.59.ULTRA.v1.4.2.",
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
    activePartitions: {
      cm4: {
        addr: 0x001ca000,
        length: 0x00195000,
        sha256:
          "540a8375b143df90c20f73570c557b97065af79c15a837b00eda770687cd1afe",
      },
      rofs: {
        addr: 0x0046f000,
        length: 0x00032000,
        sha256:
          "2f7b8123263d8531f03c0a3aacbcbbdd48a3230a76eca56a428954ee5777dde1",
      },
    },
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
    version: "V310.1.865.10.ULTRA.v1.4.2 (Popup + Directional Clicks + AirPods Pro Chimes)",
    chip: "AB1571AM_Earbuds",
    channel: "community-mod",
    recommended: true,
    notes:
      "The firmware these buds deserve: official 865.10 with popup restored (default ON), 15% gentler (-1.5 dB) padded zero-cutoff 48 kHz AirPods Pro chimes, directional up/down volume clicks, stock HFP/SCO Live Translation compatibility preserved, the \"cc ultimate\" default name fixed to \"AirPods Pro\", and explicit V310.1.865.10.ULTRA.v1.4.2 revision tagging.",
    sha256: "134c26540043400018bbc98a40fa3bb6428b9b5110b5882f05fbaaed35867ffd",
    activePartitions: {
      cm4: {
        addr: 0x001ca000,
        length: 0x0019d000,
        sha256:
          "a6e196e5dd5581a5ffa2af4c81eb92460ac3eb561bee3eb2a0d96b572fc56855",
      },
      rofs: {
        addr: 0x0046f000,
        length: 0x00032000,
        sha256:
          "82edc4e29cdc5e13b5419d78c64dd20b17e2e1d3b62404ca112987db7ab5395e",
      },
    },
    bundledUrl: "./firmware/V310.1.865.10_ultra_fota.bin?v=134c2654",
    chimePreviews: [
      { label: "Connect", url: "./chimes/ultra/YFY_NT_Connect_or_InEar.mp3?v=82edc4e2" },
      { label: "Disconnect", url: "./chimes/ultra/YFY_NT_Disconnected.mp3?v=82edc4e2" },
      { label: "ANC On", url: "./chimes/ultra/YFY_NT_Noise_Anc_On.mp3?v=82edc4e2" },
      { label: "ANC Off", url: "./chimes/ultra/YFY_NT_Noise_Anc_Off.mp3?v=82edc4e2" },
      { label: "Transparency", url: "./chimes/ultra/YFY_NT_Noise_Trans.mp3?v=82edc4e2" },
      { label: "Adaptive", url: "./chimes/ultra/YFY_NT_Noise_Adaptive.mp3?v=82edc4e2" },
      { label: "Low Battery", url: "./chimes/ultra/YFY_NT_Low_Bat.mp3?v=82edc4e2" },
      { label: "Find My", url: "./chimes/ultra/Doorbell.mp3?v=82edc4e2" },
      { label: "Volume click", url: "./chimes/ultra/YFY_NT_Slide_normal.mp3?v=82edc4e2" },
      { label: "Volume max", url: "./chimes/ultra/YFY_NT_Slide_max.mp3?v=82edc4e2" },
      { label: "Volume min", url: "./chimes/ultra/YFY_NT_Slide_min.mp3?v=82edc4e2" },
    ],
    features: [
      "Padded zero-cutoff 48 kHz chimes",
      "Directional up/down volume clicks",
      "Popup restored & defaults ON",
      "Default name fixed (AirPods Pro)",
      "No idle hiss",
    ],
    releaseNotes: [
      {
        title: "Sound",
        items: [
          "New chime set that sounds like real AirPods Pro: connect, disconnect, ANC on/off, Adaptive, Transparency, low battery, mic mute, error and Find My.",
          "Every chime re-encoded at 48 kHz / 64–80 kbps (stock is 32 kbps) and tuned 15% gentler (-1.5 dB) on non-slider chimes, with Airoha-safe leading DAC pre-roll, trailing DSP EOF padding, and smooth fade-outs so chimes never cut off early.",
          "No more digital buzz or hiss in silence (fixed from 865.8).",
          "Directional stem volume clicks: +1 semitone going up, -1 semitone going down, with distinct max and min clicks.",
        ],
      },
      {
        title: "iPhone & Identity",
        items: [
          "Stock AACP capability packet kept intact (0x24 & 0x25 enabled, standard HFP/SCO mic transport preserved for Live Translation).",
          "Popup card unlocked unconditionally on all stock FlyCC V7 TB units (0xFC04 gate bypassed + 0xFB03 default ON) while preserving the FlyCC/Studio toggle.",
          "Fixed default Bluetooth name from \"cc ultimate\" to \"AirPods Pro\" across all 4 firmware locations, with explicit V310.1.865.10.ULTRA.v1.4.2 revision tag in both FOTA header and NVDM 0xFC06.",
        ],
      },
      {
        title: "Install",
        items: [
          "Installs on both buds in one go (~9 min) with dual-bud SHA-256 verification and automatic commit & reboot.",
          "Targets S865 (AirPods Pro 3 V7 TB) only — cross-model flashing onto S705 is blocked.",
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
      "Minimal patch on top of official 865.10: unlocks the iOS popup unconditionally (0xFC04 gate bypassed + default ON), fixes the \"cc ultimate\" default name to \"AirPods Pro\", tags NVDM 0xFC06 as V310.1.865.10.PATCH, and keeps stock chimes untouched.",
    sha256: "38793ed3141774f75d27fd039815ceca15a1539c0a24161f38970a4d51b44f99",
    activePartitions: {
      cm4: {
        addr: 0x001ca000,
        length: 0x0019d000,
        sha256:
          "bb65f5cd0e0ed47b92d31c84538b4197b8f36dcd93b8029d7fc3ba495b78a381",
      },
      rofs: {
        addr: 0x0046f000,
        length: 0x00032000,
        sha256:
          "2f7b8123263d8531f03c0a3aacbcbbdd48a3230a76eca56a428954ee5777dde1",
      },
    },
    bundledUrl: "./firmware/V310.1.865.10_popup_patched_fota.bin?v=38793ed3",
    features: [
      "Unconditional popup unlock",
      "Default name fixed (AirPods Pro)",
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
      "Fun 8-bit retro arcade sound pack (coin connect, power-up ANC, retro disconnect) with unconditional popup unlock, default name fixed to \"AirPods Pro\", and NVDM 0xFC06 tagged as V310.1.865.10.ARCADE.",
    sha256: "1f5ba9c5954fcf07886fbdeceb82b477767630ce07a52792c7494c4ae1d13ae6",
    activePartitions: {
      cm4: {
        addr: 0x001ca000,
        length: 0x0019d000,
        sha256:
          "bb65f5cd0e0ed47b92d31c84538b4197b8f36dcd93b8029d7fc3ba495b78a381",
      },
      rofs: {
        addr: 0x0046f000,
        length: 0x00032000,
        sha256:
          "cadda4dc169afe2763d0a1e63907899850f210a814a4669adca391dd2e0065ec",
      },
    },
    bundledUrl: "./firmware/V310.1.865.10_arcade_fota.bin?v=1f5ba9c5",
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
      "Unconditional popup unlock",
      "Default name fixed (AirPods Pro)",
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
    activePartitions: {
      cm4: {
        addr: 0x001ca000,
        length: 0x0019d000,
        sha256:
          "cc95be57057c00970c665756c29eb94c9d071a2f4734bdf1f289ededecb10f20",
      },
      rofs: {
        addr: 0x0046f000,
        length: 0x00032000,
        sha256:
          "2f7b8123263d8531f03c0a3aacbcbbdd48a3230a76eca56a428954ee5777dde1",
      },
    },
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
