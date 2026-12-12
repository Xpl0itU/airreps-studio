"use strict";
(() => {
  // src/lib/race.ts
  var RACE_HEAD = 5;
  var RACE_HEAD_FOTA = 21;
  var RACE_TYPE_REQUEST = 90;
  var RACE_TYPE_RESPONSE = 91;
  var RACE_TYPE_INDICATION = 93;
  var RACE_CMD = {
    GET_SDK_VERSION: 769,
    STORAGE_PAGE_PROGRAM: 1026,
    STORAGE_PAGE_READ: 1027,
    STORAGE_DUAL_ERASE: 1074,
    STORAGE_ERASE_STATUS: 1075,
    STORAGE_PARTITION_SHA256: 1073,
    HOSTAUDIO_MMI_SET_ENUM: 2304,
    HOSTAUDIO_MMI_GET_ENUM: 2305,
    NVKEY_READ: 2560,
    NVKEY_WRITE: 2561,
    NVKEY_RECLAIM: 2563,
    GET_BATTERY: 3074,
    TWS_GET_BATTERY: 3286,
    RELAY_GET_AVA_DST: 3328,
    RELAY_PASS_TO_DST: 3329,
    DSP_REALTIME_PEQ: 3587,
    FOTA_PARTITION_INFO: 7168,
    FOTA_INTEGRITY_CHECK: 7169,
    FOTA_COMMIT: 7170,
    FOTA_STOP: 7171,
    FOTA_WRITE_STATE: 7174,
    FOTA_GET_VERSION: 7175,
    FOTA_START: 7176,
    FOTA_START_TRANSACTION: 7178,
    FOTA_TWS_START_TRANSACTION: 7184,
    FOTA_TWS_COMMIT: 7185,
    FOTA_TWS_QUERY_STATE: 7186,
    FOTA_TWS_WRITE_STATE: 7187,
    FOTA_TWS_QUERY_PARTITION: 7188,
    FOTA_QUERY_TRANSMIT_INTERVAL: 7196,
    FOTA_TWS_CANCEL: 7189,
    GET_BUILD_INFO: 7688,
    YFY_VENDOR: 8448
  };
  var AWS_PEER_TYPE = 5;
  function buildRaceFrame(cmd, payload = new Uint8Array(0), type = RACE_TYPE_REQUEST) {
    const length = 2 + payload.length;
    const out = new Uint8Array(6 + payload.length);
    out[0] = RACE_HEAD;
    out[1] = type & 255;
    out[2] = length & 255;
    out[3] = length >> 8 & 255;
    out[4] = cmd & 255;
    out[5] = cmd >> 8 & 255;
    out.set(payload, 6);
    return out;
  }
  function toHex(bytes) {
    let s = "";
    for (let i = 0; i < bytes.length; i++) {
      s += bytes[i].toString(16).padStart(2, "0");
    }
    return s;
  }
  function fromHex(hex) {
    const clean = hex.replace(/\s+/g, "");
    if (clean.length % 2 !== 0) {
      throw new Error("Invalid hex length");
    }
    const out = new Uint8Array(clean.length / 2);
    for (let i = 0; i < out.length; i++) {
      out[i] = parseInt(clean.slice(i * 2, i * 2 + 2), 16);
    }
    return out;
  }
  var RaceStreamParser = class {
    buf = [];
    feed(chunk) {
      for (let i = 0; i < chunk.length; i++) {
        this.buf.push(chunk[i]);
      }
      const frames = [];
      while (this.buf.length >= 6) {
        if (this.buf[0] !== RACE_HEAD && this.buf[0] !== RACE_HEAD_FOTA || this.buf[1] !== RACE_TYPE_REQUEST && this.buf[1] !== RACE_TYPE_RESPONSE && this.buf[1] !== RACE_TYPE_INDICATION) {
          this.buf.shift();
          continue;
        }
        const length = this.buf[2] | this.buf[3] << 8;
        if (length < 2 || length > 4096) {
          this.buf.shift();
          continue;
        }
        const total = 4 + length;
        if (this.buf.length < total) {
          break;
        }
        const raw = new Uint8Array(this.buf.splice(0, total));
        const cmd = raw[4] | raw[5] << 8;
        frames.push({
          type: raw[1],
          cmd,
          payload: raw.slice(6),
          raw
        });
      }
      if (this.buf.length > 8192) {
        this.buf.splice(0, this.buf.length - 4096);
      }
      return frames;
    }
    reset() {
      this.buf = [];
    }
  };
  function buildReadNvkeyFrame(nvkey, maxLen = 1e3) {
    const payload = new Uint8Array([
      nvkey & 255,
      nvkey >> 8 & 255,
      maxLen & 255,
      maxLen >> 8 & 255
    ]);
    return buildRaceFrame(RACE_CMD.NVKEY_READ, payload);
  }
  function buildWriteNvkeyFrame(nvkey, value) {
    const payload = new Uint8Array(2 + value.length);
    payload[0] = nvkey & 255;
    payload[1] = nvkey >> 8 & 255;
    payload.set(value, 2);
    return buildRaceFrame(RACE_CMD.NVKEY_WRITE, payload);
  }
  function buildRelayFrame(inner, peer) {
    const payload = new Uint8Array(2 + inner.length);
    payload[0] = peer.type & 255;
    payload[1] = peer.id & 255;
    payload.set(inner, 2);
    return buildRaceFrame(RACE_CMD.RELAY_PASS_TO_DST, payload);
  }
  function parseNvkeyPayload(payload) {
    if (payload.length < 2) return null;
    const len = payload[0] | payload[1] << 8;
    if (payload.length < 2 + len) return null;
    return payload.slice(2, 2 + len);
  }
  function parsePeerFromDestinations(payload) {
    for (let i = 0; i + 1 < payload.length; i += 2) {
      if (payload[i] === AWS_PEER_TYPE) {
        return { type: payload[i], id: payload[i + 1] };
      }
    }
    return null;
  }
  function parseNullStrings(payload, stripLeadingLen = false) {
    let slice = payload;
    if (stripLeadingLen && slice.length >= 2) {
      const prefix = slice[0];
      const rest = slice.slice(1);
      let trimmed = rest.length;
      while (trimmed > 0 && rest[trimmed - 1] === 0) trimmed--;
      if (prefix === rest.length || prefix === trimmed || prefix === trimmed + 1) {
        slice = rest;
      }
    }
    const out = [];
    let start = 0;
    for (let i = 0; i <= slice.length; i++) {
      if (i === slice.length || slice[i] === 0) {
        if (i > start) {
          let s = "";
          for (let j = start; j < i; j++) s += String.fromCharCode(slice[j]);
          const clean = s.trim();
          if (clean) out.push(clean);
        }
        start = i + 1;
      }
    }
    return out;
  }
  var RaceClient = class {
    constructor(transport) {
      this.transport = transport;
      this.unsubData = transport.onData((chunk) => {
        const frames = this.parser.feed(chunk);
        for (const frame of frames) {
          this.emitLog("rx", frame.cmd, frame.type, frame.raw);
          for (const cb of this.frameListeners) cb(frame);
          for (let i = 0; i < this.waiters.length; i++) {
            const w = this.waiters[i];
            if (w.match(frame)) {
              this.waiters.splice(i, 1);
              clearTimeout(w.timer);
              w.resolve(frame);
              break;
            }
          }
        }
      });
      this.unsubDisc = transport.onDisconnect(() => {
        this.failAllWaiters(new Error("Bluetooth link disconnected"));
      });
    }
    parser = new RaceStreamParser();
    waiters = [];
    frameListeners = /* @__PURE__ */ new Set();
    logListeners = /* @__PURE__ */ new Set();
    reqChain = Promise.resolve();
    unsubData = null;
    unsubDisc = null;
    onFrame(cb) {
      this.frameListeners.add(cb);
      return () => this.frameListeners.delete(cb);
    }
    onLog(cb) {
      this.logListeners.add(cb);
      return () => this.logListeners.delete(cb);
    }
    emitLog(dir, cmd, type, raw) {
      const entry = {
        ts: Date.now(),
        dir,
        cmd,
        type,
        hex: toHex(raw)
      };
      for (const cb of this.logListeners) cb(entry);
    }
    failAllWaiters(err) {
      while (this.waiters.length > 0) {
        const w = this.waiters.pop();
        clearTimeout(w.timer);
        w.reject(err);
      }
    }
    async sendRaw(frame) {
      const cmd = frame.length >= 6 ? frame[4] | frame[5] << 8 : 0;
      const type = frame.length >= 2 ? frame[1] : 0;
      this.emitLog("tx", cmd, type, frame);
      await this.transport.write(frame);
    }
    waitFor(match, timeoutMs = 2e3) {
      return new Promise((resolve, reject) => {
        const timer = setTimeout(() => {
          const idx = this.waiters.findIndex((w) => w.resolve === resolve);
          if (idx >= 0) this.waiters.splice(idx, 1);
          reject(new Error(`RACE response timed out after ${timeoutMs}ms`));
        }, timeoutMs);
        this.waiters.push({ match, resolve, reject, timer });
      });
    }
    request(frame, match, timeoutMs = 2e3) {
      const run = async () => {
        const pending = this.waitFor(match, timeoutMs);
        await this.sendRaw(frame);
        return pending;
      };
      const next = this.reqChain.then(run, run);
      this.reqChain = next.catch(() => {
      });
      return next;
    }
    async readNvkey(nvkey, timeoutMs = 1500) {
      const resp = await this.request(
        buildReadNvkeyFrame(nvkey),
        (f) => f.cmd === RACE_CMD.NVKEY_READ && f.type === RACE_TYPE_RESPONSE,
        timeoutMs
      );
      return parseNvkeyPayload(resp.payload);
    }
    async writeNvkey(nvkey, value, timeoutMs = 1800) {
      const resp = await this.request(
        buildWriteNvkeyFrame(nvkey, value),
        (f) => f.cmd === RACE_CMD.NVKEY_WRITE && f.type === RACE_TYPE_RESPONSE,
        timeoutMs
      );
      return resp.payload.length > 0 && resp.payload[0] === 0;
    }
    async getPeerDestination(timeoutMs = 1200) {
      try {
        const resp = await this.request(
          buildRaceFrame(RACE_CMD.RELAY_GET_AVA_DST),
          (f) => f.cmd === RACE_CMD.RELAY_GET_AVA_DST,
          timeoutMs
        );
        return parsePeerFromDestinations(resp.payload);
      } catch {
        return null;
      }
    }
    async readPeerNvkey(nvkey, peer) {
      const reply = await this.relayFrame(buildReadNvkeyFrame(nvkey), peer, RACE_CMD.NVKEY_READ);
      if (!reply) throw new Error("Missing partner read response.");
      return parseNvkeyPayload(reply.payload.slice(8));
    }
    async relayFrame(inner, peer, expectedInnerCmd, timeoutMs = 2500) {
      const wrapped = buildRelayFrame(inner, peer);
      if (expectedInnerCmd === void 0) {
        await this.sendRaw(wrapped);
        return null;
      }
      const resp = await this.request(
        wrapped,
        (f) => {
          if (f.cmd !== RACE_CMD.RELAY_PASS_TO_DST) return false;
          const p = f.payload;
          if (f.type === RACE_TYPE_RESPONSE) return p.length === 1 && p[0] !== 0;
          return f.type === RACE_TYPE_INDICATION && p.length >= 8 && p[0] === peer.type && p[1] === peer.id && p[2] === RACE_HEAD && p[3] === RACE_TYPE_RESPONSE && (p[4] | p[5] << 8) === p.length - 6 && (p[6] | p[7] << 8) === expectedInnerCmd;
        },
        timeoutMs
      );
      if (resp.type === RACE_TYPE_RESPONSE) throw new Error("Partner relay rejected.");
      if (expectedInnerCmd === RACE_CMD.NVKEY_WRITE && resp.payload[8] !== 0) {
        throw new Error("Partner rejected the setting.");
      }
      return resp;
    }
    async getBuildInfo() {
      try {
        const resp = await this.request(
          buildRaceFrame(RACE_CMD.GET_BUILD_INFO),
          (f) => f.cmd === RACE_CMD.GET_BUILD_INFO,
          1500
        );
        return parseNullStrings(resp.payload, false);
      } catch {
        return [];
      }
    }
    async getSdkVersion() {
      try {
        const resp = await this.request(
          buildRaceFrame(RACE_CMD.GET_SDK_VERSION),
          (f) => f.cmd === RACE_CMD.GET_SDK_VERSION,
          1500
        );
        return parseNullStrings(resp.payload, true)[0] ?? null;
      } catch {
        return null;
      }
    }
    async close() {
      this.failAllWaiters(new Error("Client closed"));
      this.unsubData?.();
      this.unsubDisc?.();
      await this.transport.close();
    }
  };

  // src/lib/battery.ts
  function percentage(n) {
    return Number.isInteger(n) && n >= 0 && n <= 100 ? n : null;
  }
  function unpack(raw) {
    const level = percentage(raw & 127);
    return { level, charging: level === null ? null : Boolean(raw & 128) };
  }
  function parseYfyBattery(payload, now = Date.now()) {
    const check = payload[0] === 9;
    const event = payload[0] === 13 && (payload[1] === 0 || payload[1] === 5);
    if (check ? payload.length < 13 || !(payload[2] & 4) : !event || payload.length < 6) return null;
    const [r, l, c, status] = payload.subarray(check ? 9 : 2);
    const both = (status & 127) === 5;
    const leftPrimary = Boolean(status & 128);
    const left = unpack(both || leftPrimary ? l : 255);
    const right = unpack(both || !leftPrimary ? r : 255);
    const box = unpack(c);
    return {
      batteryLeft: left.level,
      batteryRight: right.level,
      batteryCase: box.level,
      batteryAgent: leftPrimary ? left.level : right.level,
      batteryPartner: leftPrimary ? right.level : left.level,
      batteryCharging: { left: left.charging, right: right.charging, case: box.charging },
      batterySource: check ? "check" : "event",
      batteryUpdatedAt: now
    };
  }
  function batteryEvent(f) {
    if (f.cmd !== RACE_CMD.YFY_VENDOR || f.payload[0] !== 13 || f.type !== RACE_TYPE_RESPONSE && f.type !== RACE_TYPE_INDICATION) return null;
    return parseYfyBattery(f.payload);
  }
  async function readRoleBattery(race2, role) {
    const cmd = RACE_CMD.TWS_GET_BATTERY;
    try {
      const reply = await race2.request(
        buildRaceFrame(cmd, new Uint8Array([role])),
        (f) => f.cmd === cmd && (f.type === RACE_TYPE_INDICATION && f.payload.length >= 3 && f.payload[1] === role || f.type === RACE_TYPE_RESPONSE && f.payload.length === 1 && f.payload[0] !== 0),
        1800
      );
      return reply.payload[0] === 0 ? percentage(reply.payload[2]) : null;
    } catch {
      return null;
    }
  }
  async function readRoleBatteries(race2) {
    const agent = await readRoleBattery(race2, 0);
    const partner = await readRoleBattery(race2, 1);
    const missing = agent === null && partner === null;
    return {
      batteryAgent: agent,
      batteryPartner: partner,
      batteryLeft: null,
      batteryRight: null,
      batteryCase: null,
      batteryCharging: { left: null, right: null, case: null },
      batteryUpdatedAt: missing ? 0 : Date.now(),
      batterySource: missing ? "unavailable" : "race"
    };
  }

  // src/lib/fota.ts
  function extractProjectCode(version) {
    if (!version) return null;
    const parts = version.trim().split(".");
    if (parts.length < 4 || !/^\d+$/.test(parts[2])) return null;
    return parts[2] === "1" ? "F01" : `S${parts[2]}`;
  }
  function checkFotaProjectMatch(deviceVersion, pkgVersion) {
    const deviceProject = extractProjectCode(deviceVersion);
    const pkgProject = extractProjectCode(pkgVersion);
    if (!deviceProject) {
      return { ok: true, deviceProject: null, pkgProject };
    }
    if (!pkgProject) {
      return {
        ok: false,
        deviceProject,
        pkgProject: null,
        reason: `Package doesn\u2019t declare a project code matching your earbuds (${deviceProject}).`
      };
    }
    if (deviceProject !== pkgProject) {
      return {
        ok: false,
        deviceProject,
        pkgProject,
        reason: `Wrong model: this firmware is for ${pkgProject}, but your earbuds are ${deviceProject}. Flashing cross-model firmware can brick your earbuds.`
      };
    }
    return { ok: true, deviceProject, pkgProject };
  }
  var CRC8_TABLE = (() => {
    const table = new Uint8Array(256);
    for (let i = 0; i < 256; i++) {
      let crc = i;
      for (let bit = 0; bit < 8; bit++) {
        crc = (crc & 128) !== 0 ? (crc << 1 ^ 49) & 255 : crc << 1 & 255;
      }
      table[i] = crc;
    }
    return table;
  })();
  var NIBBLE_REVERSE = [0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15];
  function crc8Airoha(data) {
    let crc = 0;
    for (let i = 0; i < data.length; i++) {
      crc = CRC8_TABLE[(crc ^ data[i]) & 255];
    }
    return (NIBBLE_REVERSE[crc >> 4] | NIBBLE_REVERSE[crc & 15] << 4) & 255;
  }
  async function sha256Hex(bytes) {
    const copy = new Uint8Array(bytes.length);
    copy.set(bytes);
    const digest = await crypto.subtle.digest("SHA-256", copy);
    return toHex(new Uint8Array(digest));
  }
  function readAscii(bytes) {
    let end = bytes.length;
    while (end > 0 && (bytes[end - 1] === 0 || bytes[end - 1] === 255)) end--;
    let s = "";
    for (let i = 0; i < end; i++) {
      const b = bytes[i];
      if (b >= 32 && b < 127) s += String.fromCharCode(b);
    }
    return s.trim();
  }
  async function parseFotaPackage(data) {
    if (data.length < 4352) {
      throw new Error("File is too small to be a valid Airoha FOTA package.");
    }
    const headerSha256 = toHex(data.slice(0, 32));
    const computedSha256 = await sha256Hex(data.slice(256));
    const sha256Valid = headerSha256 === computedSha256;
    let compressionType = -1;
    let version = null;
    let targetChip = null;
    let targetBoard = null;
    const movers = [];
    let regionShaCount = 0;
    const regionShas = [];
    let nvdmIncompatible = false;
    const dv = new DataView(data.buffer, data.byteOffset, data.byteLength);
    let off = 256;
    while (off + 4 <= Math.min(data.length, 4096)) {
      const rtype = dv.getUint16(off, true);
      const rlen = dv.getUint16(off + 2, true);
      if (rtype === 65535 || rtype === 0 || off + 4 + rlen > 4096) {
        break;
      }
      const val = data.slice(off + 4, off + 4 + rlen);
      const vdv = new DataView(val.buffer, val.byteOffset, val.byteLength);
      if (rtype === 17 && val.length >= 2) {
        compressionType = val[0];
      } else if (rtype === 19) {
        version = readAscii(val);
      } else if (rtype === 18 && val.length >= 4) {
        const count = vdv.getUint32(0, true);
        for (let i = 0; i < count && 4 + (i + 1) * 12 <= val.length; i++) {
          movers.push({
            srcOffset: vdv.getUint32(4 + i * 12, true),
            length: vdv.getUint32(4 + i * 12 + 4, true),
            dstAddress: vdv.getUint32(4 + i * 12 + 8, true)
          });
        }
      } else if (rtype === 20 && val.length >= 4) {
        regionShaCount = vdv.getUint32(0, true);
        for (let i = 0; i < regionShaCount && 4 + (i + 1) * 32 <= val.length; i++) {
          regionShas.push(toHex(val.subarray(4 + i * 32, 4 + (i + 1) * 32)));
        }
      } else if (rtype === 32) {
        targetChip = readAscii(val);
      } else if (rtype === 33) {
        targetBoard = readAscii(val);
      } else if (rtype === 240 && val.length >= 1) {
        nvdmIncompatible = val[0] !== 0;
      }
      off += 4 + rlen;
    }
    const isAB1571Compatible = Boolean(targetChip && /AB1571/i.test(targetChip));
    const targetProject = extractProjectCode(version);
    return {
      fileSize: data.length,
      headerSha256,
      computedSha256,
      sha256Valid,
      compressionType,
      version,
      targetProject,
      targetChip,
      targetBoard,
      movers,
      regionShaCount,
      regionShas,
      nvdmIncompatible,
      isAB1571Compatible
    };
  }
  function isAllFF(page) {
    for (let i = 0; i < page.length; i++) {
      if (page[i] !== 255) return false;
    }
    return true;
  }
  var PAGES_PER_WRITE = 2;
  var SECTOR = 4096;
  var ERASE_PACE_MS = 40;
  var ERASE_PACE_BUSY_MS = 250;
  var FOTA_MODE_ACTIVE = 1;
  function asFotaFrame(frame) {
    frame[0] = RACE_HEAD_FOTA;
    return frame;
  }
  function buildPageProgramFrame(storageType, pages, fotaHead = true) {
    const payload = new Uint8Array(2 + pages.length * 261);
    const dv = new DataView(payload.buffer);
    payload[0] = storageType & 255;
    payload[1] = pages.length;
    pages.forEach((p, i) => {
      const o = 2 + i * 261;
      payload[o] = crc8Airoha(p.data);
      dv.setUint32(o + 1, p.addr, true);
      payload.set(p.data, o + 5);
    });
    const frame = buildRaceFrame(RACE_CMD.STORAGE_PAGE_PROGRAM, payload);
    return fotaHead ? asFotaFrame(frame) : frame;
  }
  var FOTA_PARTNER_DST_FALLBACK = { type: AWS_PEER_TYPE, id: 6 };
  async function flashTwsFota(race2, fotaData, batteryAgent, batteryPartner, options) {
    const { onProgress, signal, minBatteryPercent = 20 } = options;
    const checkAbort = () => {
      if (signal?.aborted) {
        throw new Error("Firmware update cancelled by user.");
      }
    };
    let fotaStarted = false;
    const frameOf = (cmd, payload) => {
      const f = buildRaceFrame(cmd, payload);
      return fotaStarted ? asFotaFrame(f) : f;
    };
    const step = async (label, cmd, payload, type, timeoutMs, frame) => {
      checkAbort();
      try {
        return await race2.request(
          frame ?? frameOf(cmd, payload),
          (f) => f.cmd === cmd && (type === void 0 ? f.type !== RACE_TYPE_REQUEST : f.type === type),
          timeoutMs
        );
      } catch (e) {
        const why = e instanceof Error ? e.message : String(e);
        throw new Error(`${label}: ${why}`);
      }
    };
    const requireOk = (label, resp) => {
      if (resp.payload.length > 0 && resp.payload[0] !== 0) {
        throw new Error(
          `${label} rejected by the earbuds (status 0x${resp.payload[0].toString(16)}).`
        );
      }
    };
    const RETRY_WAITS_MS = [600, 2e3, 5e3, 9e3];
    const retrying = async (label, cmd, frame, type, timeoutMs, addrOffset, addr, onWait) => {
      let lastWhy = "";
      for (let attempt = 0; attempt <= RETRY_WAITS_MS.length; attempt++) {
        if (attempt > 0) {
          onWait(attempt, lastWhy);
          await new Promise((r) => setTimeout(r, RETRY_WAITS_MS[attempt - 1]));
        }
        checkAbort();
        try {
          const resp = await race2.request(
            frame,
            (f) => {
              if (f.cmd !== cmd || f.type !== type) return false;
              if (f.payload.length < addrOffset + 4) return true;
              const a = (f.payload[addrOffset] | f.payload[addrOffset + 1] << 8 | f.payload[addrOffset + 2] << 16 | f.payload[addrOffset + 3] << 24) >>> 0;
              return a === addr;
            },
            timeoutMs
          );
          const pagesAccepted = cmd !== RACE_CMD.STORAGE_PAGE_PROGRAM || resp.payload.length >= 3 && resp.payload[2] > 0;
          if ((resp.payload.length === 0 || resp.payload[0] === 0) && pagesAccepted)
            return;
          lastWhy = resp.payload[0] !== 0 ? `status 0x${resp.payload[0].toString(16)}` : "write queue full (0 pages accepted)";
        } catch (e) {
          if (signal?.aborted) throw e;
          lastWhy = e instanceof Error ? e.message : String(e);
        }
      }
      throw new Error(
        `${label} failed after ${RETRY_WAITS_MS.length + 1} tries (${lastWhy}).`
      );
    };
    const retryingRelay = async (label, frame, addr, onWait) => {
      let lastWhy = "";
      for (let attempt = 0; attempt <= RETRY_WAITS_MS.length; attempt++) {
        if (attempt > 0) {
          onWait(attempt, lastWhy);
          await new Promise((r) => setTimeout(r, RETRY_WAITS_MS[attempt - 1]));
        }
        checkAbort();
        try {
          const resp = await race2.request(
            frame(),
            (f) => {
              if (f.cmd !== RACE_CMD.RELAY_PASS_TO_DST) return false;
              const p2 = f.payload;
              if (f.type === RACE_TYPE_RESPONSE) return p2.length === 1 && p2[0] !== 0;
              if (f.type !== RACE_TYPE_INDICATION) return false;
              if (p2.length < 8 || (p2[6] | p2[7] << 8) !== RACE_CMD.STORAGE_PAGE_PROGRAM)
                return false;
              return p2.length < 15 || u32(p2, 11) === addr;
            },
            9e3
          );
          const p = resp.payload;
          if (resp.type === RACE_TYPE_RESPONSE) return "rejected";
          const innerType = p[3];
          const status = p[8] ?? 255;
          const count = p[10] ?? 0;
          if (innerType === RACE_TYPE_RESPONSE && status === 0 && count > 0) return "ok";
          lastWhy = status !== 0 ? `status 0x${status.toString(16)}` : "relay queue full (0 pages accepted)";
        } catch (e) {
          if (signal?.aborted) throw e;
          lastWhy = e instanceof Error ? e.message : String(e);
        }
      }
      throw new Error(
        `${label} failed after ${RETRY_WAITS_MS.length + 1} tries (${lastWhy}).`
      );
    };
    const writeState = async (state) => {
      const lo = state & 255;
      const hi = state >> 8 & 255;
      const label = `Write FOTA state 0x${state.toString(16)}`;
      requireOk(
        label,
        await step(
          label,
          RACE_CMD.FOTA_WRITE_STATE,
          new Uint8Array([lo, hi]),
          RACE_TYPE_RESPONSE,
          5e3
        )
      );
    };
    const writeTwsState = async (state) => {
      const lo = state & 255;
      const hi = state >> 8 & 255;
      const label = `Write TWS FOTA state 0x${state.toString(16)}`;
      requireOk(
        label,
        await step(
          label,
          RACE_CMD.FOTA_TWS_WRITE_STATE,
          new Uint8Array([lo, hi, lo, hi]),
          RACE_TYPE_INDICATION,
          5e3
        )
      );
    };
    onProgress({
      stage: "preflight",
      percent: 0,
      message: "Verifying FOTA package SHA-256\u2026"
    });
    const pkg = await parseFotaPackage(fotaData);
    if (!pkg.sha256Valid) {
      throw new Error(
        "FOTA package failed SHA-256 integrity check \u2014 file may be corrupt."
      );
    }
    if (!pkg.isAB1571Compatible) {
      throw new Error(
        `Target chip mismatch: package is for "${pkg.targetChip ?? "unknown"}", expected AB1571*.`
      );
    }
    if (options.expectedDeviceVersion) {
      const projectMatch = checkFotaProjectMatch(
        options.expectedDeviceVersion,
        pkg.version
      );
      if (!projectMatch.ok) {
        throw new Error(
          projectMatch.reason ?? `Project mismatch: package ${projectMatch.pkgProject ?? "unknown"} != device ${projectMatch.deviceProject ?? "unknown"}.`
        );
      }
    }
    if (batteryAgent !== null && batteryAgent < minBatteryPercent || batteryPartner !== null && batteryPartner < minBatteryPercent) {
      throw new Error(
        `Battery too low (Agent: ${batteryAgent ?? "?"}%, Partner: ${batteryPartner ?? "?"}%). Charge both earbuds above ${minBatteryPercent}% before flashing.`
      );
    }
    const peer = await race2.getPeerDestination();
    if (!peer) {
      throw new Error(
        "Both earbuds must be out of the case and linked together for TWS FOTA."
      );
    }
    onProgress({
      stage: "query-partition",
      percent: 2,
      message: "Querying FOTA flash partitions\u2026"
    });
    const partResp = await step(
      "Query FOTA partition",
      RACE_CMD.FOTA_TWS_QUERY_PARTITION,
      new Uint8Array([0]),
      RACE_TYPE_INDICATION,
      5e3
    );
    requireOk("Query FOTA partition", partResp);
    if (partResp.payload.length < 20) {
      throw new Error(
        `Query FOTA partition: short reply (${partResp.payload.length} bytes).`
      );
    }
    const pdv = new DataView(
      partResp.payload.buffer,
      partResp.payload.byteOffset,
      partResp.payload.byteLength
    );
    const storage = partResp.payload[2];
    const agentStart = pdv.getUint32(3, true);
    const agentLen = pdv.getUint32(7, true);
    const partnerStart = pdv.getUint32(12, true) || agentStart;
    const partnerLen = pdv.getUint32(16, true);
    const startFor = (role) => role === 0 ? agentStart : partnerStart;
    if (storage !== 1 && agentStart === 0) {
      throw new Error("Earbuds reported an empty FOTA partition.");
    }
    const eraseLen = Math.ceil(fotaData.length / SECTOR) * SECTOR;
    for (const len of [agentLen, partnerLen]) {
      if (len - SECTOR > 0 && eraseLen > len - SECTOR) {
        throw new Error("FOTA package exceeds the earbuds' FOTA partition size.");
      }
    }
    onProgress({
      stage: "start-transaction",
      percent: 3,
      message: "Entering TWS FOTA mode\u2026"
    });
    let partnerDst = FOTA_PARTNER_DST_FALLBACK;
    for (let i = 0; i < 4; i++) {
      checkAbort();
      const d = await race2.getPeerDestination(1500);
      if (d && d.type === AWS_PEER_TYPE) {
        partnerDst = d;
        break;
      }
      await new Promise((r) => setTimeout(r, 500));
    }
    try {
      fotaStarted = true;
      const startResp = await step(
        "FOTA start",
        RACE_CMD.FOTA_START,
        new Uint8Array([3, FOTA_MODE_ACTIVE]),
        RACE_TYPE_INDICATION,
        5e3
      );
      if (startResp.payload.length > 0 && startResp.payload[0] !== 0) {
        fotaStarted = false;
      }
    } catch (e) {
      if (signal?.aborted) throw e;
    }
    try {
      await step(
        "Query transmit interval",
        RACE_CMD.FOTA_QUERY_TRANSMIT_INTERVAL,
        new Uint8Array([1, 0]),
        RACE_TYPE_INDICATION,
        3e3
      );
    } catch (e) {
      if (signal?.aborted) throw e;
    }
    const sectors = eraseLen / SECTOR;
    const queryErased = async (role) => {
      const q = new Uint8Array(10);
      const qdv = new DataView(q.buffer);
      q[0] = storage;
      q[1] = role;
      qdv.setUint32(2, startFor(role), true);
      qdv.setUint32(6, eraseLen, true);
      try {
        const r = await race2.request(
          frameOf(RACE_CMD.STORAGE_ERASE_STATUS, q),
          (f) => f.cmd === RACE_CMD.STORAGE_ERASE_STATUS && f.type === RACE_TYPE_INDICATION && f.payload.length >= 3 && f.payload[2] === role,
          6e3
        );
        const p = r.payload;
        if (p[0] !== 0 || p.length < 13) return null;
        const bitmapLen = p[11] | p[12] << 8;
        const bitmap = p.subarray(13, 13 + bitmapLen);
        const out = [];
        for (let i = 0; i < sectors; i++) {
          const byte = bitmap[i >> 3] ?? 0;
          out.push((byte & 128 >> (i & 7)) !== 0);
        }
        return out;
      } catch (e) {
        if (signal?.aborted) throw e;
        return null;
      }
    };
    onProgress({
      stage: "start-transaction",
      percent: 4,
      message: "Checking which flash sectors are already blank\u2026"
    });
    const agentErased = await queryErased(0);
    const partnerErased = await queryErased(1);
    onProgress({
      stage: "start-transaction",
      percent: 4,
      message: "Starting FOTA transaction\u2026"
    });
    requireOk(
      "Start transaction",
      await step(
        "Start transaction",
        RACE_CMD.FOTA_START_TRANSACTION,
        void 0,
        RACE_TYPE_RESPONSE,
        5e3
      )
    );
    requireOk(
      "Start TWS transaction",
      await step(
        "Start TWS transaction",
        RACE_CMD.FOTA_TWS_START_TRANSACTION,
        void 0,
        RACE_TYPE_INDICATION,
        5e3
      )
    );
    await writeState(768);
    await writeTwsState(768);
    const dualEraseFrame = (aAddr, pAddr) => {
      const erasePayload = new Uint8Array(18);
      const edv = new DataView(erasePayload.buffer);
      erasePayload[0] = storage;
      edv.setUint32(1, aAddr === void 0 ? 0 : SECTOR, true);
      edv.setUint32(5, aAddr ?? 0, true);
      erasePayload[9] = storage;
      edv.setUint32(10, pAddr === void 0 ? 0 : SECTOR, true);
      edv.setUint32(14, pAddr ?? 0, true);
      return frameOf(RACE_CMD.STORAGE_DUAL_ERASE, erasePayload);
    };
    const pages = [];
    const partnerPages = [];
    for (let off = 0; off < fotaData.length; off += 256) {
      const page = new Uint8Array(256).fill(255);
      page.set(fotaData.subarray(off, Math.min(off + 256, fotaData.length)));
      if (!isAllFF(page)) {
        pages.push({ addr: agentStart + off, data: page });
        partnerPages.push({ addr: partnerStart + off, data: page });
      }
    }
    const programBatch = (batch, onWait) => retrying(
      `Write 0x${batch[0].addr.toString(16)}`,
      RACE_CMD.STORAGE_PAGE_PROGRAM,
      buildPageProgramFrame(storage, batch),
      RACE_TYPE_RESPONSE,
      5e3,
      3,
      batch[0].addr,
      onWait
    );
    const u32 = (b, o) => (b[o] | b[o + 1] << 8 | b[o + 2] << 16 | b[o + 3] << 24) >>> 0;
    let sha0431 = true;
    const deviceSha = async (role, off, len) => {
      if (!sha0431) return null;
      const q = new Uint8Array(10);
      const qdv = new DataView(q.buffer);
      const base = startFor(role);
      q[0] = storage;
      q[1] = role;
      qdv.setUint32(2, base + off, true);
      qdv.setUint32(6, len, true);
      checkAbort();
      for (let attempt = 0; attempt < 2; attempt++) {
        try {
          const r = await race2.request(
            frameOf(RACE_CMD.STORAGE_PARTITION_SHA256, q),
            (f) => f.cmd === RACE_CMD.STORAGE_PARTITION_SHA256 && f.type === RACE_TYPE_INDICATION && (f.payload.length < 7 || f.payload[2] === role && u32(f.payload, 3) === base + off),
            Math.max(5e3, Math.ceil(len / 65536) * 1e3)
          );
          if (r.payload[0] === 0 && r.payload.length >= 43) {
            return toHex(r.payload.subarray(11, 43));
          }
        } catch (e) {
          if (signal?.aborted) throw e;
        }
      }
      sha0431 = false;
      return null;
    };
    const ffHashes = /* @__PURE__ */ new Map();
    const ffHash = async (len) => {
      let h = ffHashes.get(len);
      if (!h) {
        h = await sha256Hex(new Uint8Array(len).fill(255));
        ffHashes.set(len, h);
      }
      return h;
    };
    const fileHash = (off, len) => sha256Hex(fotaData.subarray(off, off + len));
    const BLOCK = 16 * SECTOR;
    const classify = async (role, onBlock) => {
      const out = [];
      for (let b = 0; b < fotaData.length; b += BLOCK) {
        onBlock(b);
        const blockLen = Math.min(BLOCK, fotaData.length - b);
        const h = await deviceSha(role, b, blockLen);
        if (h === null) return null;
        const n = Math.ceil(blockLen / SECTOR);
        if (h === await fileHash(b, blockLen)) {
          for (let i = 0; i < n; i++) out.push("file");
          continue;
        }
        if (h === await ffHash(blockLen)) {
          for (let i = 0; i < n; i++) out.push("blank");
          continue;
        }
        for (let o = b; o < b + blockLen; o += SECTOR) {
          const len = Math.min(SECTOR, fotaData.length - o);
          const sh = await deviceSha(role, o, len);
          if (sh === null) return null;
          out.push(
            sh === await fileHash(o, len) ? "file" : sh === await ffHash(len) ? "blank" : "dirty"
          );
        }
      }
      return out;
    };
    const MAX_PASSES = 3;
    let agentMatches = null;
    let repairedSectors = 0;
    for (let pass = 1; pass <= MAX_PASSES; pass++) {
      const tag = pass > 1 ? `Pass ${pass}: ` : "";
      if (pass > 1) {
        await writeState(768);
        await writeTwsState(768);
      }
      const scan = (who) => (b) => onProgress({
        stage: "erase",
        percent: 5,
        message: `${tag}Checking ${who} flash contents (${Math.round(b / fotaData.length * 100)}%)\u2026`
      });
      const agentState = (pass === 1 ? [] : await classify(0, scan("agent"))) ?? Array.from(
        { length: sectors },
        (_, i) => pass === 1 && agentErased?.[i] ? "blank" : "dirty"
      );
      const partnerState = (pass === 1 ? [] : await classify(1, scan("partner"))) ?? Array.from(
        { length: sectors },
        (_, i) => pass === 1 && partnerErased?.[i] ? "blank" : "dirty"
      );
      const dirty = (st, base) => st.flatMap((v, i) => v === "dirty" ? [base + i * SECTOR] : []);
      const allAgent = Array.from({ length: sectors }, (_, i) => agentStart + i * SECTOR);
      const allPartner = Array.from({ length: sectors }, (_, i) => partnerStart + i * SECTOR);
      const agentTodo = pass === 1 ? allAgent : dirty(agentState, agentStart);
      const partnerTodo = pass === 1 ? allPartner : dirty(partnerState, partnerStart);
      const eraseCmds = Math.max(agentTodo.length, partnerTodo.length);
      const skipped = sectors - eraseCmds;
      if (pass > 1) repairedSectors += agentTodo.length;
      let paceMs = ERASE_PACE_MS;
      for (let c = 0; c < eraseCmds; c++) {
        const aAddr = agentTodo[c];
        const pAddr = partnerTodo[c];
        const label = `Erase sector 0x${(aAddr ?? pAddr).toString(16)}`;
        const done = skipped + c;
        try {
          await retrying(
            label,
            RACE_CMD.STORAGE_DUAL_ERASE,
            dualEraseFrame(aAddr, pAddr),
            RACE_TYPE_INDICATION,
            8e3,
            6,
            aAddr ?? 0,
            (n, why) => {
              paceMs = ERASE_PACE_BUSY_MS;
              onProgress({
                stage: "erase",
                percent: 5 + Math.round(done / sectors * 10),
                message: `${tag}Earbuds busy at sector ${done + 1}/${sectors} (${why}) \u2014 retrying ${n}/${RETRY_WAITS_MS.length}\u2026`
              });
            }
          );
        } catch (e) {
          const why = e instanceof Error ? e.message : String(e);
          throw new Error(
            `${why} Sectors erased so far are kept \u2014 put both buds in the case for 5 s, take them out, reconnect and start again to resume.`
          );
        }
        if (c % 8 === 0 || c + 1 === eraseCmds) {
          onProgress({
            stage: "erase",
            percent: 5 + Math.round((done + 1) / sectors * 10),
            message: `${tag}Erasing staging flash on both buds (${done + 1}/${sectors})\u2026` + (skipped > 0 ? ` \xB7 ${skipped} already blank or correct` : "")
          });
        }
        if (paceMs > 0) await new Promise((r) => setTimeout(r, paceMs));
      }
      await writeState(769);
      await writeTwsState(769);
      await writeState(784);
      const sectorOf = (addr) => Math.floor((addr - agentStart) / SECTOR);
      const erasedAgent = new Set(agentTodo.map(sectorOf));
      const todo = pages.filter((p) => erasedAgent.has(sectorOf(p.addr)));
      let written = 0;
      const progressFor = (w) => 15 + Math.round(w / Math.max(1, todo.length) * 40);
      for (let i = 0; i < todo.length; i += PAGES_PER_WRITE) {
        const batch = todo.slice(i, i + PAGES_PER_WRITE);
        await programBatch(
          batch,
          (n, why) => onProgress({
            stage: "program",
            percent: progressFor(written),
            message: `${tag}Earbuds busy at page ${written + 1}/${todo.length} (${why}) \u2014 retrying ${n}/${RETRY_WAITS_MS.length}\u2026`,
            pagesWritten: written,
            pagesTotal: todo.length
          })
        );
        written += batch.length;
        if (i / PAGES_PER_WRITE % 8 === 0 || written === todo.length) {
          onProgress({
            stage: "program",
            percent: progressFor(written),
            message: `${tag}Writing firmware to the first bud (${written}/${todo.length} pages)\u2026`,
            pagesWritten: written,
            pagesTotal: todo.length
          });
        }
      }
      onProgress({
        stage: "integrity-check",
        percent: 55,
        message: `${tag}Reading back the first bud to confirm every page landed\u2026`
      });
      const h = await deviceSha(0, 0, fotaData.length);
      agentMatches = h === null ? null : h === await fileHash(0, fotaData.length);
      if (agentMatches !== false) break;
      if (pass === MAX_PASSES) {
        throw new Error(
          `The agent bud's flash still differs from the firmware file after ${MAX_PASSES} erase-and-write passes. Put both buds in the case for 5 s, take them out, reconnect and start again.`
        );
      }
    }
    const dstCandidates = [
      partnerDst,
      FOTA_PARTNER_DST_FALLBACK,
      { type: 0, id: 2 }
      // FlyCC's hardcoded Dst
    ].filter(
      (d, i, a) => a.findIndex((x) => x.type === d.type && x.id === d.id) === i
    );
    let dstIdx = 0;
    const relayBatch = async (batch, onWait) => {
      const inner = buildPageProgramFrame(storage, batch, false);
      const label = `Partner write 0x${batch[0].addr.toString(16)}`;
      for (; ; ) {
        const dst = dstCandidates[dstIdx];
        const r = await retryingRelay(
          label,
          () => {
            const outer = new Uint8Array(2 + inner.length);
            outer[0] = dst.type;
            outer[1] = dst.id;
            outer.set(inner, 2);
            return frameOf(RACE_CMD.RELAY_PASS_TO_DST, outer);
          },
          batch[0].addr,
          onWait
        );
        if (r === "ok") return;
        if (++dstIdx >= dstCandidates.length) {
          throw new Error(
            `${label}: the first bud refused to relay to the second bud on every known address (${dstCandidates.map((d) => `${d.type}/${d.id}`).join(", ")}).`
          );
        }
      }
    };
    const fileMatches = async (h) => h === null ? null : h === await fileHash(0, fotaData.length);
    let partnerMatches = await fileMatches(await deviceSha(1, 0, fotaData.length));
    let relayedPages = 0;
    for (let rpass = 1; partnerMatches !== true && rpass <= MAX_PASSES; rpass++) {
      const tag = rpass > 1 ? `Partner pass ${rpass}: ` : "";
      await writeState(784);
      const st = await classify(
        1,
        (b) => onProgress({
          stage: "program",
          percent: 55,
          message: `${tag}Checking the second bud's flash (${Math.round(b / fotaData.length * 100)}%)\u2026`
        })
      ) ?? Array.from(
        { length: sectors },
        () => rpass === 1 ? "blank" : "dirty"
      );
      const dirtyP = st.flatMap(
        (v, i) => v === "dirty" ? [partnerStart + i * SECTOR] : []
      );
      for (const pAddr of dirtyP) {
        await retrying(
          `Erase partner sector 0x${pAddr.toString(16)}`,
          RACE_CMD.STORAGE_DUAL_ERASE,
          dualEraseFrame(void 0, pAddr),
          RACE_TYPE_INDICATION,
          8e3,
          6,
          0,
          () => {
          }
        );
        if (ERASE_PACE_MS > 0) await new Promise((r) => setTimeout(r, ERASE_PACE_MS));
      }
      const partnerSectorOf = (addr) => Math.floor((addr - partnerStart) / SECTOR);
      const todo = partnerPages.filter((p) => st[partnerSectorOf(p.addr)] !== "file");
      let written = 0;
      const pct = (w) => 56 + Math.round(w / Math.max(1, todo.length) * 36);
      for (let i = 0; i < todo.length; i += PAGES_PER_WRITE) {
        const batch = todo.slice(i, i + PAGES_PER_WRITE);
        await relayBatch(
          batch,
          (n, why) => onProgress({
            stage: "program",
            percent: pct(written),
            message: `${tag}Second bud busy at page ${written + 1}/${todo.length} (${why}) \u2014 retrying ${n}/${RETRY_WAITS_MS.length}\u2026`,
            pagesWritten: written,
            pagesTotal: todo.length
          })
        );
        written += batch.length;
        relayedPages += batch.length;
        if (i / PAGES_PER_WRITE % 8 === 0 || written === todo.length) {
          onProgress({
            stage: "program",
            percent: pct(written),
            message: `${tag}Writing firmware to the second bud through the first (${written}/${todo.length} pages)\u2026`,
            pagesWritten: written,
            pagesTotal: todo.length
          });
        }
      }
      onProgress({
        stage: "integrity-check",
        percent: 92,
        message: `${tag}Reading back the second bud\u2026`
      });
      partnerMatches = await fileMatches(await deviceSha(1, 0, fotaData.length));
      if (partnerMatches === null) break;
    }
    if (partnerMatches === false) {
      throw new Error(
        `The second bud's flash still differs from the firmware file after ${MAX_PASSES} relay passes. Put both buds in the case for 5 s, take them out, reconnect and start again.`
      );
    }
    const readBack = `Read-back: first bud ${agentMatches === null ? "not checked" : "matches the file"}, second bud ${partnerMatches === null ? "not checked" : "matches the file"}` + (relayedPages > 0 ? ` (${relayedPages} pages relayed)` : "") + (repairedSectors > 0 ? `, ${repairedSectors} sector(s) re-done` : "") + ".";
    onProgress({
      stage: "integrity-check",
      percent: 94,
      message: "Verifying staged firmware SHA-256 on both buds\u2026"
    });
    const integrityOk = (p) => p.length > 0 && p[0] === 0;
    const partnerCheck = await step(
      "Second bud integrity check",
      RACE_CMD.FOTA_INTEGRITY_CHECK,
      new Uint8Array([1, 1, storage]),
      RACE_TYPE_INDICATION,
      3e4
    );
    if (!integrityOk(partnerCheck.payload)) {
      throw new Error(
        `The second bud rejected its staged firmware (status 0x${partnerCheck.payload[0].toString(16)}) \u2014 installing now would leave the buds on mismatched firmware. ${readBack}`
      );
    }
    await writeTwsState(785);
    const check = await step(
      "Integrity check",
      RACE_CMD.FOTA_INTEGRITY_CHECK,
      new Uint8Array([1, 0, storage]),
      RACE_TYPE_INDICATION,
      3e4
    );
    if (!integrityOk(check.payload)) {
      const status = `status 0x${check.payload[0].toString(16)}`;
      throw new Error(
        agentMatches ? `The earbuds refused this firmware build (${status}) even though their flash matches the file byte-for-byte. ${readBack}` : `Earbuds rejected the staged firmware integrity check (${status}). ${readBack}`
      );
    }
    await writeState(785);
    let queryStateResp = null;
    try {
      queryStateResp = await step(
        "Query TWS state",
        RACE_CMD.FOTA_TWS_QUERY_STATE,
        void 0,
        RACE_TYPE_INDICATION,
        3e3
      );
    } catch (e) {
      if (signal?.aborted) throw e;
    }
    if (queryStateResp && queryStateResp.payload.length >= 5 && queryStateResp.payload[0] === 0) {
      const agentState = queryStateResp.payload[1] | queryStateResp.payload[2] << 8;
      const partnerState = queryStateResp.payload[3] | queryStateResp.payload[4] << 8;
      if (agentState !== 785 || partnerState !== 785) {
        throw new Error(
          `Earbuds did not latch FOTA ready state before commit (agent 0x${agentState.toString(16)}, partner 0x${partnerState.toString(16)}, expected 0x311/0x311). Nothing was committed \u2014 put both buds in the case for 5 s, reconnect, and retry.`
        );
      }
    }
    onProgress({
      stage: "ready-to-commit",
      percent: 98,
      message: "Staged & verified on both buds. Ready to commit and reboot."
    });
    const commit = async () => {
      onProgress({
        stage: "committing",
        percent: 99,
        message: "Committing firmware \u2014 earbuds will reboot automatically\u2026"
      });
      const COMMIT_WAIT_MS = 10 * 6e4;
      const outcome = await new Promise(
        (resolve) => {
          let settled = false;
          const done = (v) => {
            if (settled) return;
            settled = true;
            clearTimeout(timer);
            unsubFrame();
            unsubDisc();
            resolve(v);
          };
          const started = Date.now();
          const timer = setTimeout(() => done("timeout"), COMMIT_WAIT_MS);
          const unsubDisc = race2.transport.onDisconnect(() => done("rebooted"));
          const unsubFrame = race2.onFrame((f) => {
            if (f.cmd === RACE_CMD.FOTA_TWS_COMMIT && f.payload.length > 0 && f.payload[0] !== 0) {
              done(
                new Error(
                  f.payload[0] === 1 ? "Commit rejected by the earbuds (status 0x1 \u2014 the FOTA session timed out or a bud lost sync). Your earbuds are still safe on their previous firmware; click Flash again to resume and commit." : `Commit rejected by the earbuds (status 0x${f.payload[0].toString(16)}). Your previous firmware is untouched.`
                )
              );
              return;
            }
            if (f.cmd === 2304 && f.type === RACE_TYPE_REQUEST)
              done("rebooted");
            onProgress({
              stage: "committing",
              percent: 99,
              message: `Installing \u2014 the buds finish the update and reboot on their own (${Math.round((Date.now() - started) / 1e3)} s). Keep them out of the case.`
            });
          });
          void race2.sendRaw(frameOf(RACE_CMD.FOTA_TWS_COMMIT)).catch((e) => done(e));
        }
      );
      if (outcome instanceof Error) throw outcome;
      if (outcome === "timeout") {
        throw new Error(
          "The earbuds accepted the install but didn't reboot within 10 minutes."
        );
      }
      onProgress({
        stage: "complete",
        percent: 100,
        message: "Earbuds rebooted into the new firmware."
      });
    };
    return { pkg, commit };
  }

  // src/lib/models.ts
  var SUPPORTED_MODELS = [
    {
      id: "pro3-v7-tb",
      name: "AirPods Pro 3 V7 TB",
      category: "pro",
      chipset: "airoha-yfy",
      chipLabel: "Airoha AB1571AM \xB7 YFY",
      chipIcon: "./chips/flycc.png",
      image: "./buds/airpods-pro-3.png",
      iconSvg: "./buds/airpods-pro.svg",
      yfyProject: "S865",
      status: "supported",
      capabilities: {
        popup: true,
        serial: true,
        eq10Band: true,
        empMultipoint: true,
        ancControls: true,
        stemRemap: true,
        fota: true,
        findMe: true,
        liveTranslationNote: "V310.1.865.8 supports popup natively; V310.1.865.10.ULTRA restores popup and upgrades all 16 chimes to 48 kHz Hi-Fi MP3."
      }
    },
    {
      id: "pro3-v7-huilian",
      name: "AirPods Pro 3 V7 / V6 Huilian",
      category: "pro",
      chipset: "huilian",
      chipLabel: "Huilian 377H3 \xB7 StarFun SPP",
      chipIcon: "./chips/starfun.png",
      image: "./buds/airpods-pro-3.png",
      iconSvg: "./buds/airpods-pro.svg",
      status: "supported",
      capabilities: {
        popup: true,
        serial: true,
        eq10Band: true,
        empMultipoint: false,
        ancControls: true,
        stemRemap: true,
        fota: true,
        findMe: false,
        liveTranslationNote: "Full StarFun 0xC0 parity over Web Serial SPP (0x1101): popup, ANC/Adaptive, Spatial Audio, 3\xD73 Hearing Assistance, stem remapper, SLEQ flash 10-band EQ, and experimental .up OTA flashing."
      }
    },
    {
      id: "pro2-v53-tb",
      name: "AirPods Pro 2 V5.3 TB",
      category: "pro",
      chipset: "airoha-yfy",
      chipLabel: "Airoha AB1571AM \xB7 YFY",
      chipIcon: "./chips/flycc.png",
      image: "./buds/airpods-pro-2.png",
      iconSvg: "./buds/airpods-pro.svg",
      yfyProject: "S705",
      status: "supported",
      capabilities: {
        popup: true,
        serial: true,
        eq10Band: true,
        empMultipoint: true,
        ancControls: true,
        stemRemap: true,
        fota: true,
        findMe: true,
        liveTranslationNote: "Shares the exact FlyCC YFY 0x2100 settings, stem remapper, EMP multipoint, and 10-band RACE PEQ stack."
      }
    },
    {
      id: "pro2-v54-huilian",
      name: "AirPods Pro 2 V5.4 / V5.3 Huilian",
      category: "pro",
      chipset: "huilian",
      chipLabel: "Huilian 277 / 377 \xB7 StarFun SPP",
      chipIcon: "./chips/starfun.png",
      image: "./buds/airpods-pro-2.png",
      iconSvg: "./buds/airpods-pro.svg",
      status: "supported",
      capabilities: {
        popup: true,
        serial: true,
        eq10Band: true,
        empMultipoint: false,
        ancControls: true,
        stemRemap: true,
        fota: true,
        findMe: false,
        liveTranslationNote: "Full StarFun 0xC0 parity: ANC, Spatial Audio, 3\xD73 Hearing Assistance, popup toggle, rename, gestures, SLEQ flash 10-band EQ, and experimental .up OTA flashing."
      }
    },
    {
      id: "pro2-v52-tb",
      name: "AirPods Pro 2 V5.2 TB",
      category: "pro",
      chipset: "airoha-yfy",
      chipLabel: "Airoha AB1562AE \xB7 YFY",
      chipIcon: "./chips/flycc.png",
      image: "./buds/airpods-pro-2.png",
      iconSvg: "./buds/airpods-pro.svg",
      status: "beta",
      capabilities: {
        popup: true,
        serial: true,
        eq10Band: true,
        empMultipoint: true,
        ancControls: true,
        stemRemap: true,
        fota: false,
        findMe: true,
        liveTranslationNote: "YFY 0x2100 toggles, EMP multipoint, stem remapper, and 10-band EQ work over RACE. AB1562AE FOTA is gated read-only for safety."
      }
    },
    {
      id: "pro2-v53-hr",
      name: "AirPods Pro 2 V5.3 / V5.2 HR",
      category: "pro",
      chipset: "airoha-hr",
      chipLabel: "Airoha AB1562AE \xB7 BullSuper SPP",
      chipIcon: "./chips/bullsuper.png",
      image: "./buds/airpods-pro-2.png",
      iconSvg: "./buds/airpods-pro.svg",
      status: "supported",
      capabilities: {
        popup: true,
        serial: true,
        eq10Band: false,
        empMultipoint: false,
        ancControls: true,
        stemRemap: true,
        fota: false,
        findMe: false,
        liveTranslationNote: "Full BullSuper AT-over-SPP parity: ANC & Transparency strength, built-in EQ presets, stem remapper + 4-mode ANC cycle, per-bud press sensitivity, Game Mode, Voice Wake, iOS popup, Head Gestures, and Case/L/R serials."
      }
    },
    {
      id: "airpods4-v3-tb",
      name: "AirPods 4 V3 / V2 TB",
      category: "standard",
      chipset: "airoha-yfy",
      chipLabel: "Airoha AB1571AM / 1562E \xB7 YFY",
      chipIcon: "./chips/flycc.png",
      image: "./buds/airpods-4.png",
      iconSvg: "./buds/airpods.svg",
      status: "beta",
      capabilities: {
        popup: true,
        serial: true,
        eq10Band: true,
        empMultipoint: true,
        ancControls: true,
        stemRemap: true,
        fota: false,
        findMe: true,
        liveTranslationNote: "Full FlyCC YFY settings, ANC (V3 TB), EMP multipoint, stem remapper, and 10-band parametric EQ."
      }
    },
    {
      id: "airpods4-v2-huilian",
      name: "AirPods 4 V2 / Gen 5.1 Huilian",
      category: "standard",
      chipset: "huilian",
      chipLabel: "Huilian 277 / 377 \xB7 StarFun SPP",
      chipIcon: "./chips/starfun.png",
      image: "./buds/airpods-4.png",
      iconSvg: "./buds/airpods.svg",
      status: "supported",
      capabilities: {
        popup: true,
        serial: true,
        eq10Band: true,
        empMultipoint: false,
        ancControls: true,
        stemRemap: true,
        fota: true,
        findMe: false,
        liveTranslationNote: "Full StarFun Huilian parity: popup, rename, gestures, SLEQ flash custom EQ, and experimental .up OTA flashing."
      }
    },
    {
      id: "max-v3-tb",
      name: "AirPods Max V3 / V2 TB",
      category: "max",
      chipset: "airoha-yfy",
      chipLabel: "Airoha AB1562AE / 1561M \xB7 YFY",
      chipIcon: "./chips/flycc.png",
      image: "./buds/airpods-max.svg",
      iconSvg: "./buds/airpods-max.svg",
      status: "beta",
      capabilities: {
        popup: false,
        serial: true,
        eq10Band: true,
        empMultipoint: true,
        ancControls: true,
        stemRemap: false,
        fota: false,
        findMe: false,
        liveTranslationNote: "Full FlyCC YFY AirPods Max support: ANC, Digital Crown direction (setting 24), ANC button cycle (setting 25), Headset Style (setting 27), EMP multipoint, and 10-band EQ."
      }
    }
  ];
  var COMMUNITY_FIRMWARES = [
    {
      id: "s705-705.59-ultra",
      modelId: "pro2-v53-tb",
      version: "V310.1.705.59.ULTRA (AirPods Pro Chimes + Directional Clicks + Popup Fix)",
      chip: "AB1571AM_Earbuds",
      channel: "community-mod",
      recommended: true,
      notes: 'Built specifically from official Pro 2 V5.3 TB (S705) 705.59: keeps all Pro 2 ANC/acoustic drivers and stock HFP/SCO Live Translation compatibility untouched while upgrading 14 chimes to padded, zero-cutoff 48 kHz AirPods Pro tones, adding directional up/down volume clicks, fixing the "cc ultimate" default name, and making the iOS popup default ON.',
      sha256: "9b9f37b5dd68c4a8ffdd0d200134575f351c8826cd58b1b296e541b0bba39bf9",
      activePartitions: {
        cm4: {
          addr: 1875968,
          length: 1658880,
          sha256: "c6030816800958d4981ac7a381919b93347cca30aa7f2b496a824a26cbda9ee2"
        },
        rofs: {
          addr: 4648960,
          length: 204800,
          sha256: "470ebe2393d06ab97457ec7cc2881002fbfbd38d9a9abd7735ae401d35a1cd9a"
        }
      },
      bundledUrl: "./firmware/V310.1.705.59_ultra_fota.bin?v=9b9f37b5",
      chimePreviews: [
        { label: "Connect", url: "./chimes/ultra/YFY_NT_Connect_or_InEar.mp3?v=470ebe23" },
        { label: "Disconnect", url: "./chimes/ultra/YFY_NT_Disconnected.mp3?v=470ebe23" },
        { label: "ANC On", url: "./chimes/ultra/YFY_NT_Noise_Anc_On.mp3?v=470ebe23" },
        { label: "ANC Off", url: "./chimes/ultra/YFY_NT_Noise_Anc_Off.mp3?v=470ebe23" },
        { label: "Transparency", url: "./chimes/ultra/YFY_NT_Noise_Trans.mp3?v=470ebe23" },
        { label: "Adaptive", url: "./chimes/ultra/YFY_NT_Noise_Adaptive.mp3?v=470ebe23" },
        { label: "Low Battery", url: "./chimes/ultra/YFY_NT_Low_Bat.mp3?v=470ebe23" },
        { label: "Find My", url: "./chimes/ultra/Doorbell.mp3?v=470ebe23" },
        { label: "Volume click", url: "./chimes/ultra/YFY_NT_Slide_normal.mp3?v=470ebe23" },
        { label: "Volume max", url: "./chimes/ultra/YFY_NT_Slide_max.mp3?v=470ebe23" },
        { label: "Volume min", url: "./chimes/ultra/YFY_NT_Slide_min.mp3?v=470ebe23" }
      ],
      features: [
        "Pro 2 V5.3 TB (S705) native",
        "Padded zero-cutoff 48 kHz chimes",
        "Directional up/down volume clicks",
        "Default name fixed (AirPods Pro)",
        "Popup defaults ON"
      ],
      releaseNotes: [
        {
          title: "Sound",
          items: [
            "14 chimes upgraded to 48 kHz AirPods Pro tones (connect, disconnect, ANC on/off, Adaptive, Transparency, low battery, mic mute, error, Find My), level-matched with Airoha-safe leading DAC pre-roll, trailing DSP EOF padding, and smooth fade-outs so chimes never cut off early.",
            "Directional stem volume clicks: +1 semitone when swiping up, -1 semitone when swiping down, with distinct max and min clicks.",
            "Stock Pro 2 V5.3 TB DSP and ANC calibration remain 100% bit-identical to official 705.59."
          ]
        },
        {
          title: "iPhone & Identity",
          items: [
            "Stock AACP capability packet kept intact (0x24 & 0x25 enabled, standard HFP/SCO mic transport preserved for Live Translation).",
            'Default Bluetooth name fixed from "cc ultimate" to "AirPods Pro" across all 4 firmware locations.',
            "Popup card unlocked unconditionally (0xFC04 gate bypassed so NVDM resets never lock popup off) and defaults ON while preserving the FlyCC/Studio toggle."
          ]
        },
        {
          title: "Install",
          items: [
            "Targets S705 (AirPods Pro 2 V5.3 TB) only \u2014 Studio blocks flashing onto Pro 3 V7 TB (S865) and vice versa.",
            "Both buds are SHA-256 verified and reboot automatically into V310.1.705.59.ULTRA."
          ]
        }
      ]
    },
    {
      id: "s705-705.59-official",
      modelId: "pro2-v53-tb",
      version: "V310.1.705.59.CC (Official Stock)",
      chip: "AB1571AM_Earbuds",
      channel: "official",
      notes: "Untouched official FlyCC/CloudCC release for AirPods Pro 2 V5.3 TB (S705). Keep as a one-click stock revert.",
      sha256: "65fed16752268def939662fa419bb23eb45925d910f79778bae5c8b106a7613e",
      activePartitions: {
        cm4: {
          addr: 1875968,
          length: 1658880,
          sha256: "540a8375b143df90c20f73570c557b97065af79c15a837b00eda770687cd1afe"
        },
        rofs: {
          addr: 4648960,
          length: 204800,
          sha256: "2f7b8123263d8531f03c0a3aacbcbbdd48a3230a76eca56a428954ee5777dde1"
        }
      },
      bundledUrl: "./firmware/V310.1.705.59_fota.bin",
      officialUrl: "http://twsfota.198509.xyz/tws_fota_bin/AB157x/S705/AB1571AM/V310.1.705.59_fota/V310.1.705.59_fota.bin",
      features: [
        "Untouched FlyCC S705 build",
        "One-click stock revert",
        "SHA-256 verified"
      ]
    },
    {
      id: "s865-865.10-ultra",
      modelId: "pro3-v7-tb",
      version: "V310.1.865.10.ULTRA (Popup + Directional Clicks + AirPods Pro Chimes)",
      chip: "AB1571AM_Earbuds",
      channel: "community-mod",
      recommended: true,
      notes: 'The firmware these buds deserve: official 865.10 with popup restored (default ON), padded zero-cutoff 48 kHz AirPods Pro chimes, directional up/down volume clicks, stock HFP/SCO Live Translation compatibility preserved, and the "cc ultimate" default name fixed to "AirPods Pro".',
      sha256: "7f5e241340391924749b92374ef19efefa79eac5aee4fc47a08ff0d1e251327b",
      activePartitions: {
        cm4: {
          addr: 1875968,
          length: 1691648,
          sha256: "a6e196e5dd5581a5ffa2af4c81eb92460ac3eb561bee3eb2a0d96b572fc56855"
        },
        rofs: {
          addr: 4648960,
          length: 204800,
          sha256: "470ebe2393d06ab97457ec7cc2881002fbfbd38d9a9abd7735ae401d35a1cd9a"
        }
      },
      bundledUrl: "./firmware/V310.1.865.10_ultra_fota.bin?v=7f5e2413",
      chimePreviews: [
        { label: "Connect", url: "./chimes/ultra/YFY_NT_Connect_or_InEar.mp3?v=470ebe23" },
        { label: "Disconnect", url: "./chimes/ultra/YFY_NT_Disconnected.mp3?v=470ebe23" },
        { label: "ANC On", url: "./chimes/ultra/YFY_NT_Noise_Anc_On.mp3?v=470ebe23" },
        { label: "ANC Off", url: "./chimes/ultra/YFY_NT_Noise_Anc_Off.mp3?v=470ebe23" },
        { label: "Transparency", url: "./chimes/ultra/YFY_NT_Noise_Trans.mp3?v=470ebe23" },
        { label: "Adaptive", url: "./chimes/ultra/YFY_NT_Noise_Adaptive.mp3?v=470ebe23" },
        { label: "Low Battery", url: "./chimes/ultra/YFY_NT_Low_Bat.mp3?v=470ebe23" },
        { label: "Find My", url: "./chimes/ultra/Doorbell.mp3?v=470ebe23" },
        { label: "Volume click", url: "./chimes/ultra/YFY_NT_Slide_normal.mp3?v=470ebe23" },
        { label: "Volume max", url: "./chimes/ultra/YFY_NT_Slide_max.mp3?v=470ebe23" },
        { label: "Volume min", url: "./chimes/ultra/YFY_NT_Slide_min.mp3?v=470ebe23" }
      ],
      features: [
        "Padded zero-cutoff 48 kHz chimes",
        "Directional up/down volume clicks",
        "Popup restored & defaults ON",
        "Default name fixed (AirPods Pro)",
        "No idle hiss"
      ],
      releaseNotes: [
        {
          title: "Sound",
          items: [
            "New chime set that sounds like real AirPods Pro: connect, disconnect, ANC on/off, Adaptive, Transparency, low battery, mic mute, error and Find My.",
            "Every chime re-encoded at 48 kHz / 64\u201380 kbps (stock is 32 kbps) and level-matched to stock loudness, with Airoha-safe leading DAC pre-roll, trailing DSP EOF padding, and smooth fade-outs so chimes never cut off early.",
            "No more digital buzz or hiss in silence (fixed from 865.8).",
            "Directional stem volume clicks: +1 semitone going up, -1 semitone going down, with distinct max and min clicks."
          ]
        },
        {
          title: "iPhone & Identity",
          items: [
            "Stock AACP capability packet kept intact (0x24 & 0x25 enabled, standard HFP/SCO mic transport preserved for Live Translation).",
            "Popup card unlocked unconditionally on all stock FlyCC V7 TB units (0xFC04 gate bypassed + 0xFB03 default ON) while preserving the FlyCC/Studio toggle.",
            'Fixed default Bluetooth name from "cc ultimate" to "AirPods Pro" across all 4 firmware locations, and tagged version as V310.1.865.10.ULTRA.'
          ]
        },
        {
          title: "Install",
          items: [
            "Installs on both buds in one go (~9 min) with dual-bud SHA-256 verification and automatic commit & reboot.",
            "Targets S865 (AirPods Pro 3 V7 TB) only \u2014 cross-model flashing onto S705 is blocked."
          ]
        }
      ]
    },
    {
      id: "s865-865.10-patched",
      modelId: "pro3-v7-tb",
      version: "V310.1.865.10.PATCH (Stock Chimes + Popup)",
      chip: "AB1571AM_Earbuds",
      channel: "community-mod",
      notes: 'Minimal patch on top of official 865.10: unlocks the iOS popup unconditionally (0xFC04 gate bypassed + default ON), fixes the "cc ultimate" default name to "AirPods Pro", tags NVDM 0xFC06 as V310.1.865.10.PATCH, and keeps stock chimes untouched.',
      sha256: "38793ed3141774f75d27fd039815ceca15a1539c0a24161f38970a4d51b44f99",
      activePartitions: {
        cm4: {
          addr: 1875968,
          length: 1691648,
          sha256: "bb65f5cd0e0ed47b92d31c84538b4197b8f36dcd93b8029d7fc3ba495b78a381"
        },
        rofs: {
          addr: 4648960,
          length: 204800,
          sha256: "2f7b8123263d8531f03c0a3aacbcbbdd48a3230a76eca56a428954ee5777dde1"
        }
      },
      bundledUrl: "./firmware/V310.1.865.10_popup_patched_fota.bin?v=38793ed3",
      features: [
        "Unconditional popup unlock",
        "Default name fixed (AirPods Pro)",
        "Stock ROFS chimes"
      ]
    },
    {
      id: "s865-865.10-arcade",
      modelId: "pro3-v7-tb",
      version: "V310.1.865.10.ARCADE (Popup + 8-Bit Meme Chimes)",
      chip: "AB1571AM_Earbuds",
      channel: "community-mod",
      notes: 'Fun 8-bit retro arcade sound pack (coin connect, power-up ANC, retro disconnect) with unconditional popup unlock, default name fixed to "AirPods Pro", and NVDM 0xFC06 tagged as V310.1.865.10.ARCADE.',
      sha256: "1f5ba9c5954fcf07886fbdeceb82b477767630ce07a52792c7494c4ae1d13ae6",
      activePartitions: {
        cm4: {
          addr: 1875968,
          length: 1691648,
          sha256: "bb65f5cd0e0ed47b92d31c84538b4197b8f36dcd93b8029d7fc3ba495b78a381"
        },
        rofs: {
          addr: 4648960,
          length: 204800,
          sha256: "cadda4dc169afe2763d0a1e63907899850f210a814a4669adca391dd2e0065ec"
        }
      },
      bundledUrl: "./firmware/V310.1.865.10_arcade_fota.bin?v=1f5ba9c5",
      chimePreviews: [
        {
          label: "Coin Connect",
          url: "./chimes/arcade/YFY_NT_Connect_or_InEar.mp3"
        },
        { label: "Power-Up ANC", url: "./chimes/arcade/YFY_NT_Noise_Anc_On.mp3" },
        { label: "Transparency", url: "./chimes/arcade/YFY_NT_Noise_Trans.mp3" },
        { label: "Low Battery", url: "./chimes/arcade/YFY_NT_Low_Bat.mp3" }
      ],
      features: [
        "Unconditional popup unlock",
        "Default name fixed (AirPods Pro)",
        "Retro 8-bit sound pack",
        "Audition before flashing"
      ]
    },
    {
      id: "s865-865.10-official",
      modelId: "pro3-v7-tb",
      version: "V310.1.865.10.CC (Official Stock)",
      chip: "AB1571AM_Earbuds",
      channel: "official",
      notes: "Untouched official FlyCC/CloudCC release for Pro 3 V7 TB (S865). Note: stock 865.10 ignores popup writes until patched.",
      sha256: "501929cdaa99ecb82fff7d6f1c1aef5aee372d15c0bd63cc085697d2c9ecd89b",
      activePartitions: {
        cm4: {
          addr: 1875968,
          length: 1691648,
          sha256: "cc95be57057c00970c665756c29eb94c9d071a2f4734bdf1f289ededecb10f20"
        },
        rofs: {
          addr: 4648960,
          length: 204800,
          sha256: "2f7b8123263d8531f03c0a3aacbcbbdd48a3230a76eca56a428954ee5777dde1"
        }
      },
      bundledUrl: "./firmware/V310.1.865.10_fota.bin",
      officialUrl: "http://twsfota.198509.xyz/tws_fota_bin/AB157x/S865/AB1571AM/V310.1.865.10_fota/V310.1.865.10_fota.bin",
      features: [
        "Untouched FlyCC build",
        "One-click in-app load",
        "SHA-256 verified"
      ]
    }
  ];

  // src/lib/firmwareVerify.ts
  var YFY_NVKEY_FW_VERSION = 64518;
  function u32le(buf, offset) {
    return (buf[offset] | buf[offset + 1] << 8 | buf[offset + 2] << 16 | buf[offset + 3] << 24) >>> 0;
  }
  function decodeAscii(bytes) {
    if (!bytes || bytes.length === 0) return null;
    let end = bytes.length;
    while (end > 0 && bytes[end - 1] === 0) end--;
    if (end === 0) return null;
    let s = "";
    for (let i = 0; i < end; i++) {
      const b = bytes[i];
      if (b >= 32 && b < 127) s += String.fromCharCode(b);
    }
    return s.trim() || null;
  }
  function buildPartitionSha256Frame(role, addr, length, storageType = 0) {
    const payload = new Uint8Array(10);
    const dv = new DataView(payload.buffer);
    payload[0] = storageType & 255;
    payload[1] = role & 255;
    dv.setUint32(2, addr >>> 0, true);
    dv.setUint32(6, length >>> 0, true);
    return buildRaceFrame(RACE_CMD.STORAGE_PARTITION_SHA256, payload);
  }
  async function queryPartitionSha256(race2, role, addr, length, options) {
    const storageType = options?.storageType ?? 0;
    const targetAddr = addr >>> 0;
    const timeoutMs = options?.timeoutMs ?? Math.max(8e3, Math.ceil(length / 65536) * 1e3);
    try {
      const frame = await race2.request(
        buildPartitionSha256Frame(role, targetAddr, length, storageType),
        (f) => {
          if (f.cmd !== RACE_CMD.STORAGE_PARTITION_SHA256) return false;
          if (f.type === RACE_TYPE_RESPONSE) {
            return f.payload.length >= 1 && f.payload[0] !== 0;
          }
          if (f.type !== RACE_TYPE_INDICATION) return false;
          return f.payload.length < 7 || f.payload[2] === role && u32le(f.payload, 3) === targetAddr;
        },
        timeoutMs
      );
      if (frame.type === RACE_TYPE_INDICATION && frame.payload[0] === 0 && frame.payload.length >= 43) {
        return toHex(frame.payload.subarray(11, 43)).toLowerCase();
      }
      return null;
    } catch {
      return null;
    }
  }
  function resolveModelIdForVerification(options) {
    const projectCode = extractProjectCode(options.firmwareVersion);
    if (options.modelId) {
      return { modelId: options.modelId, projectCode };
    }
    if (!projectCode) {
      return { modelId: null, projectCode: null };
    }
    const spec = SUPPORTED_MODELS.find((m) => m.yfyProject === projectCode);
    return { modelId: spec?.id ?? null, projectCode };
  }
  async function verifyInstalledFirmware(race2, options = {}) {
    const storageType = options.storageType ?? 0;
    const checkPartner = options.checkPartner ?? true;
    let firmwareVersion = options.firmwareVersion;
    if (firmwareVersion === void 0 && !options.modelId) {
      firmwareVersion = decodeAscii(
        await race2.readNvkey(YFY_NVKEY_FW_VERSION, 1200).catch(() => null)
      );
    }
    const { modelId, projectCode } = resolveModelIdForVerification({
      modelId: options.modelId,
      firmwareVersion
    });
    const catalogEntries = modelId ? COMMUNITY_FIRMWARES.filter(
      (e) => e.modelId === modelId && Boolean(e.activePartitions)
    ) : [];
    const latestRecommended = catalogEntries.find((e) => e.recommended) ?? catalogEntries.find((e) => e.channel === "community-mod") ?? null;
    if (!modelId || catalogEntries.length === 0) {
      return {
        status: "unsupported",
        matchedEntry: null,
        latestRecommended: null,
        cm4Sha256: null,
        rofsSha256: null,
        partnerMatchesAgent: null,
        detail: projectCode ? `No active-flash SHA-256 catalog entries are available for project ${projectCode}.` : "Could not identify a supported AB1571AM model (S865 / S705) for SHA-256 verification."
      };
    }
    const layout = (latestRecommended ?? catalogEntries[0]).activePartitions;
    const modelName = SUPPORTED_MODELS.find((m) => m.id === modelId)?.name ?? modelId;
    const rofsSha256 = await queryPartitionSha256(
      race2,
      0,
      layout.rofs.addr,
      layout.rofs.length,
      { storageType, timeoutMs: options.timeoutMs }
    );
    if (!rofsSha256) {
      return {
        status: "unsupported",
        matchedEntry: null,
        latestRecommended,
        cm4Sha256: null,
        rofsSha256: null,
        partnerMatchesAgent: null,
        detail: "Earbuds did not support RACE 0x0431 active-flash SHA-256 hashing."
      };
    }
    const cm4Sha256 = await queryPartitionSha256(
      race2,
      0,
      layout.cm4.addr,
      layout.cm4.length,
      { storageType, timeoutMs: options.timeoutMs }
    );
    if (!cm4Sha256) {
      return {
        status: "unsupported",
        matchedEntry: null,
        latestRecommended,
        cm4Sha256: null,
        rofsSha256,
        partnerMatchesAgent: null,
        detail: "Earbuds hashed ROFS but did not return a valid CM4 SHA-256 over RACE 0x0431."
      };
    }
    const matchedEntry = catalogEntries.find((entry) => {
      const p = entry.activePartitions;
      return p.cm4.addr === layout.cm4.addr && p.cm4.length === layout.cm4.length && p.rofs.addr === layout.rofs.addr && p.rofs.length === layout.rofs.length && p.cm4.sha256.toLowerCase() === cm4Sha256 && p.rofs.sha256.toLowerCase() === rofsSha256;
    }) ?? null;
    let partnerMatchesAgent = null;
    let partnerCm4Sha256 = null;
    let partnerRofsSha256 = null;
    if (checkPartner) {
      const peer = options.peer !== void 0 ? options.peer : await race2.getPeerDestination(1200);
      if (peer) {
        partnerRofsSha256 = await queryPartitionSha256(
          race2,
          1,
          layout.rofs.addr,
          layout.rofs.length,
          { storageType, timeoutMs: options.timeoutMs }
        );
        if (partnerRofsSha256) {
          partnerCm4Sha256 = await queryPartitionSha256(
            race2,
            1,
            layout.cm4.addr,
            layout.cm4.length,
            { storageType, timeoutMs: options.timeoutMs }
          );
        }
        if (partnerRofsSha256 && partnerCm4Sha256) {
          partnerMatchesAgent = partnerCm4Sha256 === cm4Sha256 && partnerRofsSha256 === rofsSha256;
        }
      }
    }
    let status;
    let detail;
    if (matchedEntry) {
      if (matchedEntry.channel === "official") {
        status = "stock";
        detail = latestRecommended ? `Verified stock firmware (${matchedEntry.version}). Recommended community update available: ${latestRecommended.version}.` : `Verified stock firmware (${matchedEntry.version}).`;
      } else if (latestRecommended && matchedEntry.id === latestRecommended.id) {
        status = "latest";
        detail = `Verified latest recommended community firmware (${matchedEntry.version}).`;
      } else {
        status = "outdated-community";
        detail = latestRecommended ? `Verified older/alternate community firmware (${matchedEntry.version}). Latest recommended build is ${latestRecommended.version}.` : `Verified community firmware (${matchedEntry.version}).`;
      }
    } else {
      status = "unrecognized";
      const cm4OnlyMatch = catalogEntries.find(
        (e) => e.activePartitions.cm4.sha256.toLowerCase() === cm4Sha256
      );
      if (cm4OnlyMatch) {
        detail = `CM4 matches ${cm4OnlyMatch.version}, but ROFS chimes SHA-256 is unrecognized (custom chime pack or older revision).`;
      } else {
        const verSuffix = firmwareVersion ? ` (reported version: ${firmwareVersion})` : "";
        detail = `Active flash SHA-256 did not match any cataloged ${modelName} build${verSuffix}.`;
      }
    }
    if (partnerMatchesAgent === false) {
      detail += " Warning: partner bud flash SHA-256 does not match the primary bud \u2014 re-flash both buds to sync.";
    } else if (partnerMatchesAgent === true) {
      detail += " Both earbuds match.";
    }
    return {
      status,
      matchedEntry,
      latestRecommended,
      cm4Sha256,
      rofsSha256,
      partnerMatchesAgent,
      partnerCm4Sha256,
      partnerRofsSha256,
      detail
    };
  }

  // src/lib/yfy.ts
  var YFY_SUB = {
    CHECK_DEVICE: 9,
    GET_SETTINGS: 10,
    SET_CONFIG_LEGACY: 11,
    STATUS: 13,
    SET_SETTING: 15
  };
  var YFY_SETTING_ID = {
    IN_EAR_DETECTION: 1,
    HEY_SIRI: 2,
    POPUP_OFF: 3,
    DOUBLE_TAP_L: 4,
    DOUBLE_TAP_R: 5,
    PRESS_SENSOR_L: 6,
    PRESS_SENSOR_R: 7,
    ANC_FILTER: 8,
    ANC_MODE: 9,
    EQ_PRESET: 10,
    GAME_MODE: 11,
    TRIPLE_TAP_L: 12,
    TRIPLE_TAP_R: 13,
    FIVE_TAP_L: 14,
    FIVE_TAP_R: 15,
    WIND_NOISE: 16,
    PRESS_SENSITIVITY_L: 17,
    PRESS_SENSITIVITY_R: 18,
    PRESS_TIMING: 19,
    SPATIAL_HEAD_TRACKING: 20,
    EMP_MODE: 21,
    WIND_NOISE_SENSITIVITY: 22,
    CASE_CHIME: 23,
    DIGITAL_CROWN: 24,
    ANC_BUTTON: 25,
    END_CALL: 26,
    MAX_COLOR: 27,
    ADAPTIVE_ANC: 28,
    VIVID_TRANSPARENCY: 29,
    TOUCH_WHILE_WORN: 30,
    IN_EAR_SENSITIVITY_L: 31,
    IN_EAR_SENSITIVITY_R: 32,
    CONVERSATION_AWARENESS: 33,
    HEAD_GESTURES: 34,
    LEFT_RIGHT_ADAPT: 35,
    EMP_MULTIPOINT: 36,
    /** FlyCC YfyGlobalConfig.SETTING_CUSTOM_EQ_COUNT (37). */
    EXTENDED_FLAGS: 37,
    /** Actions, not stored settings (FlyCC gyroCalibrationBt / gyroCalibrationSynchronize). */
    GYRO_CALIBRATE: 100,
    GYRO_SYNC: 101
  };
  var PRESS_SENSITIVITY_DEFAULT = 75;
  var IN_EAR_SENSITIVITY_DEFAULT = 40;
  var YFY_PROJECT_MAX_1MIC = 128;
  var YFY_PROJECT_MAX_2MIC = 129;
  var MAX_COLOR_LABELS = [
    "Black",
    "White",
    "Green",
    "Blue",
    "Pink"
  ];
  var MAX2_COLOR_LABELS = [
    "Black",
    "White",
    "Green",
    "Blue",
    "Pink",
    "Midnight",
    "Starlight",
    "Blue 2",
    "Orange",
    "Purple"
  ];
  var YFY_NVKEY = {
    BT_DEVICE_NAME: 61955,
    BT_LE_NAME: 61954,
    /** Name the Apple-emulation ("Newton") layer reports to iPhones/Macs over AACP. */
    APPLE_NAME: 14593,
    EMP_ENABLE: 61956,
    SERIAL_MAIN: 64257,
    MODEL_NUMBER: 64258,
    SERIAL_LEFT: 64279,
    SERIAL_RIGHT: 64280,
    FW_VERSION: 64518
  };
  var SERIAL_MAX_LEN = 30;
  var CHECK_DEVICE_PAYLOAD = new Uint8Array([
    YFY_SUB.CHECK_DEVICE,
    68,
    69,
    86,
    73,
    67,
    69
    // "DEVICE"
  ]);
  function buildCheckDeviceFrame() {
    return buildRaceFrame(RACE_CMD.YFY_VENDOR, CHECK_DEVICE_PAYLOAD);
  }
  function buildReadSettingsFrame() {
    return buildRaceFrame(
      RACE_CMD.YFY_VENDOR,
      new Uint8Array([YFY_SUB.GET_SETTINGS])
    );
  }
  function decodeAncMode(code) {
    return code === 2 ? "anc" : code === 3 ? "transparency" : code === 4 ? "adaptive" : "off";
  }
  function encodeAncMode(mode) {
    return mode === "anc" ? 2 : mode === "transparency" ? 3 : mode === "adaptive" ? 4 : 1;
  }
  function parseYfyCheckDevice(payload) {
    if (payload.length < 3 || payload[0] !== YFY_SUB.CHECK_DEVICE) return null;
    const projectId = payload[1];
    const flags1 = payload[2];
    const chipModel = payload.length > 5 ? payload[5] : 0;
    const caseVersion = payload.length > 6 ? payload[6] === 0 ? 1 : payload[6] : 1;
    const flags2 = payload.length > 7 ? payload[7] : 0;
    const hasExtendedFlags = payload.length > 7 && (projectId !== 0 || flags2 !== 0);
    return {
      projectId,
      chipModel,
      caseVersion,
      flags1,
      flags2,
      hasExtendedFlags,
      useNewProtocol: (flags1 & 128) === 128,
      isAirPodsMax: projectId === YFY_PROJECT_MAX_1MIC || projectId === YFY_PROJECT_MAX_2MIC,
      isAb157xAncScene: projectId === 145 || projectId === 146,
      heySiri: (flags1 & 1) === 1,
      batterySupported: (flags1 & 4) === 4,
      gameMode: (flags1 & 8) === 8,
      fiveTap: (flags1 & 16) === 16,
      windNoise: (flags1 & 32) === 32 && projectId !== 50,
      inEarDetection: (flags1 & 64) === 0,
      pressSensitivity: (flags2 & 1) === 1,
      pressTiming: (flags2 & 2) === 2,
      emp: (flags2 & 4) === 4,
      windSensitivity: (flags2 & 8) === 8,
      flyccPopup: (flags2 & 16) === 16,
      maxColorIsGen2: (flags2 & 64) === 64
    };
  }
  function parseYfyStatusEvent(payload) {
    if (payload.length < 3 || payload[0] !== YFY_SUB.STATUS) return null;
    if (payload[1] === 8 && payload[2] >= 1 && payload[2] <= 4) {
      return { ancMode: decodeAncMode(payload[2]) };
    }
    if (payload[1] === 7 && (payload[2] === 0 || payload[2] === 1)) {
      return { gameMode: payload[2] === 1 };
    }
    if (payload[1] === 9 && (payload[2] === 1 || payload[2] === 2)) {
      return { empEnabled: payload[2] === 1 };
    }
    if ((payload[1] === 0 || payload[1] === 5) && payload.length > 6) {
      const patch = {};
      if (payload[6] >= 1 && payload[6] <= 4) {
        patch.ancMode = decodeAncMode(payload[6]);
      }
      if (payload.length > 7 && (payload[7] === 0 || payload[7] === 1)) {
        patch.gameMode = payload[7] === 1;
      }
      return Object.keys(patch).length > 0 ? patch : null;
    }
    return null;
  }
  function decodeGyroCalNibble(n) {
    if (n === 1) return "pass";
    if (n === 2) return "fail";
    if (n === 3) return "disconnected";
    return "none";
  }
  function parseYfyGyroCalEvent(payload) {
    if (payload.length < 3 || payload[0] !== YFY_SUB.STATUS || payload[1] !== 2) {
      return null;
    }
    return {
      left: decodeGyroCalNibble(payload[2] >> 4 & 15),
      right: decodeGyroCalNibble(payload[2] & 15)
    };
  }
  function buildFindMeFrame(enable, target = "both", blink = false) {
    const targetByte = target === "left" ? 0 : target === "right" ? 1 : 2;
    const payload = new Uint8Array([
      blink ? 1 : 0,
      enable ? 1 : 0,
      targetByte
    ]);
    return buildRaceFrame(11265, payload);
  }
  function buildLegacyConfigFrame(rawSettings, settingId, value) {
    const payload = new Uint8Array(Math.max(38, rawSettings.length, settingId + 1));
    payload.set(rawSettings);
    payload[0] = YFY_SUB.SET_CONFIG_LEGACY;
    payload[settingId] = value & 255;
    return buildRaceFrame(RACE_CMD.YFY_VENDOR, payload);
  }
  function buildSetSettingFrame(settingId, value) {
    return buildRaceFrame(
      RACE_CMD.YFY_VENDOR,
      new Uint8Array([
        YFY_SUB.SET_SETTING,
        settingId & 255,
        0,
        0,
        value & 255,
        0
      ])
    );
  }
  function byteAt(buf, idx, fallback = 0) {
    if (idx >= buf.length) return fallback;
    const v = buf[idx];
    return v === 255 ? fallback : v;
  }
  function supports(buf, idx) {
    return buf.length > idx && buf[idx] !== 255;
  }
  function pressTiming(buf, capabilities) {
    const v = byteAt(buf, YFY_SETTING_ID.PRESS_TIMING, 17);
    const rawSupported = supports(buf, YFY_SETTING_ID.PRESS_TIMING);
    return {
      pressSpeed: Math.min(2, v & 15),
      holdDuration: Math.min(2, v >> 4),
      pressTimingSupported: capabilities?.hasExtendedFlags ? capabilities.pressTiming && rawSupported : rawSupported
    };
  }
  function parseYfySettings(payload, capabilities) {
    if (payload.length < 10 || payload[0] !== YFY_SUB.GET_SETTINGS) {
      return null;
    }
    const popupFlag = payload[YFY_SETTING_ID.POPUP_OFF];
    if (popupFlag !== 0 && popupFlag !== 1) {
      return null;
    }
    const ancCode = byteAt(payload, YFY_SETTING_ID.ANC_MODE, 1);
    const ancMode = decodeAncMode(ancCode);
    const htRaw = payload.length > YFY_SETTING_ID.SPATIAL_HEAD_TRACKING ? payload[YFY_SETTING_ID.SPATIAL_HEAD_TRACKING] : 0;
    const headTrackingSupported = htRaw !== 0 && htRaw !== 255;
    const htCode = byteAt(payload, YFY_SETTING_ID.SPATIAL_HEAD_TRACKING, 1);
    const headTracking = htCode === 2 ? "head-tracked" : htCode === 3 ? "fixed" : "off";
    const eqByte = payload.length > 10 ? payload[10] : 0;
    const eqPresetCount = (eqByte & 240) >> 4 || 3;
    const eqPresetIndex = eqByte & 15;
    const headGesturesRaw = byteAt(payload, YFY_SETTING_ID.HEAD_GESTURES, 0);
    const empStart = payload[YFY_SETTING_ID.EMP_MULTIPOINT];
    const empSwitchSupported = empStart === 1 || empStart === 2;
    const empModeByte = payload[YFY_SETTING_ID.EMP_MODE];
    const empModeRawSupported = empModeByte === 0 || empModeByte === 1;
    const empModeSupported = capabilities?.hasExtendedFlags ? capabilities.emp && empModeRawSupported : empModeRawSupported;
    const convByte = byteAt(payload, YFY_SETTING_ID.CONVERSATION_AWARENESS, 2);
    const isAirPodsMax = Boolean(capabilities?.isAirPodsMax);
    const inEarSensRawL = supports(payload, YFY_SETTING_ID.IN_EAR_SENSITIVITY_L);
    const inEarSensRawR = supports(payload, YFY_SETTING_ID.IN_EAR_SENSITIVITY_R);
    const inEarSensitivitySupported = isAirPodsMax ? inEarSensRawL : inEarSensRawL && inEarSensRawR;
    const pressSensRaw = supports(payload, YFY_SETTING_ID.PRESS_SENSITIVITY_L) && supports(payload, YFY_SETTING_ID.PRESS_SENSITIVITY_R);
    const windSensRaw = supports(payload, YFY_SETTING_ID.WIND_NOISE_SENSITIVITY);
    const maxColorIsGen2 = Boolean(capabilities?.maxColorIsGen2);
    const maxColorLimit = maxColorIsGen2 ? MAX2_COLOR_LABELS.length - 1 : MAX_COLOR_LABELS.length - 1;
    const maxColorRaw = byteAt(payload, YFY_SETTING_ID.MAX_COLOR, 0);
    const customEqCount = byteAt(payload, YFY_SETTING_ID.EXTENDED_FLAGS, 0);
    return {
      raw: payload.slice(),
      popupEnabled: popupFlag === 0,
      inEarDetection: byteAt(payload, YFY_SETTING_ID.IN_EAR_DETECTION) === 1,
      inEarDetectionSupported: capabilities ? capabilities.inEarDetection && supports(payload, YFY_SETTING_ID.IN_EAR_DETECTION) : supports(payload, YFY_SETTING_ID.IN_EAR_DETECTION),
      heySiri: byteAt(payload, YFY_SETTING_ID.HEY_SIRI) === 1,
      heySiriSupported: capabilities ? capabilities.heySiri && supports(payload, YFY_SETTING_ID.HEY_SIRI) : supports(payload, YFY_SETTING_ID.HEY_SIRI),
      doubleTapL: byteAt(payload, 4, 2),
      doubleTapR: byteAt(payload, 5, 1),
      pressL: byteAt(payload, 6, 2),
      pressR: byteAt(payload, 7, 2),
      tripleTapL: byteAt(payload, 12, 1),
      tripleTapR: byteAt(payload, 13, 1),
      fiveTapL: byteAt(payload, 14, 1),
      fiveTapR: byteAt(payload, 15, 1),
      fiveTapSupported: capabilities ? capabilities.fiveTap && supports(payload, 14) && supports(payload, 15) : supports(payload, 14) && supports(payload, 15),
      ancMode,
      ancFilter: Math.max(
        1,
        Math.min(3, byteAt(payload, YFY_SETTING_ID.ANC_FILTER, 1))
      ),
      eqPresetIndex,
      eqPresetCount,
      gameMode: byteAt(payload, YFY_SETTING_ID.GAME_MODE) === 1,
      gameModeSupported: capabilities ? capabilities.gameMode && supports(payload, YFY_SETTING_ID.GAME_MODE) : supports(payload, YFY_SETTING_ID.GAME_MODE),
      windNoiseReduction: byteAt(payload, YFY_SETTING_ID.WIND_NOISE) === 1,
      windNoiseSupported: capabilities ? capabilities.windNoise && supports(payload, YFY_SETTING_ID.WIND_NOISE) : supports(payload, YFY_SETTING_ID.WIND_NOISE),
      pressSensitivityL: byteAt(
        payload,
        YFY_SETTING_ID.PRESS_SENSITIVITY_L,
        PRESS_SENSITIVITY_DEFAULT
      ),
      pressSensitivityR: byteAt(
        payload,
        YFY_SETTING_ID.PRESS_SENSITIVITY_R,
        PRESS_SENSITIVITY_DEFAULT
      ),
      pressSensitivitySupported: capabilities?.hasExtendedFlags ? capabilities.pressSensitivity && pressSensRaw : pressSensRaw,
      headTracking,
      headTrackingSupported,
      empEnabled: empSwitchSupported ? empStart === 1 : null,
      empSwitchSupported,
      empModeSupported,
      empMode: empModeByte === 1 ? "normal" : "smart",
      caseChime: byteAt(payload, YFY_SETTING_ID.CASE_CHIME) === 1,
      caseChimeSupported: supports(payload, YFY_SETTING_ID.CASE_CHIME),
      digitalCrown: byteAt(payload, YFY_SETTING_ID.DIGITAL_CROWN, 0) === 1 ? 1 : 0,
      digitalCrownSupported: isAirPodsMax && supports(payload, YFY_SETTING_ID.DIGITAL_CROWN),
      ancButton: Math.min(3, byteAt(payload, YFY_SETTING_ID.ANC_BUTTON, 0)),
      ancButtonSupported: isAirPodsMax && supports(payload, YFY_SETTING_ID.ANC_BUTTON),
      endCall: byteAt(payload, YFY_SETTING_ID.END_CALL, 0) === 1 ? 1 : 0,
      endCallSupported: supports(payload, YFY_SETTING_ID.END_CALL),
      maxColor: maxColorRaw > maxColorLimit ? 0 : maxColorRaw,
      maxColorSupported: supports(payload, YFY_SETTING_ID.MAX_COLOR) && capabilities?.projectId !== YFY_PROJECT_MAX_2MIC,
      maxColorIsGen2,
      isAirPodsMax,
      // FlyCC SettingFragment.java:4534/4549 checks != 0 (not strictly === 1).
      adaptiveAnc: byteAt(payload, YFY_SETTING_ID.ADAPTIVE_ANC) !== 0,
      adaptiveAncSupported: supports(payload, YFY_SETTING_ID.ADAPTIVE_ANC),
      vividTransparency: byteAt(payload, YFY_SETTING_ID.VIVID_TRANSPARENCY) !== 0,
      vividTransparencySupported: supports(payload, YFY_SETTING_ID.VIVID_TRANSPARENCY),
      inEarSensitivityL: Math.min(
        100,
        byteAt(payload, YFY_SETTING_ID.IN_EAR_SENSITIVITY_L, IN_EAR_SENSITIVITY_DEFAULT)
      ),
      inEarSensitivityR: Math.min(
        100,
        byteAt(payload, YFY_SETTING_ID.IN_EAR_SENSITIVITY_R, IN_EAR_SENSITIVITY_DEFAULT)
      ),
      inEarSensitivitySupported,
      conversationAwareness: convByte === 1,
      conversationAwarenessSupported: supports(payload, YFY_SETTING_ID.CONVERSATION_AWARENESS),
      headGestures: (headGesturesRaw & 16) === 16,
      headGesturesSupported: supports(payload, YFY_SETTING_ID.HEAD_GESTURES),
      headGesturesRaw,
      leftRightAdapt: (byteAt(payload, YFY_SETTING_ID.LEFT_RIGHT_ADAPT) & 1) === 1,
      leftRightAdaptSupported: supports(payload, YFY_SETTING_ID.LEFT_RIGHT_ADAPT),
      customEqCount,
      extendedFlagsRaw: customEqCount,
      ...pressTiming(payload, capabilities),
      windSensitivity: Math.min(2, byteAt(payload, YFY_SETTING_ID.WIND_NOISE_SENSITIVITY, 1)),
      windSensitivitySupported: capabilities?.hasExtendedFlags ? capabilities.windSensitivity && windSensRaw : windSensRaw,
      touchWhileWorn: byteAt(payload, YFY_SETTING_ID.TOUCH_WHILE_WORN) === 1,
      touchWhileWornSupported: supports(payload, YFY_SETTING_ID.TOUCH_WHILE_WORN),
      headGestureAcceptShake: (headGesturesRaw & 15) === 1
    };
  }
  function decodeAscii2(bytes) {
    if (!bytes || bytes.length === 0) return null;
    let end = bytes.length;
    while (end > 0 && bytes[end - 1] === 0) end--;
    if (end === 0) return null;
    let s = "";
    for (let i = 0; i < end; i++) {
      const b = bytes[i];
      if (b >= 32 && b < 127) s += String.fromCharCode(b);
    }
    return s.trim() || null;
  }
  var NAME_KEYS = [YFY_NVKEY.BT_DEVICE_NAME, YFY_NVKEY.BT_LE_NAME, YFY_NVKEY.APPLE_NAME];
  function decodeName(bytes) {
    if (!bytes?.length) return null;
    return new TextDecoder().decode(bytes).replace(/\0+$/, "").trim() || null;
  }
  var YfyDevice = class {
    constructor(race2) {
      this.race = race2;
    }
    requiresAppleName = false;
    verifiedYfy = false;
    /** FlyCC SettingFragment: USE_NEW_PROTOCAL = (checkDevice[2] & 0x80) === 0x80. */
    useNewProtocol = true;
    lastRawSettings = null;
    _capabilities = null;
    lastFirmwareVersion = null;
    lastPeer = null;
    get isVerifiedYfy() {
      return this.verifiedYfy;
    }
    get capabilities() {
      return this._capabilities;
    }
    /**
     * Perform YFY handshake + compatibility gate and load full device state.
     */
    async handshakeAndRead() {
      const initialBattery = await this.checkBattery();
      const settings = await this.readSettings();
      if (!settings) {
        this.verifiedYfy = false;
        throw new Error(
          "This device did not answer the YFY settings channel (0x2100/0x0A). Only YFY / TigerBuilder Airoha units are supported here \u2014 nothing was modified."
        );
      }
      this.verifiedYfy = true;
      const fwRaw = await this.safeReadNvkey(YFY_NVKEY.FW_VERSION);
      const modelRaw = await this.safeReadNvkey(YFY_NVKEY.MODEL_NUMBER);
      const btNameRaw = await this.safeReadNvkey(YFY_NVKEY.BT_DEVICE_NAME);
      const leNameRaw = await this.safeReadNvkey(YFY_NVKEY.BT_LE_NAME);
      const appleNameRaw = await this.safeReadNvkey(YFY_NVKEY.APPLE_NAME);
      const names = [btNameRaw, leNameRaw, appleNameRaw].map(decodeName).filter(Boolean);
      const serialRaw = await this.safeReadNvkey(YFY_NVKEY.SERIAL_MAIN);
      const leftRaw = await this.safeReadNvkey(YFY_NVKEY.SERIAL_LEFT);
      const rightRaw = await this.safeReadNvkey(YFY_NVKEY.SERIAL_RIGHT);
      const sdkVersion = await this.race.getSdkVersion();
      const buildInfo = await this.race.getBuildInfo();
      const peer = await this.race.getPeerDestination(1800);
      const battery = initialBattery ?? await readRoleBatteries(this.race);
      const resolvedSettings = settings;
      const firmwareVersion = decodeAscii2(fwRaw);
      this.lastFirmwareVersion = firmwareVersion;
      this.lastPeer = peer;
      this.requiresAppleName = /865\.10\b/.test(firmwareVersion ?? "") || !!appleNameRaw?.length;
      if (peer && this.requiresAppleName) {
        for (const key of NAME_KEYS) {
          const value = await this.race.readPeerNvkey(key, peer).catch(() => null);
          if (!value) break;
          const name = decodeName(value);
          if (name) names.push(name);
        }
      }
      const isUnpatched86510 = Boolean(
        firmwareVersion && /865\.10\b/i.test(firmwareVersion) && !/patch|ultra|arcade|pro\b/i.test(firmwareVersion)
      );
      return {
        settings: resolvedSettings,
        info: {
          compatible: true,
          firmwareVersion,
          sdkVersion,
          buildInfo,
          modelNumber: decodeAscii2(modelRaw),
          bluetoothName: decodeName(btNameRaw) ?? names[0] ?? null,
          nameMismatch: new Set(names).size > 1,
          serial: decodeAscii2(serialRaw),
          serialLeft: decodeAscii2(leftRaw),
          serialRight: decodeAscii2(rightRaw),
          ...battery,
          peer,
          isUnpatched86510
        }
      };
    }
    async safeReadNvkey(nvkey) {
      try {
        return await this.race.readNvkey(nvkey, 1200);
      } catch {
        return null;
      }
    }
    async readSettings() {
      try {
        const resp = await this.race.request(
          buildReadSettingsFrame(),
          (f) => f.cmd === RACE_CMD.YFY_VENDOR && f.type === RACE_TYPE_RESPONSE && f.payload.length > 0 && f.payload[0] === YFY_SUB.GET_SETTINGS,
          2e3
        );
        const parsed = parseYfySettings(resp.payload, this._capabilities);
        if (parsed) this.lastRawSettings = parsed.raw.slice();
        return parsed;
      } catch {
        return null;
      }
    }
    async checkBattery() {
      try {
        const chk = await this.race.request(
          buildCheckDeviceFrame(),
          (f) => f.cmd === RACE_CMD.YFY_VENDOR && f.payload[0] === YFY_SUB.CHECK_DEVICE,
          1500
        );
        const caps = parseYfyCheckDevice(chk.payload);
        if (caps) {
          this._capabilities = caps;
          this.useNewProtocol = caps.useNewProtocol;
        }
        return parseYfyBattery(chk.payload);
      } catch {
        return null;
      }
    }
    async readBatterySnapshot() {
      return await this.checkBattery() ?? readRoleBatteries(this.race);
    }
    async readBattery() {
      const snapshot = await this.readBatterySnapshot();
      return { agent: snapshot.batteryAgent, partner: snapshot.batteryPartner };
    }
    /** Listen for events already emitted by the buds. No wakeups or polling. */
    onBattery(callback) {
      return this.race.onFrame((frame) => {
        const reading = batteryEvent(frame);
        if (reading) callback(reading);
      });
    }
    /** Listen for unsolicited 0x2100/0x0D status notifications (ANC mode, game mode, EMP). */
    onStatus(callback) {
      return this.race.onFrame((frame) => {
        if (frame.cmd !== RACE_CMD.YFY_VENDOR) return;
        const patch = parseYfyStatusEvent(frame.payload);
        if (patch) callback(patch);
      });
    }
    /** Listen for unsolicited 0x2100/0x0D subtype 0x02 gyro calibration status events. */
    onGyroCalibration(callback) {
      return this.race.onFrame((frame) => {
        if (frame.cmd !== RACE_CMD.YFY_VENDOR) return;
        const status = parseYfyGyroCalEvent(frame.payload);
        if (status) callback(status);
      });
    }
    assertVerified() {
      if (!this.verifiedYfy) {
        throw new Error(
          "Refusing to write before YFY compatibility gate passes."
        );
      }
    }
    async sendSettingCommand(settingId, value) {
      if (this.useNewProtocol || !this.lastRawSettings) {
        await this.race.request(
          buildSetSettingFrame(settingId, value),
          (f) => f.cmd === RACE_CMD.YFY_VENDOR && f.type === RACE_TYPE_RESPONSE && f.payload.length >= 1 && f.payload[0] === YFY_SUB.SET_SETTING,
          2e3
        );
        return;
      }
      try {
        await this.race.request(
          buildLegacyConfigFrame(this.lastRawSettings, settingId, value),
          (f) => f.cmd === RACE_CMD.YFY_VENDOR && f.type === RACE_TYPE_RESPONSE && f.payload.length >= 1 && f.payload[0] === YFY_SUB.SET_CONFIG_LEGACY,
          1500
        );
      } catch {
        await this.race.request(
          buildSetSettingFrame(settingId, value),
          (f) => f.cmd === RACE_CMD.YFY_VENDOR && f.type === RACE_TYPE_RESPONSE && f.payload.length >= 1 && f.payload[0] === YFY_SUB.SET_SETTING,
          2e3
        );
        this.useNewProtocol = true;
      }
    }
    async setSetting(settingId, value) {
      this.assertVerified();
      await this.sendSettingCommand(settingId, value);
      await new Promise((r) => setTimeout(r, 80));
      const refreshed = await this.readSettings();
      if (!refreshed) {
        throw new Error("Could not read back updated settings from earbuds.");
      }
      return refreshed;
    }
    async setPopup(enabled) {
      const settings = await this.setSetting(
        YFY_SETTING_ID.POPUP_OFF,
        enabled ? 0 : 1
      );
      return { settings, confirmed: settings.popupEnabled === enabled };
    }
    async setAncMode(mode) {
      this.assertVerified();
      const code = encodeAncMode(mode);
      let pushedMode = null;
      const unsub = this.onStatus((patch) => {
        if (patch.ancMode) pushedMode = patch.ancMode;
      });
      try {
        await this.sendSettingCommand(YFY_SETTING_ID.ANC_MODE, code);
        for (const delayMs of [120, 260, 380]) {
          await new Promise((r) => setTimeout(r, delayMs));
          const refreshed = await this.readSettings();
          if (!refreshed) continue;
          if (refreshed.ancMode === mode) return refreshed;
          if (pushedMode === mode) {
            return { ...refreshed, ancMode: mode };
          }
        }
        const finalRead = await this.readSettings();
        if (!finalRead) {
          throw new Error("Could not read back updated settings from earbuds.");
        }
        return pushedMode === mode ? { ...finalRead, ancMode: mode } : finalRead;
      } finally {
        unsub();
      }
    }
    /** Configure only the controls this build exposes. Apple routing is independent. */
    async configureSmartSwitching() {
      this.assertVerified();
      let current = await this.readSettings();
      if (!current?.empModeSupported) throw new Error("Smart switching mode is unavailable.");
      if (current.empSwitchSupported && current.empEnabled === false) {
        current = await this.setEmpMultipoint(true);
      }
      if (!current.empModeSupported || current.empMode !== "smart") {
        current = await this.setEmpMode("smart");
      }
      if (current.empEnabled === false) throw new Error("The earbuds still report multipoint off.");
      return current;
    }
    async setEmpMultipoint(enabled) {
      this.assertVerified();
      if (!(await this.readSettings())?.empSwitchSupported) {
        throw new Error("This firmware does not expose a multipoint switch.");
      }
      const result = await this.setSetting(YFY_SETTING_ID.EMP_MULTIPOINT, enabled ? 1 : 2);
      if (!result.empSwitchSupported || result.empEnabled !== enabled) {
        throw new Error("The earbuds did not confirm the multipoint change.");
      }
      return result;
    }
    async setEmpMode(mode) {
      this.assertVerified();
      if (!(await this.readSettings())?.empModeSupported) {
        throw new Error("Switching mode unavailable.");
      }
      const result = await this.setSetting(YFY_SETTING_ID.EMP_MODE, mode === "normal" ? 1 : 0);
      if (!result.empModeSupported || result.empMode !== mode) {
        throw new Error("The earbuds did not confirm the switching mode.");
      }
      return result;
    }
    async setHeadTracking(mode) {
      const code = mode === "head-tracked" ? 2 : mode === "fixed" ? 3 : 1;
      return this.setSetting(YFY_SETTING_ID.SPATIAL_HEAD_TRACKING, code);
    }
    async setHeadGestures(enabled, currentRaw) {
      const next = enabled ? currentRaw | 16 : currentRaw & ~16;
      return this.setSetting(YFY_SETTING_ID.HEAD_GESTURES, next);
    }
    /** FlyCC writes both nibbles of setting 19 together. */
    async setPressTiming(speed, hold) {
      const v = (Math.max(0, Math.min(2, hold)) << 4 | Math.max(0, Math.min(2, speed))) & 255;
      return this.setSetting(YFY_SETTING_ID.PRESS_TIMING, v);
    }
    async setWindSensitivity(level) {
      return this.setSetting(YFY_SETTING_ID.WIND_NOISE_SENSITIVITY, Math.max(0, Math.min(2, level)));
    }
    async setAncFilter(filter) {
      return this.setSetting(YFY_SETTING_ID.ANC_FILTER, filter);
    }
    async setTouchWhileWorn(enabled) {
      return this.setSetting(YFY_SETTING_ID.TOUCH_WHILE_WORN, enabled ? 1 : 0);
    }
    /** Keeps the 0x10 "gestures on" bit; low nibble picks which motion accepts. */
    async setHeadGestureAccept(shake, currentRaw) {
      return this.setSetting(YFY_SETTING_ID.HEAD_GESTURES, currentRaw & 240 | (shake ? 1 : 0));
    }
    /** Re-zero the head-tracking gyros (FlyCC "Gyro calibration"). Keep the buds still. */
    async calibrateGyro() {
      return this.setSetting(YFY_SETTING_ID.GYRO_CALIBRATE, 0);
    }
    /** Sync the gyro calibration between both buds (FlyCC "Synchronize"). */
    async syncGyro() {
      return this.setSetting(YFY_SETTING_ID.GYRO_SYNC, 0);
    }
    async setConversationAwareness(enabled) {
      return this.setSetting(
        YFY_SETTING_ID.CONVERSATION_AWARENESS,
        enabled ? 1 : 2
      );
    }
    async setInEarDetection(enabled) {
      return this.setSetting(YFY_SETTING_ID.IN_EAR_DETECTION, enabled ? 1 : 0);
    }
    async setHeySiri(enabled) {
      return this.setSetting(YFY_SETTING_ID.HEY_SIRI, enabled ? 1 : 0);
    }
    async setGameMode(enabled) {
      return this.setSetting(YFY_SETTING_ID.GAME_MODE, enabled ? 1 : 0);
    }
    async setWindNoiseReduction(enabled) {
      return this.setSetting(YFY_SETTING_ID.WIND_NOISE, enabled ? 1 : 0);
    }
    async setCaseChime(enabled) {
      return this.setSetting(YFY_SETTING_ID.CASE_CHIME, enabled ? 1 : 0);
    }
    async setAdaptiveAnc(enabled) {
      return this.setSetting(YFY_SETTING_ID.ADAPTIVE_ANC, enabled ? 1 : 0);
    }
    async setVividTransparency(enabled) {
      return this.setSetting(YFY_SETTING_ID.VIVID_TRANSPARENCY, enabled ? 1 : 0);
    }
    /** Setting 17 (L) / 18 (R): Stem squeeze sensitivity (0–100%, FlyCC default reset 75%). */
    async setPressSensitivity(side, percent) {
      const clamped = Math.max(0, Math.min(100, Math.round(percent)));
      const id = side === "L" ? YFY_SETTING_ID.PRESS_SENSITIVITY_L : YFY_SETTING_ID.PRESS_SENSITIVITY_R;
      return this.setSetting(id, clamped);
    }
    async resetPressSensitivity(side = "both") {
      if (side === "both") {
        await this.setPressSensitivity("L", PRESS_SENSITIVITY_DEFAULT);
        return this.setPressSensitivity("R", PRESS_SENSITIVITY_DEFAULT);
      }
      return this.setPressSensitivity(side, PRESS_SENSITIVITY_DEFAULT);
    }
    /** Setting 31 (L) / 32 (R): In-Ear Detection sensitivity (0–100%, FlyCC default reset 40%). */
    async setInEarSensitivity(side, percent) {
      const clamped = Math.max(0, Math.min(100, Math.round(percent)));
      const id = side === "L" ? YFY_SETTING_ID.IN_EAR_SENSITIVITY_L : YFY_SETTING_ID.IN_EAR_SENSITIVITY_R;
      return this.setSetting(id, clamped);
    }
    async resetInEarSensitivity(side = "both") {
      if (side === "both") {
        await this.setInEarSensitivity("L", IN_EAR_SENSITIVITY_DEFAULT);
        return this.setInEarSensitivity("R", IN_EAR_SENSITIVITY_DEFAULT);
      }
      return this.setInEarSensitivity(side, IN_EAR_SENSITIVITY_DEFAULT);
    }
    /** Setting 26 (Call Control): 0 = Press Once (Click), 1 = Press Twice (Double click). */
    async setEndCall(mode) {
      return this.setSetting(YFY_SETTING_ID.END_CALL, mode === 1 ? 1 : 0);
    }
    /** Setting 24 (AirPods Max): 0 = Back to Front, 1 = Front to Back. */
    async setDigitalCrown(direction) {
      return this.setSetting(YFY_SETTING_ID.DIGITAL_CROWN, direction === 1 ? 1 : 0);
    }
    /** Setting 25 (AirPods Max): 0..3 ANC button cycle mode. */
    async setAncButton(mode) {
      const clamped = Math.max(0, Math.min(3, Math.round(mode)));
      return this.setSetting(YFY_SETTING_ID.ANC_BUTTON, clamped);
    }
    /** Setting 27 (AirPods Max): Headset color / theme index. */
    async setMaxColor(index) {
      const max = this._capabilities?.maxColorIsGen2 ? MAX2_COLOR_LABELS.length - 1 : MAX_COLOR_LABELS.length - 1;
      const clamped = Math.max(0, Math.min(max, Math.round(index)));
      return this.setSetting(YFY_SETTING_ID.MAX_COLOR, clamped);
    }
    /**
     * Setting 35 (Left/Right Ear Adapt):
     * Verified from FlyCC SettingFragment.java:760-775:
     *   bit 0 (0x01) = enabled (1) / disabled (0)
     *   bit 1 (0x02) = non-Chinese voice prompt flag (set when !isChinese()).
     */
    async setLeftRightAdapt(enabled, englishPrompt = true) {
      const val = (enabled ? 1 : 0) | (englishPrompt ? 2 : 0);
      return this.setSetting(YFY_SETTING_ID.LEFT_RIGHT_ADAPT, val);
    }
    async setEqPreset(index) {
      return this.setSetting(YFY_SETTING_ID.EQ_PRESET, index & 15);
    }
    /**
     * Write the main serial number (NVKEY 0xFB01) to BOTH earbuds (agent + peer relay)
     * and read back to verify. Always gated behind YFY compatibility check.
     */
    async setSerial(rawSerial) {
      this.assertVerified();
      const clean = rawSerial.trim();
      if (!clean || clean.length > SERIAL_MAX_LEN || !/^[\x20-\x7e]+$/.test(clean)) {
        throw new Error(
          `Serial must be printable ASCII (1\u2013${SERIAL_MAX_LEN} characters).`
        );
      }
      const bytes = new TextEncoder().encode(clean);
      const peer = await this.race.getPeerDestination();
      const ok = await this.race.writeNvkey(YFY_NVKEY.SERIAL_MAIN, bytes);
      if (!ok) {
        throw new Error("The earbuds rejected the serial write.");
      }
      let syncedBothBuds = false;
      if (peer) {
        const inner = buildWriteNvkeyFrame(YFY_NVKEY.SERIAL_MAIN, bytes);
        try {
          await this.race.relayFrame(inner, peer, RACE_CMD.NVKEY_WRITE, 2e3);
          syncedBothBuds = true;
        } catch {
          syncedBothBuds = false;
        }
      }
      const readBack = decodeAscii2(
        await this.safeReadNvkey(YFY_NVKEY.SERIAL_MAIN)
      );
      if (readBack !== clean) {
        throw new Error(
          `Read-back mismatch: expected "${clean}", got "${readBack ?? "empty"}".`
        );
      }
      return { serial: readBack, syncedBothBuds };
    }
    /**
     * Read or write an arbitrary YFY / Airoha NVKEY (advanced / experimental flag lab).
     */
    async readCustomNvkey(nvkey) {
      this.assertVerified();
      return this.race.readNvkey(nvkey);
    }
    async writeCustomNvkey(nvkey, value, relayToPeer = true) {
      this.assertVerified();
      const ok = await this.race.writeNvkey(nvkey, value);
      if (!ok) return false;
      if (relayToPeer) {
        const peer = await this.race.getPeerDestination();
        if (peer) {
          await this.race.relayFrame(
            buildWriteNvkeyFrame(nvkey, value),
            peer,
            RACE_CMD.NVKEY_WRITE,
            2e3
          );
        }
      }
      return true;
    }
    /**
     * Trigger the Find My Earbuds alert chime (`RACE_FIND_ME = 0x2C01`: [blink, ring, target]).
     * Target mapping verified from FlyCC `AB158xDeviceControl.doSetFindMyBuds` & `MmiStageFindMe`:
     *   0 = left, 1 = right, 2 = both.
     */
    async triggerFindMe(enable, target = "both", blink = false) {
      this.assertVerified();
      await this.race.sendRaw(buildFindMeFrame(enable, target, blink));
    }
    /** Read both copies before writing. Older models may lack optional name records. */
    async readNameRecords() {
      this.assertVerified();
      let peer = await this.race.getPeerDestination();
      for (let retry = 0; !peer && retry < 2; retry++) {
        await new Promise((resolve) => setTimeout(resolve, 200));
        peer = await this.race.getPeerDestination();
      }
      if (!peer) throw new Error("Both earbuds must be connected to verify the name.");
      const records = [];
      for (const key of NAME_KEYS) {
        const agent = await this.race.readNvkey(key);
        const partner = await this.race.readPeerNvkey(key, peer);
        if (!agent || !partner) throw new Error("Incomplete name response from the earbuds.");
        if (!agent.length && !partner.length && key !== YFY_NVKEY.BT_DEVICE_NAME && !this.requiresAppleName) continue;
        records.push({ key, agent: decodeName(agent), partner: decodeName(partner) });
      }
      return { peer, records };
    }
    async setBluetoothName(name) {
      this.assertVerified();
      const clean = name.trim();
      const bytes = new TextEncoder().encode(clean);
      if (!bytes.length || bytes.length > 32 || clean.includes("\0")) {
        throw new Error("Device name must be 1\u201332 UTF-8 bytes with no null characters.");
      }
      const { peer, records } = await this.readNameRecords();
      for (const { key, agent, partner } of records) {
        if (agent !== clean && !await this.race.writeNvkey(key, bytes)) {
          throw new Error("Primary earbud rejected the name.");
        }
        if (partner !== clean) {
          await this.race.relayFrame(buildWriteNvkeyFrame(key, bytes), peer, RACE_CMD.NVKEY_WRITE);
        }
      }
      for (const { key } of records) {
        const agent = decodeName(await this.race.readNvkey(key));
        const partner = decodeName(await this.race.readPeerNvkey(key, peer));
        if (agent !== clean || partner !== clean) {
          throw new Error(`Name verification failed on the ${agent !== clean ? "primary" : "partner"} earbud (0x${key.toString(16)}).`);
        }
      }
      return true;
    }
    /**
     * Read-only cryptographic verification of the active firmware installed in flash
     * via `RACE 0x0431` (CM4 + ROFS partitions, plus optional partner bud sync check).
     */
    async verifyInstalledFirmware(options = {}) {
      return verifyInstalledFirmware(this.race, {
        firmwareVersion: options.firmwareVersion !== void 0 ? options.firmwareVersion : this.lastFirmwareVersion ?? void 0,
        peer: options.peer !== void 0 ? options.peer : this.lastPeer ?? void 0,
        ...options
      });
    }
  };

  // src/lib/peq.ts
  var DEFAULT_FREQUENCIES = [
    32,
    64,
    125,
    250,
    500,
    1e3,
    2e3,
    4e3,
    8e3,
    16e3
  ];
  var CURATED_PRESETS = [
    {
      id: "flat",
      name: "Flat",
      description: "Neutral reference with 0 dB across all 10 bands",
      gains: [0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
    },
    {
      id: "airpods-target",
      name: "Pro 3 Balanced",
      description: "Tight sub-bass, clean mids, smooth upper treble",
      gains: [2, 1.5, 0.5, -1, -0.5, 0.5, 1.5, 1, 0.5, 1]
    },
    {
      id: "bass-boost",
      name: "Deep Bass",
      description: "Punchy low end without muddying vocals",
      gains: [5.5, 4.5, 2.5, 0, -1, 0, 0.5, 1, 1, 0.5]
    },
    {
      id: "vocal",
      name: "Vocal Clarity",
      description: "Forward voices and podcasts, reduced boominess",
      gains: [-2, -1.5, -0.5, 0.5, 2, 3, 3.5, 2, 0.5, 0]
    },
    {
      id: "v-shape",
      name: "Energetic V",
      description: "Lively lows and crisp sparkling highs",
      gains: [4.5, 3.5, 1.5, -1.5, -2, -1, 1.5, 3, 4, 3]
    },
    {
      id: "treble-smooth",
      name: "Warm & Smooth",
      description: "Tames harsh sibilance for long listening sessions",
      gains: [1.5, 2, 1.5, 1, 0, -0.5, -1.5, -2.5, -2, -1.5]
    }
  ];
  function createDefaultBands(gains = CURATED_PRESETS[0].gains) {
    return DEFAULT_FREQUENCIES.map((freq, idx) => ({
      freq,
      gain: gains[idx] ?? 0,
      q: idx === 0 || idx === 9 ? 1 : 1.41,
      type: "peaking",
      enabled: true
    }));
  }
  function designBiquad(band, sampleRate) {
    if (!band.enabled || Math.abs(band.gain) < 1e-3) {
      return { b0: 1, b1: 0, b2: 0, a1: 0, a2: 0 };
    }
    const freq = Math.max(10, Math.min(sampleRate * 0.45, band.freq));
    const q = Math.max(0.1, Math.min(20, band.q));
    const w0 = 2 * Math.PI * freq / sampleRate;
    const cosW0 = Math.cos(w0);
    const sinW0 = Math.sin(w0);
    const A = Math.pow(10, band.gain / 40);
    const alpha = sinW0 / (2 * q);
    let b0;
    let b1;
    let b2;
    let a0;
    let a1;
    let a2;
    if (band.type === "lowshelf") {
      const twoSqrtAAlpha = 2 * Math.sqrt(A) * alpha;
      b0 = A * (A + 1 - (A - 1) * cosW0 + twoSqrtAAlpha);
      b1 = 2 * A * (A - 1 - (A + 1) * cosW0);
      b2 = A * (A + 1 - (A - 1) * cosW0 - twoSqrtAAlpha);
      a0 = A + 1 + (A - 1) * cosW0 + twoSqrtAAlpha;
      a1 = -2 * (A - 1 + (A + 1) * cosW0);
      a2 = A + 1 + (A - 1) * cosW0 - twoSqrtAAlpha;
    } else if (band.type === "highshelf") {
      const twoSqrtAAlpha = 2 * Math.sqrt(A) * alpha;
      b0 = A * (A + 1 + (A - 1) * cosW0 + twoSqrtAAlpha);
      b1 = -2 * A * (A - 1 + (A + 1) * cosW0);
      b2 = A * (A + 1 + (A - 1) * cosW0 - twoSqrtAAlpha);
      a0 = A + 1 - (A - 1) * cosW0 + twoSqrtAAlpha;
      a1 = 2 * (A - 1 - (A + 1) * cosW0);
      a2 = A + 1 - (A - 1) * cosW0 - twoSqrtAAlpha;
    } else {
      b0 = 1 + alpha * A;
      b1 = -2 * cosW0;
      b2 = 1 - alpha * A;
      a0 = 1 + alpha / A;
      a1 = -2 * cosW0;
      a2 = 1 - alpha / A;
    }
    return {
      b0: b0 / a0,
      b1: b1 / a0,
      b2: b2 / a0,
      a1: a1 / a0,
      a2: a2 / a0
    };
  }
  function toFixed32(val, fracBits) {
    const scaled = Math.trunc(val * Math.pow(2, fracBits));
    return Math.max(-2147483648, Math.min(2147483647, scaled)) | 0;
  }
  function packAirohaCoefShorts(bands2, sampleRate, masterGainDb) {
    const active = bands2.filter((b) => b.enabled);
    const count = active.length;
    const shortCount = count * 10 + 3;
    const out = new Uint8Array(shortCount * 2);
    const dv = new DataView(out.buffer);
    let rescaleDb = masterGainDb;
    if (rescaleDb === void 0) {
      const maxBoost = Math.max(0, ...active.map((b) => b.gain));
      rescaleDb = maxBoost > 0 ? -Math.min(maxBoost, 12) : 0;
    }
    const linearGain = Math.pow(10, rescaleDb / 20);
    let pos = 0;
    const writeShort = (s) => {
      dv.setInt16(pos, s, true);
      pos += 2;
    };
    const writeFixed32AsHiLo = (fixed) => {
      const hi = fixed >> 16 & 65535;
      const lo = fixed & 65535;
      writeShort(hi > 32767 ? hi - 65536 : hi);
      writeShort(lo > 32767 ? lo - 65536 : lo);
    };
    writeShort(count);
    for (const band of active) {
      const bq = designBiquad(band, sampleRate);
      writeFixed32AsHiLo(toFixed32(bq.b0, 31));
      writeFixed32AsHiLo(toFixed32(bq.b1, 30));
      writeFixed32AsHiLo(toFixed32(bq.b2, 31));
      writeFixed32AsHiLo(toFixed32(-bq.a1, 30));
      writeFixed32AsHiLo(toFixed32(-bq.a2, 31));
    }
    writeFixed32AsHiLo(toFixed32(linearGain, 26));
    return out;
  }
  var RATE_TABLE = [
    { id: 1, hz: 44100 },
    // Rate.R441
    { id: 2, hz: 48e3 }
    // Rate.R48
  ];
  function buildRealtimePeqFrame(bands2, masterGainDb) {
    const rateBlocks = RATE_TABLE.map(({ id, hz }) => {
      const coefBytes = packAirohaCoefShorts(bands2, hz, masterGainDb);
      const shortCount = coefBytes.length / 2;
      const block = new Uint8Array(4 + coefBytes.length);
      const dv2 = new DataView(block.buffer);
      dv2.setUint16(0, id, true);
      dv2.setUint16(2, shortCount, true);
      block.set(coefBytes, 4);
      return block;
    });
    const totalBody = rateBlocks.reduce((acc, b) => acc + b.length, 0);
    const payload = new Uint8Array(5 + totalBody);
    const dv = new DataView(payload.buffer);
    payload[0] = 0;
    dv.setUint16(1, rateBlocks.length, true);
    payload[3] = 0;
    payload[4] = 0;
    let offset = 5;
    for (const block of rateBlocks) {
      payload.set(block, offset);
      offset += block.length;
    }
    return buildRaceFrame(RACE_CMD.DSP_REALTIME_PEQ, payload);
  }
  var CUSTOM_PEQ_COEF_NVKEY_BASE = 62076;
  var PeqController = class {
    constructor(race2) {
      this.race = race2;
    }
    /** Apply a 10-band EQ curve live to the earbuds DSP (instant preview while playing music). */
    async applyRealtime(bands2, masterGainDb) {
      const frame = buildRealtimePeqFrame(bands2, masterGainDb);
      const resp = await this.race.request(
        frame,
        (f) => f.cmd === RACE_CMD.DSP_REALTIME_PEQ && f.type === RACE_TYPE_RESPONSE,
        2e3
      );
      return resp.payload.length > 0 && resp.payload[0] === 0;
    }
    /**
     * Save custom EQ coefficients to flash NVKEY (slot 1..4 → 0xF27C..0xF27F) on both agent & partner.
     * Offset verified against FlyCC `AirohaPEQControl.java:508` (`offset = catId - 101`)
     * and `MgrPeqData.setPeqCoefTargetNvKey` (`0xF260 + 28 + offset`).
     */
    async saveCustomSlot(slot, bands2, masterGainDb) {
      if (slot < 1 || slot > 4) {
        throw new Error("Custom EQ slot must be 1\u20134");
      }
      const nvkey = CUSTOM_PEQ_COEF_NVKEY_BASE + (slot - 1);
      const rtFrame = buildRealtimePeqFrame(bands2, masterGainDb);
      const coefPayload = rtFrame.slice(7);
      const ok = await this.race.writeNvkey(nvkey, coefPayload);
      if (!ok) return false;
      const peer = await this.race.getPeerDestination();
      if (peer) {
        await this.race.relayFrame(
          buildWriteNvkeyFrame(nvkey, coefPayload),
          peer,
          RACE_CMD.NVKEY_WRITE,
          2e3
        );
      }
      return true;
    }
    /** Switch active hardware EQ group index (0 = Off, 1..N = presets/custom). */
    async setGroupIndex(index) {
      const payload = new Uint8Array([0, 0, index & 255]);
      const resp = await this.race.request(
        buildRaceFrame(RACE_CMD.HOSTAUDIO_MMI_SET_ENUM, payload),
        (f) => f.cmd === RACE_CMD.HOSTAUDIO_MMI_SET_ENUM,
        1500
      );
      return resp.payload.length >= 3 && resp.payload[2] === 0;
    }
  };

  // emulator/ui/nodeCryptoShim.ts
  var K = new Uint32Array([
    1116352408,
    1899447441,
    3049323471,
    3921009573,
    961987163,
    1508970993,
    2453635748,
    2870763221,
    3624381080,
    310598401,
    607225278,
    1426881987,
    1925078388,
    2162078206,
    2614888103,
    3248222580,
    3835390401,
    4022224774,
    264347078,
    604807628,
    770255983,
    1249150122,
    1555081692,
    1996064986,
    2554220882,
    2821834349,
    2952996808,
    3210313671,
    3336571891,
    3584528711,
    113926993,
    338241895,
    666307205,
    773529912,
    1294757372,
    1396182291,
    1695183700,
    1986661051,
    2177026350,
    2456956037,
    2730485921,
    2820302411,
    3259730800,
    3345764771,
    3516065817,
    3600352804,
    4094571909,
    275423344,
    430227734,
    506948616,
    659060556,
    883997877,
    958139571,
    1322822218,
    1537002063,
    1747873779,
    1955562222,
    2024104815,
    2227730452,
    2361852424,
    2428436474,
    2756734187,
    3204031479,
    3329325298
  ]);
  function rotr(x, n) {
    return (x >>> n | x << 32 - n) >>> 0;
  }
  function sha256Hex2(data) {
    let h0 = 1779033703, h1 = 3144134277, h2 = 1013904242, h3 = 2773480762;
    let h4 = 1359893119, h5 = 2600822924, h6 = 528734635, h7 = 1541459225;
    const bitLen = data.length * 8;
    const paddedLen = (data.length + 8 >> 6) + 1 << 6;
    const msg = new Uint8Array(paddedLen);
    msg.set(data);
    msg[data.length] = 128;
    const dv = new DataView(msg.buffer);
    dv.setUint32(paddedLen - 4, bitLen >>> 0, false);
    dv.setUint32(paddedLen - 8, Math.floor(bitLen / 4294967296), false);
    const w = new Uint32Array(64);
    for (let block = 0; block < paddedLen; block += 64) {
      for (let i = 0; i < 16; i++) w[i] = dv.getUint32(block + i * 4, false);
      for (let i = 16; i < 64; i++) {
        const s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ w[i - 15] >>> 3;
        const s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ w[i - 2] >>> 10;
        w[i] = w[i - 16] + s0 + w[i - 7] + s1 >>> 0;
      }
      let a = h0, b = h1, c = h2, d = h3, e = h4, f = h5, g = h6, h = h7;
      for (let i = 0; i < 64; i++) {
        const s1 = rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25);
        const ch = e & f ^ ~e & g;
        const t1 = h + s1 + ch + K[i] + w[i] >>> 0;
        const s0 = rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22);
        const maj = a & b ^ a & c ^ b & c;
        const t2 = s0 + maj >>> 0;
        h = g;
        g = f;
        f = e;
        e = d + t1 >>> 0;
        d = c;
        c = b;
        b = a;
        a = t1 + t2 >>> 0;
      }
      h0 = h0 + a >>> 0;
      h1 = h1 + b >>> 0;
      h2 = h2 + c >>> 0;
      h3 = h3 + d >>> 0;
      h4 = h4 + e >>> 0;
      h5 = h5 + f >>> 0;
      h6 = h6 + g >>> 0;
      h7 = h7 + h >>> 0;
    }
    return [h0, h1, h2, h3, h4, h5, h6, h7].map((x) => x.toString(16).padStart(8, "0")).join("");
  }
  function createHash(algorithm) {
    if (algorithm !== "sha256") throw new Error(`shim only supports sha256, got ${algorithm}`);
    return {
      update(data) {
        return {
          digest(encoding) {
            if (encoding !== "hex") throw new Error(`shim only supports hex digest, got ${encoding}`);
            return sha256Hex2(data);
          }
        };
      }
    };
  }

  // emulator/fotaPackage.ts
  function extractProjectCodeEmu(version) {
    if (!version) return null;
    const parts = version.trim().split(".");
    if (parts.length < 4 || !/^\d+$/.test(parts[2])) return null;
    return parts[2] === "1" ? "F01" : `S${parts[2]}`;
  }
  function asciiTrim(bytes) {
    let end = bytes.length;
    while (end > 0 && (bytes[end - 1] === 0 || bytes[end - 1] === 255)) end--;
    let s = "";
    for (let i = 0; i < end; i++) if (bytes[i] >= 32 && bytes[i] < 127) s += String.fromCharCode(bytes[i]);
    return s.trim();
  }
  function parseFotaPackageEmu(data) {
    if (data.length < 4352) throw new Error("File is too small to be a valid Airoha FOTA package.");
    const headerSha256 = Buffer.from(data.subarray(0, 32)).toString("hex");
    const computedSha256 = createHash("sha256").update(data.subarray(256)).digest("hex");
    const dv = new DataView(data.buffer, data.byteOffset, data.byteLength);
    const payloadOffset = data.length >= 266 ? dv.getUint32(262, true) : 0;
    const payloadLength = data.length >= 270 ? dv.getUint32(266, true) : 0;
    let compressionType = -1, version = null, targetChip = null, targetBoard = null;
    let nvdmIncompatible = false;
    const movers = [];
    const regionShas = [];
    let off = 256;
    while (off + 4 <= Math.min(data.length, 4096)) {
      const rtype = dv.getUint16(off, true);
      const rlen = dv.getUint16(off + 2, true);
      if (rtype === 65535 || rtype === 0 || off + 4 + rlen > 4096) break;
      const val = data.subarray(off + 4, off + 4 + rlen);
      const vdv = new DataView(val.buffer, val.byteOffset, val.byteLength);
      if (rtype === 17 && val.length >= 1) compressionType = val[0];
      else if (rtype === 19) version = asciiTrim(val);
      else if (rtype === 18 && val.length >= 4) {
        const n = vdv.getUint32(0, true);
        for (let i = 0; i < n && 4 + (i + 1) * 12 <= val.length; i++)
          movers.push({ srcOffset: vdv.getUint32(4 + i * 12, true), length: vdv.getUint32(4 + i * 12 + 4, true), dstAddress: vdv.getUint32(4 + i * 12 + 8, true) });
      } else if (rtype === 20 && val.length >= 4) {
        const n = vdv.getUint32(0, true);
        for (let i = 0; i < n && 4 + (i + 1) * 32 <= val.length; i++)
          regionShas.push(Buffer.from(val.subarray(4 + i * 32, 4 + (i + 1) * 32)).toString("hex"));
      } else if (rtype === 32) targetChip = asciiTrim(val);
      else if (rtype === 33) targetBoard = asciiTrim(val);
      else if (rtype === 240 && val.length >= 1) nvdmIncompatible = val[0] !== 0;
      off += 4 + rlen;
    }
    return {
      fileSize: data.length,
      headerSha256,
      computedSha256,
      sha256Valid: headerSha256 === computedSha256,
      compressionType,
      version,
      targetProject: extractProjectCodeEmu(version),
      targetChip,
      targetBoard,
      movers,
      regionShas,
      nvdmIncompatible,
      isAB1571Compatible: Boolean(targetChip && /AB1571/i.test(targetChip)),
      payloadOffset,
      payloadLength
    };
  }

  // emulator/virtualDevice.ts
  var SECTOR2 = 4096;
  var FOTA_STAGING_BASE = 4849664;
  var FOTA_STAGING_LEN = 2490368;
  var enc = new TextEncoder();
  var dec = new TextDecoder();
  var VirtualTbDevice = class {
    kind = "demo";
    name;
    _connected = true;
    dataListeners = /* @__PURE__ */ new Set();
    discListeners = /* @__PURE__ */ new Set();
    parser = new RaceStreamParser();
    // --- persistent state (survives simulated reboot) ---
    nvkeys = /* @__PURE__ */ new Map();
    peerNvkeys = /* @__PURE__ */ new Map();
    settings = new Uint8Array([
      10,
      1,
      0,
      0,
      2,
      1,
      2,
      2,
      1,
      2,
      80,
      0,
      1,
      1,
      1,
      1,
      1,
      75,
      75,
      32,
      1,
      0,
      1,
      1,
      0,
      0,
      0,
      255,
      1,
      1,
      0,
      40,
      40,
      1,
      16,
      0,
      1,
      0
    ]);
    flashByRole = [/* @__PURE__ */ new Map(), /* @__PURE__ */ new Map()];
    erasedByRole = [/* @__PURE__ */ new Set(), /* @__PURE__ */ new Set()];
    activeHashes = /* @__PURE__ */ new Map();
    // `${role}:${addr}:${len}` -> sha256 hex
    fotaState = [0, 0];
    pagesProgrammed = 0;
    peqGroup = 0;
    peerConnected;
    /** Highest staging offset written per role, for commit-time image assembly. */
    stagedHigh = [0, 0];
    constructor(opts = {}) {
      this.name = "Virtual TB (Airoha AB1571AM \xB7 emulator)";
      this.peerConnected = opts.peerConnected ?? true;
      const version = opts.version ?? "V310.1.865.10";
      this.nvkeys.set(64518, enc.encode(version));
      this.nvkeys.set(64257, enc.encode("D499MQFGQ1"));
      this.nvkeys.set(64258, enc.encode("A3065"));
      this.nvkeys.set(64279, enc.encode("GMPHK302SKG0000UHZ"));
      this.nvkeys.set(64280, enc.encode("GFGHKW0B5A30000UHY"));
      this.nvkeys.set(61955, enc.encode("AirPods Pro 3"));
      this.nvkeys.set(61954, enc.encode("AirPods Pro 3"));
      this.nvkeys.set(14593, enc.encode("AirPods Pro 3"));
      this.nvkeys.set(61956, new Uint8Array([1]));
      for (const [k, v] of this.nvkeys) this.peerNvkeys.set(k, v.slice());
      const entry = COMMUNITY_FIRMWARES.find((f) => f.id === (opts.catalogEntryId ?? "s865-865.10-official"));
      if (entry?.activePartitions) {
        for (const role of [0, 1]) {
          this.activeHashes.set(`${role}:${entry.activePartitions.cm4.addr}:${entry.activePartitions.cm4.length}`, entry.activePartitions.cm4.sha256);
          this.activeHashes.set(`${role}:${entry.activePartitions.rofs.addr}:${entry.activePartitions.rofs.length}`, entry.activePartitions.rofs.sha256);
        }
      }
    }
    get connected() {
      return this._connected;
    }
    onData(cb) {
      this.dataListeners.add(cb);
      return () => {
        this.dataListeners.delete(cb);
      };
    }
    onDisconnect(cb) {
      this.discListeners.add(cb);
      return () => {
        this.discListeners.delete(cb);
      };
    }
    /** Simulated reboot: link drops, all stored state persists. Call reconnect() after. */
    async close() {
      if (!this._connected) return;
      this._connected = false;
      for (const cb of this.discListeners) cb();
    }
    reconnect() {
      this._connected = true;
      this.parser.reset();
    }
    emit(frame) {
      setTimeout(() => {
        if (this._connected) for (const cb of this.dataListeners) cb(frame);
      }, 1);
    }
    respond(cmd, payload, type = RACE_TYPE_RESPONSE) {
      this.emit(buildRaceFrame(cmd, payload, type));
    }
    async write(data) {
      if (!this._connected) throw new Error("Virtual device disconnected (rebooting?)");
      for (const f of this.parser.feed(data)) this.handle(f.cmd, f.payload);
    }
    // --- flash helpers ---
    sector(role, addr) {
      const base = addr - addr % SECTOR2;
      let s = this.flashByRole[role].get(base);
      if (!s) {
        s = new Uint8Array(SECTOR2).fill(this.erasedByRole[role].has(base) ? 255 : 0);
        this.flashByRole[role].set(base, s);
      }
      return s;
    }
    readFlash(role, addr, len) {
      const out = new Uint8Array(len);
      for (let o = 0; o < len; ) {
        const at = (addr + o) % SECTOR2;
        const n = Math.min(SECTOR2 - at, len - o);
        out.set(this.sector(role, addr + o).subarray(at, at + n), o);
        o += n;
      }
      return out;
    }
    programPages(role, payload) {
      const count = payload[1] ?? 0;
      const out = new Uint8Array(3 + count * 4);
      out[1] = payload[0];
      out[2] = count;
      let ok = true;
      for (let i = 0; i < count; i++) {
        const o = 2 + i * 261;
        if (payload.length < o + 261) {
          ok = false;
          break;
        }
        if (crc8Airoha(payload.subarray(o + 5, o + 261)) !== payload[o]) ok = false;
        out.set(payload.subarray(o + 1, o + 5), 3 + i * 4);
        const addr = new DataView(payload.buffer, payload.byteOffset + o + 1, 4).getUint32(0, true);
        if (ok) {
          const sec = this.sector(role, addr);
          const at = addr % SECTOR2;
          for (let b = 0; b < 256; b++) sec[at + b] &= payload[o + 5 + b];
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
    handle(cmd, payload) {
      if (cmd === RACE_CMD.YFY_VENDOR) {
        const sub = payload[0];
        if (sub === 9) {
          this.respond(cmd, new Uint8Array([9, 0, 189, 0, 0, 34, 0, 0, 0, 84, 88, 76, 133]));
        } else if (sub === 10) {
          this.respond(cmd, this.settings.slice());
        } else if (sub === 11 && payload.length >= 10) {
          for (let i = 1; i < Math.min(payload.length, this.settings.length); i++) this.settings[i] = payload[i];
          const ack = this.settings.slice();
          ack[0] = 11;
          this.respond(cmd, ack);
        } else if (sub === 15 && payload.length >= 6) {
          const id = payload[1];
          const val = payload[4];
          if (id > 0 && id < this.settings.length) {
            if (id === 10) this.settings[10] = this.settings[10] & 240 | val & 15;
            else this.settings[id] = val;
          }
          this.respond(cmd, new Uint8Array([15, id, 0, 0, 0]));
        }
        return;
      }
      if (cmd === RACE_CMD.NVKEY_READ && payload.length >= 2) {
        const key = payload[0] | payload[1] << 8;
        const val = this.nvkeys.get(key) ?? new Uint8Array(0);
        const out = new Uint8Array(2 + val.length);
        out[0] = val.length & 255;
        out[1] = val.length >> 8 & 255;
        out.set(val, 2);
        this.respond(cmd, out);
        return;
      }
      if (cmd === RACE_CMD.NVKEY_WRITE && payload.length >= 2) {
        const key = payload[0] | payload[1] << 8;
        this.nvkeys.set(key, payload.slice(2));
        this.respond(cmd, new Uint8Array([0]));
        return;
      }
      if (cmd === RACE_CMD.RELAY_GET_AVA_DST) {
        this.respond(cmd, this.peerConnected ? new Uint8Array([AWS_PEER_TYPE, 6]) : new Uint8Array(0));
        return;
      }
      if (cmd === RACE_CMD.RELAY_PASS_TO_DST && payload.length >= 2) {
        const [dstType, dstId] = [payload[0], payload[1]];
        if (dstType !== AWS_PEER_TYPE || !this.peerConnected) {
          this.respond(cmd, new Uint8Array([1]));
          return;
        }
        const inner = payload.subarray(2);
        if (inner.length < 6) {
          this.respond(cmd, new Uint8Array([1]));
          return;
        }
        const innerCmd = inner[4] | inner[5] << 8;
        const innerPayload = inner.subarray(6);
        let result = new Uint8Array([0]);
        if (innerCmd === RACE_CMD.STORAGE_PAGE_PROGRAM) result = this.programPages(1, new Uint8Array(innerPayload));
        else if (innerCmd === RACE_CMD.NVKEY_WRITE && innerPayload.length >= 2) {
          this.peerNvkeys.set(innerPayload[0] | innerPayload[1] << 8, new Uint8Array(innerPayload.subarray(2)));
        } else if (innerCmd === RACE_CMD.NVKEY_READ && innerPayload.length >= 2) {
          const v = this.peerNvkeys.get(innerPayload[0] | innerPayload[1] << 8) ?? new Uint8Array(0);
          result = new Uint8Array([v.length & 255, v.length >> 8 & 255, ...v]);
        }
        const innerResp = buildRaceFrame(innerCmd, result, RACE_TYPE_RESPONSE);
        const wrapped = new Uint8Array(2 + innerResp.length);
        wrapped[0] = dstType;
        wrapped[1] = dstId;
        wrapped.set(innerResp, 2);
        this.respond(cmd, wrapped, RACE_TYPE_INDICATION);
        return;
      }
      if (cmd === RACE_CMD.GET_SDK_VERSION) {
        const sdk = enc.encode("IoT_SDK_for_BT_Audio_V3.10.0.c43sp_YFY_1\0");
        const out = new Uint8Array(1 + sdk.length);
        out[0] = sdk.length;
        out.set(sdk, 1);
        this.respond(cmd, out);
        return;
      }
      if (cmd === RACE_CMD.GET_BUILD_INFO) {
        this.respond(cmd, enc.encode("ab157x_evk\0IoT_SDK_for_BT_Audio_V3.10.0.c43sp_YFY_1\0emulator\0"));
        return;
      }
      if (cmd === RACE_CMD.GET_BATTERY) {
        this.respond(cmd, new Uint8Array([0, 0, 88]));
        return;
      }
      if (cmd === RACE_CMD.TWS_GET_BATTERY) {
        const role = payload[0] ?? 0;
        this.respond(cmd, new Uint8Array([0]));
        this.respond(cmd, new Uint8Array([0, role, role === 0 ? 88 : 84]), RACE_TYPE_INDICATION);
        return;
      }
      if (cmd === RACE_CMD.HOSTAUDIO_MMI_SET_ENUM && payload.length >= 3) {
        this.peqGroup = payload[2];
        this.respond(cmd, new Uint8Array([0, 0, 0]));
        return;
      }
      if (cmd === RACE_CMD.HOSTAUDIO_MMI_GET_ENUM) {
        this.respond(cmd, new Uint8Array([0, 0, this.peqGroup]));
        return;
      }
      if (cmd === RACE_CMD.DSP_REALTIME_PEQ) {
        this.respond(cmd, new Uint8Array([0]));
        return;
      }
      if (cmd === RACE_CMD.STORAGE_PAGE_READ && payload.length >= 6) {
        const dv = new DataView(payload.buffer, payload.byteOffset, payload.byteLength);
        const addr = dv.getUint32(2, true);
        const out = new Uint8Array(7 + 256);
        const odv = new DataView(out.buffer);
        out[0] = 0;
        out[1] = payload[0];
        out[2] = 1;
        odv.setUint32(3, addr, true);
        out.set(this.readFlash(0, addr, 256), 7);
        this.respond(cmd, out);
        return;
      }
      if (cmd === RACE_CMD.STORAGE_PAGE_PROGRAM && payload.length >= 2 + 261) {
        this.respond(cmd, this.programPages(0, payload));
        return;
      }
      if (cmd === RACE_CMD.STORAGE_DUAL_ERASE && payload.length >= 18) {
        const dv = new DataView(payload.buffer, payload.byteOffset, payload.byteLength);
        if (dv.getUint32(1, true) > 0) {
          const a = dv.getUint32(5, true);
          this.erasedByRole[0].add(a);
          this.sector(0, a).fill(255);
        }
        if (dv.getUint32(10, true) > 0) {
          const a = dv.getUint32(14, true);
          this.erasedByRole[1].add(a);
          this.sector(1, a).fill(255);
        }
        this.respond(cmd, new Uint8Array([0]), RACE_TYPE_INDICATION);
        return;
      }
      if (cmd === RACE_CMD.STORAGE_ERASE_STATUS && payload.length >= 10) {
        const dv = new DataView(payload.buffer, payload.byteOffset, payload.byteLength);
        const role = payload[1] ?? 0;
        const addr = dv.getUint32(2, true);
        const len = dv.getUint32(6, true);
        const n = Math.ceil(len / SECTOR2);
        const bitmap = new Uint8Array(Math.ceil(n / 8));
        for (let i = 0; i < n; i++) if (this.erasedByRole[role].has(addr + i * SECTOR2)) bitmap[i >> 3] |= 128 >> (i & 7);
        const out = new Uint8Array(13 + bitmap.length);
        const odv = new DataView(out.buffer);
        out[1] = payload[0];
        out[2] = role;
        odv.setUint32(3, addr, true);
        odv.setUint32(7, len, true);
        odv.setUint16(11, bitmap.length, true);
        out.set(bitmap, 13);
        this.respond(cmd, out, RACE_TYPE_INDICATION);
        return;
      }
      if (cmd === RACE_CMD.STORAGE_PARTITION_SHA256 && payload.length >= 10) {
        const dv = new DataView(payload.buffer, payload.byteOffset, payload.byteLength);
        const role = payload[1] ?? 0;
        const addr = dv.getUint32(2, true);
        const len = dv.getUint32(6, true);
        if (role === 1 && !this.peerConnected) {
          this.respond(cmd, new Uint8Array([1]));
          return;
        }
        const known = this.activeHashes.get(`${role}:${addr}:${len}`);
        const finish = (digest) => {
          const out = new Uint8Array(43);
          out[1] = payload[0];
          out[2] = role;
          out.set(payload.subarray(2, 10), 3);
          out.set(digest, 11);
          this.respond(cmd, out, RACE_TYPE_INDICATION);
        };
        if (known) {
          this.respond(cmd, new Uint8Array([0]));
          finish(fromHex(known));
          return;
        }
        void crypto.subtle.digest("SHA-256", this.readFlash(role, addr, len)).then((d) => finish(new Uint8Array(d)));
        return;
      }
      if (cmd === RACE_CMD.FOTA_TWS_QUERY_PARTITION) {
        const out = new Uint8Array(20);
        const dv = new DataView(out.buffer);
        dv.setUint32(3, FOTA_STAGING_BASE, true);
        dv.setUint32(7, FOTA_STAGING_LEN, true);
        dv.setUint32(12, FOTA_STAGING_BASE, true);
        dv.setUint32(16, FOTA_STAGING_LEN, true);
        this.respond(cmd, out, RACE_TYPE_INDICATION);
        return;
      }
      if (cmd === RACE_CMD.FOTA_WRITE_STATE && payload.length >= 2) {
        this.fotaState[0] = payload[0] | payload[1] << 8;
        this.respond(cmd, new Uint8Array([0]));
        return;
      }
      if (cmd === RACE_CMD.FOTA_TWS_WRITE_STATE && payload.length >= 4) {
        this.fotaState[0] = payload[0] | payload[1] << 8;
        this.fotaState[1] = payload[2] | payload[3] << 8;
        this.respond(cmd, new Uint8Array([0]), RACE_TYPE_INDICATION);
        return;
      }
      if (cmd === RACE_CMD.FOTA_TWS_QUERY_STATE) {
        this.respond(cmd, new Uint8Array([0, this.fotaState[0] & 255, this.fotaState[0] >> 8, this.fotaState[1] & 255, this.fotaState[1] >> 8]), RACE_TYPE_INDICATION);
        return;
      }
      if (cmd === RACE_CMD.FOTA_INTEGRITY_CHECK) {
        this.respond(cmd, new Uint8Array([this.pagesProgrammed > 0 ? 0 : 1]), RACE_TYPE_INDICATION);
        return;
      }
      if (cmd === RACE_CMD.FOTA_GET_VERSION) {
        const v = this.nvkeys.get(64518) ?? new Uint8Array(0);
        this.respond(cmd, v.slice());
        return;
      }
      if (cmd === RACE_CMD.FOTA_TWS_COMMIT) {
        this.respond(cmd, new Uint8Array([0]));
        setTimeout(() => {
          this.applyStagedImage();
          void this.close();
        }, 30);
        return;
      }
      if (cmd === RACE_CMD.FOTA_START || cmd === RACE_CMD.FOTA_QUERY_TRANSMIT_INTERVAL || cmd === RACE_CMD.FOTA_TWS_START_TRANSACTION || cmd === RACE_CMD.FOTA_PARTITION_INFO || cmd === RACE_CMD.FOTA_STOP || cmd === RACE_CMD.FOTA_TWS_CANCEL) {
        this.respond(cmd, new Uint8Array([0]), RACE_TYPE_INDICATION);
        return;
      }
      if (cmd === RACE_CMD.FOTA_START_TRANSACTION || cmd === RACE_CMD.FOTA_COMMIT) {
        if (cmd === RACE_CMD.FOTA_START_TRANSACTION) {
          this.pagesProgrammed = 0;
          this.stagedHigh = [0, 0];
        }
        this.respond(cmd, new Uint8Array([0]));
        return;
      }
    }
    /**
     * Bootloader-mover simulation: parse the staged package header, adopt its
     * version (NVKEY 0xFC06) and its per-region SHA-256s as the active partitions.
     * Simplification (documented): real buds take the version from the image's NVDM
     * region; the emulator takes TLV 0x0013, which the community builders keep
     * consistent with 0xFC06 (see scripts/build_ultra_launch.py patch 6).
     */
    applyStagedImage() {
      const len = this.stagedHigh[0];
      if (len < 4352) return;
      try {
        const img = this.readFlash(0, FOTA_STAGING_BASE, len);
        const pkg = parseFotaPackageEmu(img);
        if (pkg.version) {
          const v = enc.encode(pkg.version.replace(/\.CC$/, ""));
          this.nvkeys.set(64518, v);
          this.peerNvkeys.set(64518, v);
        }
        pkg.movers.forEach((m, i) => {
          const sha = pkg.regionShas[i];
          if (sha) for (const role of [0, 1]) this.activeHashes.set(`${role}:${m.dstAddress}:${m.length}`, sha);
        });
      } catch {
      }
    }
    /** Test/inspection helper: decoded firmware version string. */
    get firmwareVersion() {
      const v = this.nvkeys.get(64518);
      return v ? dec.decode(v) : "";
    }
  };

  // emulator/ui/ancModel.ts
  var DEFAULT_ANC_MODEL = {
    maxAttenuationDb: 25,
    plateauHz: 100,
    cutoffHz: 3e3,
    bassShelfDb: 1,
    bassShelfHz: 150,
    enabled: true
  };
  function ancGainDb(freqHz, opts = DEFAULT_ANC_MODEL) {
    if (!opts.enabled || freqHz <= 0) return 0;
    let atten;
    if (freqHz <= opts.plateauHz) {
      atten = opts.maxAttenuationDb;
    } else if (freqHz >= opts.cutoffHz) {
      atten = 0;
    } else {
      const t = (Math.log(opts.cutoffHz) - Math.log(freqHz)) / (Math.log(opts.cutoffHz) - Math.log(opts.plateauHz));
      atten = opts.maxAttenuationDb * t;
    }
    const shelf = opts.bassShelfDb / (1 + (freqHz / opts.bassShelfHz) ** 2);
    return -atten + shelf;
  }
  var AUDITION_BAND_FREQS = [31, 62, 125, 250, 500, 1e3, 2e3, 4e3, 8e3, 16e3];
  function auditionBandGains(opts = DEFAULT_ANC_MODEL) {
    return AUDITION_BAND_FREQS.map((freq) => ({ freq, gainDb: ancGainDb(freq, opts) }));
  }
  function encodeWavPcm16(channels, sampleRate) {
    const numCh = channels.length;
    const frames = numCh > 0 ? channels[0].length : 0;
    const dataSize = frames * numCh * 2;
    const out = new Uint8Array(44 + dataSize);
    const dv = new DataView(out.buffer);
    const writeAscii = (off, s) => {
      for (let i = 0; i < s.length; i++) out[off + i] = s.charCodeAt(i);
    };
    writeAscii(0, "RIFF");
    dv.setUint32(4, 36 + dataSize, true);
    writeAscii(8, "WAVE");
    writeAscii(12, "fmt ");
    dv.setUint32(16, 16, true);
    dv.setUint16(20, 1, true);
    dv.setUint16(22, numCh, true);
    dv.setUint32(24, sampleRate, true);
    dv.setUint32(28, sampleRate * numCh * 2, true);
    dv.setUint16(32, numCh * 2, true);
    dv.setUint16(34, 16, true);
    writeAscii(36, "data");
    dv.setUint32(40, dataSize, true);
    let pos = 44;
    for (let i = 0; i < frames; i++) {
      for (let c = 0; c < numCh; c++) {
        const s = Math.max(-1, Math.min(1, channels[c][i]));
        dv.setInt16(pos, Math.round(s < 0 ? s * 32768 : s * 32767), true);
        pos += 2;
      }
    }
    return out;
  }

  // emulator/ui/main.ts
  function el(id) {
    const node = document.getElementById(id);
    if (!node) throw new Error(`missing element #${id}`);
    return node;
  }
  function setStatus(msg) {
    el("statusLine").textContent = msg;
  }
  function spacedHex(bytes) {
    return Array.from(bytes, (b) => b.toString(16).padStart(2, "0")).join(" ");
  }
  var CMD_NAMES = new Map(
    Object.entries(RACE_CMD).map(([name, code]) => [code, name])
  );
  var TYPE_NAMES = /* @__PURE__ */ new Map([[90, "Request"], [91, "Response"], [93, "Indication"]]);
  var YFY_SUB_NAMES = /* @__PURE__ */ new Map([
    [9, "CHECK_DEVICE"],
    [10, "GET_SETTINGS"],
    [11, "SET_CONFIG_LEGACY"],
    [13, "STATUS"],
    [15, "SET_SETTING"]
  ]);
  var logLines = [];
  function logFrame(entry) {
    const name = CMD_NAMES.get(entry.cmd) ?? `0x${entry.cmd.toString(16).padStart(4, "0")}`;
    let detail = name;
    if (entry.cmd === RACE_CMD.YFY_VENDOR && entry.hex.length >= 14) {
      const sub = parseInt(entry.hex.slice(12, 14), 16);
      const subName = YFY_SUB_NAMES.get(sub);
      if (subName) detail += `/${subName}`;
    }
    const dir = entry.dir === "tx" ? "\u2192 TX" : "\u2190 RX";
    const type = TYPE_NAMES.get(entry.type) ?? `0x${entry.type.toString(16)}`;
    logLines.push(`${dir} ${detail} (${type}) ${entry.hex}`);
    if (logLines.length > 400) logLines = logLines.slice(-400);
    const box = el("raceLog");
    box.textContent = logLines.join("\n");
    box.scrollTop = box.scrollHeight;
  }
  var device = null;
  var race = null;
  var yfy = null;
  var peq = null;
  var lastInfo = null;
  var commitFn = null;
  function setConnectedUi(connected) {
    el("connStatus").textContent = connected ? "connected (virtual)" : "disconnected";
    el("btnConnect").disabled = connected;
    el("btnDisconnect").disabled = !connected;
    el("btnReconnect").disabled = connected || !device;
    el("btnFotaFlash").disabled = !connected;
  }
  function renderInfo(info) {
    const rows = [
      ["Firmware version", info.firmwareVersion ?? "\u2014"],
      ["SDK version", info.sdkVersion ?? "\u2014"],
      ["Build info", info.buildInfo.join(" \xB7 ") || "\u2014"],
      ["Model number", info.modelNumber ?? "\u2014"],
      ["Bluetooth name", info.bluetoothName ?? "\u2014"],
      ["Serial (main)", info.serial ?? "\u2014"],
      ["Serial (left)", info.serialLeft ?? "\u2014"],
      ["Serial (right)", info.serialRight ?? "\u2014"],
      ["Battery L / R / Case", `${info.batteryLeft ?? "\u2014"}% / ${info.batteryRight ?? "\u2014"}% / ${info.batteryCase ?? "\u2014"}%`],
      ["Battery agent / partner", `${info.batteryAgent ?? "\u2014"}% / ${info.batteryPartner ?? "\u2014"}%`],
      ["Peer bud", info.peer ? `type ${info.peer.type}, id ${info.peer.id}` : "not linked"]
    ];
    el("infoBody").innerHTML = rows.map(([k]) => `<tr><th>${k}</th><td></td></tr>`).join("");
    const cells = el("infoBody").querySelectorAll("td");
    rows.forEach(([, v], i) => {
      cells[i].textContent = v;
    });
  }
  function renderAnc(mode) {
    el("ancCurrent").textContent = mode;
    document.querySelectorAll("[data-anc]").forEach((b) => {
      b.classList.toggle("active", b.dataset.anc === mode);
    });
    if (device) {
      el("ancByte").textContent = `0x${device.settings[YFY_SETTING_ID.ANC_MODE].toString(16).padStart(2, "0")}`;
      el("settingsHex").textContent = spacedHex(device.settings);
    }
  }
  async function buildClients() {
    if (!device) throw new Error("no device");
    race = new RaceClient(device);
    race.onLog(logFrame);
    yfy = new YfyDevice(race);
    peq = new PeqController(race);
  }
  async function handshake() {
    if (!yfy) throw new Error("no client");
    const { info, settings } = await yfy.handshakeAndRead();
    lastInfo = info;
    renderInfo(info);
    renderAnc(settings.ancMode);
  }
  async function connect() {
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
  async function disconnect() {
    try {
      await race?.close();
    } catch {
    }
    setConnectedUi(false);
  }
  async function reconnect() {
    setStatus("");
    try {
      if (!device) throw new Error("nothing to reconnect \u2014 connect first");
      device.reconnect();
      await buildClients();
      await handshake();
      setConnectedUi(true);
    } catch (err) {
      setStatus(`Reconnect failed: ${err instanceof Error ? err.message : String(err)}`);
    }
  }
  async function setAnc(mode) {
    if (!yfy) {
      setStatus("Connect first.");
      return;
    }
    setStatus("");
    try {
      const settings = await yfy.setAncMode(mode);
      renderAnc(settings.ancMode);
    } catch (err) {
      setStatus(`ANC change failed: ${err instanceof Error ? err.message : String(err)}`);
    }
  }
  var bands = createDefaultBands();
  function renderPeq() {
    const packed = packAirohaCoefShorts(bands, 48e3);
    el("peqBytes").textContent = `${packed.length} bytes`;
    el("peqHex").textContent = spacedHex(packed);
  }
  function buildPeqSliders() {
    const host = el("peqSliders");
    host.innerHTML = "";
    bands.forEach((band, i) => {
      const row = document.createElement("div");
      row.className = "slider-row";
      const label = document.createElement("label");
      label.textContent = `${band.freq} Hz`;
      const slider = document.createElement("input");
      slider.type = "range";
      slider.min = "-12";
      slider.max = "12";
      slider.step = "0.5";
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
  async function peqApply() {
    if (!peq) {
      setStatus("Connect first.");
      return;
    }
    setStatus("");
    try {
      const ok = await peq.applyRealtime(bands);
      setStatus(ok ? "Realtime PEQ applied to the virtual DSP." : "Virtual device rejected the realtime PEQ.");
    } catch (err) {
      setStatus(`PEQ apply failed: ${err instanceof Error ? err.message : String(err)}`);
    }
  }
  async function peqSave() {
    if (!peq || !race) {
      setStatus("Connect first.");
      return;
    }
    setStatus("");
    const slot = Number(el("peqSlot").value);
    try {
      const ok = await peq.saveCustomSlot(slot, bands);
      if (!ok) {
        setStatus("Virtual device rejected the NVKEY write.");
        return;
      }
      const readback = await race.readNvkey(CUSTOM_PEQ_COEF_NVKEY_BASE + slot - 1);
      el("peqReadback").textContent = readback ? `NVKEY 0x${(CUSTOM_PEQ_COEF_NVKEY_BASE + slot - 1).toString(16)} (${readback.length} bytes):
${spacedHex(readback)}` : "read-back failed";
    } catch (err) {
      setStatus(`PEQ save failed: ${err instanceof Error ? err.message : String(err)}`);
    }
  }
  async function fetchPackage(name) {
    const candidates = [`../../firmware/${name}`, `../../public/firmware/${name}`];
    for (const url of candidates) {
      try {
        const resp = await fetch(url);
        if (resp.ok) return new Uint8Array(await resp.arrayBuffer());
      } catch {
      }
    }
    throw new Error(`Could not fetch ${name} \u2014 serve the repo root (see README) or pick the .bin file manually.`);
  }
  function fotaLogLine(line) {
    const pre = el("fotaLog");
    pre.textContent += `${line}
`;
    pre.scrollTop = pre.scrollHeight;
  }
  async function fotaFlash() {
    if (!race) {
      setStatus("Connect first.");
      return;
    }
    setStatus("");
    el("fotaLog").textContent = "";
    el("btnFotaCommit").disabled = true;
    commitFn = null;
    try {
      const file = el("fotaFile").files?.[0];
      const data = file ? new Uint8Array(await file.arrayBuffer()) : await fetchPackage(el("fotaSelect").value);
      fotaLogLine(`Package: ${data.length} bytes`);
      const { commit } = await flashTwsFota(
        race,
        data,
        lastInfo?.batteryAgent ?? 90,
        lastInfo?.batteryPartner ?? 90,
        { onProgress: (p) => fotaLogLine(`[${p.stage}] ${p.percent}% \u2014 ${p.message}`) }
      );
      commitFn = commit;
      el("btnFotaCommit").disabled = false;
      fotaLogLine("Ready to commit.");
    } catch (err) {
      fotaLogLine(`Flash failed: ${err instanceof Error ? err.message : String(err)}`);
    }
  }
  async function fotaCommit() {
    if (!commitFn) return;
    try {
      await commitFn();
      commitFn = null;
      el("btnFotaCommit").disabled = true;
      fotaLogLine("Committed \u2014 the virtual buds rebooted. Use \u201CReconnect\u201D to talk to the new firmware.");
      setConnectedUi(false);
    } catch (err) {
      fotaLogLine(`Commit failed: ${err instanceof Error ? err.message : String(err)}`);
    }
  }
  var audioCtx = null;
  var beforeUrl = null;
  var afterUrl = null;
  function modelOpts() {
    return {
      ...DEFAULT_ANC_MODEL,
      maxAttenuationDb: Number(el("audMax").value) || DEFAULT_ANC_MODEL.maxAttenuationDb,
      cutoffHz: Number(el("audCutoff").value) || DEFAULT_ANC_MODEL.cutoffHz,
      bassShelfDb: Number(el("audShelf").value) || 0
    };
  }
  function renderBandTable() {
    const opts = modelOpts();
    el("audBands").textContent = auditionBandGains(opts).map((b) => `${String(b.freq).padStart(5)} Hz  ${b.gainDb >= 0 ? "+" : ""}${b.gainDb.toFixed(1)} dB`).join("\n");
  }
  async function decodeFile(file) {
    audioCtx ??= new AudioContext();
    return audioCtx.decodeAudioData(await file.arrayBuffer());
  }
  function bufferToWavUrl(buf) {
    const channels = [];
    for (let c = 0; c < buf.numberOfChannels; c++) channels.push(buf.getChannelData(c).slice());
    const wav = encodeWavPcm16(channels, buf.sampleRate);
    return URL.createObjectURL(new Blob([wav.buffer], { type: "audio/wav" }));
  }
  async function renderMix(buffers, opts) {
    const sr = buffers[0].sampleRate;
    const len = buffers[0].length;
    const off = new OfflineAudioContext(2, len, sr);
    let head = off.destination;
    if (opts) {
      let node = off.destination;
      for (const { freq, gainDb } of auditionBandGains(opts)) {
        const b = off.createBiquadFilter();
        b.type = "peaking";
        b.frequency.value = freq;
        b.Q.value = 1;
        b.gain.value = gainDb;
        b.connect(node);
        node = b;
      }
      head = node;
    }
    buffers.forEach((buf, i) => {
      const src = off.createBufferSource();
      src.buffer = buf;
      if (i > 0) src.loop = true;
      src.connect(head);
      src.start();
    });
    return off.startRendering();
  }
  async function auditionRender() {
    setStatus("");
    try {
      const mix = el("audMix").files?.[0];
      const music = el("audMusic").files?.[0];
      const noise = el("audNoise").files?.[0];
      let sources;
      if (music && noise) sources = [await decodeFile(music), await decodeFile(noise)];
      else if (mix) sources = [await decodeFile(mix)];
      else {
        setStatus("Pick a mixed clip, or a music + noise pair.");
        return;
      }
      const opts = modelOpts();
      const before = await renderMix(sources, null);
      const after = await renderMix(sources, opts);
      if (beforeUrl) URL.revokeObjectURL(beforeUrl);
      if (afterUrl) URL.revokeObjectURL(afterUrl);
      beforeUrl = bufferToWavUrl(before);
      afterUrl = bufferToWavUrl(after);
      el("audBefore").src = beforeUrl;
      el("audAfter").src = afterUrl;
      const dl = el("audDownload");
      dl.href = afterUrl;
      renderBandTable();
    } catch (err) {
      setStatus(`Audition render failed: ${err instanceof Error ? err.message : String(err)}`);
    }
  }
  el("btnConnect").addEventListener("click", () => void connect());
  el("btnDisconnect").addEventListener("click", () => void disconnect());
  el("btnReconnect").addEventListener("click", () => void reconnect());
  document.querySelectorAll("[data-anc]").forEach((b) => {
    b.addEventListener("click", () => void setAnc(b.dataset.anc));
  });
  el("btnPeqApply").addEventListener("click", () => void peqApply());
  el("btnPeqSave").addEventListener("click", () => void peqSave());
  el("btnFotaFlash").addEventListener("click", () => void fotaFlash());
  el("btnFotaCommit").addEventListener("click", () => void fotaCommit());
  el("btnAudRender").addEventListener("click", () => void auditionRender());
  el("btnLogClear").addEventListener("click", () => {
    logLines = [];
    el("raceLog").textContent = "";
  });
  for (const id of ["audMax", "audCutoff", "audShelf"]) {
    el(id).addEventListener("input", renderBandTable);
  }
  buildPeqSliders();
  renderBandTable();
  setConnectedUi(false);
})();
