import type { ReactNode } from "react";
import { useI18n } from "../i18n";
import type { FotaPackageInfo } from "../lib/fota";
import type { HuilianUpPackageInfo } from "../lib/huilianFota";
import { useTechNames } from "../techNames";
import { formatBytes, hex32 } from "../util";
import { namedVersion } from "./builds";
import type { Flasher } from "./flasher";
import type { Flashers } from "./flashers";

/** Where the parts of the file go. */
function Parts({ head, rows }: { head: string[]; rows: string[][] }) {
  return (
    <div className="mt-4 overflow-x-auto">
      <table className="w-full font-mono text-[12px] text-ink-2">
        <thead className="text-ink-3">
          <tr>
            {head.map((h) => (
              <th key={h} className="py-1 pe-4 text-start font-normal">
                {h}
              </th>
            ))}
          </tr>
        </thead>
        <tbody>
          {rows.map((row) => (
            <tr key={row.join()}>
              {row.map((cell, i) => (
                <td key={i} className="py-1 pe-4">
                  {cell}
                </td>
              ))}
            </tr>
          ))}
        </tbody>
      </table>
    </div>
  );
}

/** The parts of a file that every family has, and what its parser found in it. */
export interface FileContents {
  fileNames: string[];
  size: number;
  sha256: string;
  tb: FotaPackageInfo | null;
  huilian: HuilianUpPackageInfo | null;
}

/** What is inside the file, for people who want to see that before it is installed. */
export function FileFacts({ flasher, flashers }: { flasher: Flasher; flashers: Flashers }) {
  const { chosen, family } = flasher;
  if (!useTechNames() || !chosen) return null;
  const { fileNames, size, sha256, entry } = chosen;
  const tb = family === "yfy" ? flashers.tb.pkg : null;
  const huilian = family === "huilian" ? flashers.huilian.pkg : null;
  return <FileDetails file={{ fileNames, size, sha256, tb, huilian }} version={entry?.version} />;
}

export function FileDetails({
  file: { fileNames, size, sha256, tb, huilian },
  version,
  build,
}: {
  file: FileContents;
  /** The catalog says more about it than the file does. */
  version?: string;
  /** The builds of the catalog that are this very file. */
  build?: string;
}) {
  const { t } = useI18n();
  const facts: [string, ReactNode][] = [
    [t("fw.look.known"), build],
    [t("firmware.version"), version ?? namedVersion(tb?.version) ?? huilian?.version],
    [t("firmware.targetChip"), tb?.targetChip ?? huilian?.chipId],
    [t("firmware.board"), tb?.targetBoard ?? huilian?.productMode],
    [t("fw.file.name"), `${fileNames.join(" · ")} (${formatBytes(size)})`],
    ["SHA-256", sha256],
  ];
  return (
    <section className="card p-4 sm:p-6">
      <dl className="kv">
        {facts.map(
          ([label, value]) =>
            value && (
              <div key={label} className="contents">
                <dt>{label}</dt>
                <dd className="[overflow-wrap:anywhere]">{value}</dd>
              </div>
            ),
        )}
      </dl>
      {tb && tb.movers.length > 0 && (
        <Parts
          head={[t("firmware.colSource"), t("firmware.colLength"), t("firmware.colDestination")]}
          rows={tb.movers.map((m) => [hex32(m.srcOffset), formatBytes(m.length), hex32(m.dstAddress)])}
        />
      )}
      {huilian && (
        <Parts
          head={[t("huilianFota.colPartition"), t("huilianFota.colOffset"), t("huilianFota.colLength")]}
          rows={huilian.partitions.map((p) => [p.tag, hex32(p.offset), formatBytes(p.length)])}
        />
      )}
    </section>
  );
}
