//! S865 stock function at 0x0825e0ec — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/0825/app_fn_0825e0ec.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped frame helpers
//! with named offsets, the frame zeroing as one scoped
//! block, FFI calls in their own scoped blocks).
//!
//! Understanding: partial — the mechanics are fully
//! traced (a 16-byte slot in the frame is
//! cleared and keyed by the second argument, the
//! first argument selects a code in 1..=4, an option
//! bit is set in the slot when the key is nonzero,
//! and the result is whether the dispatch callee's
//! return value is a single-bit word, via count of
//! leading zeros), but the dispatch's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08256ac0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Task JU frame-model fix: the frame is a stack
// local (MaybeUninit, initialised by the entry's
// volatile zeroing) rather than a static, so this
// object carries no .bss section.

/// Frame offsets (mechanical): the key word and the
/// slot the dispatch runs over.
const KEY_WORD_OFF_984: usize = 984;
const SLOT_OFF_992: usize = 992;
const SLOT_HALF_OFF_996: usize = 996;

/// Volatile word store into the frame at `off` (the
/// frame is the chain's raw model, never a reference).
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u32, value) }
}

/// Volatile halfword read from the frame at `off`.
#[inline(always)]
fn frame_read_u16(bp: *mut u8, off: usize) -> u32 {
    unsafe { core::ptr::read_volatile(bp.add(off) as *const u16) as u32 }
}

/// Volatile halfword store into the frame at `off`.
#[inline(always)]
fn frame_write_u16(bp: *mut u8, off: usize, value: u16) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn fn_0825e0ec(selector: u32, key: u32, _unused2: u32, fwd3: u32) -> u32 {
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation. Only the first 1024 bytes are
    // zeroed, as in the C.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let frame_addr = bp as u32;
    let slot = frame_addr + SLOT_OFF_992 as u32;
    unsafe { ext_082665c0(slot, 0, 0x10, fwd3) };
    frame_write_u32(bp, KEY_WORD_OFF_984, key);
    unsafe { ext_08309260(0x08339008, 0x060B97FA, 2, selector) };
    let code = selector.wrapping_sub(1);
    if code > 3 {
        unsafe { ext_08309260(0x08339008, 0x060B984B, 0, code) };
        return 0;
    }
    frame_write_u32(bp, SLOT_OFF_992, selector.wrapping_add(0x34));
    if key != 0 {
        let half = frame_read_u16(bp, SLOT_HALF_OFF_996) | 4;
        frame_write_u16(bp, SLOT_HALF_OFF_996, half as u16);
    }
    let dispatched = unsafe { ext_08256ac0(slot, 0, 2, code) };
    let clz = if dispatched != 0 { dispatched.leading_zeros() } else { 32 };
    clz >> 5
}
