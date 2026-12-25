import { useSession } from "../session";
import type { Flasher } from "./flasher";
import { useBluetrumFlasher } from "./useBluetrumFlasher";
import { useHrFlasher } from "./useHrFlasher";
import { useHuilianFlasher } from "./useHuilianFlasher";
import { useTbFlasher } from "./useTbFlasher";

/**
 * All four, always: they live as long as the Firmware section, so a file and an update
 * survive the moment the earbuds restart and nothing is connected.
 */
export function useFlashers() {
  const chipset = useSession().session?.chipset;
  const tb = useTbFlasher();
  const hr = useHrFlasher();
  const huilian = useHuilianFlasher();
  const bluetrum = useBluetrumFlasher();
  const current: Flasher | null =
    chipset === "yfy"
      ? tb.flasher
      : chipset === "huilian"
        ? huilian.flasher
        : chipset === "hr"
          ? (hr?.flasher ?? null)
          : chipset === "bluetrum"
            ? (bluetrum?.flasher ?? null)
            : null;
  return { tb, hr, huilian, bluetrum, current };
}

export type Flashers = ReturnType<typeof useFlashers>;
