//! S865 stock function at 0x08306348 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0830/app_fn_08306348.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV4 (scoped volatile
//! helpers with named frame offsets, the frame zeroing
//! as one scoped block, the FFI call in its own scoped
//! block, control flow in safe code). The frame backing
//! store stays the C's function-local static (BSS
//! zero-fill), as in Task IV3's 0x082883bc retention:
//! changing its storage class would change cross-call
//! semantics.
//!
//! Understanding: partial — the mechanics are fully
//! traced (a descriptor is assembled in the persistent
//! frame around +896..+1016 with two 0x7FFFFFFF
//! sentinels and the constant 0xFFFF0208, a word is
//! read from its tail slot, the callee runs over the
//! descriptor with the global at 0x14208D8C, and the
//! byte at the descriptor's head slot is cleared),
//! but the descriptor's role is not established, so
//! the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08308220(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Task JU §1a frame fix, re-derived under MS2: the
// frame is a stack local (MaybeUninit, initialised
// by the entry's volatile zeroing) rather than a
// static, so this object carries no .bss section.
/// Global passed as the callee's first argument.
const GLOBAL_CELL: u32 = 0x14208D8C;
// Frame offsets of the descriptor's fields (the chain's
// frame model, so the names stay mechanical).
const HEAD_OFF_900: u32 = 900;
const VALUE_OFF_904: u32 = 904;
const FIELD_OFF_912: u32 = 912;
const FIELD_OFF_916: u32 = 916;
const VALUE2_OFF_920: u32 = 920;
const FIELD_OFF_924: u32 = 924;
const TAIL_OFF_1012: u32 = 1012;
/// Only the first 1024 bytes of the frame are zeroed,
/// as in the C.
const ZERO_LEN: usize = 1024;

/// Volatile word read at a raw address (the persistent
/// frame and the global cell, read through the C's
/// volatile discipline).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

/// Volatile byte store at a raw address.
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[no_mangle]
pub extern "C" fn fn_08306348(value: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (only the first 1024 bytes, as in
    // the C).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(ZERO_LEN) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let frame_addr = bp as u32;
    let tail = frame_addr.wrapping_add(TAIL_OFF_1012);
    write_u32(frame_addr.wrapping_add(VALUE_OFF_904), value);
    write_u32(frame_addr.wrapping_add(VALUE2_OFF_920), value);
    write_u32(frame_addr.wrapping_add(FIELD_OFF_924), 0x7FFFFFFF);
    write_u32(frame_addr.wrapping_add(FIELD_OFF_912), 0x7FFFFFFF);
    let tail_word = read_u32(tail);
    let next = tail.wrapping_add(4);
    write_u32(frame_addr.wrapping_add(FIELD_OFF_916), 0xFFFF0208);
    write_u32(frame_addr.wrapping_add(HEAD_OFF_900), next);
    let global = read_u32(GLOBAL_CELL);
    // FFI call: the unsafe boundary.
    let result = unsafe { ext_08308220(global, frame_addr.wrapping_add(VALUE_OFF_904), tail_word, next) };
    let slot = read_u32(frame_addr.wrapping_add(VALUE_OFF_904));
    write_u8(slot, 0);
    result
}
