//! S865 stock function at 0x08243124 — Rust port (Task IR3),
//! refactored and renamed under Task IV (name: Task IS
//! decision for this record). Original: the Task IJ2
//! readability rewrite in `src/app/0824/app_fn_08243124.c`.
//!
//! What it does (traced from the body): builds an 8-byte
//! local slot whose word at +4 starts as `value`, passes the
//! slot to the first helper (key 0x11, target `target`);
//! on success merges the low nibble of `value` into the
//! slot's byte at +4 (high nibble preserved) and passes the
//! slot to the second helper. Returns the failing helper's
//! result, else the second helper's. Arguments 2..3 unused.

#![no_std]

extern "C" {
    fn ext_08242f58(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08242f66(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn indexed_byte_low_nibble_update__08243124(
    target: u32,
    value: u32,
    _unused2: u32,
    _unused3: u32,
) -> u32 {
    let mut slot_buf = [0u32; 2];
    let slot_word_addr = slot_buf.as_mut_ptr() as u32 + 4;
    // Volatile local-slot setup and the FFI calls: the
    // unsafe boundary. The zeroing is volatile byte by byte
    // and the +4 word store is volatile, both as in the C;
    // the nibble merge below is a plain access in the C and
    // stays a safe array access here.
    let first = unsafe {
        let base = slot_buf.as_mut_ptr() as *mut u8;
        let mut zp = base;
        while zp < base.add(8) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        core::ptr::write_volatile(base.add(4) as *mut u32, value);
        ext_08242f58(target, 0x11, slot_word_addr, 1)
    };
    if first != 0 {
        return first;
    }
    let bytes = slot_buf[1].to_le_bytes();
    let merged = (bytes[0] & !0x0Fu8) | (value as u8 & 0x0F);
    slot_buf[1] = u32::from_le_bytes([merged, bytes[1], bytes[2], bytes[3]]);
    // FFI call: the unsafe boundary.
    unsafe { ext_08242f66(target, 0x11, slot_word_addr, 1) }
}
