//! S865 stock function at 0x082511b4 — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ2
//! readability rewrite in `src/app/0825/app_fn_082511b4.c`.
//!
//! What it does (traced from the body): if the second
//! argument is nonzero, it builds a small record in a
//! 32-byte stack buffer (volatile-zeroed): the source
//! record's first halfword is stored plainly at
//! buffer + 20 and a callee runs on buffer + 14. On both
//! paths it then reports the source's first byte through a
//! reporting callee and returns a final callee's result.
//! Arguments 2 and 3 are unused.

#![no_std]

extern "C" {
    fn ext_0824079c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08255668(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082511b4(record: u32, flag: u32, _unused2: u32, _unused3: u32) -> u32 {
    if flag != 0 {
        // The C's 32-byte stack buffer, 4-aligned here by
        // construction ([u32; 8]).
        let mut fbuf = core::mem::MaybeUninit::<[u32; 8]>::uninit();
        let buf_ptr = fbuf.as_mut_ptr() as *mut u8;
        // Volatile zeroing of the buffer, the volatile
        // read of the record's head halfword, its plain
        // store into the buffer (plain in the C), and the
        // FFI call: the unsafe boundary.
        unsafe {
            let mut zp = buf_ptr;
            while zp < buf_ptr.add(32) {
                core::ptr::write_volatile(zp, 0);
                zp = zp.add(1);
            }
            let head = core::ptr::read_volatile(record as *const u16);
            core::ptr::write(buf_ptr.add(20) as *mut u16, head);
            ext_08255668(1, 0x4A, (buf_ptr as u32).wrapping_add(14), 2);
        }
    }
    // Volatile read of the record's first byte and the
    // reporting call: the unsafe boundary.
    let first_byte = unsafe { core::ptr::read_volatile(record as *const u8) } as u32;
    // FFI reporting and final calls: the unsafe boundary.
    // The chain binds each ext_ name to the stock callee.
    unsafe {
        ext_08309260(0x08339008, 0x060ABE6D, 4, first_byte);
        ext_0824079c(0, 4, 1, 0x4A)
    }
}
