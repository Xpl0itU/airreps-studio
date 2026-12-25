import type { Session } from "../session";
import { isGenericDeviceName, type KnownIdentifiers } from "./knownIdentifiers";

/** Every identifier the current session exposes, for the known-value masking layer. */
export function sessionIdentifiers(session: Session | null): KnownIdentifiers {
  const out: KnownIdentifiers = { addresses: [], serials: [], names: [] };
  if (!session) return out;
  const info = session.info as unknown as Record<string, unknown>;
  for (const key of ["serial", "serialLeft", "serialRight"]) {
    const v = info[key];
    if (typeof v === "string" && v.trim()) out.serials.push(v.trim());
  }
  const address = info.btAddress;
  if (typeof address === "string" && address.trim()) out.addresses.push(address.trim());
  const name = info.bluetoothName;
  if (typeof name === "string" && !isGenericDeviceName(name)) out.names.push(name.trim());
  return out;
}
