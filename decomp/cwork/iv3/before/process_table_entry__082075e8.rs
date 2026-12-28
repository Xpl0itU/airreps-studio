//! S865 stock function at 0x082075e8 — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/0820/app_fn_082075e8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: full (mechanics) — looks up the
//! entry byte for the caller's index byte (at +25)
//! in the table at 0x14232708 (32-byte entries, byte
//! at +20). When the entry is nonzero and the second
//! argument is nonzero, it builds an 8-byte local
//! buffer (zero word, zero halfword, the second
//! argument's high halfword) and runs two callees
//! over it, logging when the second reports nonzero.
//! The tail callee always runs and its result is
//! returned.

#![no_std]

extern "C" {
    fn ext_08206ed8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820756c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082204f0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Entry table base; entries are 32 bytes, the entry
/// byte sits at +20.
const TABLE: u32 = 0x14232708;

#[no_mangle]
pub extern "C" fn process_table_entry__082075e8(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The 8-byte buffer is a plain local array (safe);
    // only its address crosses the FFI boundary.
    let mut buf = [0u8; 8];
    buf[6] = (a1 >> 16) as u8;
    buf[7] = (a1 >> 24) as u8;
    // FFI calls and volatile accesses to the caller's
    // struct and the entry table: the unsafe boundary
    // (raw addresses of unprovable extent).
    unsafe {
        let obj = a0 as *const u8;
        let index = core::ptr::read_volatile(obj.add(25)) as u32;
        let entry = core::ptr::read_volatile(
            (TABLE.wrapping_add((index << 5) + 20)) as *const u8,
        ) as u32;
        if entry != 0 && a1 != 0 {
            let buf_addr = buf.as_mut_ptr() as u32;
            let head = core::ptr::read_volatile(obj as *const u16) as u32;
            ext_0820756c(buf_addr, head, index, entry);
            let word72 = core::ptr::read_volatile(obj.add(72) as *const u32);
            if ext_082204f0(buf_addr, word72, index, entry) != 0 {
                ext_08309260(0x08338CC0, 0x06068C22, 0, entry);
            }
        }
        ext_08206ed8(a0, a1, a2, entry)
    }
}
