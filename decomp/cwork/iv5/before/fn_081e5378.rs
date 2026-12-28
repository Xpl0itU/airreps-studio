//! S865 stock function at 0x081e5378 — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/081e/app_fn_081e5378.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: partial — the mechanics are fully
//! traced (a lookup callee resolves an object from a
//! two-word frame key; the object's counter fields at
//! +16/+20 are advanced, its fields are packed into
//! frame bytes at +1004..+1012, its tail word is
//! published to 0x14230344, and a one-shot flag at
//! 0x14230341 gates a final callee), but the object's
//! role is not established, so the entry keeps its
//! fn_ name.

#![no_std]

extern "C" {
    fn ext_081dd958(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08305498(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Task JU frame-model fix: the frame is a stack
// local (MaybeUninit, initialised by the entry's
// volatile zeroing) rather than a static, so this
// object carries no .bss section.

/// Published tail word and one-shot flag cells.
const TAIL_CELL: u32 = 0x14230344;
const FLAG_CELL: u32 = 0x14230341;

#[no_mangle]
pub extern "C" fn fn_081e5378(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses to the frame and the resolved object: the unsafe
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
        core::ptr::write_volatile(bp.add(992) as *mut u32, a0);
        core::ptr::write_volatile(bp.add(996) as *mut u32, a1);
        let obj = ext_08305498(frame_addr + 992, a1, a2, a3) as *mut u8;
        let f20 = core::ptr::read_volatile(obj.add(20) as *const u32);
        core::ptr::write_volatile(obj.add(20) as *mut u32, f20 + 0x76C);
        let f16 = core::ptr::read_volatile(obj.add(16) as *const u32);
        let r1v = f20.wrapping_sub(0x78);
        core::ptr::write_volatile(obj.add(16) as *mut u32, f16 + 1);
        if r1v > 0x7F {
            return 0;
        }
        let byte_from = |off: usize| {
            (core::ptr::read_volatile(obj.add(off) as *const u32)) as u8
        };
        core::ptr::write_volatile(bp.add(1010), (f20 + 0x788) as u8);
        core::ptr::write_volatile(bp.add(1008), (f16 + 1) as u8);
        core::ptr::write_volatile(bp.add(1007), byte_from(12));
        core::ptr::write_volatile(bp.add(1006), byte_from(8));
        core::ptr::write_volatile(bp.add(1005), byte_from(4));
        core::ptr::write_volatile(bp.add(1004), byte_from(0));
        core::ptr::write_volatile(bp.add(1009), byte_from(24));
        core::ptr::write_volatile(bp.add(1012) as *mut u16, 0);
        let tail = core::ptr::read_volatile(obj.add(32) as *const u32);
        core::ptr::write_volatile(TAIL_CELL as *mut u32, tail);
        let flag = core::ptr::read_volatile(FLAG_CELL as *const u8) as u32;
        if flag != 0 {
            return 1;
        }
        let t = ext_081dd958(frame_addr + 1004, r1v, tail, flag);
        if t != 0 {
            return 0;
        }
        core::ptr::write_volatile(FLAG_CELL as *mut u8, 1);
        1
    }
}
