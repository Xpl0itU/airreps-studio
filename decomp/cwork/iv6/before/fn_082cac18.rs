//! S865 stock function at 0x082cac18 — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/082c/app_fn_082cac18.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: partial — the mechanics are fully
//! traced (a state machine over the byte at the first
//! argument, gated by a callee verdict: state 0 runs
//! an init callee and advances to 1; state 1 computes
//! an address from the peripheral register at
//! 0xB0010000 + 260 and the context struct, runs three
//! callees and publishes the address; state 2 runs a
//! request callee and forwards its handle; anything
//! else runs the assert-style callee), but the
//! protocol's meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cab84(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cf614(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cf654(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d261e(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2d38(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2e18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Context struct pointer cell.
const CTX_CELL: u32 = 0x14242DCC;
/// Peripheral register holding the address base.
const PERIPH: u32 = 0xB0010000;

#[no_mangle]
pub extern "C" fn fn_082cac18(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame: the argument triple is
    // staged at +992..+1000. The frame is part of the
    // chain's frame model, so it stays a raw buffer;
    // only the first 1024 bytes are zeroed, as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses to the frame,
    // the state struct and the context struct: the
    // unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        core::ptr::write_volatile(bp.add(992) as *mut u32, a0);
        core::ptr::write_volatile(bp.add(996) as *mut u32, a1);
        core::ptr::write_volatile(bp.add(1000) as *mut u32, a2);
        let obj = a0 as *mut u8;
        let ctx = core::ptr::read_volatile(CTX_CELL as *const u32) as *mut u8;
        let count = core::ptr::read_volatile(ctx.add(4)) as u32;
        if ext_082d2d38(count, a0, a2, a3) == 0 {
            return 1;
        }
        let state = core::ptr::read_volatile(obj) as u32;
        match state {
            1 => {
                let reg = core::ptr::read_volatile((PERIPH as *const u8).add(260) as *const u32);
                let addr = (reg & !3)
                    .wrapping_add(core::ptr::read_volatile(ctx.add(176) as *const u32));
                let field12 = core::ptr::read_volatile(obj.add(12) as *const u32);
                ext_082cf614(count, state, 0x0C, field12);
                let saved = core::ptr::read_volatile(obj.add(1)) as u32;
                core::ptr::write_volatile(bp.add(996) as *mut u32, saved);
                let node = ext_082d2e18(a0, saved, 0x0C, field12);
                let staged = core::ptr::read_volatile(bp.add(996) as *const u32);
                ext_082cab84(ctx as u32, staged, node, field12);
                let mut calc = addr & !0xF0000000;
                calc &= !1;
                calc = calc.wrapping_add(
                    (core::ptr::read_volatile(ctx.add(124) as *const u16) as u32) << 1,
                );
                calc &= !0xF0000000;
                core::ptr::write_volatile(ctx.add(140) as *mut u32, calc);
                core::ptr::write_volatile(obj, 2);
                0
            }
            2 => {
                let cell = core::ptr::read_volatile(CTX_CELL as *const u32);
                let tag = (core::ptr::read_volatile(obj.add(1)) as u32) | 0xFE;
                let handle = ext_082d261e(cell + 0x334, tag, 0x11, 4);
                if handle == 0 {
                    return 1;
                }
                core::ptr::write_volatile((0x142422A4 as *mut u8).add(122), 0);
                let tag = (core::ptr::read_volatile(obj.add(1)) as u32) | 0xFE;
                ext_08309150(handle, tag, 0, 0x142422A4);
                state
            }
            0 => {
                let u = ext_082cf654(0x0C, a0, a2, a3);
                core::ptr::write_volatile(obj.add(8) as *mut u16, u as u16);
                core::ptr::write_volatile(obj, 1);
                1
            }
            _ => {
                ext_08267dd4(0x0832E881, 0x083304F9, 0x313, a3);
                0
            }
        }
    }
}
