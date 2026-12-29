/**
 * What a problem report needs to know about the channel a connect attempt used: which kind
 * of entry was offered and opened, and whether it only echoed. Kinds and channel numbers
 * only, never the device name, address or id.
 */

import type { BridgeDeviceInfo, BridgeProbeResult } from "./bridge";

type BridgeEndpoint = Pick<BridgeDeviceInfo, "mode" | "protocol" | "channel">;

export function describeBridgeEndpoint(d: BridgeEndpoint): string {
  return `${d.mode} ${d.protocol}${d.channel === null || d.channel === undefined ? "" : ` ch ${d.channel}`}`;
}

export function describeBridgeProbe(
  { version, devices, bluetooth, away, noEntry }: Omit<BridgeProbeResult, "devices"> & { devices: readonly BridgeEndpoint[] },
): string {
  const list = devices.map(describeBridgeEndpoint).join("; ") || "none";
  // Bridges up to 1.14.1 say no more than that.
  const why = bluetooth === "unknown" ? "" : `, Bluetooth ${bluetooth}, ${away} paired elsewhere, ${noEntry} connected without an entry`;
  return `v${version}, entries: ${list}${why}`;
}

/** Enough to tell an echo from an answer; a handshake sends far less. */
const ECHO_KEEP_BYTES = 1024;
/** Shorter than any handshake frame would prove nothing. */
const ECHO_MIN_BYTES = 8;

/**
 * Spots a channel that sends back exactly what Studio writes. Some Bluetooth entries do
 * that (AR-EHSZ8K): the port opens, bytes arrive, and yet no earbuds are answering.
 */
export class EchoWatch {
  private sent: number[] = [];
  private received: number[] = [];

  noteSent(bytes: Uint8Array): void {
    this.sent.push(...bytes.subarray(0, ECHO_KEEP_BYTES - this.sent.length));
  }

  noteReceived(bytes: Uint8Array): void {
    this.received.push(...bytes.subarray(0, ECHO_KEEP_BYTES - this.received.length));
  }

  /** True when every byte received so far is the byte that was sent, in order. */
  get echoing(): boolean {
    const n = this.received.length;
    if (n < ECHO_MIN_BYTES || n > this.sent.length) return false;
    for (let i = 0; i < n; i++) if (this.received[i] !== this.sent[i]) return false;
    return true;
  }
}

export const ECHO_NOTE =
  "This Bluetooth entry only repeats what Studio sends, so it is not the earbuds’ control channel. Pick the other entry with the same name.";
