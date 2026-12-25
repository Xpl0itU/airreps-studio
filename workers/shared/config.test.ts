import { readFileSync } from "node:fs";
import { describe, expect, it } from "vitest";

interface WorkerConfig {
  observability: { redact_query_string: boolean; logs: { enabled: boolean; invocation_logs: boolean } };
  ratelimits: { namespace_id: string }[];
}

function configOf(worker: string): WorkerConfig {
  const text = readFileSync(new URL(`../${worker}/wrangler.jsonc`, import.meta.url), "utf8");
  return JSON.parse(text.replace(/^\s*\/\/.*$/gm, "")) as WorkerConfig;
}

const WORKERS = ["ota-proxy", "reports"];

describe("worker configuration", () => {
  it.each(WORKERS)("%s keeps no address and no query string of a visitor", (worker) => {
    const { observability } = configOf(worker);
    // Cloudflare's own invocation logs hold both, and they are on unless switched off.
    expect(observability.logs.invocation_logs).toBe(false);
    expect(observability.redact_query_string).toBe(true);
    expect(observability.logs.enabled).toBe(true);
  });

  it("gives every rate limit its own counter in the account", () => {
    const ids = WORKERS.flatMap((worker) => configOf(worker).ratelimits.map((r) => r.namespace_id));
    expect(new Set(ids).size).toBe(ids.length);
  });
});
