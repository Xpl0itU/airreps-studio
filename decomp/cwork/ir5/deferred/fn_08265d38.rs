//! S865 stock function at 0x08265d38 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0826/app_fn_08265d38.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a descriptor table is built in the persistent frame
//! at +944..+980 from a2-relative pointers and a1, a log
//! call runs, the cell at +980 is re-read and fed to a
//! second callee and back into +944, the table is rebuilt
//! in a permuted order, and a second log call closes the
//! sequence; returns 3), but what the descriptor drives
//! is not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08265d24(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Frame backing store (the C's function-local static).
static mut FRAME: [u32; 512] = [0; 512];

#[no_mangle]
pub extern "C" fn fn_08265d38(_a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses to the persistent
    // frame: the unsafe boundary (the frame is the
    // chain's frame model). Only the first 1024 bytes of
    // the frame are zeroed, as in the C.
    unsafe {
        let bp = core::ptr::addr_of_mut!(FRAME) as *mut u8;
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let st = |off: usize, val: u32| {
            core::ptr::write_volatile(bp.add(off) as *mut u32, val)
        };
        st(944, a2);
        st(948, a2.wrapping_add(6));
        st(980, a1);
        st(960, a2.wrapping_add(24));
        st(964, a2.wrapping_add(30));
        st(952, a2.wrapping_add(12));
        st(956, a2.wrapping_add(18));
        ext_08309260(0x08339414, 0x060C1CC3u32.wrapping_add(0x22D), 7, a1);
        let cell = core::ptr::read_volatile(bp.add(980) as *const u32);
        ext_08265d24(cell, 0x060C1CC3u32.wrapping_add(0x22D), 7, cell);
        st(944, core::ptr::read_volatile(bp.add(980) as *const u32));
        st(964, a2.wrapping_add(24));
        st(968, a2.wrapping_add(30));
        st(956, a2.wrapping_add(12));
        st(960, a2.wrapping_add(18));
        st(948, a2);
        st(952, a2.wrapping_add(6));
        ext_08309260(0x08339414, 0x060C1CC3u32.wrapping_add(0x287), 8, 3);
        3
    }
}
