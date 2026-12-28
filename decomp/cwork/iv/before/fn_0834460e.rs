//! S865 stock function at 0x0834460e — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/0834/app_fn_0834460e.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

#[no_mangle]
pub extern "C" fn fn_0834460e(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile accesses over the caller-supplied buffer:
    // the unsafe boundary. The count follows the C's IT
    // arm on the flags of (0 - (x + 1)) exactly.
    unsafe {
        if a0 == 0 {
            return 0xFFFFFFFF;
        }
        let x = core::ptr::read_volatile(a0 as *const u8) as u32;
        let y = core::ptr::read_volatile((a0 as *mut u8).add(1)) as u32;
        if y == x {
            return !2;
        }
        let t = x.wrapping_add(1);
        let neg = 0u32.wrapping_sub(t);
        let mut cnt = t & 0x1F;
        if (neg as i32) >= 0 {
            cnt = 0u32.wrapping_sub(neg & 0x1F);
        }
        cnt &= 0xFF;
        if a1 != 0 {
            let idx = a0.wrapping_add(x << 2);
            let w = core::ptr::read_volatile((idx as *mut u8).add(4) as *const u32);
            core::ptr::write_volatile(a1 as *mut u32, w);
        }
        core::ptr::write_volatile(a0 as *mut u8, cnt as u8);
        cnt
    }
}
