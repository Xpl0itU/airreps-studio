# Problem reports

The private inbox behind **Report a problem**, at `reports.airpodsreplicas.com`. It is separate from the firmware proxy in `../ota-proxy`: a change here can never break a firmware download.

Bluetooth addresses, serial numbers and custom device names are masked in the browser (`src/report/redact.ts`) before anything is sent, and the form shows the exact report. Reports and their files are deleted after 90 days. Nothing is posted publicly.

## Reading the inbox

The CLI needs `REPORTS_API_URL` and `REPORTS_ADMIN_TOKEN`, from the environment or from `~/.config/airreps-studio/reports.env`.

```bash
npx vite-node scripts/reports-cli.ts -- list --status new
npx vite-node scripts/reports-cli.ts -- list --locale vi            # one language
npx vite-node scripts/reports-cli.ts -- show AR-7F3K2Q              # description, contact, diagnostics, log
npx vite-node scripts/reports-cli.ts -- download AR-7F3K2Q          # report.json and files, into the temp folder
npx vite-node scripts/reports-cli.ts -- status AR-7F3K2Q closed     # new | triaged | closed
npx vite-node scripts/reports-cli.ts -- answer AR-7F3K2Q looking    # what the sender sees, see below
npx vite-node scripts/reports-cli.ts -- delete AR-7F3K2Q --yes
npx vite-node scripts/reports-cli.ts -- promote AR-7F3K2Q           # dry run; add --yes to open a GitHub issue
```

`promote` opens a public issue through `gh` from a sanitised summary only: problem type, description, model, firmware, platform, Studio version and report ID. Contact details, identifiers and logs stay private. Read the dry run before you add `--yes`. If the issue opens but the inbox update fails, the CLI prints a `link <id> <issue-url>` command that records the existing issue instead of opening a second one.

## What the sender sees

Studio keeps the IDs of a person's own reports in their browser, each with a key that only that browser has. When Studio opens, at most every six hours, and when somebody opens "Your reports", it asks this worker whether there is news. It sends only the IDs and their keys. The server stores a hash of each key and answers with a state and, if there is one, the version or the questions below, never with the content of a report.

| `answer` | `status` | Studio shows |
|---|---|---|
| none | `new` | Received |
| none or `looking` | `triaged` | Being looked at |
| `needs-answer --ask …` | any | Needs more details from you, with the questions |
| `fixed --version X` | any | Fixed in version X |
| none | `closed` | Closed |

An answer wins over the status, and `answer <id> none` takes it back. Closing a report takes back `looking` and `needs-answer` as well, but not `fixed`.

`needs-answer` asks one or more fixed questions, so Studio can show them in the sender's language:

| `--ask` | Studio asks |
|---|---|
| `model` | Which earbuds are they? The product name from the shop helps most. |
| `phone` | Which phone or computer do you use, and which browser? |
| `steps` | What did you do, step by step, and what happened then? |
| `newest` | Reload this page to get the newest Studio. Does it still happen? |
| `screenshot` | Can you add a screenshot, or a photo of what you see? |
| `firmware` | A fix for your version can only be built from its firmware. Can you send it to us? … |

`firmware` only works for the versions in `WANTED_FIRMWARE` (`src/report/bootDump.ts`): with one of those connected, the form can send everything up to the end of the firmware instead of only the start-up area. Add a version there when nobody serves its file and it needs a build of its own. The CLI refuses the question for every other version, and asks `newest` along with it, because a Studio from before 2.4.3 does not know `firmware`.

What the sender writes back is a report of its own. `show` says "Opened from: follow-up" with the ID of the first one. If you need to know more, ask on the new report.

## Problems with a known answer

Before Studio takes a report it looks for a known problem and shows the answer first. The rules are in `src/report/knownProblems.ts`, the texts in `src/i18n/parts/reports2.*.ts`. A rule may only use facts Studio has recorded, such as how the last connect attempt ended. When someone sends the report anyway, `show` names the answer they saw. If many reports name the same one, the answer needs work.

## Limits

| What | Limit |
|---|---|
| One sender | 4 per minute, 10 a day, 4 a day without the human check |
| Everybody | 250 a day, of which 60 without the human check |
| Files | 700 MB in all, of which 200 MB without the human check. After that, reports are kept without their files |

A sender is an IPv4 address or an IPv6 /64, counted by a hash that changes every day. The numbers can be changed with the `DAILY_LIMIT_*` and `FILE_BUDGET_MB*` variables, see `ReportsEnv` in `src/index.ts`.

## Deploying

Always in this order: database, worker, site. The columns must be there before the worker that writes them, and a site in a new language needs a worker that accepts it.

```bash
cd workers/reports
npm ci
npx wrangler d1 migrations list airreps-studio-reports --remote   # what is still missing
npx wrangler d1 migrations apply airreps-studio-reports --remote
npx wrangler deploy
curl -s https://reports.airpodsreplicas.com/health
```

Migrations only ever add columns that may be empty, so the worker from before keeps working and there is nothing to undo in the database. To go back, run `npx wrangler rollback` in this folder.

First deploy only:

```bash
npx wrangler secret put ADMIN_TOKEN    # long random value, the CLI's REPORTS_ADMIN_TOKEN
npx wrangler secret put IP_HASH_SALT   # long random value for the sender hashes
```

Optional secrets: `TURNSTILE_SECRET_KEY` (with `TURNSTILE_MODE` `soft` or `required` in `wrangler.jsonc`) and `REPORT_WEBHOOK_URL`, a Discord-compatible webhook that gets the report ID, problem type, model, firmware and the first 200 characters of the description.

Files live in Workers KV with a 90-day expiry. To move them to R2, create the bucket with a 90-day lifecycle rule and uncomment `r2_buckets` in `wrangler.jsonc`. The app's endpoint and Turnstile site key can be set at build time with `VITE_REPORT_ENDPOINT` and `VITE_TURNSTILE_SITE_KEY`.
