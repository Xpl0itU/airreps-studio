//! S865 stock function at 0x082075e8 — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/0820/app_fn_082075e8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV3 (the local buffer is
//! MaybeUninit + volatile init, then a safe byte array;
//! scoped volatile helpers elsewhere).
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
/// Entry stride.
const ENTRY_STRIDE: u32 = 32;
/// The entry byte's offset within an entry.
const ENTRY_BYTE_20: u32 = 20;
// Caller-struct offsets.
const OBJ_INDEX_BYTE_25: u32 = 25;
const OBJ_WORD_72: u32 = 72;

/// Volatile byte read at a raw address (the caller's
/// struct and the entry table are raw addresses of
/// unprovable extent).
#[inline(always)]
fn read_u8(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[no_mangle]
pub extern "C" fn process_table_entry__082075e8(obj: u32, value: u32, fwd2: u32, _a3: u32) -> u32 {
    // The C's 8-byte local buffer: zero word, zero
    // halfword, then the value's high halfword bytes.
    let mut buf = core::mem::MaybeUninit::<[u8; 8]>::uninit();
    let bp = buf.as_mut_ptr() as *mut u8;
    // Volatile zeroing: one scoped block for the
    // compound raw operation (the chain-honest
    // initialisation; see the v2 standard §2).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(8) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    // The buffer is function-owned and fully zeroed
    // above: the two byte writes are plain safe code
    // (v2 §5, owned-memory rule); the view ends before
    // the address crosses the FFI boundary.
    {
        let bytes = unsafe { buf.assume_init_mut() };
        bytes[6] = (value >> 16) as u8;
        bytes[7] = (value >> 24) as u8;
    }
    let index = read_u8(obj.wrapping_add(OBJ_INDEX_BYTE_25)) as u32;
    let entry = read_u8(TABLE.wrapping_add(index * ENTRY_STRIDE + ENTRY_BYTE_20)) as u32;
    if entry != 0 && value != 0 {
        let buf_addr = bp as u32;
        let head = read_u16(obj) as u32;
        unsafe { ext_0820756c(buf_addr, head, index, entry) };
        let word72 = read_u32(obj.wrapping_add(OBJ_WORD_72));
        if unsafe { ext_082204f0(buf_addr, word72, index, entry) } != 0 {
            unsafe { ext_08309260(0x08338CC0, 0x06068C22, 0, entry) };
        }
    }
    unsafe { ext_08206ed8(obj, value, fwd2, entry) }
}
