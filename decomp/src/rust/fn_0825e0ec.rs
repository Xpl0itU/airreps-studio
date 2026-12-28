//! S865 stock function at 0x0825e0ec — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/0825/app_fn_0825e0ec.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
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


#[no_mangle]
pub extern "C" fn fn_0825e0ec(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses to the frame: the unsafe boundary (the frame is the
    // chain's frame model). Only the first 1024 bytes
    // are zeroed, as in the C.
    unsafe {
        let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
        let bp = frame.as_mut_ptr() as *mut u8;
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        let slot = frame_addr + 992;
        ext_082665c0(slot, 0, 0x10, a3);
        core::ptr::write_volatile(bp.add(984) as *mut u32, a1);
        ext_08309260(0x08339008, 0x060B97FA, 2, a0);
        let code = a0.wrapping_sub(1);
        if code > 3 {
            ext_08309260(0x08339008, 0x060B984B, 0, code);
            return 0;
        }
        core::ptr::write_volatile(bp.add(992) as *mut u32, a0 + 0x34);
        if a1 != 0 {
            let h = core::ptr::read_volatile(bp.add(996) as *const u16) | 4;
            core::ptr::write_volatile(bp.add(996) as *mut u16, h);
        }
        let v = ext_08256ac0(slot, 0, 2, code);
        let clz = if v != 0 { v.leading_zeros() } else { 32 };
        clz >> 5
    }
}
