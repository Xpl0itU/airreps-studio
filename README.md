<p align="center">
  <img src="public/studio-icon-192.png" alt="" width="88" height="88" />
</p>

<h1 align="center">AirReps Studio</h1>

<p align="center">
  Update your AirPods replicas, tune the sound and change what they do, right in the browser.<br />
  No app and no account.
</p>

<p align="center">
  <a href="https://studio.airpodsreplicas.com"><strong>Open Studio</strong></a>
  &nbsp;&middot;&nbsp;
  <a href="https://studio.airpodsreplicas.com/?demo=tb">Try it with demo earbuds</a>
  &nbsp;&middot;&nbsp;
  <a href="https://airpodsreplicas.com">AirReps Ultimate Guide</a>
  &nbsp;&middot;&nbsp;
  <a href="https://github.com/airpodsreplicas/airreps-studio/releases">Releases</a>
</p>

<p align="center">
  <img src="docs/images/home.webp" alt="The Home section with battery, noise control and sound of a connected pair" width="100%" />
</p>

## What it does

Replica earbuds come with phone apps from their makers: FlyCC, StarFun, BullSuper. Studio does the same work for all of them in one place, and it is open source.

- **Home**: battery, noise control and sound at a glance, and what needs your attention.
- **Controls**: noise cancelling, transparency, what taps and holds do, spatial audio, hearing help. Only what your earbuds can do.
- **Sound**: an equalizer you hear while you move it, and ready-made sounds.
- **Firmware**: the maker's updates and community builds such as ULTRA, checked against your earbuds before anything is written. An update that was interrupted on TigerBuilder or HR earbuds continues where it stopped.
- **Device**: which earbuds you really have, their names and serial numbers, a check of both sides, and a card to share.
- **Help**: answers to common problems, and test sounds for left, right and noise cancelling that also play without connecting anything.

<p align="center">
  <img src="docs/images/sound.webp" alt="The equalizer" width="49%" />
  <img src="docs/images/firmware.webp" alt="The Firmware section" width="49%" />
</p>

## Which earbuds

| Family | Maker's app | What works |
|---|---|---|
| **TigerBuilder** (Airoha) | FlyCC | Everything, including AirPods Max replicas |
| **Huilian** | StarFun | Settings and sound. Updates are experimental and say so |
| **HR** | BullSuper | Settings, ready-made sounds and updates |
| **Bluetrum** (such as Pro 3 SE) | None | Sound, noise control and updates, in beta |

Studio shows the exact models under **More → Compatible models**. Don't know what you have? Connect them: Studio finds out.

## Where it works

| On | Use | Good to know |
|---|---|---|
| Windows, Linux | Chrome, Edge or Brave | Pair the earbuds in the system's Bluetooth settings first |
| Mac | Chrome, Edge or Brave | Some earbuds need the small [macOS Bridge](bridge/macos/README.md). Studio shows how |
| Android | Chrome or Edge | Pair the earbuds in the phone's Bluetooth settings first. An update can take longer than on a computer |
| iPhone, iPad | The free [Bluefy](https://apps.apple.com/app/bluefy-web-ble-browser/id1492822055) browser | Experimental: some iPhones never get a connection. No firmware updates |

Close the maker's app before you connect, and take both earbuds out of the case. If something fails, Studio shows the next step for your system.

After the first visit Studio also opens without internet. Firmware downloads still need it.

## Privacy

- Studio talks to your earbuds directly from your browser. There is no account, no tracking and no analytics, and the page loads nothing from other companies. The one exception is Cloudflare's check for bots, when you open the form to report a problem.
- Sounds and settings are kept in your browser.
- When you look for an update from the maker, Studio asks our own server with the model and firmware version. Serial numbers and Bluetooth addresses are not part of it.
- **Report a problem** shows you everything before it is sent, with addresses, serial numbers and custom names masked. Reports are private and deleted after 90 days. [How the inbox works](workers/reports/README.md). After you sent one, Studio asks our server now and then whether there is news about it. Only the report ID and its key are sent.

## Links to help others

Paste these when somebody asks. They work before anything is connected; a goal opens the right section once the earbuds are.

| Link | Opens |
|---|---|
| `/?goal=pair` | "My iPhone won’t pair with my earbuds" |
| `/?goal=popup` | The iPhone popup switch, after connecting |
| `/?goal=sound`, `/?goal=taps`, `/?goal=update` | Sound, touch controls or firmware, after connecting |
| `/?goal=broken` | "Something is wrong", with the guided check |
| `/?section=connect` | "Can't find your earbuds?" on the start page, already open |
| `/?tab=help&section=iphone` | "Will my earbuds work with iOS 26 and 27?" Add `&for=152.6.23.41` to answer for one firmware number |
| `/?tab=help&section=which` | "Which AirReps do I have?" from a firmware number |
| `/?tab=help` | The ten most asked questions. Each answer has its own link |

## Run it yourself

You need Node.js 22, or 24 and newer.

```bash
git clone https://github.com/airpodsreplicas/airreps-studio.git
cd airreps-studio
npm ci
npm run dev
```

| Command | What it does |
|---|---|
| `npm test` | Unit tests, with simulated earbuds for every family |
| `npm run build` | Checks the types and builds into `dist/` |
| `npm run test:e2e` | Browser tests against `dist/`, with your Chrome or Chromium |

No earbuds at hand? Add `?demo=tb`, `huilian`, `huilian-presets-only`, `hr`, `bluetrum` or `705.59-ultra` to the address.

## Contributing

Issues and pull requests are welcome. For a bug, **Report a problem** inside Studio is best: it adds the facts that help.

**A language.** Copy `src/i18n/zh.ts` and the `*.zh.ts` files in `src/i18n/parts/`, translate them, and add one entry to `LOCALES` in `src/i18n/locales.ts`. `npm test` names every text that is missing or has other placeholders. Short, plain sentences are better than exact ones.

**A firmware build.** Put the files in `public/firmware/` and add an entry to `COMMUNITY_FIRMWARES` in `src/lib/models.ts` with the chip, the project and the SHA-256 of each file; the tests check that they match. Say in the pull request which earbuds you tried it on. A build that nobody has run on real earbuds goes in as a `tester` build: it is offered under its own heading, with a warning, and only to earbuds that already run the version it was made from.

**Code.** `src/lib/` talks to the earbuds, `src/tabs/` holds the sections, `src/platform/` starts the page and keeps the offline copy. Code that erases, writes or checks firmware needs a test with the simulated earbuds, and a note about the real ones you used.

## Deploying

A push to `main` is tested, built and published to Cloudflare Pages by `.github/workflows/pages.yml`. Files that a deploy replaces stay on the server for 30 days, for people who have Studio open. If they can't be fetched the deploy stops; run it by hand with `start_over` to go on without them.

If the offline copy ever causes trouble:

1. Set `OFFLINE_COPY` in `src/platform/offlineSwitch.ts` to `"off"` and deploy. Every browser removes its copy on the next visit. Never delete `sw.js` instead: browsers keep the old one.
2. If that is not enough, also set the `studio-offline` tag in `index.html` to `off`.
3. To help one person, send them `https://studio.airpodsreplicas.com/?reset=1`. It removes the copy and keeps their sounds and settings.

## License

MIT, see [LICENSE](LICENSE). The Geist fonts are under the [SIL Open Font License](src/platform/fonts/OFL.txt). Built by the AirReps community. Not affiliated with Apple, Airoha, FlyCC, StarFun, BullSuper or Bluetrum.
