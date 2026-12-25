import { useCallback, useEffect, useRef, useState } from "react";
import { rememberHrRaceProbe } from "../hrRaceProbeStore";
import { useI18n } from "../i18n";
import { LocalBridgeTransport, probeLocalBridge } from "../lib/bridge";
import { DemoHrRaceTransport, probeHrRaceChannel, type HrFotaProbe } from "../lib/hrFota";
import { RaceClient, type ByteTransport } from "../lib/race";
import { StudioError, textOf } from "../lib/say";
import { WebBluetoothRaceTransport, WebSerialTransport } from "../lib/transport";
import { useSession, type Session } from "../session";

export type HrSession = Extract<Session, { chipset: "hr" }>;
export type HrChannelKind = "spp" | "ble" | "bridge" | "demo";

async function bridgeTransport(): Promise<ByteTransport> {
  const { devices } = await probeLocalBridge();
  const found = devices.find(
    (d) => d.protocol === "airoha" || (d.mode === "ble" && /airoha/i.test(d.protocol)),
  );
  if (!found) throw new StudioError("fw.hr.bridgeNoChannel");
  return LocalBridgeTransport.connect({ deviceId: found.id });
}

/** HR earbuds take their settings over one connection and firmware over a second one. */
export function useHrChannel(hr: HrSession | null) {
  const { fotaLock } = useSession();
  const { t } = useI18n();
  const [client, setClient] = useState<RaceClient | null>(null);
  const [probe, setProbe] = useState<HrFotaProbe | null>(null);
  const [opening, setOpening] = useState<HrChannelKind | null>(null);
  const [probing, setProbing] = useState(false);
  const [problem, setProblem] = useState<string | null>(null);
  const openingRef = useRef<AbortController | null>(null);
  const clientRef = useRef<RaceClient | null>(null);
  const openedFor = useRef<number | null>(null);

  const close = useCallback(async () => {
    openingRef.current?.abort();
    openingRef.current = null;
    const current = clientRef.current;
    clientRef.current = null;
    setClient(null);
    setProbe(null);
    setOpening(null);
    // Closing twice is harmless, and nobody waits for the answer.
    await current?.close().catch(() => {});
  }, []);

  useEffect(() => () => void close(), [close]);

  // The channel belongs to one connection. While an update runs over it, it stays open even
  // when the other connection drops: closing it would break off the update.
  const sessionId = hr?.id ?? null;
  useEffect(() => {
    if (!fotaLock && openedFor.current !== sessionId) {
      setProblem(null);
      void close();
    }
  }, [fotaLock, sessionId, close]);

  const open = async (kind: HrChannelKind) => {
    if (!hr || fotaLock || opening) return;
    const closing = close();
    const attempt = new AbortController();
    openingRef.current = attempt;
    openedFor.current = hr.id;
    setOpening(kind);
    setProblem(null);
    const outdated = () => openingRef.current !== attempt;
    try {
      await closing;
      if (outdated()) return;
      const transport: ByteTransport =
        kind === "demo" || hr.kind === "demo"
          ? new DemoHrRaceTransport({ chipName: hr.info.chipModel || "AB1562AE", agentSide: "right" })
          : kind === "spp"
            ? await WebSerialTransport.connect({ secondary: true })
            : kind === "ble"
              ? await WebBluetoothRaceTransport.connect({ secondary: true, signal: attempt.signal })
              : await bridgeTransport();
      const next = new RaceClient(transport);
      if (outdated()) {
        await next.close();
        return;
      }
      // Leaving the page must be able to close the channel while the probe is pending.
      clientRef.current = next;
      next.transport.onDisconnect(() => {
        if (clientRef.current !== next) return;
        clientRef.current = null;
        setClient(null);
        setProbe(null);
      });
      const found = await probeHrRaceChannel(next, hr.info.chipModel);
      if (clientRef.current !== next) return;
      setClient(next);
      setProbe(found);
      rememberHrRaceProbe(hr.id, found);
    } catch (e) {
      if (outdated()) return;
      setProblem(textOf(t, e));
      await close();
    } finally {
      if (openingRef.current === attempt) {
        openingRef.current = null;
        setOpening(null);
      }
    }
  };

  const probeAgain = async () => {
    if (!hr || !client || fotaLock || probing) return;
    setProbing(true);
    setProblem(null);
    try {
      const found = await probeHrRaceChannel(client, hr.info.chipModel);
      if (clientRef.current !== client) return;
      setProbe(found);
      rememberHrRaceProbe(hr.id, found);
    } catch (e) {
      if (clientRef.current === client) setProblem(textOf(t, e));
    } finally {
      setProbing(false);
    }
  };

  return { client, probe, opening, probing, problem, open, close, probeAgain };
}
