<#
.SYNOPSIS
Finds the Bluetooth device that keeps Chrome and Edge from listing any earbuds on Windows.

.DESCRIPTION
Before Chrome and Edge fill the list after "Connect earbuds", they ask Windows which services every
paired Bluetooth device has. If that fails for one of them, the list stays empty for all of them:
https://github.com/airpodsreplicas/airreps-studio/issues/104

This asks Windows the same questions in the same way (device/bluetooth/bluetooth_task_manager_win.cc
in Chromium) and says which device fails. It only reads what Windows has stored. It changes nothing,
contacts no device and needs no admin rights.

A device that fails is shown with its name. Please remove the name before you post the result.

.EXAMPLE
powershell -ExecutionPolicy Bypass -File scripts\windows-bluetooth-check.ps1
#>

$code = @'
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;

public static class BtCheck {
  // BLUETOOTH_DEVICE_INFO
  [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
  struct Info {
    public int Size;
    public long Address;
    public uint Class;
    public int Connected, Remembered, Paired;
    public long Seen1, Seen2, Used1, Used2;
    [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 248)] public string Name;
  }

  // BLUETOOTH_DEVICE_SEARCH_PARAMS
  [StructLayout(LayoutKind.Sequential)]
  struct Search {
    public int Size, Paired, Remembered, Unknown, Connected, Inquiry;
    public byte Timeout;
    public IntPtr Radio;
  }

  // WSAQUERYSETW
  [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
  struct Query {
    public int Size;
    public string Name;
    public IntPtr ClassId, Version;
    public string Comment;
    public int Space;
    public IntPtr Provider;
    public string Context;
    public int Protocols;
    public IntPtr ProtocolList;
    public string Text;
    public int Addresses;
    public IntPtr AddressList;
    public int Flags;
    public IntPtr Blob;
  }

  [DllImport("bthprops.cpl", SetLastError = true)] static extern IntPtr BluetoothFindFirstDevice(ref Search s, ref Info i);
  [DllImport("bthprops.cpl", SetLastError = true)] static extern bool BluetoothFindNextDevice(IntPtr h, ref Info i);
  [DllImport("bthprops.cpl")] static extern bool BluetoothFindDeviceClose(IntPtr h);
  [DllImport("ws2_32.dll")] static extern int WSAStartup(short version, byte[] data);
  [DllImport("ws2_32.dll")] static extern int WSAGetLastError();
  [DllImport("ws2_32.dll", CharSet = CharSet.Unicode)] static extern int WSALookupServiceBeginW(ref Query q, int flags, out IntPtr h);
  [DllImport("ws2_32.dll")] static extern int WSALookupServiceNextW(IntPtr h, int flags, ref int size, IntPtr buffer);
  [DllImport("ws2_32.dll")] static extern int WSALookupServiceEnd(IntPtr h);

  const int LUP_RETURN_ALL = 0x0FF0; // Without LUP_FLUSHCACHE: only what Windows has stored.
  const int NS_BTH = 16;
  const int WSAENOMORE = 10102, WSA_E_NO_MORE = 10110;
  const int ERROR_NO_MORE_ITEMS = 259;
  const int BufferSize = 5000; // As in Chromium. A bigger answer fails there too.
  static readonly Guid L2Cap = new Guid("00000100-0000-1000-8000-00805f9b34fb");

  static readonly Dictionary<uint, string> Kinds = new Dictionary<uint, string> {
    { 1, "computer" }, { 2, "phone" }, { 4, "audio" }, { 5, "mouse, keyboard or controller" }, { 7, "wearable" },
  };

  static Info NewInfo() {
    var i = new Info();
    i.Size = Marshal.SizeOf(typeof(Info));
    return i;
  }

  static bool HasSerialPort(IntPtr blob) {
    if (blob == IntPtr.Zero) return false;
    var record = new byte[Marshal.ReadInt32(blob)];
    Marshal.Copy(Marshal.ReadIntPtr(blob, IntPtr.Size), record, 0, record.Length);
    return BitConverter.ToString(record).Contains("19-11-01"); // UUID 0x1101
  }

  static string Ask(long address, out bool ok) {
    ok = false;
    string hex = address.ToString("X12");
    var parts = new string[6];
    for (int n = 0; n < 6; n++) parts[n] = hex.Substring(n * 2, 2);
    IntPtr id = Marshal.AllocHGlobal(16), buffer = Marshal.AllocHGlobal(BufferSize), h;
    try {
      Marshal.Copy(L2Cap.ToByteArray(), 0, id, 16);
      var q = new Query();
      q.Size = Marshal.SizeOf(typeof(Query));
      q.ClassId = id;
      q.Space = NS_BTH;
      q.Context = "(" + string.Join(":", parts) + ")";
      if (WSALookupServiceBeginW(ref q, LUP_RETURN_ALL, out h) != 0) return "FAILED, error " + WSAGetLastError();
      int found = 0;
      bool serial = false;
      while (true) {
        int size = BufferSize;
        if (WSALookupServiceNextW(h, LUP_RETURN_ALL, ref size, buffer) != 0) {
          int error = WSAGetLastError();
          WSALookupServiceEnd(h);
          if (error != WSA_E_NO_MORE && error != WSAENOMORE) return "FAILED after " + found + " services, error " + error;
          ok = true;
          return "ok, " + found + " services, serial port: " + (serial ? "yes" : "no");
        }
        found++;
        serial |= HasSerialPort(((Query)Marshal.PtrToStructure(buffer, typeof(Query))).Blob);
      }
    } finally {
      Marshal.FreeHGlobal(id);
      Marshal.FreeHGlobal(buffer);
    }
  }

  public static List<string> Run() {
    var lines = new List<string>();
    WSAStartup(0x0202, new byte[512]);
    var s = new Search { Paired = 1, Remembered = 1, Connected = 1, Timeout = 1 };
    s.Size = Marshal.SizeOf(typeof(Search));
    var i = NewInfo();
    IntPtr h = BluetoothFindFirstDevice(ref s, ref i);
    if (h == IntPtr.Zero) {
      lines.Add("Windows lists no Bluetooth device (error " + Marshal.GetLastWin32Error() + ").");
      return lines;
    }
    int count = 0, failed = 0;
    do {
      bool ok;
      string kind, result = Ask(i.Address, out ok);
      if (!Kinds.TryGetValue((i.Class >> 8) & 31, out kind)) kind = "other";
      count++;
      if (!ok) failed++;
      lines.Add(count + ". " + kind + (i.Connected != 0 ? ", connected" : "") + ": " + result + (ok ? "" : "  <-- " + i.Name));
      i = NewInfo();
    } while (BluetoothFindNextDevice(h, ref i));
    int end = Marshal.GetLastWin32Error();
    BluetoothFindDeviceClose(h);
    // BluetoothFindNextDevice also returns false when it fails, and Chromium then gives up.
    if (end != ERROR_NO_MORE_ITEMS) {
      lines.Add("Windows stopped listing after " + count + " (error " + end + "). Chrome and Edge then drop the list for ALL devices.");
      return lines;
    }
    lines.Add(failed == 0
      ? "All " + count + " devices answered. Chrome and Edge can fill their list."
      : failed + " of " + count + " devices failed. Chrome and Edge then drop the list for ALL devices.");
    return lines;
  }
}
'@

if (-not ('BtCheck' -as [type])) { Add-Type -TypeDefinition $code }
[BtCheck]::Run()
