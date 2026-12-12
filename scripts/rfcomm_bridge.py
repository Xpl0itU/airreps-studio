"""stdin/stdout <-> Airoha RACE RFCOMM channel bridge (macOS, IOBluetooth).

Used by scripts/flash-cli.ts so the Studio flasher code can drive real earbuds from a
terminal. Usage: python rfcomm_bridge.py <bt-address>. Status lines go to stderr.
"""

import os
import queue
import sys
import threading
import time

import IOBluetooth
import objc
from Foundation import NSData, NSDate, NSObject, NSRunLoop

RACE_CHANNEL = int(sys.argv[2]) if len(sys.argv) > 2 else 21
out = sys.stdout.buffer


def log(msg):
    sys.stderr.write(f"[bridge] {msg}\n")
    sys.stderr.flush()


def pump(seconds):
    NSRunLoop.currentRunLoop().runUntilDate_(NSDate.dateWithTimeIntervalSinceNow_(seconds))


class Delegate(NSObject):
    def init(self):
        self = objc.super(Delegate, self).init()
        self.closed = False
        return self

    def rfcommChannelData_data_length_(self, channel, ptr, length):
        out.write(bytes(ptr)[:length])
        out.flush()

    def rfcommChannelClosed_(self, channel):
        self.closed = True


def main():
    addr = sys.argv[1]
    dev = IOBluetooth.IOBluetoothDevice.deviceWithAddressString_(addr)
    if dev is None:
        log("no such paired device")
        sys.exit(2)
    if not dev.isConnected():
        log("opening baseband connection")
        dev.openConnection()
        t = time.time() + 12
        while time.time() < t and not dev.isConnected():
            pump(0.25)
    # macOS 26+ routes IOBluetooth through a CoreBluetooth shim that powers on
    # asynchronously on the main run loop. An RFCOMM open issued before that
    # finishes is silently dropped ("API MISUSE … powered on state") and times
    # out with kIOReturnError, which looks exactly like the earbuds refusing.
    pump(2.5)
    delegate = Delegate.alloc().init()
    channel = None
    deadline = time.time() + 20
    while time.time() < deadline:
        _s, ch = dev.openRFCOMMChannelSync_withChannelID_delegate_(None, RACE_CHANNEL, delegate)
        if ch and ch.isOpen():
            ch.setDelegate_(delegate)
            channel = ch
            break
        if ch:
            try:
                ch.closeChannel()
            except Exception:
                pass
        pump(1.0)
    if channel is None:
        log("could not open RACE channel")
        sys.exit(3)
    mtu = channel.getMTU() or 127
    log(f"open mtu={mtu}")

    q = queue.Queue()

    def reader():
        fd = sys.stdin.buffer.fileno()
        while True:
            chunk = os.read(fd, 4096)
            if not chunk:
                q.put(None)
                return
            q.put(chunk)

    threading.Thread(target=reader, daemon=True).start()
    while True:
        try:
            while True:
                chunk = q.get_nowait()
                if chunk is None:
                    channel.closeChannel()
                    log("stdin closed")
                    return
                for i in range(0, len(chunk), mtu):
                    part = chunk[i : i + mtu]
                    channel.writeSync_length_(NSData.dataWithBytes_length_(part, len(part)), len(part))
        except queue.Empty:
            pass
        if delegate.closed or not channel.isOpen():
            log("channel closed")
            sys.exit(4)
        pump(0.005)


main()
