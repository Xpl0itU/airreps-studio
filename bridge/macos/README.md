# AirReps Studio macOS Companion Bridge

Optional, zero-dependency local Bluetooth bridge for **macOS** users whose earbuds hit Apple `IOBluetooth` or Chrome Web Bluetooth limitations inside the browser:

- **Pro 2 V5.2 TB (AB1562AE) — GitHub #1:** Uses CoreBluetooth `retrieveConnectedPeripherals(withServices:)` to open the Airoha RACE BLE GATT service on earbuds that are already connected to macOS.
- **Pro 2 V5.4 Huilian (and other Huilian SL_SPP models) — GitHub #6:** Parses raw SDP attribute 4 (`ProtocolDescriptorList`) directly so `uint32`-encoded RFCOMM channels (like `SL_SPP` channel `3`) are opened accurately instead of macOS `IOBluetooth`'s buggy `getRFCOMMChannelID()` returning channel `1` (`Handsfree`).

## Security

- Listens strictly on loopback **`127.0.0.1:47321`** (never accessible over LAN).
- Enforces WebSocket `Origin` checks (`https://studio.airpodsreplicas.com` and `http://localhost` / `http://127.0.0.1` only).
- Pure byte relay — all RACE, StarFun, and BullSuper protocol logic stays inside AirReps Studio.

## Quick Start

Download and run the universal (`arm64` + `x86_64`) binary from the latest GitHub Release:

```bash
curl -fsSL https://github.com/airpodsreplicas/airreps-studio/releases/latest/download/airreps-macos-bridge -o /tmp/airreps-macos-bridge && chmod +x /tmp/airreps-macos-bridge && /tmp/airreps-macos-bridge
```

Then click **Connect via macOS Bridge** in [AirReps Studio](https://studio.airpodsreplicas.com).

## Build from Source

Requires macOS 13+ with Xcode Command Line Tools (`swiftc`):

```bash
chmod +x bridge/macos/build.sh
./bridge/macos/build.sh
```
