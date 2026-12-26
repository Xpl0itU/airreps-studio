import { useEffect, useRef, useState } from "react";

/**
 * Runs jobs one after the other. For settings that travel together in one command: each write
 * then starts from what the one before it left behind.
 */
export function oneAtATime() {
  let last: Promise<unknown> = Promise.resolve();
  return <T,>(job: () => Promise<T>): Promise<T> => {
    const mine = last.then(job);
    last = mine.catch(() => {});
    return mine;
  };
}

/**
 * Runs one write at a time. Values that come in meanwhile replace each other, so five presses
 * on an arrow key end in the last value and not in five queued writes. Calls `onSettled` with
 * the last value once nothing is left to write.
 */
export function latestWrite<T>(write: (value: T) => Promise<unknown>, onSettled: (last: T) => void) {
  let waiting: { value: T } | null = null;
  let running = false;
  return async (value: T): Promise<void> => {
    waiting = { value };
    if (running) return;
    running = true;
    let last = value;
    try {
      while (waiting) {
        last = (waiting as { value: T }).value;
        waiting = null;
        await write(last);
      }
    } finally {
      running = false;
      onSettled(last);
    }
  };
}

/**
 * A value held by the earbuds, on a slider. While it is dragged or written the slider shows the
 * new value; after that it shows what the earbuds hold. A write they refused therefore springs
 * back by itself. `write` updates the stored value and must not reject.
 */
export function useDeviceValue<T extends number | null>(stored: T, write: (value: number) => Promise<unknown>) {
  const [draft, setDraft] = useState<number | null>(null);
  const writeRef = useRef(write);
  writeRef.current = write;
  const mounted = useRef(true);
  useEffect(() => {
    mounted.current = true;
    return () => {
      mounted.current = false;
    };
  }, []);
  const [commit] = useState(() =>
    latestWrite<number>(
      (v) => writeRef.current(v),
      // Not when the next drag has already begun.
      (last) => mounted.current && setDraft((d) => (d === last ? null : d)),
    ),
  );
  return {
    value: (draft ?? stored) as T | number,
    onChange: (v: number) => setDraft(v === stored ? null : v),
    onCommit: (v: number) => {
      setDraft(v);
      void commit(v);
    },
  };
}
