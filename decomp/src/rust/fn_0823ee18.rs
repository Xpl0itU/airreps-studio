//! S865 stock function at 0x0823ee18 — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ2
//! readability rewrite in `src/app/0823/app_fn_0823ee18.c`.
//!
//! What it does (traced from the body): primes a 16-byte
//! stack buffer (volatile-zeroed) with a callee writing at
//! buffer + 4, then loops: it reads the fixed byte at
//! 0x14239FCC + 1, probes with it, and refreshes the buffer
//! word at +8 through a second callee; a nonzero refresh
//! ends the loop, as does a nonzero combine call on the
//! buffer words at +4/+8 (writing at +12), or a zero probe
//! result. It returns a final callee's result carrying the
//! buffer word at +12 and the last call's result. Only the
//! third argument is used, forwarded to the priming call.
//! The buffer's word reads at +4/+8/+12 are plain in the
//! C and plain here; the zeroing is volatile in both.

#![no_std]

extern "C" {
    fn ext_081e2f3c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e479c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308e80(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a0c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0823ee18(_unused0: u32, _unused1: u32, count: u32, _unused3: u32) -> u32 {
    // The C's 16-byte stack buffer.
    let mut fbuf = core::mem::MaybeUninit::<[u32; 4]>::uninit();
    let buf_ptr = fbuf.as_mut_ptr() as *mut u8;
    // Volatile zeroing of the buffer, as in the C: the
    // unsafe boundary.
    unsafe {
        let mut zp = buf_ptr;
        while zp < buf_ptr.add(16) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let base = buf_ptr as u32;
    // FFI priming call: the unsafe boundary. The chain
    // binds each ext_ name to the stock callee.
    unsafe {
        ext_0830a0c0(1, base.wrapping_add(4), count, 0);
    }
    let mut last: u32;
    loop {
        // Volatile read of the fixed byte and the probe
        // call: the unsafe boundary.
        let probe = unsafe {
            let fixed_byte = core::ptr::read_volatile((0x14239FCCu32 + 1) as *const u8) as u32;
            ext_081e2f3c(fixed_byte, 0x16, 0, 0)
        };
        // FFI refresh call: the unsafe boundary.
        last = unsafe { ext_0830a0c0(1, base.wrapping_add(8), 0, 0) };
        if last != 0 {
            break;
        }
        // Plain reads of the buffer words (plain in the C)
        // and the combine call: the unsafe boundary.
        last = unsafe {
            let word4 = core::ptr::read(buf_ptr.add(4) as *const u32);
            let word8 = core::ptr::read(buf_ptr.add(8) as *const u32);
            ext_08308e80(word4, word8, base.wrapping_add(12), 0)
        };
        if last != 0 {
            break;
        }
        if probe == 0 {
            break;
        }
    }
    // Plain read of the buffer's tail word (plain in the
    // C) and the final call: the unsafe boundary.
    unsafe {
        let word12 = core::ptr::read(buf_ptr.add(12) as *const u32);
        ext_081e479c(0x0609FAD9, word12, last, 0)
    }
}
