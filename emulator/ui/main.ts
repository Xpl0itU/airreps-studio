/**
 * TigerBuilder emulator UI — drives VirtualTbDevice ONLY.
 *
 * Safety: this page has no path to real hardware. It imports no real
 * transport (no Web Bluetooth / Web Serial), constructs exactly one
 * VirtualTbDevice, and runs every protocol flow (YFY settings, PEQ, FOTA)
 * against that virtual device's simulated state. See emulator/README.md.
 */
import {
  RACE_CMD, RaceClient, type PacketLogEntry,
} from "../../src/lib/race";
import {
  YfyDevice, YFY_SETTING_ID, type AncMode, type DeviceInfo,
} from "../../src/lib/yfy";
import {
  PeqController, createDefaultBands, packAirohaCoefShorts,
  CUSTOM_PEQ_COEF_NVKEY_BASE, type EqBand,
} from "../../src/lib/peq";
import { flashTwsFota } from "../../src/lib/fota";
import { VirtualTbDevice } from "../virtualDevice";
import {
  DEFAULT_ANC_MODEL, auditionBandGains, encodeWavPcm16, type AncModelOptions,
} from "./ancModel";

// ---------- tiny DOM helpers ----------
function el<T extends HTMLElement>(id: string): T {
  const node = document.getElementById(id);
  if (!node) throw new Error(`missing element #${id}`);
  return node as T;
}
function setStatus(msg: string): void { el("statusLine").textContent = msg; }
function spacedHex(bytes: Uint8Array): string {
  return Array.from(bytes, (b) => b.toString(16).padStart(2, "0")).join(" ");
}

// ---------- RACE frame log ----------
const CMD_NAMES = new Map<number, string>(
  Object.entries(RACE_CMD).map(([name, code]) => [code as number, name]),
);
const TYPE_NAMES = new Map([[0x5a, "Request"], [0x5b, "Response"], [0x5d, "Indication"]]);
const YFY_SUB_NAMES = new Map([
  [0x09, "CHECK_DEVICE"], [0x0a, "GET_SETTINGS"], [0x0b, "SET_CONFIG_LEGACY"],
  [0x0d, "STATUS"], [0x0f, "SET_SETTING"],
]);
let logLines: string[] = [];
function logFrame(entry: PacketLogEntry): void {
  const name = CMD_NAMES.get(entry.cmd) ?? `0x${entry.cmd.toString(16).padStart(4, "0")}`;
  let detail = name;
  if (entry.cmd === RACE_CMD.YFY_VENDOR && entry.hex.length >= 14) {
    const sub = parseInt(entry.hex.slice(12, 14), 16);
    const subName = YFY_SUB_NAMES.get(sub);
    if (subName) detail += `/${subName}`;
  }
  const dir = entry.dir === "tx" ? "→ TX" : "← RX";
  const type = TYPE_NAMES.get(entry.type) ?? `0x${entry.type.toString(16)}`;
  logLines.push(`${dir} ${detail} (${type}) ${entry.hex}`);
  if (logLines.length > 400) logLines = logLines.slice(-400);
  const box = el("raceLog");
  box.textContent = logLines.join("\n");
  box.scrollTop = box.scrollHeight;
}

// ---------- emulator session ----------
let device: VirtualTbDevice | null = null;
let race: RaceClient | null = null;
let yfy: YfyDevice | null = null;
let peq: PeqController | null = null;
let lastInfo: DeviceInfo | null = null;
let commitFn: (() => Promise<void>) | null = null;

function setConnectedUi(connected: boolean): void {
  el("connStatus").textContent = connected ? "connected (virtual)" : "disconnected";
  el<HTMLButtonElement>("btnConnect").disabled = connected;
  el<HTMLButtonElement>("btnDisconnect").disabled = !connected;
  el<HTMLButtonElement>("btnReconnect").disabled = connected || !device;
  el<HTMLButtonElement>("btnFotaFlash").disabled = !connected;
}

function renderInfo(info: DeviceInfo): void {
  const rows: Array<[string, string]> = [
    ["Firmware version", info.firmwareVersion ?? "—"],
    ["SDK version", info.sdkVersion ?? "—"],
    ["Build info", info.buildInfo.join(" · ") || "—"],
    ["Model number", info.modelNumber ?? "—"],
    ["Bluetooth name", info.bluetoothName ?? "—"],
    ["Serial (main)", info.serial ?? "—"],
    ["Serial (left)", info.serialLeft ?? "—"],
    ["Serial (right)", info.serialRight ?? "—"],
    ["Battery L / R / Case", `${info.batteryLeft ?? "—"}% / ${info.batteryRight ?? "—"}% / ${info.batteryCase ?? "—"}%`],
    ["Battery agent / partner", `${info.batteryAgent ?? "—"}% / ${info.batteryPartner ?? "—"}%`],
    ["Peer bud", info.peer ? `type ${info.peer.type}, id ${info.peer.id}` : "not linked"],
  ];
  el("infoBody").innerHTML = rows
    .map(([k]) => `<tr><th>${k}</th><td></td></tr>`)
    .join("");
  const cells = el("infoBody").querySelectorAll("td");
  rows.forEach(([, v], i) => { cells[i].textContent = v; });
}

function renderAnc(mode: AncMode): void {
  el("ancCurrent").textContent = mode;
  document.querySelectorAll<HTMLButtonElement>("[data-anc]").forEach((b) => {
    b.classList.toggle("active", b.dataset.anc === mode);
  });
  if (device) {
    el("ancByte").textContent = `0x${device.settings[YFY_SETTING_ID.ANC_MODE].toString(16).padStart(2, "0")}`;
    el("settingsHex").textContent = spacedHex(device.settings);
  }
}

async function buildClients(): Promise<void> {
  if (!device) throw new Error("no device");
  race = new RaceClient(device);
  race.onLog(logFrame);
  yfy = new YfyDevice(race);
  peq = new PeqController(race);
}

async function handshake(): Promise<void> {
  if (!yfy) throw new Error("no client");
  const { info, settings } = await yfy.handshakeAndRead();
  lastInfo = info;
  renderInfo(info);
  renderAnc(settings.ancMode);
}

async function connect(): Promise<void> {
  setStatus("");
  try {
    device = new VirtualTbDevice();
    device.onDisconnect(() => setConnectedUi(false));
    await buildClients();
    await handshake();
    setConnectedUi(true);
  } catch (err) {
    setStatus(`Connect failed: ${err instanceof Error ? err.message : String(err)}`);
  }
}

async function disconnect(): Promise<void> {
  try { await race?.close(); } catch { /* already down */ }
  setConnectedUi(false);
}

async function reconnect(): Promise<void> {
  setStatus("");
  try {
    if (!device) throw new Error("nothing to reconnect — connect first");
    device.reconnect();
    await buildClients();
    await handshake();
    setConnectedUi(true);
  } catch (err) {
    setStatus(`Reconnect failed: ${err instanceof Error ? err.message : String(err)}`);
  }
}

// ---------- ANC ----------
async function setAnc(mode: AncMode): Promise<void> {
  if (!yfy) { setStatus("Connect first."); return; }
  setStatus("");
  try {
    const settings = await yfy.setAncMode(mode);
    renderAnc(settings.ancMode);
  } catch (err) {
    setStatus(`ANC change failed: ${err instanceof Error ? err.message : String(err)}`);
  }
}

// ---------- PEQ ----------
let bands: EqBand[] = createDefaultBands();
function renderPeq(): void {
  const packed = packAirohaCoefShorts(bands, 48000);
  el("peqBytes").textContent = `${packed.length} bytes`;
  el("peqHex").textContent = spacedHex(packed);
}
function buildPeqSliders(): void {
  const host = el("peqSliders");
  host.innerHTML = "";
  bands.forEach((band, i) => {
    const row = document.createElement("div");
    row.className = "slider-row";
    const label = document.createElement("label");
    label.textContent = `${band.freq} Hz`;
    const slider = document.createElement("input");
    slider.type = "range";
    slider.min = "-12"; slider.max = "12"; slider.step = "0.5";
    slider.value = String(band.gain);
    const out = document.createElement("output");
    out.textContent = `${band.gain.toFixed(1)} dB`;
    slider.addEventListener("input", () => {
      bands[i] = { ...bands[i], gain: Number(slider.value) };
      out.textContent = `${bands[i].gain.toFixed(1)} dB`;
      renderPeq();
    });
    row.append(label, slider, out);
    host.append(row);
  });
  renderPeq();
}

async function peqApply(): Promise<void> {
  if (!peq) { setStatus("Connect first."); return; }
  setStatus("");
  try {
    const ok = await peq.applyRealtime(bands);
    setStatus(ok ? "Realtime PEQ applied to the virtual DSP." : "Virtual device rejected the realtime PEQ.");
  } catch (err) {
    setStatus(`PEQ apply failed: ${err instanceof Error ? err.message : String(err)}`);
  }
}

async function peqSave(): Promise<void> {
  if (!peq || !race) { setStatus("Connect first."); return; }
  setStatus("");
  const slot = Number(el<HTMLSelectElement>("peqSlot").value);
  try {
    const ok = await peq.saveCustomSlot(slot, bands);
    if (!ok) { setStatus("Virtual device rejected the NVKEY write."); return; }
    const readback = await race.readNvkey(CUSTOM_PEQ_COEF_NVKEY_BASE + slot - 1);
    el("peqReadback").textContent = readback
      ? `NVKEY 0x${(CUSTOM_PEQ_COEF_NVKEY_BASE + slot - 1).toString(16)} (${readback.length} bytes):\n${spacedHex(readback)}`
      : "read-back failed";
  } catch (err) {
    setStatus(`PEQ save failed: ${err instanceof Error ? err.message : String(err)}`);
  }
}

// ---------- FOTA (virtual device only) ----------
async function fetchPackage(name: string): Promise<Uint8Array> {
  const candidates = [`../../firmware/${name}`, `../../public/firmware/${name}`];
  for (const url of candidates) {
    try {
      const resp = await fetch(url);
      if (resp.ok) return new Uint8Array(await resp.arrayBuffer());
    } catch { /* try next */ }
  }
  throw new Error(`Could not fetch ${name} — serve the repo root (see README) or pick the .bin file manually.`);
}

function fotaLogLine(line: string): void {
  const pre = el("fotaLog");
  pre.textContent += `${line}\n`;
  pre.scrollTop = pre.scrollHeight;
}

async function fotaFlash(): Promise<void> {
  if (!race) { setStatus("Connect first."); return; }
  setStatus("");
  el("fotaLog").textContent = "";
  el<HTMLButtonElement>("btnFotaCommit").disabled = true;
  commitFn = null;
  try {
    const file = el<HTMLInputElement>("fotaFile").files?.[0];
    const data = file
      ? new Uint8Array(await file.arrayBuffer())
      : await fetchPackage(el<HTMLSelectElement>("fotaSelect").value);
    fotaLogLine(`Package: ${data.length} bytes`);
    const { commit } = await flashTwsFota(
      race, data, lastInfo?.batteryAgent ?? 90, lastInfo?.batteryPartner ?? 90,
      { onProgress: (p) => fotaLogLine(`[${p.stage}] ${p.percent}% — ${p.message}`) },
    );
    commitFn = commit;
    el<HTMLButtonElement>("btnFotaCommit").disabled = false;
    fotaLogLine("Ready to commit.");
  } catch (err) {
    fotaLogLine(`Flash failed: ${err instanceof Error ? err.message : String(err)}`);
  }
}

async function fotaCommit(): Promise<void> {
  if (!commitFn) return;
  try {
    await commitFn();
    commitFn = null;
    el<HTMLButtonElement>("btnFotaCommit").disabled = true;
    fotaLogLine("Committed — the virtual buds rebooted. Use “Reconnect” to talk to the new firmware.");
    setConnectedUi(false);
  } catch (err) {
    fotaLogLine(`Commit failed: ${err instanceof Error ? err.message : String(err)}`);
  }
}

// ---------- ANC audition (MODEL — not firmware DSP output) ----------
let audioCtx: AudioContext | null = null;
let beforeUrl: string | null = null;
let afterUrl: string | null = null;

function modelOpts(): AncModelOptions {
  return {
    ...DEFAULT_ANC_MODEL,
    maxAttenuationDb: Number(el<HTMLInputElement>("audMax").value) || DEFAULT_ANC_MODEL.maxAttenuationDb,
    cutoffHz: Number(el<HTMLInputElement>("audCutoff").value) || DEFAULT_ANC_MODEL.cutoffHz,
    bassShelfDb: Number(el<HTMLInputElement>("audShelf").value) || 0,
  };
}

function renderBandTable(): void {
  const opts = modelOpts();
  el("audBands").textContent = auditionBandGains(opts)
    .map((b) => `${String(b.freq).padStart(5)} Hz  ${b.gainDb >= 0 ? "+" : ""}${b.gainDb.toFixed(1)} dB`)
    .join("\n");
}

async function decodeFile(file: File): Promise<AudioBuffer> {
  audioCtx ??= new AudioContext();
  return audioCtx.decodeAudioData(await file.arrayBuffer());
}

function bufferToWavUrl(buf: AudioBuffer): string {
  const channels: Float32Array[] = [];
  for (let c = 0; c < buf.numberOfChannels; c++) channels.push(buf.getChannelData(c).slice());
  const wav = encodeWavPcm16(channels, buf.sampleRate);
  return URL.createObjectURL(new Blob([wav.buffer as ArrayBuffer], { type: "audio/wav" }));
}

async function renderMix(buffers: AudioBuffer[], opts: AncModelOptions | null): Promise<AudioBuffer> {
  const sr = buffers[0].sampleRate;
  const len = buffers[0].length;
  const off = new OfflineAudioContext(2, len, sr);
  let head: AudioNode = off.destination;
  if (opts) {
    // Build the biquad chain destination-first, then connect sources to its head.
    // (Series peaking filters commute, so band order in the chain is immaterial.)
    let node: AudioNode = off.destination;
    for (const { freq, gainDb } of auditionBandGains(opts)) {
      const b = off.createBiquadFilter();
      b.type = "peaking"; b.frequency.value = freq; b.Q.value = 1.0; b.gain.value = gainDb;
      b.connect(node);
      node = b;
    }
    head = node;
  }
  buffers.forEach((buf, i) => {
    const src = off.createBufferSource();
    src.buffer = buf;
    if (i > 0) src.loop = true; // noise bed loops under the music
    src.connect(head);
    src.start();
  });
  return off.startRendering();
}

async function auditionRender(): Promise<void> {
  setStatus("");
  try {
    const mix = el<HTMLInputElement>("audMix").files?.[0];
    const music = el<HTMLInputElement>("audMusic").files?.[0];
    const noise = el<HTMLInputElement>("audNoise").files?.[0];
    let sources: AudioBuffer[];
    if (music && noise) sources = [await decodeFile(music), await decodeFile(noise)];
    else if (mix) sources = [await decodeFile(mix)];
    else { setStatus("Pick a mixed clip, or a music + noise pair."); return; }
    const opts = modelOpts();
    const before = await renderMix(sources, null);
    const after = await renderMix(sources, opts);
    if (beforeUrl) URL.revokeObjectURL(beforeUrl);
    if (afterUrl) URL.revokeObjectURL(afterUrl);
    beforeUrl = bufferToWavUrl(before);
    afterUrl = bufferToWavUrl(after);
    el<HTMLAudioElement>("audBefore").src = beforeUrl;
    el<HTMLAudioElement>("audAfter").src = afterUrl;
    const dl = el<HTMLAnchorElement>("audDownload");
    dl.href = afterUrl;
    renderBandTable();
  } catch (err) {
    setStatus(`Audition render failed: ${err instanceof Error ? err.message : String(err)}`);
  }
}

// ---------- wiring ----------
el("btnConnect").addEventListener("click", () => void connect());
el("btnDisconnect").addEventListener("click", () => void disconnect());
el("btnReconnect").addEventListener("click", () => void reconnect());
document.querySelectorAll<HTMLButtonElement>("[data-anc]").forEach((b) => {
  b.addEventListener("click", () => void setAnc(b.dataset.anc as AncMode));
});
el("btnPeqApply").addEventListener("click", () => void peqApply());
el("btnPeqSave").addEventListener("click", () => void peqSave());
el("btnFotaFlash").addEventListener("click", () => void fotaFlash());
el("btnFotaCommit").addEventListener("click", () => void fotaCommit());
el("btnAudRender").addEventListener("click", () => void auditionRender());
el("btnLogClear").addEventListener("click", () => { logLines = []; el("raceLog").textContent = ""; });
for (const id of ["audMax", "audCutoff", "audShelf"]) {
  el<HTMLInputElement>(id).addEventListener("input", renderBandTable);
}
buildPeqSliders();
renderBandTable();
setConnectedUi(false);
