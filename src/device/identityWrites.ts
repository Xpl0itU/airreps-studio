import { useEffect, useRef, useState } from "react";
import { useI18n } from "../i18n";
import { StudioError } from "../lib/say";
import { YFY_NVKEY } from "../lib/yfy";
import { asHl, asHr, asYfy, useSession, type Session } from "../session";

function decode(bytes: Uint8Array | null | undefined): string {
  if (!bytes) return "";
  let end = bytes.length;
  while (end > 0 && bytes[end - 1] === 0) end--;
  return new TextDecoder().decode(bytes.slice(0, end)).trim();
}

/** The name the earbuds told when they connected; null when they told none. */
function reportedName(session: Session): string | null {
  return session.chipset === "bluetrum" ? null : session.info.bluetoothName || null;
}

/**
 * The name stored on the earbuds. TigerBuilder earbuds keep several copies, and the one a
 * rename changes first is read here, once per connection. What Studio learns later, from a
 * rename or a restored backup, is newer than that.
 */
export function useStoredName(session: Session): [string | null, (name: string) => void] {
  const told = reportedName(session);
  const [name, setName] = useState(told);
  // Also when only the differing copies were made the same: then all of them hold this name.
  const news = `${session.id} ${session.chipset === "yfy" && session.info.nameMismatch} ${told}`;
  const [seen, setSeen] = useState(news);
  if (news !== seen) {
    setSeen(news);
    setName(told);
  }
  const latest = useRef(news);
  latest.current = news;

  useEffect(() => {
    if (session.chipset !== "yfy") return;
    const asked = latest.current;
    session.yfy
      .readCustomNvkey(YFY_NVKEY.BT_DEVICE_NAME)
      .then((bytes) => {
        const stored = decode(bytes);
        if (stored && latest.current === asked) setName(stored);
      })
      .catch(() => {}); // The name from the connection stays.
    // eslint-disable-next-line react-hooks/exhaustive-deps
  }, [session.id]);
  return [name, setName];
}

/** Renames the earbuds. Resolves to true only when they hold the new name. */
export function useNameWriter(onStored: (name: string) => void) {
  const { act, patchInfo, patchHlInfo, patchHrInfo, toast } = useSession();
  const { t } = useI18n();
  const errorTitle = t("identity.renameFailed");

  return async (session: Session, name: string): Promise<boolean> => {
    if (session.chipset === "yfy") {
      const ok = await act(
        "name",
        async (s) => {
          // The backend throws when read-back fails; a plain `false` means the write itself was refused.
          const res: unknown = await asYfy(s).yfy.setBluetoothName(name);
          if (res === false) throw new StudioError("identity.renameRefused");
          return true;
        },
        { errorTitle },
      );
      if (!ok) return false;
      onStored(name);
      patchInfo({ bluetoothName: name, nameMismatch: false });
      return true;
    }
    if (session.chipset === "huilian") {
      const ok = await act("name", (s) => asHl(s).hl.setBluetoothName(name).then(() => true), { errorTitle });
      if (!ok) return false;
      onStored(name);
      patchHlInfo({ bluetoothName: name });
      return true;
    }
    const confirmed = await act("name", (s) => asHr(s).hr.setBluetoothName(name), { errorTitle });
    if (confirmed === undefined) return false;
    if (confirmed === null) {
      toast({
        tone: "warning",
        title: t("identity.nameUnansweredTitle"),
        body: t("identity.nameUnansweredBody", { name }),
      });
      return false;
    }
    onStored(confirmed);
    patchHrInfo({ bluetoothName: confirmed });
    if (confirmed === name) return true;
    toast({
      tone: "warning",
      title: t("identity.hrReadbackDiffTitle"),
      body: t("identity.hrReadbackDiffBody", { name: confirmed }),
    });
    return false;
  };
}

export interface SavedSerial {
  serial: string;
  /** The partner earbud took the write too. */
  synced: boolean;
}

/** Writes the main serial number of TigerBuilder earbuds and reads it back. */
export function useSerialWriter() {
  const { act, patchInfo } = useSession();
  return async (serial: string, errorTitle: string): Promise<SavedSerial | null> => {
    const res = await act("serial", (s) => asYfy(s).yfy.setSerial(serial), { errorTitle });
    if (!res) return null;
    patchInfo({ serial: res.serial });
    return { serial: res.serial, synced: res.syncedBothBuds };
  };
}
