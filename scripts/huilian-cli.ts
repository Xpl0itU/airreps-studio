/**
 * Terminal driver for Huilian (StarFun / SmartLink) earbuds — same protocol code as Studio.
 *   npx vite-node scripts/huilian-cli.ts -- probe <bt-addr> [channel]
 *   npx vite-node scripts/huilian-cli.ts -- raw <bt-addr> <hex>[,<hex>…] [channel]
 * Talks SPP through scripts/rfcomm_bridge.py (macOS IOBluetooth). Read-only unless you
 * send raw write commands yourself.
 */
import { spawn } from "node:child_process";
import { fileURLToPath } from "node:url";
import path from "node:path";
import { toHex, type ByteTransport } from "../src/lib/race";
import { HuilianClient } from "../src/lib/huilian";

const here = path.dirname(fileURLToPath(import.meta.url));
const args = process.argv.slice(2).filter((a) => a !== "--");
const [mode, addr, a3, a4] = args;
const channel = mode === "raw" ? (a4 ?? "1") : (a3 ?? "1");

function openBridge(address: string, ch: string): Promise<ByteTransport> {
  const py = path.resolve(here, "../../.venv/bin/python");
  const child = spawn(py, [path.join(here, "rfcomm_bridge.py"), address, ch], {
    stdio: ["pipe", "pipe", "pipe"],
  });
  const dataCbs = new Set<(c: Uint8Array) => void>();
  const discCbs = new Set<() => void>();
  let connected = false;
  return new Promise((resolve, reject) => {
    const transport: ByteTransport = {
      kind: "webserial",
      name: "rfcomm-bridge",
      get connected() {
        return connected;
      },
      onData(cb) {
        dataCbs.add(cb);
        return () => dataCbs.delete(cb);
      },
      onDisconnect(cb) {
        discCbs.add(cb);
        return () => discCbs.delete(cb);
      },
      async write(data) {
        child.stdin.write(Buffer.from(data));
      },
      async close() {
        child.stdin.end();
        await new Promise((r) => setTimeout(r, 300));
        child.kill();
      },
    };
    child.stderr.on("data", (d: Buffer) => {
      const s = d.toString();
      process.stderr.write(s);
      if (!connected && s.includes("open mtu=")) {
        connected = true;
        resolve(transport);
      }
    });
    child.stdout.on("data", (d: Buffer) => {
      for (const cb of dataCbs) cb(new Uint8Array(d));
    });
    child.on("exit", (code) => {
      connected = false;
      for (const cb of discCbs) cb();
      reject(new Error(`bridge exited (${code})`));
    });
  });
}

/** Never print the owner's personal device name; keep only its shape. */
const redactName = (s: unknown) =>
  typeof s === "string" && s.length > 0 ? `<name: ${s.length} chars>` : s;

async function main() {
  const t = await openBridge(addr, channel);
  const client = new HuilianClient(t);
  try {
    if (mode === "probe") {
      const { info, settings } = await client.handshakeAndRead();
      console.log(
        "info:",
        JSON.stringify({ ...info, bluetoothName: redactName(info.bluetoothName) }, null, 1),
      );
      console.log("settings:", JSON.stringify(settings, null, 1));
    } else if (mode === "raw") {
      await client.handshakeAndRead();
      for (const hex of (a3 ?? "").split(",").filter(Boolean)) {
        const r = await client.sendHex(hex, 2500).catch((e) => String(e));
        console.log(hex, "→", typeof r === "string" ? r : toHex(r));
      }
    }
  } finally {
    await client.close().catch(() => {});
    await t.close().catch(() => {});
  }
}

main().then(
  () => process.exit(0),
  (e) => {
    console.error("FAILED:", e instanceof Error ? e.message : e);
    process.exit(1);
  },
);
