import type { ReactNode } from "react";
import { useI18n } from "../i18n";
import { useTechNames } from "../techNames";
import { formatBytes, hex32 } from "../util";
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

/** What is inside the file, for people who want to see that before it is installed. */
export function FileFacts({ flasher, flashers }: { flasher: Flasher; flashers: Flashers }) {
  const { t } = useI18n();
  const { chosen, family } = flasher;
  if (!useTechNames() || !chosen) return null;
  const tb = family === "yfy" ? flashers.tb.pkg : null;
  const huilian = family === "huilian" ? flashers.huilian.pkg : null;
  const facts: [string, ReactNode][] = [
    [t("firmware.version"), chosen.entry?.version ?? tb?.version ?? huilian?.version],
    [t("firmware.targetChip"), tb?.targetChip ?? huilian?.chipId],
    [t("firmware.board"), tb?.targetBoard ?? huilian?.productMode],
    [t("fw.file.name"), `${chosen.fileNames.join(" · ")} (${formatBytes(chosen.size)})`],
    ["SHA-256", chosen.sha256],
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
