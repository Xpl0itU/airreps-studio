import { useEffect, useRef, useState } from "react";
import { useI18n } from "../i18n";
import { textOf } from "../lib/say";
import type { MakerServer, MakerUpdate } from "./flasher";

type OnProgress = (loaded: number, total: number) => void;

/** Asks the maker's server and fetches what it offers. Each family brings its own server. */
export function useMakerServer<R>({
  name,
  sessionId,
  address = null,
  ask,
  read,
  fetchFiles,
}: {
  name: string;
  sessionId: number | null;
  address?: string | null;
  /** Null when the earbuds did not report what the server is asked with. */
  ask: (() => Promise<R>) | null;
  read: (answer: R) => MakerUpdate;
  /** Downloads and loads the files; false when another file was chosen meanwhile. */
  fetchFiles: (answer: R, onProgress: OnProgress) => Promise<boolean>;
}): MakerServer & { raw: R | null } {
  const { t } = useI18n();
  const [raw, setRaw] = useState<R | null>(null);
  const [asking, setAsking] = useState(false);
  const [problem, setProblem] = useState<string | null>(null);
  const [downloading, setDownloading] = useState<MakerServer["downloading"]>(null);
  // An answer belongs to the earbuds it was asked for.
  const sessionRef = useRef(sessionId);
  sessionRef.current = sessionId;
  useEffect(() => {
    setRaw(null);
    setAsking(false);
    setProblem(null);
    setDownloading(null);
  }, [sessionId]);

  const run = async (busy: (on: boolean) => void, work: () => Promise<boolean>): Promise<boolean> => {
    const startedFor = sessionId;
    const stillHere = () => sessionRef.current === startedFor;
    busy(true);
    setProblem(null);
    try {
      return (await work()) && stillHere();
    } catch (e) {
      if (stillHere()) setProblem(textOf(t, e));
      return false;
    } finally {
      if (stillHere()) busy(false);
    }
  };

  const answer = raw === null ? null : read(raw);

  return {
    name,
    canAsk: ask !== null,
    address,
    raw,
    asking,
    answer,
    problem,
    downloading,
    ask: async () => {
      if (!ask || asking || downloading) return;
      const startedFor = sessionId;
      await run(setAsking, async () => {
        const answer = await ask();
        if (sessionRef.current === startedFor) setRaw(answer);
        return true;
      });
    },
    download: async () => {
      if (raw === null || answer?.blocked || downloading) return false;
      return run(
        (on) => setDownloading(on ? { percent: null } : null),
        () =>
          fetchFiles(raw, (loaded, total) =>
            setDownloading({ percent: total > 0 ? Math.round((loaded / total) * 100) : null }),
          ),
      );
    },
  };
}
