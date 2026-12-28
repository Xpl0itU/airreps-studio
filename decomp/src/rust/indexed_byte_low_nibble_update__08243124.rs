//! S865 stock function at 0x08243124 — Rust port (Task IR3),
//! refactored and renamed under Task IV (name: Task IS
//! decision for this record). Original: the Task IJ2
//! readability rewrite in `src/app/0824/app_fn_08243124.c`.
//! Rewritten to idiom standard v2 under Task IV4 (scoped
//! volatile helpers, the slot zeroing as one scoped
//! block, FFI calls in their own scoped blocks, the
//! initialised slot read back as a safe array).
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

/// The helper key this record uses.
const KEY: u32 = 0x11;

/// Volatile word store at a raw address (the local
/// slot during setup, written through the C's volatile
/// discipline).
#[inline(always)]
fn write_u32(addr: *mut u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr, value) }
}

#[no_mangle]
pub extern "C" fn indexed_byte_low_nibble_update__08243124(
    target: u32,
    value: u32,
    _unused2: u32,
    _unused3: u32,
) -> u32 {
    // The C's 8-byte local slot. It is zeroed volatile
    // byte by byte and its +4 word stored volatile, both
    // as in the C; after that initialisation the slot is
    // function-owned memory and is read back as a safe
    // array (the v2 owned-buffer rule).
    let mut slot_buf = core::mem::MaybeUninit::<[u32; 2]>::uninit();
    let base = slot_buf.as_mut_ptr() as *mut u8;
    let slot_word_addr = base as u32 + 4;
    // Slot zeroing: one scoped block for the compound
    // raw operation.
    unsafe {
        let mut zp = base;
        while zp < base.add(8) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    write_u32((base as *mut u32).wrapping_add(1), value);
    // FFI call: the unsafe boundary.
    let first = unsafe { ext_08242f58(target, KEY, slot_word_addr, 1) };
    if first != 0 {
        return first;
    }
    let slot = unsafe { slot_buf.assume_init_mut() };
    let bytes = slot[1].to_le_bytes();
    let merged = (bytes[0] & !0x0Fu8) | (value as u8 & 0x0F);
    slot[1] = u32::from_le_bytes([merged, bytes[1], bytes[2], bytes[3]]);
    // FFI call: the unsafe boundary.
    unsafe { ext_08242f66(target, KEY, slot_word_addr, 1) }
}
