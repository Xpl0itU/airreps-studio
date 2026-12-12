/** Offline full-image rehearsal. No Bluetooth transport, no hardware writes.
 * Run from web with vite-node scripts/verify-staging.ts -- path/to/package.bin
 */
import { readFileSync } from "node:fs";
import { createHash } from "node:crypto";
import { flashTwsFota } from "../src/lib/fota";
import { RaceClient } from "../src/lib/race";
import { DemoTransport } from "../src/lib/transport";

const path = process.argv.slice(2).find((arg) => arg !== "--");
if (!path) throw new Error("Provide a firmware package path.");
const image = readFileSync(path);
const device = new DemoTransport("865.10");
const race = new RaceClient(device);

try {
  const { pkg, commit } = await flashTwsFota(race, new Uint8Array(image), 80, 81, {
    onProgress: () => {},
  });
  // Reconstruct from the simulator's independent sector maps, including blank pages.
  for (const [index, sectors] of device.flash.entries()) {
    const chunks: Uint8Array[] = [];
    for (let offset = 0; offset < image.length; offset += 4096) {
      const sector = sectors.get(0x4a0000 + offset);
      if (!sector) throw new Error(`Missing sector at offset ${offset} on bud ${index}`);
      chunks.push(sector);
    }
    const staged = Buffer.concat(chunks).subarray(0, image.length);
    if (!staged.equals(image)) throw new Error(`Image mismatch on bud ${index}`);
    console.log("Simulated bud", index, pkg.version, createHash("sha256").update(staged).digest("hex"));
  }
  await commit();
  console.log("Simulated reboot OK. Relayed pages", device.relayedWrites);
} finally {
  await race.close();
}
