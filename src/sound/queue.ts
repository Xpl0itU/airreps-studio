/**
 * For requests that follow a finger: one runs at a time, and of everything asked meanwhile
 * only the last one is sent. So letting go of a button always ends in the state it asked for.
 */
export function latestOnly() {
  let next: (() => Promise<unknown>) | null = null;
  let running: Promise<void> | null = null;
  const drain = async () => {
    while (next) {
      const job = next;
      next = null;
      // Every job reports its own failure; here it only must not stop the ones after it.
      await job().catch(() => {});
    }
    running = null;
  };
  return {
    run(job: () => Promise<unknown>): Promise<void> {
      next = job;
      return (running ??= drain());
    },
    settled: (): Promise<void> => running ?? Promise.resolve(),
  };
}
