import { describeSession, reportedVersion } from "../deviceView";
import type { Session } from "../session";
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
      image: view.image,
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
