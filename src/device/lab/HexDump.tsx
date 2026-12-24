import { useI18n } from "../../i18n";

const ROW = 16;

export function HexDump({ bytes }: { bytes: Uint8Array }) {
  const { t } = useI18n();
  if (bytes.length === 0) return <p className="px-3 py-3 font-mono text-[12px] text-ink-3">{t("lab.emptyBytes")}</p>;
  const rows = Array.from({ length: Math.ceil(bytes.length / ROW) }, (_, i) => bytes.slice(i * ROW, (i + 1) * ROW));
  return (
    // Hex is read left to right in every language.
    <div dir="ltr" className="scroll-thin max-h-[220px] overflow-auto px-3 py-2.5 font-mono text-[12px] leading-[1.7]" tabIndex={0}>
      {rows.map((row, i) => (
        <div key={i} className="flex gap-4 whitespace-pre">
          <span className="text-ink-3">{(i * ROW).toString(16).padStart(4, "0")}</span>
          <span className="text-ink">
            {Array.from(row, (b) => b.toString(16).padStart(2, "0")).join(" ").padEnd(ROW * 3 - 1, " ")}
          </span>
          <span className="text-teal">
            {Array.from(row, (b) => (b >= 32 && b < 127 ? String.fromCharCode(b) : "·")).join("")}
          </span>
        </div>
      ))}
    </div>
  );
}
