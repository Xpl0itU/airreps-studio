//! S865 stock function at 0x0825a0fc — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0825/app_fn_0825a0fc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: partial — the mechanics are fully
//! traced (a descriptor is assembled in the frame from the constant record at 0x0830ACCA plus
//! the second argument, a validate callee runs over
//! it, a conditional second validation can stamp the
//! descriptor's tag byte to 3, and a submit callee
//! finishes), but the descriptor's role is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08259cc0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08259ef4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825f03c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Task JU frame-model fix: the frame is a stack
// local (MaybeUninit, initialised by the entry's
// volatile zeroing) rather than a static, so this
// object carries no .bss section.

/// Constant record the descriptor is built from.
const RECORD: u32 = 0x0830ACCA;

#[no_mangle]
pub extern "C" fn fn_0825a0fc(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses to the frame and the constant record: the unsafe
    // boundary (fixed addresses; the frame is the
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
        let s = RECORD as *const u8;
        let w0 = core::ptr::read_volatile(s as *const u32);
        let w1 = core::ptr::read_volatile(s.add(4) as *const u32);
        core::ptr::write_volatile(bp.add(996) as *mut u32, w0);
        core::ptr::write_volatile(bp.add(1000) as *mut u32, w1);
        let h = core::ptr::read_volatile(s.add(8) as *const u16) as u32;
        let b = core::ptr::read_volatile(s.add(10)) as u32;
        core::ptr::write_volatile(bp.add(1004) as *mut u16, h as u16);
        core::ptr::write_volatile(bp.add(1006), b as u8);
        core::ptr::write_volatile(bp.add(1003), a1 as u8);
        let mut r3v = frame_addr + 1004;
        let v = ext_0825f03c(w0, h, b, r3v);
        if v == 1 && a1 == 1 {
            let t = ext_08259cc0(a0, h, b, r3v);
            if t == 1 {
                r3v = 3;
                core::ptr::write_volatile(bp.add(1003), 3);
            }
        }
        ext_08259ef4(a0, frame_addr + 996, 0x0B, r3v)
    }
}
