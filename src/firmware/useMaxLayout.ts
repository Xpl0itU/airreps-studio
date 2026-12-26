import { useEffect, useState } from "react";
import { useI18n } from "../i18n";
import { identityCheckRunning } from "../identityCheckStore";
import {
  evaluateMaxLayout,
  readMaxLayout,
  resolveActiveMaxTarget,
  summarizeMaxLayout,
  type MaxLayoutVerdict,
} from "../lib/maxLayout";
import { textOf } from "../lib/say";
import { rememberMaxLayout } from "../maxLayoutStore";
import { useSession, type Session } from "../session";

type YfySession = Extract<Session, { chipset: "yfy" }>;

/** The read-only layout check of a Max headset, and the opt-in that rests on it. */
export function useMaxLayout(yfy: YfySession | null, project: string | null, isMaxHeadset: boolean) {
  const { toast, fotaLock } = useSession();
  const { t } = useI18n();
  const [urlSearch] = useState(() => (typeof window === "undefined" ? "" : window.location.search));
  const [checking, setChecking] = useState(false);
  const [result, setResult] = useState<MaxLayoutVerdict | null>(null);
  const [error, setError] = useState<string | null>(null);
  const [optIn, setOptIn] = useState(false);

  // Layout-guarded H23 152.6.23.50 path: verified one-byte iOS 27 fix is offered directly
  // on eligible H23 AB1561M units, while `?tester=h23-50` keeps the official-file tester route.
  const target = resolveActiveMaxTarget(
    urlSearch,
    yfy
      ? {
          isMaxHeadset,
          project,
          module: yfy.info.fotaModule,
          firmwareVersion: yfy.info.firmwareVersion,
        }
      : null,
  );

  const sessionId = yfy?.id ?? null;
  const targetId = target?.id ?? null;
  useEffect(() => {
    // A result is for one headset, one connection and one package.
    setResult(null);
    setError(null);
    setChecking(false);
    setOptIn(false);
  }, [sessionId, targetId]);

  const check = async () => {
    if (!yfy || !target || fotaLock || checking) return;
    if (identityCheckRunning()) {
      toast({ tone: "info", title: t("firmware.maxOverrideCheckRunning") });
      return;
    }
    setChecking(true);
    setError(null);
    setOptIn(false);
    try {
      const reading = await readMaxLayout(yfy.race);
      const verdict = evaluateMaxLayout(reading, yfy.info.firmwareVersion, target);
      rememberMaxLayout(yfy.id, summarizeMaxLayout(reading, verdict, target));
      setResult(verdict);
    } catch (e) {
      setResult(null);
      setError(textOf(t, e));
    } finally {
      setChecking(false);
    }
  };

  return { target, checking, result, error, optIn, setOptIn, check };
}
