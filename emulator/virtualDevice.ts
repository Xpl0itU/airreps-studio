/**
 * Layer B — Virtual TigerBuilder / Airoha AB1571AM device.
 *
 * A stateful RACE protocol endpoint implementing the ByteTransport interface —
 * the exact interface Studio's DemoTransport implements (src/lib/transport.ts) —
 * so a RaceClient / YfyDevice / flashTwsFota() can talk to it unchanged.
 * Integration point: pass `new VirtualTbDevice()` anywhere a `ByteTransport`
 * is accepted (e.g. `new RaceClient(device)`), exactly like DemoTransport.
 *
 * Protocol behaviour is derived from src/lib/race.ts, fota.ts, yfy.ts, dumper.ts
 * and firmwareVerify.ts (see docs/firmware-analysis.md). Flash is modelled as
 * 4 KiB sectors with NOR semantics (programming only clears bits; erase sets
 * 0xFF). NVKEYs, YFY settings, flash and FOTA state live in the device object,
 * so they persist across a simulated reboot (close + reconnect).
 */
import {
  AWS_PEER_TYPE, RACE_CMD, RACE_TYPE_INDICATION, RACE_TYPE_RESPONSE,
  RaceStreamParser, buildRaceFrame, fromHex, type ByteTransport,
} from "../src/lib/race";
import { crc8Airoha } from "../src/lib/fota";
import { COMMUNITY_FIRMWARES } from "../src/lib/models";
import { parseFotaPackageEmu } from "./fotaPackage";

const SECTOR = 4096;
export const FOTA_STAGING_BASE = 0x004a0000;
export const FOTA_STAGING_LEN = 0x00260000;

const enc = new TextEncoder();
const dec = new TextDecoder();

export interface VirtualTbOptions {
  /** NVKEY 0xFC06 firmware version at boot. */
  version?: string;
  /** COMMUNITY_FIRMWARES entry id whose active-partition hashes the buds report via 0x0431. */
  catalogEntryId?: string;
  peerConnected?: boolean;
}

export class VirtualTbDevice implements ByteTransport {
  readonly kind = "demo" as const;
  readonly name: string;
  private _connected = true;
  private dataListeners = new Set<(c: Uint8Array) => void>();
  private discListeners = new Set<() => void>();
  private parser = new RaceStreamParser();

  // --- persistent state (survives simulated reboot) ---
  readonly nvkeys = new Map<number, Uint8Array>();
  readonly peerNvkeys = new Map<number, Uint8Array>();
  readonly settings = new Uint8Array([
    0x0a, 0x01, 0x00, 0x00, 0x02, 0x01, 0x02, 0x02, 0x01, 0x02, 0x50, 0x00,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x4b, 0x4b, 0x20, 0x01, 0x00, 0x01, 0x01,
    0x00, 0x00, 0x00, 0xff, 0x01, 0x01, 0x00, 0x28, 0x28, 0x01, 0x10, 0x00,
    0x01, 0x00,
  ]);
  private flashByRole: [Map<number, Uint8Array>, Map<number, Uint8Array>] = [new Map(), new Map()];
  private erasedByRole: [Set<number>, Set<number>] = [new Set(), new Set()];
  private activeHashes = new Map<string, string>(); // `${role}:${addr}:${len}` -> sha256 hex
  private fotaState: [number, number] = [0, 0];
  private pagesProgrammed = 0;
  private peqGroup = 0;
  readonly peerConnected: boolean;
  /** Highest staging offset written per role, for commit-time image assembly. */
  private stagedHigh: [number, number] = [0, 0];

  constructor(opts: VirtualTbOptions = {}) {
    this.name = "Virtual TB (Airoha AB1571AM · emulator)";
    this.peerConnected = opts.peerConnected ?? true;
    const version = opts.version ?? "V310.1.865.10";
    this.nvkeys.set(0xfc06, enc.encode(version));
    this.nvkeys.set(0xfb01, enc.encode("D499MQFGQ1"));
    this.nvkeys.set(0xfb02, enc.encode("A3065"));
    this.nvkeys.set(0xfb17, enc.encode("GMPHK302SKG0000UHZ"));
    this.nvkeys.set(0xfb18, enc.encode("GFGHKW0B5A30000UHY"));
    this.nvkeys.set(0xf203, enc.encode("AirPods Pro 3"));
    this.nvkeys.set(0xf202, enc.encode("AirPods Pro 3"));
    this.nvkeys.set(0x3901, enc.encode("AirPods Pro 3"));
    this.nvkeys.set(0xf204, new Uint8Array([1]));
    for (const [k, v] of this.nvkeys) this.peerNvkeys.set(k, v.slice());
    const entry = COMMUNITY_FIRMWARES.find((f) => f.id === (opts.catalogEntryId ?? "s865-865.10-official"));
    if (entry?.activePartitions) {
      for (const role of [0, 1] as const) {
        this.activeHashes.set(`${role}:${entry.activePartitions.cm4.addr}:${entry.activePartitions.cm4.length}`, entry.activePartitions.cm4.sha256);
        this.activeHashes.set(`${role}:${entry.activePartitions.rofs.addr}:${entry.activePartitions.rofs.length}`, entry.activePartitions.rofs.sha256);
      }
    }
  }

  get connected() { return this._connected; }
  onData(cb: (c: Uint8Array) => void) { this.dataListeners.add(cb); return () => { this.dataListeners.delete(cb); }; }
  onDisconnect(cb: () => void) { this.discListeners.add(cb); return () => { this.discListeners.delete(cb); }; }

  /** Simulated reboot: link drops, all stored state persists. Call reconnect() after. */
  async close(): Promise<void> {
    if (!this._connected) return;
    this._connected = false;
    for (const cb of this.discListeners) cb();
  }
  reconnect(): void { this._connected = true; this.parser.reset(); }

  private emit(frame: Uint8Array): void {
    setTimeout(() => { if (this._connected) for (const cb of this.dataListeners) cb(frame); }, 1);
  }
  private respond(cmd: number, payload: Uint8Array, type = RACE_TYPE_RESPONSE): void {
    this.emit(buildRaceFrame(cmd, payload, type));
  }

  async write(data: Uint8Array): Promise<void> {
    if (!this._connected) throw new Error("Virtual device disconnected (rebooting?)");
    for (const f of this.parser.feed(data)) this.handle(f.cmd, f.payload);
  }

  // --- flash helpers ---
  private sector(role: 0 | 1, addr: number): Uint8Array {
    const base = addr - (addr % SECTOR);
    let s = this.flashByRole[role].get(base);
    if (!s) { s = new Uint8Array(SECTOR).fill(this.erasedByRole[role].has(base) ? 0xff : 0x00); this.flashByRole[role].set(base, s); }
    return s;
  }
  readFlash(role: 0 | 1, addr: number, len: number): Uint8Array {
    const out = new Uint8Array(len);
    for (let o = 0; o < len;) {
      const at = (addr + o) % SECTOR; const n = Math.min(SECTOR - at, len - o);
      out.set(this.sector(role, addr + o).subarray(at, at + n), o); o += n;
    }
    return out;
  }
  private programPages(role: 0 | 1, payload: Uint8Array): Uint8Array {
    const count = payload[1] ?? 0;
    const out = new Uint8Array(3 + count * 4);
    out[1] = payload[0]; out[2] = count;
    let ok = true;
    for (let i = 0; i < count; i++) {
      const o = 2 + i * 261;
      if (payload.length < o + 261) { ok = false; break; }
      if (crc8Airoha(payload.subarray(o + 5, o + 261)) !== payload[o]) ok = false;
      out.set(payload.subarray(o + 1, o + 5), 3 + i * 4);
      const addr = new DataView(payload.buffer, payload.byteOffset + o + 1, 4).getUint32(0, true);
      if (ok) {
        const sec = this.sector(role, addr); const at = addr % SECTOR;
        for (let b = 0; b < 256; b++) sec[at + b] &= payload[o + 5 + b]; // NOR: only clears bits
        this.pagesProgrammed++;
        if (addr >= FOTA_STAGING_BASE) {
          const end = addr - FOTA_STAGING_BASE + 256;
          if (end > this.stagedHigh[role]) this.stagedHigh[role] = end;
        }
      }
    }
    out[0] = ok ? 0 : 1;
    return out;
  }

  private handle(cmd: number, payload: Uint8Array): void {
    // YFY vendor channel
    if (cmd === RACE_CMD.YFY_VENDOR) {
      const sub = payload[0];
      if (sub === 0x09) { // CHECK_DEVICE + battery (layout per FlyCC, as in DemoTransport)
        this.respond(cmd, new Uint8Array([0x09, 0x00, 0xbd, 0, 0, 34, 0, 0, 0, 84, 88, 76, 0x85]));
      } else if (sub === 0x0a) {
        this.respond(cmd, this.settings.slice());
      } else if (sub === 0x0b && payload.length >= 10) {
        for (let i = 1; i < Math.min(payload.length, this.settings.length); i++) this.settings[i] = payload[i];
        const ack = this.settings.slice(); ack[0] = 0x0b; this.respond(cmd, ack);
      } else if (sub === 0x0f && payload.length >= 6) {
        const id = payload[1]; const val = payload[4];
        if (id > 0 && id < this.settings.length) {
          if (id === 10) this.settings[10] = (this.settings[10] & 0xf0) | (val & 0x0f);
          else this.settings[id] = val;
        }
        this.respond(cmd, new Uint8Array([0x0f, id, 0, 0, 0]));
      }
      return;
    }
    if (cmd === RACE_CMD.NVKEY_READ && payload.length >= 2) {
      const key = payload[0] | (payload[1] << 8);
      const val = this.nvkeys.get(key) ?? new Uint8Array(0);
      const out = new Uint8Array(2 + val.length);
      out[0] = val.length & 0xff; out[1] = (val.length >> 8) & 0xff; out.set(val, 2);
      this.respond(cmd, out); return;
    }
    if (cmd === RACE_CMD.NVKEY_WRITE && payload.length >= 2) {
      const key = payload[0] | (payload[1] << 8);
      this.nvkeys.set(key, payload.slice(2));
      this.respond(cmd, new Uint8Array([0])); return;
    }
    if (cmd === RACE_CMD.RELAY_GET_AVA_DST) {
      this.respond(cmd, this.peerConnected ? new Uint8Array([AWS_PEER_TYPE, 0x06]) : new Uint8Array(0)); return;
    }
    if (cmd === RACE_CMD.RELAY_PASS_TO_DST && payload.length >= 2) {
      const [dstType, dstId] = [payload[0], payload[1]];
      if (dstType !== AWS_PEER_TYPE || !this.peerConnected) { this.respond(cmd, new Uint8Array([1])); return; }
      const inner = payload.subarray(2);
      if (inner.length < 6) { this.respond(cmd, new Uint8Array([1])); return; }
      const innerCmd = inner[4] | (inner[5] << 8);
      const innerPayload = inner.subarray(6);
      let result: Uint8Array = new Uint8Array([0]);
      if (innerCmd === RACE_CMD.STORAGE_PAGE_PROGRAM) result = this.programPages(1, new Uint8Array(innerPayload));
      else if (innerCmd === RACE_CMD.NVKEY_WRITE && innerPayload.length >= 2) {
        this.peerNvkeys.set(innerPayload[0] | (innerPayload[1] << 8), new Uint8Array(innerPayload.subarray(2)));
      } else if (innerCmd === RACE_CMD.NVKEY_READ && innerPayload.length >= 2) {
        const v = this.peerNvkeys.get(innerPayload[0] | (innerPayload[1] << 8)) ?? new Uint8Array(0);
        result = new Uint8Array([v.length & 0xff, (v.length >> 8) & 0xff, ...v]);
      }
      const innerResp = buildRaceFrame(innerCmd, result, RACE_TYPE_RESPONSE);
      const wrapped = new Uint8Array(2 + innerResp.length);
      wrapped[0] = dstType; wrapped[1] = dstId; wrapped.set(innerResp, 2);
      this.respond(cmd, wrapped, RACE_TYPE_INDICATION); return;
    }
    if (cmd === RACE_CMD.GET_SDK_VERSION) {
      const sdk = enc.encode("IoT_SDK_for_BT_Audio_V3.10.0.c43sp_YFY_1\0");
      const out = new Uint8Array(1 + sdk.length); out[0] = sdk.length; out.set(sdk, 1);
      this.respond(cmd, out); return;
    }
    if (cmd === RACE_CMD.GET_BUILD_INFO) {
      this.respond(cmd, enc.encode("ab157x_evk\0IoT_SDK_for_BT_Audio_V3.10.0.c43sp_YFY_1\0emulator\0")); return;
    }
    if (cmd === RACE_CMD.GET_BATTERY) { this.respond(cmd, new Uint8Array([0, 0, 88])); return; }
    if (cmd === RACE_CMD.TWS_GET_BATTERY) {
      const role = payload[0] ?? 0;
      this.respond(cmd, new Uint8Array([0]));
      this.respond(cmd, new Uint8Array([0, role, role === 0 ? 88 : 84]), RACE_TYPE_INDICATION); return;
    }
    if (cmd === RACE_CMD.HOSTAUDIO_MMI_SET_ENUM && payload.length >= 3) {
      this.peqGroup = payload[2]; this.respond(cmd, new Uint8Array([0, 0, 0])); return;
    }
    if (cmd === RACE_CMD.HOSTAUDIO_MMI_GET_ENUM) { this.respond(cmd, new Uint8Array([0, 0, this.peqGroup])); return; }
    if (cmd === RACE_CMD.DSP_REALTIME_PEQ) { this.respond(cmd, new Uint8Array([0])); return; }

    // Storage
    if (cmd === RACE_CMD.STORAGE_PAGE_READ && payload.length >= 6) {
      const dv = new DataView(payload.buffer, payload.byteOffset, payload.byteLength);
      const addr = dv.getUint32(2, true);
      const out = new Uint8Array(7 + 256);
      const odv = new DataView(out.buffer);
      out[0] = 0; out[1] = payload[0]; out[2] = 1; odv.setUint32(3, addr, true);
      out.set(this.readFlash(0, addr, 256), 7);
      this.respond(cmd, out); return;
    }
    if (cmd === RACE_CMD.STORAGE_PAGE_PROGRAM && payload.length >= 2 + 261) {
      this.respond(cmd, this.programPages(0, payload)); return;
    }
    if (cmd === RACE_CMD.STORAGE_DUAL_ERASE && payload.length >= 18) {
      const dv = new DataView(payload.buffer, payload.byteOffset, payload.byteLength);
      if (dv.getUint32(1, true) > 0) { const a = dv.getUint32(5, true); this.erasedByRole[0].add(a); this.sector(0, a).fill(0xff); }
      if (dv.getUint32(10, true) > 0) { const a = dv.getUint32(14, true); this.erasedByRole[1].add(a); this.sector(1, a).fill(0xff); }
      this.respond(cmd, new Uint8Array([0]), RACE_TYPE_INDICATION); return;
    }
    if (cmd === RACE_CMD.STORAGE_ERASE_STATUS && payload.length >= 10) {
      const dv = new DataView(payload.buffer, payload.byteOffset, payload.byteLength);
      const role = (payload[1] ?? 0) as 0 | 1;
      const addr = dv.getUint32(2, true); const len = dv.getUint32(6, true);
      const n = Math.ceil(len / SECTOR);
      const bitmap = new Uint8Array(Math.ceil(n / 8));
      for (let i = 0; i < n; i++) if (this.erasedByRole[role].has(addr + i * SECTOR)) bitmap[i >> 3] |= 0x80 >> (i & 7);
      const out = new Uint8Array(13 + bitmap.length);
      const odv = new DataView(out.buffer);
      out[1] = payload[0]; out[2] = role;
      odv.setUint32(3, addr, true); odv.setUint32(7, len, true); odv.setUint16(11, bitmap.length, true);
      out.set(bitmap, 13);
      this.respond(cmd, out, RACE_TYPE_INDICATION); return;
    }
    if (cmd === RACE_CMD.STORAGE_PARTITION_SHA256 && payload.length >= 10) {
      const dv = new DataView(payload.buffer, payload.byteOffset, payload.byteLength);
      const role = (payload[1] ?? 0) as 0 | 1;
      const addr = dv.getUint32(2, true); const len = dv.getUint32(6, true);
      if (role === 1 && !this.peerConnected) { this.respond(cmd, new Uint8Array([1])); return; }
      const known = this.activeHashes.get(`${role}:${addr}:${len}`);
      const finish = (digest: Uint8Array) => {
        const out = new Uint8Array(43);
        out[1] = payload[0]; out[2] = role;
        out.set(payload.subarray(2, 10), 3); out.set(digest, 11);
        this.respond(cmd, out, RACE_TYPE_INDICATION);
      };
      if (known) { this.respond(cmd, new Uint8Array([0])); finish(fromHex(known)); return; }
      void crypto.subtle.digest("SHA-256", this.readFlash(role, addr, len) as BufferSource).then((d) => finish(new Uint8Array(d)));
      return;
    }

    // FOTA session
    if (cmd === RACE_CMD.FOTA_TWS_QUERY_PARTITION) {
      const out = new Uint8Array(20); const dv = new DataView(out.buffer);
      dv.setUint32(3, FOTA_STAGING_BASE, true); dv.setUint32(7, FOTA_STAGING_LEN, true);
      dv.setUint32(12, FOTA_STAGING_BASE, true); dv.setUint32(16, FOTA_STAGING_LEN, true);
      this.respond(cmd, out, RACE_TYPE_INDICATION); return;
    }
    if (cmd === RACE_CMD.FOTA_WRITE_STATE && payload.length >= 2) {
      this.fotaState[0] = payload[0] | (payload[1] << 8); this.respond(cmd, new Uint8Array([0])); return;
    }
    if (cmd === RACE_CMD.FOTA_TWS_WRITE_STATE && payload.length >= 4) {
      this.fotaState[0] = payload[0] | (payload[1] << 8);
      this.fotaState[1] = payload[2] | (payload[3] << 8);
      this.respond(cmd, new Uint8Array([0]), RACE_TYPE_INDICATION); return;
    }
    if (cmd === RACE_CMD.FOTA_TWS_QUERY_STATE) {
      this.respond(cmd, new Uint8Array([0, this.fotaState[0] & 0xff, this.fotaState[0] >> 8, this.fotaState[1] & 0xff, this.fotaState[1] >> 8]), RACE_TYPE_INDICATION); return;
    }
    if (cmd === RACE_CMD.FOTA_INTEGRITY_CHECK) {
      this.respond(cmd, new Uint8Array([this.pagesProgrammed > 0 ? 0 : 1]), RACE_TYPE_INDICATION); return;
    }
    if (cmd === RACE_CMD.FOTA_GET_VERSION) {
      const v = this.nvkeys.get(0xfc06) ?? new Uint8Array(0);
      this.respond(cmd, v.slice()); return;
    }
    if (cmd === RACE_CMD.FOTA_TWS_COMMIT) {
      this.respond(cmd, new Uint8Array([0]));
      // Apply the staged image, then reboot (link drop = success, as on hardware).
      setTimeout(() => { this.applyStagedImage(); void this.close(); }, 30);
      return;
    }
    if (
      cmd === RACE_CMD.FOTA_START || cmd === RACE_CMD.FOTA_QUERY_TRANSMIT_INTERVAL ||
      cmd === RACE_CMD.FOTA_TWS_START_TRANSACTION || cmd === RACE_CMD.FOTA_PARTITION_INFO ||
      cmd === RACE_CMD.FOTA_STOP || cmd === RACE_CMD.FOTA_TWS_CANCEL
    ) { this.respond(cmd, new Uint8Array([0]), RACE_TYPE_INDICATION); return; }
    if (cmd === RACE_CMD.FOTA_START_TRANSACTION || cmd === RACE_CMD.FOTA_COMMIT) {
      if (cmd === RACE_CMD.FOTA_START_TRANSACTION) { this.pagesProgrammed = 0; this.stagedHigh = [0, 0]; }
      this.respond(cmd, new Uint8Array([0])); return;
    }
    // Unknown command: no reply (client will time out), like a real agent.
  }

  /**
   * Bootloader-mover simulation: parse the staged package header, adopt its
   * version (NVKEY 0xFC06) and its per-region SHA-256s as the active partitions.
   * Simplification (documented): real buds take the version from the image's NVDM
   * region; the emulator takes TLV 0x0013, which the community builders keep
   * consistent with 0xFC06 (see scripts/build_ultra_launch.py patch 6).
   */
  private applyStagedImage(): void {
    const len = this.stagedHigh[0];
    if (len < 0x1100) return;
    try {
      const img = this.readFlash(0, FOTA_STAGING_BASE, len);
      const pkg = parseFotaPackageEmu(img);
      if (pkg.version) {
        const v = enc.encode(pkg.version.replace(/\.CC$/, ""));
        this.nvkeys.set(0xfc06, v); this.peerNvkeys.set(0xfc06, v);
      }
      pkg.movers.forEach((m, i) => {
        const sha = pkg.regionShas[i];
        if (sha) for (const role of [0, 1] as const) this.activeHashes.set(`${role}:${m.dstAddress}:${m.length}`, sha);
      });
    } catch { /* staged image not a package: leave version unchanged */ }
  }

  /** Test/inspection helper: decoded firmware version string. */
  get firmwareVersion(): string {
    const v = this.nvkeys.get(0xfc06);
    return v ? dec.decode(v) : "";
  }
}
