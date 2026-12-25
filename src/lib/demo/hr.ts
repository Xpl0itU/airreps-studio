import type { ByteTransport } from "../race";

/** In-memory BullSuper HR simulator used by automated unit tests and `?demo=hr`. */
export class HrDemoTransport implements ByteTransport {
  readonly kind = "demo" as const;
  readonly name = "AirPods Pro 2 V5.3 HR (Test)";
  private _connected = true;
  private dataListeners = new Set<(chunk: Uint8Array) => void>();
  private discListeners = new Set<() => void>();
  private decoder = new TextDecoder();
  private encoder = new TextEncoder();
  private buf = "";

  /** Optional test hook: drop replies matching a command prefix (e.g. "AT+CC"). */
  dropReplyFor: string | null = null;
  /** Optional test hook: when true, `AT+CE=` replies `OK` instead of echoing `CE=`. */
  replyOkOnCeWrite = false;
  /** Recorded TX commands for assertions in tests. */
  readonly sentCommands: string[] = [];

  state = {
    cb: "03E_HR_V53_20250901,1",
    ver: "03E_HR_V53_1_1_100503_20250901_L",
    pro: "AirPods Pro 2 HR",
    manu: "HR",
    hd: "V5.3",
    chghd: "C1.2",
    chgsf: "S2.1",
    ca: "AirPods Pro HR",
    cc: "90,86,78",
    sn: "TH54W71MW1",
    snl: "H6NDJ2HGJQH4",
    snr: "H6NDJ2HGJQH5",
    /** BullSuper AT+CE: 0=ANC, 1=Off, 2=Transparency, 3=Adaptive. */
    ce: "0",
    cd: "1",
    cf: "80",
    cg: "65",
    /** Zero-based preset index (0..5); AT+CH reads back 1-based (`ch + 1`). */
    ch: 0,
    /** Left,Right,AncCycleMask (5=Noise Control, 7=Off|ANC|Transparency). */
    ci: "5,5,7",
    /** Left,Right press sensitivity (0..100). */
    cj: "50,50",
    ck: "0",
    cl: "0",
    cm: "0",
    cn: "0",
    co: "1",
    vad: "0",
    headShow: "1",
    head: "0",
    yes: "1",
    no: "0",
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

  private reply(line: string, delayMs = 6): void {
    const bytes = this.encoder.encode(`${line}\r\n`);
    setTimeout(() => {
      if (!this._connected) return;
      for (const cb of this.dataListeners) cb(bytes);
    }, delayMs);
  }

  /** Test hook: the earbuds say something on their own. */
  push(line: string): void {
    this.reply(line);
  }

  private replyBurst(lines: string[]): void {
    const payload = this.encoder.encode(`${lines.join("\r\n")}\r\n`);
    setTimeout(() => {
      if (!this._connected) return;
      for (const cb of this.dataListeners) cb(payload);
    }, 6);
  }

  async write(data: Uint8Array): Promise<void> {
    if (!this._connected) throw new Error("Disconnected");
    this.buf += this.decoder.decode(data, { stream: true });
    const lines = this.buf.split(/\r\n|\r|\n/);
    this.buf = lines.pop() ?? "";
    for (const raw of lines) {
      const cmd = raw.trim();
      if (!cmd) continue;
      this.sentCommands.push(cmd);
      if (this.dropReplyFor && cmd.startsWith(this.dropReplyFor)) {
        continue;
      }
      if (cmd === "AT+CB") {
        // Real HR firmware bursts non-queryable metadata right after CB=.
        this.replyBurst([
          `CB=${this.state.cb}`,
          `VER=${this.state.ver}`,
          `PRO=${this.state.pro}`,
          `MANU=${this.state.manu}`,
          `HD=${this.state.hd}`,
          `CHGHD=${this.state.chghd}`,
          `CHGSF=${this.state.chgsf}`,
          `CM=${this.state.cm}`,
          `CN=${this.state.cn}`,
          `VAD=${this.state.vad}`,
          `HEADSHOW=${this.state.headShow}`,
          `HEAD=${this.state.head}`,
          `YES=${this.state.yes}`,
          `NO=${this.state.no}`,
        ]);
      } else if (cmd === "AT+CA") this.reply(`CA=${this.state.ca}`);
      else if (cmd.startsWith("AT+CA=")) {
        this.state.ca = cmd.slice(6);
        this.reply(`CA=${this.state.ca}`);
      } else if (cmd === "AT+CC") this.reply(`CC=${this.state.cc}`);
      else if (cmd === "AT+SN") this.reply(`SN=${this.state.sn}`);
      else if (cmd.startsWith("AT+SN=")) {
        this.state.sn = cmd.slice(6);
        this.reply(`SN=${this.state.sn}`);
      } else if (cmd === "AT+SNL") this.reply(`SNL=${this.state.snl}`);
      else if (cmd.startsWith("AT+SNL=")) {
        this.state.snl = cmd.slice(7);
        this.reply(`SNL=${this.state.snl}`);
      } else if (cmd === "AT+SNR") this.reply(`SNR=${this.state.snr}`);
      else if (cmd.startsWith("AT+SNR=")) {
        this.state.snr = cmd.slice(7);
        this.reply(`SNR=${this.state.snr}`);
      } else if (cmd === "AT+CE") this.reply(`CE=${this.state.ce}`);
      else if (cmd.startsWith("AT+CE=")) {
        this.state.ce = cmd.slice(6);
        this.reply(this.replyOkOnCeWrite ? "OK" : `CE=${this.state.ce}`);
      } else if (cmd === "AT+CD") this.reply(`CD=${this.state.cd}`);
      else if (cmd.startsWith("AT+CD=")) {
        this.state.cd = cmd.slice(6);
        this.reply(`CD=${this.state.cd}`);
      } else if (cmd === "AT+CF") this.reply(`CF=${this.state.cf}`);
      else if (cmd.startsWith("AT+CF=")) {
        this.state.cf = cmd.slice(6);
        this.reply(`CF=${this.state.cf}`);
      } else if (cmd === "AT+CG") this.reply(`CG=${this.state.cg}`);
      else if (cmd.startsWith("AT+CG=")) {
        this.state.cg = cmd.slice(6);
        this.reply(`CG=${this.state.cg}`);
      } else if (cmd === "AT+CH") {
        this.reply(`CH=${this.state.ch + 1}`);
      } else if (cmd.startsWith("AT+CH=")) {
        this.state.ch = parseInt(cmd.slice(6), 10) || 0;
        this.reply(`CH=${this.state.ch + 1}`);
      } else if (cmd === "AT+CI") this.reply(`CI=${this.state.ci}`);
      else if (cmd.startsWith("AT+CI=")) {
        this.state.ci = cmd.slice(6);
        this.reply(`CI=${this.state.ci}`);
      } else if (cmd === "AT+CJ") this.reply(`CJ=${this.state.cj}`);
      else if (cmd.startsWith("AT+CJ=")) {
        this.state.cj = cmd.slice(6);
        this.reply(`CJ=${this.state.cj}`);
      } else if (cmd === "AT+CK") this.reply(`CK=${this.state.ck}`);
      else if (cmd.startsWith("AT+CK=")) {
        this.state.ck = cmd.slice(6);
        this.reply(`CK=${this.state.ck}`);
      } else if (cmd === "AT+CL") this.reply(`CL=${this.state.cl}`);
      else if (cmd.startsWith("AT+CL=")) {
        this.state.cl = cmd.slice(6);
        this.reply(`CL=${this.state.cl}`);
      } else if (cmd === "AT+CO") this.reply(`CO=${this.state.co}`);
      else if (cmd.startsWith("AT+CO=")) {
        this.state.co = cmd.slice(6);
        this.reply(`CO=${this.state.co}`);
      } else if (cmd.startsWith("AT+VAD=")) {
        this.state.vad = cmd.slice(7);
        this.reply(`VAD=${this.state.vad}`);
      } else if (cmd.startsWith("AT+HEAD=")) {
        this.state.head = cmd.slice(8);
        this.reply(`HEAD=${this.state.head}`);
      } else if (cmd.startsWith("AT+YES=")) {
        this.state.yes = cmd.slice(7);
        this.reply(`YES=${this.state.yes}`);
      } else if (cmd.startsWith("AT+NO=")) {
        this.state.no = cmd.slice(6);
        this.reply(`NO=${this.state.no}`);
      } else if (cmd.startsWith("AT+ICON=")) {
        this.state.cm = cmd.slice(8);
        this.reply(`CM=${this.state.cm}`);
      } else if (cmd.startsWith("AT+EQE=")) {
        this.state.cn = cmd.slice(7);
        this.reply(`CN=${this.state.cn}`);
      }
    }
  }

  async close(): Promise<void> {
    if (!this._connected) return;
    this._connected = false;
    for (const cb of this.discListeners) cb();
  }
}
