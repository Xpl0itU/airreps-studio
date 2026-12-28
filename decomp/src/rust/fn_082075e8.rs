//! S865 stock function at 0x082075e8 — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/0820/app_fn_082075e8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_08206ed8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820756c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082204f0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082075e8(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe
    // boundary. The local buffer reproduces the C's
    // frame bytes exactly: six zeroed bytes plus the
    // high half of a1 in the top two bytes.
    unsafe {
        let idx = core::ptr::read_volatile((a0 as *mut u8).add(25)) as u32;
        let ent = core::ptr::read_volatile(
            (0x14232708u32.wrapping_add(idx << 5).wrapping_add(20)) as *const u8,
        ) as u32;
        if ent != 0 && a1 != 0 {
            let mut buf = core::mem::MaybeUninit::<[u32; 2]>::uninit();
            let bp = buf.as_mut_ptr() as *mut u8;
            let bufaddr = bp as u32;
            core::ptr::write(bp as *mut u32, 0);
            core::ptr::write(bp.add(4) as *mut u16, 0);
            core::ptr::write(bp.add(6) as *mut u16, (a1 >> 16) as u16);
            let w = core::ptr::read_volatile(a0 as *const u16) as u32;
            ext_0820756c(bufaddr, w, idx, ent);
            let v72 = core::ptr::read_volatile((a0 as *mut u8).add(72) as *const u32);
            if ext_082204f0(bufaddr, v72, idx, ent) != 0 {
                ext_08309260(0x08338CC0, 0x06068C22, 0, ent);
            }
        }
        ext_08206ed8(a0, a1, a2, ent)
    }
}
