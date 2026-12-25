import { DeviceSection } from "../device/DeviceSection";
import { useSession } from "../session";

/** The Device section. A new connection starts it afresh: nothing typed for one pair stays for the next. */
export function IdentityTab() {
  const { session } = useSession();
  return session && <DeviceSection key={session.id} session={session} />;
}
