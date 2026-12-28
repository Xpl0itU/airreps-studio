//! S865 stock function at 0x082883bc — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/0828/app_fn_082883bc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped blocks and
//! helpers, control flow in safe code).
//!
//! The frame is the C's function-local static working
//! buffer; here it is a stack local since the Task JU
//! frame-model fix (see the note at the declaration),
//! zeroed over its first 1024 bytes on entry exactly
//! as in the C.

#![no_std]

extern "C" {
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08279960(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Task JU frame-model fix: the frame is a stack
// local (MaybeUninit, initialised by the entry's
// volatile zeroing) rather than a static, so this
// object carries no .bss section.

/// The descriptor record lives at frame + 992.
const RECORD_OFF: usize = 992;

/// Volatile byte store at a raw address inside the
/// frame.
#[inline(always)]
fn write_u8(addr: *mut u8, value: u8) {
    unsafe { core::ptr::write_volatile(addr, value) }
}

/// Volatile halfword store at a raw address.
#[inline(always)]
fn write_u16(addr: *mut u8, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: *mut u8, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn build_descriptor__082883bc(obj: u32, byte_field: u32, word_field: u32, half_field: u32) -> u32 {
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (the volatile loop is the chain-
    // honest initialisation; see the v2 standard §2).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    if obj == 0 {
        unsafe { ext_081fc7fc(0, 0x060E1E7A + 0x58, 0x060E1E7A, 0xAB) };
    }
    // Descriptor fields at record +0/+1/+2/+4, in the
    // C's store order.
    write_u8(bp.wrapping_add(RECORD_OFF), 0x18);
    write_u8(bp.wrapping_add(RECORD_OFF + 1), byte_field as u8);
    write_u16(bp.wrapping_add(RECORD_OFF + 2), half_field as u16);
    write_u32(bp.wrapping_add(RECORD_OFF + 4), word_field);
    unsafe { ext_08279960(obj, (bp as u32).wrapping_add(RECORD_OFF as u32), 0, 0x18) }
}
