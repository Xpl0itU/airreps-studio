//! S865 stock function at 0x08355554 — Rust port (Task IR),
//! refactored under Task IV batch 2. Original: the Task IJ2
//! readability rewrite in `src/app/0835/app_fn_08355554.c`.
//!
//! What it does (traced from the body): a fixed bring-up
//! sequence for the record selected by the index byte at
//! 0x0402445C: the record base is index * 0x1B4 +
//! 0x04025B98. A first callee's result threads through the
//! sequence. The record word at +1404 is written to the
//! register block at 0xB0010000 + 388 and fed to a second
//! callee; the word at +1412 (plus 0x48) goes to a third
//! (with the first word still in the fourth slot); the
//! byte at 0x04025B98 + 925 is copied to register +1297,
//! +1296 is cleared, the constant 0xEB31 is written to
//! register +416 and 1 to +420; the record halfword at
//! +1676 feeds two more callees; the running result is
//! stored at 0x14245CB0, 6 is stored at 0x0402445C + 28 and
//! 0x04012BBD at +20, and the result is returned. The first
//! argument is unused; arguments 1..3 thread through the
//! callees.

#![no_std]

extern "C" {
    fn ext_0834baf4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e14c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e52c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e598(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08365b34(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08355554(_unused0: u32, word1: u32, word2: u32, word3: u32) -> u32 {
    const STATE: u32 = 0x0402445C;
    const REGS: u32 = 0xB0010000;
    // Volatile read of the index byte at the state base:
    // the unsafe boundary, as in the C.
    let index = unsafe { core::ptr::read_volatile(STATE as *const u8) } as u32;
    // FFI first call: the unsafe boundary. The chain binds
    // each ext_ name to the stock callee.
    let mut result = unsafe { ext_0834baf4(9, word1, word2, word3) };
    let rec = 0x1B4u32.wrapping_mul(index).wrapping_add(0x04025B98);
    // Volatile read of the record word at +1404, its store
    // to the register block, and the second call: the
    // unsafe boundary.
    let word1404 = unsafe {
        let word = core::ptr::read_volatile((rec + 1404) as *const u32);
        core::ptr::write_volatile((REGS + 388) as *mut u32, word);
        word
    };
    result = unsafe { ext_0835e14c(result, word1, word2, word1404) };
    // Volatile read of the record word at +1412 and the
    // third call: the unsafe boundary.
    result = unsafe {
        let word1412 = core::ptr::read_volatile((rec + 1412) as *const u32);
        ext_0835e598(word1412.wrapping_add(0x48), word1, word2, word1404)
    };
    // Volatile register-block byte/word writes, in the C's
    // order: the unsafe boundary.
    unsafe {
        let byte925 = core::ptr::read_volatile((0x04025B98u32 + 925) as *const u8);
        core::ptr::write_volatile((REGS + 1297) as *mut u8, byte925);
        core::ptr::write_volatile((REGS + 1296) as *mut u8, 0);
        core::ptr::write_volatile((REGS + 416) as *mut u32, 0xEB31);
        core::ptr::write_volatile((REGS + 420) as *mut u8, 1);
    }
    // Volatile read of the record halfword at +1676 and
    // the two threading calls: the unsafe boundary.
    result = unsafe {
        let half = core::ptr::read_volatile((rec + 1676) as *const u16) as u32;
        let stepped = ext_08365b34(half, word1, word2, 1);
        ext_0835e52c(stepped, word1, word2, 1)
    };
    // Volatile result store and the two state stores: the
    // unsafe boundary.
    unsafe {
        core::ptr::write_volatile(0x14245CB0 as *mut u32, result);
        core::ptr::write_volatile((STATE + 28) as *mut u32, 6);
        core::ptr::write_volatile((STATE + 20) as *mut u32, 0x04012BBD);
    }
    result
}
