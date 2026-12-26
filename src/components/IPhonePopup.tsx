import { EyeOff, X } from "lucide-react";
import { useI18n } from "../i18n";
import { cx } from "../util";

const SF = `-apple-system, "SF Pro Text", "SF Pro Display", "Helvetica Neue", "Geist", system-ui, sans-serif`;

function StatusBar() {
  return (
    <div className="absolute inset-x-0 top-0 z-30 flex h-[42px] items-center justify-between px-[26px] pt-[3px] text-white">
      <span className="w-[54px] text-[13.5px] font-semibold tracking-[-0.01em]" style={{ fontFamily: SF }}>
        9:41
      </span>
      <span className="flex w-[54px] items-center justify-end gap-[4px]">
        {/* cellular */}
        <svg width="15" height="10" viewBox="0 0 17 11" fill="currentColor" aria-hidden>
          <rect x="0" y="7" width="3" height="4" rx="1" />
          <rect x="4.6" y="5" width="3" height="6" rx="1" />
          <rect x="9.2" y="2.6" width="3" height="8.4" rx="1" />
          <rect x="13.8" y="0" width="3" height="11" rx="1" />
        </svg>
        {/* wi-fi */}
        <svg width="14" height="10" viewBox="0 0 16 11.5" fill="currentColor" aria-hidden>
          <path d="M8 2.3c2.3 0 4.4.9 6 2.4l1.2-1.2A10.4 10.4 0 0 0 8 .6 10.4 10.4 0 0 0 .8 3.5L2 4.7a8.6 8.6 0 0 1 6-2.4Z" />
          <path d="M8 5.6c1.4 0 2.7.5 3.7 1.4l1.2-1.2A7 7 0 0 0 8 3.9a7 7 0 0 0-4.9 1.9L4.3 7A5.4 5.4 0 0 1 8 5.6Z" />
          <path d="M8 8.8c-.6 0-1.2.2-1.6.6L8 11.1l1.6-1.7c-.4-.4-1-.6-1.6-.6Z" />
        </svg>
        {/* battery */}
        <svg width="24" height="11" viewBox="0 0 26 12" aria-hidden>
          <rect x="0.6" y="0.6" width="22" height="10.8" rx="3.2" fill="none" stroke="currentColor" strokeOpacity="0.4" strokeWidth="1.1" />
          <rect x="2.2" y="2.2" width="16" height="7.6" rx="1.8" fill="currentColor" />
          <path d="M24.2 4v4c.8-.3 1.3-1.1 1.3-2s-.5-1.7-1.3-2Z" fill="currentColor" fillOpacity="0.45" />
        </svg>
      </span>
    </div>
  );
}

/** Native (unscaled) iPhone mockup size. */
const PHONE_W = 272;
const PHONE_H = 556;
/** Compact presentation: scale the phone down and show only its bottom half. */
const SCALE = 0.8;
const VISIBLE = 282; // unscaled px of the phone's bottom that stay in view
const SHADOW_ROOM = 16;
const BOX_W = Math.round(PHONE_W * SCALE) + 2;
const BOX_H = Math.round(VISIBLE * SCALE) + SHADOW_ROOM;
const FADE = "linear-gradient(to bottom, transparent 0, #000 56px)";

/**
 * Compact, faithful iPhone showing the iOS AirPods connect sheet. Only the bottom half
 * of the titanium phone is shown (the top fades out), so the sheet stays legible while
 * the whole mockup is ~240px tall. Slides the sheet away and says so when `on` is false.
 */
export function IPhonePopup({ on, title, image }: { on: boolean; title: string; image: string }) {
  const { locale } = useI18n();
  const today = new Date().toLocaleDateString(locale, { weekday: "long", month: "long", day: "numeric" });
  return (
    <div className="relative mx-auto flex-none select-none" style={{ width: BOX_W, height: BOX_H }} aria-hidden>
      {/* soft floor shadow */}
      <div className="absolute inset-x-5 bottom-1 h-6 rounded-[50%] bg-black/70 blur-lg" />
      <div
        className="absolute inset-0 overflow-hidden"
        style={{ WebkitMaskImage: FADE, maskImage: FADE }}
      >
        <div
          className="absolute left-px"
          style={{
            width: PHONE_W,
            height: PHONE_H,
            bottom: SHADOW_ROOM,
            transform: `scale(${SCALE})`,
            transformOrigin: "bottom left",
          }}
        >
          <Phone on={on} title={title} image={image} today={today} />
        </div>
      </div>
    </div>
  );
}

function Phone({ on, title, image, today }: { on: boolean; title: string; image: string; today: string }) {
  const { t } = useI18n();
  return (
    <div className="relative size-full">
      {/* side buttons (titanium) */}
      {[
        { side: "left", top: 106, h: 26 },
        { side: "left", top: 152, h: 46 },
        { side: "left", top: 208, h: 46 },
        { side: "right", top: 170, h: 70 },
      ].map((b, i) => (
        <span
          key={i}
          className="absolute w-[4px] rounded-[2px]"
          style={{
            [b.side]: -2.5,
            top: b.top,
            height: b.h,
            background: "linear-gradient(90deg, #6f6f74, #d6d6da 50%, #7a7a7f)",
            boxShadow: "0 0 0 0.5px rgb(0 0 0 / 0.5)",
          }}
        />
      ))}

      {/* titanium frame */}
      <div
        className="absolute inset-0 rounded-[50px] p-[3px]"
        style={{
          background:
            "linear-gradient(145deg, #a4a4a9 0%, #ececef 14%, #86868b 32%, #c9c9cd 52%, #6c6c71 74%, #d2d2d6 90%, #8e8e93 100%)",
          boxShadow:
            "0 30px 50px -26px rgb(0 0 0 / 0.95), 0 0 0 1px rgb(0 0 0 / 0.65), inset 0 0 0 0.75px rgb(255 255 255 / 0.55)",
        }}
      >
        {/* black bezel */}
        <div className="size-full rounded-[47px] bg-[#050505] p-[8px] shadow-[inset_0_0_0_1px_rgb(255_255_255/0.06)]">
          {/* screen */}
          <div
            className="relative size-full overflow-hidden rounded-[39px]"
            style={{
              fontFamily: SF,
              background:
                "radial-gradient(130% 75% at 15% 8%, #6fd0e6 0%, rgb(111 208 230 / 0) 58%)," +
                "radial-gradient(110% 70% at 100% 38%, #ff8a6b 0%, rgb(255 138 107 / 0) 58%)," +
                "radial-gradient(140% 85% at 30% 100%, #4b2a8f 0%, rgb(75 42 143 / 0) 72%)," +
                "linear-gradient(170deg, #2b74b8 0%, #5a3fa0 52%, #1b1240 100%)",
            }}
          >
            {/* subtle glass sheen */}
            <div
              className="pointer-events-none absolute inset-0"
              style={{ background: "linear-gradient(160deg, rgb(255 255 255 / 0.10), transparent 38%)" }}
            />

            <StatusBar />
            {/* Dynamic Island */}
            <div className="absolute top-[10px] left-1/2 z-40 h-[26px] w-[86px] -translate-x-1/2 rounded-full bg-black shadow-[0_0_0_0.5px_rgb(255_255_255/0.06)]">
              <span className="absolute top-1/2 right-[10px] size-[8px] -translate-y-1/2 rounded-full bg-[#0d1424] shadow-[inset_0_0_2px_rgb(80_120_255/0.5)]" />
            </div>

            {/* lock screen */}
            <div className="absolute inset-x-0 top-[58px] z-10 text-center text-white">
              <div className="text-[13px] font-semibold opacity-85">{today}</div>
              <div
                className="mt-[-2px] text-[72px] leading-none font-semibold tracking-[-0.03em]"
                style={{ textShadow: "0 2px 16px rgb(0 0 0 / 0.18)", fontFamily: `-apple-system, "SF Pro Rounded", "SF Pro Display", "Geist", system-ui` }}
              >
                9:41
              </div>
            </div>

            {/* dim behind sheet */}
            <div
              className={cx(
                "absolute inset-0 z-20 bg-black transition-opacity duration-500",
                on ? "opacity-30" : "opacity-0"
              )}
            />

            {/* AirPods connect sheet (compact proportions) */}
            <div
              className={cx(
                "absolute inset-x-[7px] bottom-[7px] z-30 rounded-[34px] px-4 pt-3 pb-3.5 transition-all duration-500 ease-[cubic-bezier(0.32,0.72,0,1)]",
                on ? "translate-y-0 opacity-100" : "translate-y-[108%] opacity-0"
              )}
              style={{
                background: "linear-gradient(180deg, rgb(255 255 255 / 0.98), rgb(246 246 248 / 0.97))",
                boxShadow: "0 -6px 30px rgb(0 0 0 / 0.25)",
              }}
            >
              <div className="relative flex h-7 items-center justify-center">
                <span className="text-[17px] font-semibold tracking-[-0.02em] text-black">{title}</span>
                <span className="absolute top-1/2 right-0 grid size-[26px] -translate-y-1/2 place-items-center rounded-full bg-[#e6e6eb] text-[#8a8a8e]">
                  <X size={14} strokeWidth={2.75} />
                </span>
              </div>
              <div className="mx-auto mt-0.5 grid h-[118px] w-full place-items-center overflow-visible">
                <img
                  src={image}
                  alt=""
                  draggable={false}
                  className="-my-[25px] h-[168px] w-auto max-w-none object-contain"
                  style={{ filter: "drop-shadow(0 8px 12px rgb(0 0 0 / 0.28)) drop-shadow(0 0 1px rgb(0 0 0 / 0.35))" }}
                />
              </div>
              <div className="mt-1.5 grid h-[42px] place-items-center rounded-full bg-[#007AFF] text-[16px] font-semibold tracking-[-0.01em] text-white shadow-[0_6px_14px_-6px_rgb(0_122_255/0.8)]">
                {t("controls2.popup.connect")}
              </div>
            </div>

            {/* suppressed state */}
            <div
              className={cx(
                "absolute inset-x-0 bottom-[70px] z-30 flex justify-center transition-all duration-500",
                on ? "translate-y-3 opacity-0" : "translate-y-0 opacity-100 delay-200"
              )}
            >
              <span className="inline-flex items-center gap-1.5 rounded-full border border-white/20 bg-black/35 px-3.5 py-2 text-[14px] font-medium text-white backdrop-blur-md">
                <EyeOff size={15} /> {t("controls2.popup.none")}
              </span>
            </div>

            {/* home indicator */}
            <div
              className={cx(
                "absolute bottom-[6px] left-1/2 z-40 h-[5px] w-[112px] -translate-x-1/2 rounded-full transition-colors duration-500",
                on ? "bg-black/85" : "bg-white/90"
              )}
            />
          </div>
        </div>
      </div>
    </div>
  );
}
