# Problem reports

The private inbox behind **Report a problem**, at `reports.airpodsreplicas.com`. It is separate from the firmware proxy in `../ota-proxy`: a change here can never break a firmware download.

Bluetooth addresses, serial numbers and custom device names are masked in the browser (`src/report/redact.ts`) before anything is sent, and the form shows the exact report. Reports and their files are deleted after 90 days. Nothing is posted publicly.

## Reading the inbox

The CLI needs `REPORTS_API_URL` and `REPORTS_ADMIN_TOKEN`, from the environment or from `~/.config/airreps-studio/reports.env`.

```bash
npx vite-node scripts/reports-cli.ts -- list --status new
npx vite-node scripts/reports-cli.ts -- list --locale vi                        # one language
npx vite-node scripts/reports-cli.ts -- show AR-7F3K2Q                          # description, contact, diagnostics, log
npx vite-node scripts/reports-cli.ts -- download AR-7F3K2Q                      # report.json and files, into the temp folder
npx vite-node scripts/reports-cli.ts -- status AR-7F3K2Q closed                 # new | triaged | closed
npx vite-node scripts/reports-cli.ts -- answer AR-7F3K2Q fixed --version 2.0.0  # what the sender sees
npx vite-node scripts/reports-cli.ts -- delete AR-7F3K2Q --yes
npx vite-node scripts/reports-cli.ts -- promote AR-7F3K2Q                       # dry run; add --yes to open a GitHub issue
```

`promote` opens a public issue through `gh` from a sanitised summary only: problem type, description, model, firmware, platform, Studio version and report ID. Contact details, identifiers and logs stay private. Read the dry run before you add `--yes`. If the issue opens but the inbox update fails, the CLI prints a `link <id> <issue-url>` command that records the existing issue instead of opening a second one.

## What the sender sees

Studio keeps the IDs of a person's own reports in their browser, each with a key that only that browser has. The server stores a hash of the key and answers with one word about the report, never with its content.

| `answer` | `status` | Studio shows |
|---|---|---|
| none | `new` | Received |
| none or `looking` | `triaged` | Being looked at |
| `needs-answer` | any | Needs more details from you |
| `fixed --version X` | any | Fixed in version X |
| none | `closed` | Closed |

An answer wins over the status. `answer <id> none` takes it back.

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
