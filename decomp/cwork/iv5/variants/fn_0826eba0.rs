//! S865 stock function at 0x0826eba0 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0826/app_fn_0826eba0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped frame helpers
//! with named offsets, the frame zeroing as one scoped
//! block, FFI calls in their own scoped blocks).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a setup callee, a probe whose failure exits through a
//! cleanup callee with 0x03FFFFF1, three segment copies
//! into the object at the probe result, a validation whose
//! outcome picks the code 0x15 or copies a halfword and
//! picks 7, then a two-word descriptor staged in the frame
//! at +992/+996 feeds the final three calls), but what the
//! objects or the codes represent is not established, so
//! the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_0826e720(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826ea28(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08270990(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08282f24(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08282f54(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Task JU frame-model fix: the frame is a stack
// local (MaybeUninit, initialised by the entry's
// volatile zeroing) rather than a static, so this
// object carries no .bss section.

/// Frame offsets of the staged descriptor words.
const DESC_WORD_OFF_992: usize = 992;
const DESC_WORD_OFF_996: usize = 996;
/// The probe-failure error word.
const ERROR_WORD: u32 = 0x03FFFFF1;

/// Volatile halfword read at a raw address (the caller
/// objects are raw memory).
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Volatile word store into the frame at `off` (the
/// frame is the chain's raw model, never a reference).
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_0826eba0(fwd0: u32, source: u32, fwd2: u32, fwd3: u32) -> u32 {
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
    unsafe { ext_082832d0(fwd0, source, fwd2, fwd3) };
    let target = unsafe { ext_0826ea28(fwd0, source, fwd2, fwd3) };
    if target == 0 {
        unsafe { ext_082832ec(target, source, fwd2, fwd3) };
        return ERROR_WORD;
    }
    let source_plus_5 = source.wrapping_add(5);
    unsafe { ext_08283798(target.wrapping_add(0x1D), source.wrapping_add(3), 2, fwd3) };
    unsafe { ext_08282f24(target.wrapping_add(9), source_plus_5, 2, fwd3) };
    let validation = unsafe { ext_08282f54(source_plus_5, source_plus_5, 2, fwd3) };
    let code = if validation == 0 {
        0x15
    } else {
        write_u16(source_plus_5, read_u16(target.wrapping_add(21)) as u16);
        7
    };
    frame_write_u32(bp, DESC_WORD_OFF_992, 0x20050000);
    frame_write_u32(bp, DESC_WORD_OFF_996, 0x0826E915);
    let first_result = unsafe { ext_0826e720(fwd0, source, code, 8) };
    let second_result = unsafe { ext_08270990(0, source, code, 8) };
    unsafe { ext_082832ec(second_result, source, code, 8) };
    first_result
}
