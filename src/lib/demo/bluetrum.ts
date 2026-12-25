import {
  BLUETRUM_FOT_AUTH_MAGIC,
  BLUETRUM_FOT_CMD,
  BLUETRUM_FOT_TLV,
  type BluetrumAecParams,
  verifyBluetrumCrc16,
} from "../bluetrum";
import type { ByteTransport } from "../race";

/**
 * In-memory simulator modelled byte-for-byte on real AirPods Pro 3 SE ("XiaoBai")
 * hardware responses (`EQ1*`, `DR0*`, `ANC*`, `aec`, `FOT_SUPER_TWS` v0.16).
 */
export class BluetrumDemoTransport implements ByteTransport {
  readonly kind = "demo" as const;
  readonly name = "AirPods Pro 3 SE (Bluetrum Demo)";
  private _connected = true;
  private dataListeners = new Set<(d: Uint8Array) => void>();
  private discListeners = new Set<() => void>();

  private eqBuf = new Uint8Array(0);
  private fotUnlocked = false;
  private fotExpectedSeq = 0;
  private fotBlockRemain = 0;
  private fotTotalBytesReceived = 0;
  public fotSimulatedFileSize = 0;
  public twsConnected = true;
  public versionCode = 0x0010;
  public lastEqFrame: Uint8Array | null = null;
  public lastAncFrame: Uint8Array | null = null;
  public aec: BluetrumAecParams = {
    micAnalogGain: 8,
    micDigitalGain: 20,
    micPostGain: 8,
    noiseThreshold: 0,
    echoLevel: 0,
    farOffset: 0,
  };

  get connected(): boolean {
    return this._connected;
  }

  onData(cb: (chunk: Uint8Array) => void): () => void {
    this.dataListeners.add(cb);
    return () => this.dataListeners.delete(cb);
  }

  onDisconnect(cb: () => void): () => void {
    this.discListeners.add(cb);
    return () => this.discListeners.delete(cb);
  }

  private emit(bytes: Uint8Array): void {
    setTimeout(() => {
      if (!this._connected) return;
      for (const cb of this.dataListeners) cb(bytes.slice());
    }, 5);
  }

  async write(data: Uint8Array): Promise<void> {
    if (!this._connected) throw new Error("Demo Bluetrum transport closed");

    // Reassemble split EQ frames (>256B)
    if (this.eqBuf.length > 0) {
      const next = new Uint8Array(this.eqBuf.length + data.length);
      next.set(this.eqBuf, 0);
      next.set(data, this.eqBuf.length);
      this.eqBuf = next;
      const expected = (this.eqBuf[4] | (this.eqBuf[5] << 8)) + 6;
      if (this.eqBuf.length >= expected) {
        const frame = this.eqBuf.slice(0, expected);
        this.eqBuf = new Uint8Array(0);
        this.handleEqFrame(frame);
      }
      return;
    }

    // 7-byte FOT auth magic
    if (
      data.length === BLUETRUM_FOT_AUTH_MAGIC.length &&
      data.every((b, i) => b === BLUETRUM_FOT_AUTH_MAGIC[i])
    ) {
      this.fotUnlocked = true;
      this.fotExpectedSeq = 0;
      this.fotBlockRemain = 0;
      this.fotTotalBytesReceived = 0;
      return;
    }

    const ascii4 =
      data.length >= 4 ? String.fromCharCode(data[0], data[1], data[2], data[3]) : "";

    if (ascii4 === "EQ?#") {
      // Exact hardware capture from AirPods Pro 3 SE
      this.emit(
        new Uint8Array([0x45, 0x51, 0x31, 0x2a, 0x06, 0x00, 0x0c, 0x04, 0x05, 0x01, 0x27, 0xdb]),
      );
      return;
    }
    if (ascii4 === "DR?#") {
      this.emit(
        new Uint8Array([0x44, 0x52, 0x30, 0x2a, 0x06, 0x00, 0x04, 0x00, 0x00, 0x01, 0x03, 0x78]),
      );
      return;
    }
    if (ascii4 === "ANC?") {
      this.emit(new Uint8Array([0x41, 0x4e, 0x43, 0x2a]));
      return;
    }
    if (ascii4 === "aec?") {
      this.emit(
        new Uint8Array([
          0x61,
          0x65,
          0x63,
          this.aec.micAnalogGain,
          this.aec.micDigitalGain,
          this.aec.micPostGain & 0x0f,
          this.aec.noiseThreshold & 0xff,
          (this.aec.noiseThreshold >> 8) & 0xff,
          this.aec.echoLevel,
          this.aec.farOffset,
          0x00,
        ]),
      );
      return;
    }
    if (
      data.length === 10 &&
      data[0] === 0x61 &&
      data[1] === 0x65 &&
      data[2] === 0x63
    ) {
      this.aec = {
        micAnalogGain: data[3],
        micDigitalGain: data[4],
        micPostGain: data[5] & 0x0f,
        noiseThreshold: data[6] | (data[7] << 8),
        echoLevel: data[8],
        farOffset: data[9],
      };
      this.emit(new TextEncoder().encode("aec ok"));
      return;
    }
    if (ascii4 === "EQ0#" || ascii4 === "EQ1#") {
      const expected = (data[4] | (data[5] << 8)) + 6;
      if (data.length < expected) {
        this.eqBuf = data.slice();
        return;
      }
      this.handleEqFrame(data.subarray(0, expected));
      return;
    }
    if (data.length >= 16 && data[0] === 0x41 && data[1] === 0x4e && data[2] === 0x43) {
      // Faithful hardware behavior: once FOT auth magic has been sent on this SPP link,
      // Bluetrum firmware routes ANC frames to fot_recv_proc() and replies 90 <seq> 40.
      if (this.fotUnlocked) {
        this.emit(new Uint8Array([BLUETRUM_FOT_CMD.NOTIFY_STA, this.fotExpectedSeq & 0xff, 0x40]));
        return;
      }
      const okCrc = verifyBluetrumCrc16(data.subarray(0, 16));
      const ch = data[5];
      const err = !okCrc ? 1 : ch < 1 || ch > 3 ? 2 : 0;
      if (err === 0) this.lastAncFrame = data.slice(0, 16);
      const chk = (-(0x59 + err)) & 0xff;
      this.emit(new Uint8Array([0x59, 0x00, err, chk]));
      return;
    }

    // Standalone FOT commands
    if (this.fotUnlocked && data.length >= 2) {
      const cmd = data[0];
      const seq = data[1];
      if (seq !== (this.fotExpectedSeq & 0xff)) {
        this.emit(new Uint8Array([BLUETRUM_FOT_CMD.NOTIFY_STA, this.fotExpectedSeq & 0xff, 0x40]));
        return;
      }
      this.fotExpectedSeq = (this.fotExpectedSeq + 1) & 0xff;

      if (cmd === BLUETRUM_FOT_CMD.GET_INFO && data.length >= 3) {
        if (data[2] === 0x01) {
          this.emit(
            new Uint8Array([
              0x91,
              seq,
              0x01,
              this.versionCode & 0xff,
              (this.versionCode >> 8) & 0xff,
            ]),
          );
          return;
        }
        if (data[2] === 0x02) {
          const rsp = new Uint8Array(14);
          const v = new DataView(rsp.buffer);
          rsp[0] = 0x91;
          rsp[1] = seq;
          rsp[2] = 0x02;
          v.setUint32(3, 0, true); // start_addr
          v.setUint32(7, 512, true); // block_len
          v.setUint16(11, 256, true); // packet_len
          rsp[13] = 1; // need_update
          this.emit(rsp);
          return;
        }
      }
      if (cmd === BLUETRUM_FOT_CMD.GET_INFO_TLV) {
        const out: number[] = [0x92, seq];
        for (let off = 2; off + 1 < data.length; off += 2) {
          const tag = data[off];
          if (tag === BLUETRUM_FOT_TLV.DEV_VER) {
            out.push(0x01, 0x02, this.versionCode & 0xff, (this.versionCode >> 8) & 0xff);
          } else if (tag === BLUETRUM_FOT_TLV.DEV_FEATURE) {
            out.push(0x03, 0x02, 0x01, 0x00); // FOT_SUPER_TWS
          } else if (tag === BLUETRUM_FOT_TLV.DEV_CONNECT_STA) {
            out.push(0x04, 0x02, this.twsConnected ? 0x01 : 0x00, 0x00);
          }
        }
        this.emit(new Uint8Array(out));
        return;
      }
      if (cmd === BLUETRUM_FOT_CMD.OUT_DATA_START && data.length >= 10) {
        if (!this.twsConnected) {
          this.emit(new Uint8Array([BLUETRUM_FOT_CMD.NOTIFY_STA, seq, 0x80]));
          return;
        }
        const v = new DataView(data.buffer, data.byteOffset, data.byteLength);
        const totalLen = v.getUint32(6, true);
        const chunkLen = data.length - 10;
        this.fotBlockRemain = totalLen - chunkLen;
        this.fotTotalBytesReceived += chunkLen;
        if (this.fotBlockRemain <= 0) {
          const done =
            this.fotSimulatedFileSize > 0 &&
            this.fotTotalBytesReceived >= this.fotSimulatedFileSize;
          this.emit(new Uint8Array([BLUETRUM_FOT_CMD.NOTIFY_STA, seq, done ? 0xff : 0x00]));
        }
        return;
      }
      if (cmd === BLUETRUM_FOT_CMD.OUT_DATA_CONTINUE) {
        const chunkLen = data.length - 2;
        this.fotBlockRemain -= chunkLen;
        this.fotTotalBytesReceived += chunkLen;
        if (this.fotBlockRemain <= 0) {
          const done =
            this.fotSimulatedFileSize > 0 &&
            this.fotTotalBytesReceived >= this.fotSimulatedFileSize;
          this.emit(new Uint8Array([BLUETRUM_FOT_CMD.NOTIFY_STA, seq, done ? 0xff : 0x00]));
        }
        return;
      }
    }
  }

  private handleEqFrame(frame: Uint8Array): void {
    const ok = verifyBluetrumCrc16(frame);
    if (ok) this.lastEqFrame = frame.slice();
    const bank = frame[6];
    const err = ok ? 0 : 1;
    const chk = (-(0x41 + bank + err)) & 0xff;
    this.emit(new Uint8Array([0x41, bank, err, chk]));
  }

  async close(): Promise<void> {
    if (!this._connected) return;
    this._connected = false;
    for (const cb of this.discListeners) cb();
  }
}
