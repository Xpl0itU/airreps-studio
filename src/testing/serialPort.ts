import type { ByteTransport } from "../lib/race";

/**
 * A Web Serial port with demo earbuds behind it. It behaves like Chromium's: `readable` and
 * `writable` are null once the link dropped, and the port still counts as open until `close()`.
 * `dropAfter` cuts the link at that many writes, like earbuds going back into the case.
 */
export class DemoSerialPort {
  writes = 0;
  opens = 0;
  isOpen = false;
  connected = true;
  readable: ReadableStream<Uint8Array> | null = null;
  writable: WritableStream<Uint8Array> | null = null;
  private controller: ReadableStreamDefaultController<Uint8Array> | null = null;

  constructor(
    private readonly service: string,
    /** The earbuds, or null for a port nobody answers on. */
    private readonly earbuds: ByteTransport | null,
    public dropAfter = Infinity,
  ) {
    earbuds?.onData((bytes) => {
      if (this.readable) this.controller?.enqueue(bytes);
    });
  }

  getInfo() {
    return { bluetoothServiceClassId: this.service };
  }

  async open(): Promise<void> {
    if (this.isOpen) throw new DOMException("The port is already open.", "InvalidStateError");
    this.isOpen = true;
    this.opens++;
    this.readable = new ReadableStream<Uint8Array>({ start: (c) => void (this.controller = c) });
    this.writable = new WritableStream<Uint8Array>({
      write: (bytes) => {
        if (++this.writes >= this.dropAfter) return this.drop();
        void this.earbuds?.write(bytes);
      },
    });
  }

  async close(): Promise<void> {
    if (!this.isOpen) throw new DOMException("The port is already closed.", "InvalidStateError");
    this.isOpen = false;
    this.readable = null;
    this.writable = null;
  }

  drop(): void {
    this.readable = null;
    this.writable = null;
    this.controller?.error(new DOMException("The device has been lost.", "NetworkError"));
  }
}
