// Starts a built Bridge and asks it what Studio asks. Needs no Bluetooth: `node smoke.mjs <binary>`
import { spawn } from "node:child_process";

const port = 47399;
const bridge = spawn(process.argv[2], ["--port", String(port)], { stdio: ["ignore", "pipe", "inherit"] });
const fail = (why) => {
  console.error(why);
  bridge.kill();
  process.exit(1);
};
bridge.on("exit", (code, signal) => fail(`The Bridge ended by itself (${code ?? signal}).`));
setTimeout(() => fail("No answer within 20 seconds."), 20_000);
await new Promise((ready) => bridge.stdout.on("data", (text) => String(text).includes("listening") && ready()));

const ws = new WebSocket(`ws://127.0.0.1:${port}`);
const ask = (message) =>
  new Promise((resolve) => {
    ws.onmessage = (e) => resolve(JSON.parse(e.data));
    ws.send(JSON.stringify(message));
  });
await new Promise((open) => (ws.onopen = open));
const pong = await ask({ type: "ping" });
for (const message of [{ type: "list" }, { type: "list", ask: true }]) {
  const reply = await ask(message);
  console.log(JSON.stringify(reply));
  const { type, version, devices, bluetoothState, away, noEntry } = reply;
  const counts = [away, noEntry].every(Number.isInteger);
  if (type !== "devices" || version !== pong.version || !Array.isArray(devices) || !counts) fail("Not the answer Studio expects.");
  if (!["on", "off", "unauthorized", "unknown"].includes(bluetoothState)) fail(`Unknown state ${bluetoothState}.`);
}
bridge.removeAllListeners("exit");
bridge.kill("SIGINT");
process.exit(0);
