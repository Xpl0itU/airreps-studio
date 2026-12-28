//! S865 stock function at 0x0824b16c — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/0824/app_fn_0824b16c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped volatile
//! helpers, the frame zeroing as one scoped block, FFI
//! calls in their own scoped blocks).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a one-shot initialisation guarded by the flag byte at
//! 0x1423AE24: a log call fires only when the flag is
//! already set; three 6-byte constant strings are copied
//! into the frame record at +992, a callee validates the
//! first slot over an 0x12 range, and the flag is set only
//! when that validation returns zero), but what the
//! strings or the flag represent is not established, so
//! the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08255668(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// One-shot flag byte.
const FLAG: u32 = 0x1423AE24;
/// Frame offset of the record the strings land in.
const RECORD_OFF_992: u32 = 992;
/// String slot offsets within the record.
const SLOT_OFF_4: u32 = 4;
const SLOT_OFF_10: u32 = 10;
const SLOT_OFF_16: u32 = 16;
/// The constant string sources.
const STR_SRC_1: u32 = 0x1423AE32;
const STR_SRC_2: u32 = 0x1423AE7E;
const STR_SRC_3: u32 = 0x1423AECA;

/// Volatile byte read at a raw address (the flag byte is
/// raw memory at a fixed address).
#[inline(always)]
fn read_u8(addr: u32) -> u8 {
    unsafe { core::ptr::read_volatile(addr as *const u8) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn fn_0824b16c(_unused0: u32, _unused1: u32, _unused2: u32, fwd3: u32) -> u32 {
    // The C's 2048-byte frame; only raw-pointer accesses
    // below touch it, exactly as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation. Only the first 1024 bytes of the
    // frame are zeroed, as in the C.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    if read_u8(FLAG) != 0 {
        unsafe { ext_08309260(0x08339008, 0x060A5E07, 0, fwd3) };
    }
    let record = (bp as u32).wrapping_add(RECORD_OFF_992);
    unsafe { ext_08309de0(record.wrapping_add(SLOT_OFF_4), STR_SRC_1, 6, fwd3) };
    unsafe { ext_08309de0(record.wrapping_add(SLOT_OFF_10), STR_SRC_2, 6, fwd3) };
    unsafe { ext_08309de0(record.wrapping_add(SLOT_OFF_16), STR_SRC_3, 6, fwd3) };
    let result = unsafe { ext_08255668(0x16, 0, record.wrapping_add(SLOT_OFF_4), 0x12) };
    if result == 0 {
        write_u8(FLAG, 1);
    }
    result
}
