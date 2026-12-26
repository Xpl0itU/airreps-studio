import { reportLog } from "../report/sessionLog";

/** Extensions can cause a violation on every change of the page: the log must stay readable. */
const MOST_ENTRIES = 10;
const EXTENSION = /^(chrome|moz|safari-web)-extension\b/;

type Violation = Pick<SecurityPolicyViolationEvent, "effectiveDirective" | "blockedURI" | "sourceFile">;

/** The rule and the host, such as "connect-src example.com". Null when an extension did it. */
export function describeViolation({ effectiveDirective, blockedURI, sourceFile }: Violation): string | null {
  if (EXTENSION.test(blockedURI) || EXTENSION.test(sourceFile ?? "")) return null;
  // Otherwise a word: "inline", "eval", "data".
  const host = /^\w+:\/\/([^/?#]+)/.exec(blockedURI)?.[1];
  return `${effectiveDirective} ${host ?? blockedURI}`;
}

/** Notes what the policies in public/_headers block, or would block: worth knowing before the long one is enforced. */
export function watchPolicy(): void {
  const seen = new Set<string>();
  document.addEventListener("securitypolicyviolation", (e) => {
    const what = describeViolation(e);
    if (!what || seen.has(what) || seen.size === MOST_ENTRIES) return;
    seen.add(what);
    reportLog.event("csp", what);
  });
}
