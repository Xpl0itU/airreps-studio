import fs from "node:fs";
import { renderToStaticMarkup } from "react-dom/server";
import { describe, expect, it } from "vitest";
import { I18nProvider } from "../i18n";
import { COMMUNITY_FIRMWARES } from "../lib/models";
import { saying } from "../lib/testing/flashLines";
import { MESSAGES } from "../testing/messages";
import { LookInside } from "./LookInsidePage";
import { knownAs, openFile, type OpenedFile } from "./openFile";

const en = MESSAGES.en;
const catalog = (id: string) => {
  const url = COMMUNITY_FIRMWARES.find((b) => b.id === id)!.bundledUrl!.split("?")[0];
  return { name: url.split("/").pop()!, bytes: new Uint8Array(fs.readFileSync(`public/${url.replace(/^\.?\//, "")}`)) };
};
const open = (name: string, bytes: Uint8Array | string) => openFile(new File([bytes as BlobPart], name));
const screen = (file: OpenedFile, canUpdateHere = true) =>
  renderToStaticMarkup(
    <I18nProvider initialLocale="en">
      <LookInside file={file} onConnect={canUpdateHere ? () => {} : undefined} />
    </I18nProvider>,
  ).replaceAll("&#x27;", "'");

const ULTRA = catalog("s865-865.10-ultra");

describe("a firmware file opened without earbuds", () => {
  it("shows what is in it, and that installing needs the earbuds", async () => {
    const file = await open(ULTRA.name, ULTRA.bytes);
    expect(file).toMatchObject({ whole: true, size: ULTRA.bytes.length, tb: { targetProject: "S865" } });
    expect(knownAs(file)).toMatch(/^ULTRA [\d.]+ · AirPods Pro 3 V7 TB/);
    const html = screen(file);
    expect(html).toContain(`<dt>${en["firmware.version"]}</dt>`);
    for (const text of [ULTRA.name, file.sha256, file.tb!.version!, file.tb!.targetChip!, knownAs(file)]) expect(html).toContain(text);
    expect(html).toContain(en["fw.look.connect"]);
    expect(html).toMatch(new RegExp(`<button[^>]* disabled=""[^>]*>[^<]*${en["fw.ready.install"]}`));
    // Where updates can't be sent, connecting would not help.
    expect(screen(file, false)).toContain(file.sha256);
    expect(screen(file, false)).not.toContain(en["fw.look.connect"]);
  });

  it("reads files for Huilian earbuds as well", async () => {
    const up = COMMUNITY_FIRMWARES.find((b) => b.bundledUrl?.split("?")[0].endsWith(".up"))!;
    const { name, bytes } = catalog(up.id);
    const file = await open(name, bytes);
    expect(file).toMatchObject({ whole: true, tb: null });
    expect(screen(file)).toContain(file.huilian!.partitions[0].tag);
  });

  it("shows no version when the file names none", async () => {
    const { name, bytes } = catalog("hr-m03-eq2-v012-ios27");
    const file = await open(name, bytes);
    expect(file.tb!.version).toBe("version_string");
    const html = screen(file);
    expect(html).toContain(file.sha256);
    expect(html).not.toContain("version_string");
    expect(html).not.toContain(`<dt>${en["firmware.version"]}</dt>`);
  });

  it("offers no way to install a file that is not whole", async () => {
    const broken = Uint8Array.from(ULTRA.bytes);
    broken[broken.length - 1] ^= 1;
    const file = await open(ULTRA.name, broken);
    expect(file.whole).toBe(false);
    // Its header still holds the fingerprint of the good file.
    expect(knownAs(file)).toBe("");
    const html = screen(file);
    expect(html).toContain(en["fw.look.damaged"]);
    expect(html).not.toContain(en["fw.ready.install"]);
    expect(screen(await open("half.fot", "no firmware"))).toContain(en["fw.look.damaged"]);
  });

  it("says so when it is no firmware at all", async () => {
    await expect(open("holiday.bin", "just words ".repeat(2000))).rejects.toEqual(saying("fw.look.notFirmware"));
    await expect(open("holiday.up", "just words ".repeat(2000))).rejects.toEqual(saying("flash.hl.notAnUpFile"));
  });
});
