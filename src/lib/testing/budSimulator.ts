/**
 * Test-only simulator of the staging flash of a pair of earbuds or a headset, for the flashers
 * in fota.ts and hrFota.ts. Stricter than the demo transports on purpose:
 *   - writing flash can only clear bits, so a page written over old data is wrong,
 *   - the integrity check hashes what is really in flash,
 *   - a paired partner ignores relayed writes to sectors that were not erased since the
 *     transaction started (seen on real AB157x buds),
 *   - commands can be lost, left unanswered or cut off by a dropped link.
 */
import { createHash } from "node:crypto";
import { type ByteTransport, RACE_CMD } from "../race";

export const SECTOR = 4096;
type Role = 0 | 1;
export type SimFamily = "ab157x" | "ab1562" | "ab1568-headset";

export interface SimEvent {
  cmd: number;
  role: Role;
  payload: Uint8Array;
  /** Running number of this command on this link, from 0. */
  n: number;
}
/** `lost`: acknowledged but not done. `drop`: done, then the link dies. `drop-before`: not done. */
export type SimFault = "no-reply" | "lost" | "drop" | "drop-before" | undefined;

const u32 = (b: Uint8Array, o: number) =>
  (b[o] | (b[o + 1] << 8) | (b[o + 2] << 16) | (b[o + 3] << 24)) >>> 0;
const setU32 = (b: Uint8Array, o: number, v: number) =>
  new DataView(b.buffer, b.byteOffset).setUint32(o, v >>> 0, true);
const sha256 = (b: Uint8Array) => new Uint8Array(createHash("sha256").update(b).digest());

/** The physical buds. They outlive a dropped link, and either one can be the connected one. */
export class SimBuds {
  readonly flash: [Uint8Array, Uint8Array];
  connected: Role = 0;
  constructor(
    readonly base: number,
    readonly size: number,
  ) {
    this.flash = [new Uint8Array(size).fill(0x11), new Uint8Array(size).fill(0x22)];
  }
  of(role: Role): Uint8Array {
    return this.flash[role === 0 ? this.connected : ((1 - this.connected) as Role)];
  }
}

export interface SimOptions {
  family: SimFamily;
  /** File length per role, for the integrity check. */
  fileLength: [number, number];
  fault?: (e: SimEvent) => SimFault;
  /** Each bud gets its own commit; they reboot after both. */
  perBudCommit?: boolean;
  /** Refuse 0x0432 when one side has length 0. */
  refuseOneSidedErase?: boolean;
  /** Relayed 0x0403 reads are answered from the connected bud's own flash. */
  relayReadsWrongBud?: boolean;
  /** Starting a transaction blanks the first staging sector. */
  startClearsStaging?: boolean;
  /**
   * The other bud can't be reached. `refused`: still listed, but the connected bud won't pass
   * anything on (seen on real buds). `gone`: not listed either.
   */
  partnerAway?: (cmd: number) => "refused" | "gone" | undefined;
  /** The connected bud doesn't answer 0x0CD4, the first way to ask which side it is on. */
  silentSide?: boolean | (() => boolean);
  /**
   * NVKEY 0xF2B5, the second way. `own`: each bud's real side, as on the AB1562AE buds in user
   * logs, which refuse 0x0CD4. A side: the same on both buds. Not answered by default.
   */
  nvkeySide?: "own" | "left" | "right";
  /** Storing the ready state changes the first staging page. */
  stateInFirstPage?: boolean;
  /** Fail this many integrity checks although the flash is right. */
  failIntegrityChecks?: number;
  /** Flash outside the staging area that can be read, as 4 KB sectors by flash offset. */
  installed?: ReadonlyMap<number, Uint8Array>;
}

/** One Bluetooth link to the buds. Make a new one after a drop. */
export class SimLink implements ByteTransport {
  readonly kind = "demo" as const;
  readonly name = "Simulated earbuds";
  connected = true;
  readonly log: SimEvent[] = [];
  /** Physical buds that were told to install, and whether their copy was complete then. */
  readonly committed: { bud: Role; intact: boolean }[] = [];
  /** Commits after which the buds reboot. */
  private readonly commitsNeeded: number;
  private readonly counts = new Map<number, number>();
  private readonly erasedNow: [Set<number>, Set<number>] = [new Set(), new Set()];
  private readonly data = new Set<(c: Uint8Array) => void>();
  private readonly disc = new Set<() => void>();
  private failChecks: number;

  constructor(
    readonly buds: SimBuds,
    readonly options: SimOptions,
  ) {
    this.failChecks = options.failIntegrityChecks ?? 0;
    this.commitsNeeded = options.perBudCommit ? 2 : 1;
  }

  onData(cb: (c: Uint8Array) => void) {
    this.data.add(cb);
    return () => this.data.delete(cb);
  }
  onDisconnect(cb: () => void) {
    this.disc.add(cb);
    return () => this.disc.delete(cb);
  }
  async close() {
    if (!this.connected) return;
    this.connected = false;
    for (const cb of [...this.disc]) cb();
  }
  count(cmd: number, role?: Role): number {
    return this.log.filter((e) => e.cmd === cmd && (role === undefined || e.role === role)).length;
  }

  async write(frame: Uint8Array) {
    if (!this.connected) throw new Error("link closed");
    const cmd = frame[4] | (frame[5] << 8);
    const p = frame.slice(6);
    const away = this.options.partnerAway?.(cmd);
    if (cmd === RACE_CMD.RELAY_GET_AVA_DST && away === "gone") {
      this.emit(this.frame(0x5b, cmd, new Uint8Array(0)));
      return;
    }
    if (cmd === RACE_CMD.RELAY_PASS_TO_DST && away) {
      this.emit(this.frame(0x5b, cmd, new Uint8Array([0xff])));
      return;
    }
    if (cmd === RACE_CMD.RELAY_GET_AVA_DST) {
      this.emit(this.frame(0x5b, cmd, new Uint8Array([5, 6])));
      return;
    }
    if (cmd === RACE_CMD.RELAY_PASS_TO_DST) {
      const inner = p.slice(2);
      const innerCmd = inner[4] | (inner[5] << 8);
      const r = this.handle(1, innerCmd, inner.slice(6), true);
      if (!r) return;
      const f = this.frame(r.type, innerCmd, r.p);
      const out = new Uint8Array(2 + f.length);
      out.set(p.subarray(0, 2));
      out.set(f, 2);
      this.emit(this.frame(0x5d, cmd, out));
      return;
    }
    const r = this.handle(0, cmd, p, false);
    if (r) this.emit(this.frame(r.type, cmd, r.p));
  }

  private frame(type: number, cmd: number, p: Uint8Array) {
    const o = new Uint8Array(6 + p.length);
    o.set([5, type, (2 + p.length) & 0xff, (2 + p.length) >> 8, cmd & 0xff, cmd >> 8]);
    o.set(p, 6);
    return o;
  }
  private emit(f: Uint8Array) {
    queueMicrotask(() => {
      if (this.connected) for (const cb of [...this.data]) cb(f);
    });
  }
  private offset(addr: number) {
    return (addr & 0xffffff) - (this.buds.base & 0xffffff);
  }
  private erase(role: Role, addr: number) {
    const at = this.offset(addr);
    this.buds.of(role).fill(0xff, at, at + SECTOR);
    this.erasedNow[role].add(at / SECTOR);
  }
  private intact(role: Role) {
    const f = this.buds.of(role).subarray(0, this.options.fileLength[role]);
    const want = sha256(f.subarray(0x100));
    return want.every((b, i) => f[i] === b);
  }

  private handle(role: Role, cmd: number, p: Uint8Array, relayed: boolean) {
    const n = this.counts.get(cmd) ?? 0;
    this.counts.set(cmd, n + 1);
    const event: SimEvent = { cmd, role, payload: p, n };
    this.log.push(event);
    const fault = this.options.fault?.(event);
    if (fault === "drop-before") {
      void this.close();
      return null;
    }
    const reply = this.answer(role, cmd, p, relayed, fault === "lost");
    if (fault === "drop") void this.close();
    return fault === "drop" || fault === "no-reply" ? null : reply;
  }

  protected answer(
    role: Role,
    cmd: number,
    p: Uint8Array,
    relayed: boolean,
    lost: boolean,
  ): { type: number; p: Uint8Array } | null {
    const { base, size } = this.buds;
    const ab1562 = this.options.family === "ab1562";
    const RESPONSE = 0x5b;
    const INDICATION = 0x5d;
    const ok = (type: number) => ({ type, p: new Uint8Array([0]) });
    switch (cmd) {
      case RACE_CMD.FOTA_TWS_QUERY_PARTITION: {
        const o = new Uint8Array(20);
        setU32(o, 3, base);
        setU32(o, 7, size + 4 * SECTOR);
        setU32(o, 12, base);
        setU32(o, 16, size + 4 * SECTOR);
        return { type: INDICATION, p: o };
      }
      case RACE_CMD.FOTA_PARTITION_INFO: {
        const o = new Uint8Array(ab1562 ? 13 : 11);
        if (ab1562) o.set([0, 1, 0xff]);
        setU32(o, ab1562 ? 5 : 3, base);
        setU32(o, ab1562 ? 9 : 7, size + (ab1562 ? 0 : 4 * SECTOR));
        return { type: INDICATION, p: o };
      }
      case RACE_CMD.FOTA_START_TRANSACTION:
        for (const s of this.erasedNow) s.clear();
        if (this.options.startClearsStaging) this.buds.of(role).fill(0xff, 0, SECTOR);
        return ok(ab1562 ? INDICATION : RESPONSE);
      case RACE_CMD.FOTA_WRITE_STATE:
        if (this.options.stateInFirstPage) this.buds.of(role)[0xf0] = 0;
        return ok(ab1562 ? INDICATION : RESPONSE);
      case RACE_CMD.FLASH_SET_PROTECT_BIT:
        return ok(RESPONSE);
      case RACE_CMD.FOTA_START:
      case RACE_CMD.FOTA_QUERY_TRANSMIT_INTERVAL:
      case RACE_CMD.FOTA_TWS_START_TRANSACTION:
      case RACE_CMD.FOTA_TWS_WRITE_STATE:
      case RACE_CMD.STORAGE_LOCK_UNLOCK:
        return ok(INDICATION);
      case RACE_CMD.FOTA_TWS_QUERY_STATE:
        return { type: INDICATION, p: new Uint8Array([0, 0x11, 3, 0x11, 3]) };
      case RACE_CMD.STORAGE_ERASE_STATUS:
        return null;
      case RACE_CMD.STORAGE_PARTITION_SHA256: {
        const at = this.offset(u32(p, 2));
        const o = new Uint8Array(43);
        o.set(p.subarray(0, 10), 1);
        o.set(sha256(this.buds.of(p[1] as Role).subarray(at, at + u32(p, 6))), 11);
        return { type: INDICATION, p: o };
      }
      case RACE_CMD.STORAGE_DUAL_ERASE: {
        const sides = [u32(p, 1) > 0, u32(p, 10) > 0];
        const o = new Uint8Array(19);
        o.set(p, 1);
        if (this.options.refuseOneSidedErase && sides[0] !== sides[1]) {
          o[0] = 1;
          return { type: INDICATION, p: o };
        }
        if (sides[0] && !lost) this.erase(0, u32(p, 5));
        if (sides[1] && !lost) this.erase(1, u32(p, 14));
        return { type: INDICATION, p: o };
      }
      case RACE_CMD.STORAGE_PARTITION_ERASE: {
        const addr = u32(p, ab1562 ? 3 : 5);
        if (!lost) this.erase(role, addr);
        const o = new Uint8Array(ab1562 ? 12 : 10);
        setU32(o, ab1562 ? 4 : 6, addr);
        return { type: INDICATION, p: o };
      }
      case RACE_CMD.STORAGE_PAGE_PROGRAM: {
        const o = new Uint8Array(3 + 4 * p[1]);
        o.set([0, p[0], p[1]]);
        const flash = this.buds.of(role);
        for (let i = 0; i < p[1]; i++) {
          const q = 2 + i * 261;
          const addr = u32(p, q + 1);
          const at = this.offset(addr);
          setU32(o, 3 + 4 * i, addr);
          const ignored =
            relayed && !ab1562 && !this.erasedNow[1].has(Math.floor(at / SECTOR));
          if (!lost && !ignored) {
            for (let j = 0; j < 256; j++) flash[at + j] &= p[q + 5 + j];
          }
        }
        return { type: RESPONSE, p: o };
      }
      case RACE_CMD.STORAGE_PAGE_READ: {
        const addr = u32(p, 2);
        const o = new Uint8Array(264);
        o[1] = p[0];
        setU32(o, 4, addr);
        const at = addr & 0xffffff;
        const sector = this.options.installed?.get(at - (at % SECTOR));
        if (sector) {
          o.set(sector.subarray(at % SECTOR, (at % SECTOR) + 256), 8);
          return { type: RESPONSE, p: o };
        }
        const from = this.options.relayReadsWrongBud ? 0 : role;
        o.set(this.buds.of(from).subarray(this.offset(addr), this.offset(addr) + 256), 8);
        return { type: RESPONSE, p: o };
      }
      case RACE_CMD.FOTA_INTEGRITY_CHECK: {
        const who = this.options.family === "ab157x" ? (p[1] as Role) : role;
        const bad = this.failChecks > 0 || !this.intact(who);
        if (this.failChecks > 0) this.failChecks--;
        return { type: INDICATION, p: new Uint8Array([bad ? 1 : 0, 1, who]) };
      }
      case RACE_CMD.GET_AUDIO_CHANNEL:
        // Bud 0 is the left one.
        if (role !== 0) return null;
        if (typeof this.options.silentSide === "function" ? this.options.silentSide() : this.options.silentSide) {
          return null;
        }
        return { type: RESPONSE, p: new Uint8Array([0, this.buds.connected]) };
      case RACE_CMD.NVKEY_READ: {
        const { nvkeySide } = this.options;
        if (!nvkeySide || (p[0] | (p[1] << 8)) !== 0xf2b5) return null;
        const right = nvkeySide === "own" ? this.buds.connected === 1 : nvkeySide === "right";
        return { type: RESPONSE, p: new Uint8Array([2, 0, 0, right ? 2 : 1]) };
      }
      case RACE_CMD.FOTA_TWS_COMMIT:
      case RACE_CMD.FOTA_COMMIT: {
        const roles: Role[] = cmd === RACE_CMD.FOTA_TWS_COMMIT ? [0, 1] : [role];
        for (const r of roles) {
          const bud = r === 0 ? this.buds.connected : ((1 - this.buds.connected) as Role);
          this.committed.push({ bud, intact: this.intact(r) });
        }
        if (this.count(cmd) >= this.commitsNeeded) setTimeout(() => void this.close(), 300);
        return ok(RESPONSE);
      }
    }
    return null;
  }
}

/** A package that parses and checks out, with blank pages and a blank sector inside. */
export function simPackage(
  length: number,
  seed: number,
  chip = "AB1571AM_Earbuds",
  version = "V310.1.865.10",
): Uint8Array {
  const d = new Uint8Array(length).fill(0xff);
  const dv = new DataView(d.buffer);
  let off = 0x100;
  for (const [type, text] of [
    [0x13, version],
    [0x20, chip],
  ] as const) {
    const v = new TextEncoder().encode(text);
    dv.setUint16(off, type, true);
    dv.setUint16(off + 2, v.length, true);
    d.set(v, off + 4);
    off += 4 + v.length;
  }
  let x = Math.imul(seed, 2654435761) >>> 0 || 1;
  for (let i = 0x800; i < length; i++) {
    x ^= x << 13;
    x ^= x >>> 17;
    x ^= x << 5;
    d[i] = x & 0xff;
  }
  if (length > 0x5000) {
    d.fill(0xff, 0x1300, 0x1500);
    d.fill(0xff, 0x3000, 0x4000);
  }
  d.set(sha256(d.subarray(0x100)), 0);
  return d;
}
