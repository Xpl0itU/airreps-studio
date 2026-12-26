import { useControlItems } from "../controls/useControlItems";
import { describeSession } from "../deviceView";
import { canChime, FindButton, FindCard, ShareButton } from "../home/FindEarbuds";
import { FirmwareCard, SoundCard } from "../home/cards";
import { Stage } from "../home/Stage";
import { Tiles } from "../home/Tiles";
import { useSession, type Session } from "../session";
import { HomeSetups } from "../setups/HomeSetups";

/** Bluetrum tells its version only over the update link; without it the field names the EQ protocol. */
const reportedFirmware = (session: Session) =>
  session.chipset === "bluetrum" && !session.info.fot ? null : describeSession(session).firmware;

/** The first screen after connecting: how the earbuds are doing, and what people change daily. */
export function HomeTab() {
  const { session } = useSession();
  const items = useControlItems();
  if (!session) return null;
  const chime = canChime(session);
  return (
    <div className="home-grid">
      <Stage key={session.id} session={session} noise={items.find((i) => i.id === "noise")} />
      <Tiles items={items} />
      <HomeSetups />
      <div className="home-side">
        <SoundCard />
        <FirmwareCard reported={reportedFirmware(session)} />
        {chime && (
          <div className="max-lg:hidden">
            <FindCard />
          </div>
        )}
        <div className="home-actions rise grid gap-3 max-lg:flex max-lg:flex-wrap max-lg:*:flex-[1_1_150px]">
          {chime && (
            <div className="grid lg:hidden">
              <FindButton />
            </div>
          )}
          <ShareButton />
        </div>
      </div>
    </div>
  );
}
