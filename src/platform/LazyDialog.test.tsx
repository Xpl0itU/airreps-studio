import { renderToStaticMarkup } from "react-dom/server";
import { afterEach, describe, expect, it, vi } from "vitest";

const session = vi.hoisted(() => ({ current: {} as Record<string, unknown> }));
const boundary = vi.hoisted(() => vi.fn(({ children }) => children));
vi.mock("../session", () => ({ useSession: () => session.current }));
vi.mock("../components/ErrorBoundary", () => ({ ErrorBoundary: boundary }));

const { LazyDialog } = await import("./LazyDialog");

const disconnect = async () => {};
function open(current: Record<string, unknown>) {
  session.current = { disconnect, ...current };
  renderToStaticMarkup(
    <LazyDialog open onClose={() => {}}>
      <p>Models</p>
    </LazyDialog>,
  );
  return boundary.mock.lastCall![0];
}

describe("LazyDialog", () => {
  afterEach(() => void boundary.mockClear());

  it("knows about an update and a connection when its dialog crashes", () => {
    // Otherwise it would offer a plain reload, which can lock the port of the earbuds.
    expect(open({ session: { kind: "webserial" }, fotaLock: true })).toMatchObject({ updating: true, disconnect });
    expect(open({ session: { kind: "demo" }, fotaLock: false })).toMatchObject({ updating: false, disconnect: undefined });
    expect(open({ session: null, fotaLock: false })).toMatchObject({ disconnect: undefined, dialog: { open: true } });
  });
});
