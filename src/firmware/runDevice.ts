import { describeSession } from "../deviceView";
import type { Session } from "../session";
import { reportedVersion } from "./compatible";
import type { RunDevice, RunStart } from "./run";

/** The earbuds an update runs on, noted before they restart and the connection is gone. */
export function runDevice(
  session: Session,
  units: RunDevice["units"],
): Pick<RunStart, "device" | "link"> {
  const view = describeSession(session);
  return {
    device: {
      modelId: view.model?.id ?? null,
      modelName: view.modelName,
      drawing: view.iconSvg,
      units,
      versionBefore: reportedVersion(session),
    },
    link: {
      kind: session.kind,
      demoProfile: session.demoProfile,
      sessionId: session.id,
    },
  };
}
