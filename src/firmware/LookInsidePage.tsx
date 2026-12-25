import { Bluetooth, TriangleAlert } from "lucide-react";
import { useId, useState } from "react";
import { Button } from "../components/ui";
import { useI18n } from "../i18n";
import { isWithheldFirmwareSha } from "../lib/models";
import { textOf } from "../lib/say";
import { FileDetails } from "./FileFacts";
import { FileDrop } from "./FileDrop";
import { knownAs, openFile, type OpenedFile } from "./openFile";

/** A firmware file without earbuds: what is in it. Installing it needs them. */
export function LookInsidePage({ onConnect }: { /** Leave out where no update can be sent from. */ onConnect?: () => void }) {
  const { t } = useI18n();
  const [file, setFile] = useState<OpenedFile | null>(null);
  const [problem, setProblem] = useState<string | null>(null);
  const [reading, setReading] = useState(false);

  const look = async ([picked]: File[]) => {
    setReading(true);
    setFile(null);
    setProblem(null);
    try {
      setFile(await openFile(picked));
    } catch (e) {
      setProblem(textOf(t, e));
    } finally {
      setReading(false);
    }
  };

  return (
    <div className="grid max-w-[720px] gap-3 sm:gap-4">
      <section className="card grid gap-4 p-4 sm:p-6">
        <FileDrop
          kind=".bin / .up / .fot"
          accept=".bin,.up,.fot,application/octet-stream"
          loading={reading}
          onFiles={(files) => void look(files)}
        />
        {problem && (
          <div className="notice notice-bad text-[13px]" role="alert">
            <TriangleAlert size={16} aria-hidden className="mt-0.5 flex-none" />
            <span>{problem}</span>
          </div>
        )}
      </section>
      {file && <LookInside file={file} onConnect={onConnect} />}
    </div>
  );
}

export function LookInside({ file, onConnect }: { file: OpenedFile; onConnect?: () => void }) {
  const { t } = useI18n();
  const why = useId();
  const refused = !file.whole
    ? "fw.look.damaged"
    : isWithheldFirmwareSha(file.sha256)
      ? "firmware.gateWithheldBuild"
      : null;
  return (
    <>
      <div role="status">
        <FileDetails file={file} build={knownAs(file)} />
      </div>
      {refused ? (
        <div className="notice notice-warn text-[14px]" role="alert">
          <TriangleAlert size={16} aria-hidden className="mt-0.5 flex-none" />
          <span>{t(refused)}</span>
        </div>
      ) : (
        onConnect && (
          <section className="card grid gap-3.5 p-4 sm:p-6">
            <p id={why} className="text-[14px] leading-relaxed text-ink-2">
              {t("fw.look.connect")}
            </p>
            <div className="flex flex-wrap gap-2.5">
              <Button variant="primary" disabled aria-describedby={why}>
                {t("fw.ready.install")}
              </Button>
              <Button icon={Bluetooth} onClick={onConnect}>
                {t("connect.connectEarbuds")}
              </Button>
            </div>
          </section>
        )
      )}
    </>
  );
}
