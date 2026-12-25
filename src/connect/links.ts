import { useGoal } from "../help/goals";

export const BLUEFY_APP_STORE = "https://apps.apple.com/app/bluefy-web-ble-browser/id1492822055";
const STUDIO_URL = "https://studio.airpodsreplicas.com";

/** Studio's address for another browser or device. What the owner came for goes along. */
export function useStudioLink(): string {
  const { goal } = useGoal();
  return goal ? `${STUDIO_URL}/?goal=${goal}` : STUDIO_URL;
}
