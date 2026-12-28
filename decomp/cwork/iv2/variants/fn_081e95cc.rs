//! S865 stock function at 0x081e95cc — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ
//! readability rewrite in `src/app/081e/app_fn_081e95cc.c`.
//!
//! What it does (traced from the body): a guarded publish
//! into the fixed block at 0x142304A0. The object must be
//! non-null with a nonzero byte at +16 and byte 0x20 at
//! +4 (else 0), and a non-null pointer at +12 (else
//! 0x03FFFFF1). It copies the object's first word into the
//! block via a callee, sets the block byte at +16, copies
//! the pointed-to halfwords at +2 and +0 into block +8 and
//! block +6, runs a worker callee on the object's word and
//! stores its result at block +12. It then builds a 24-byte
//! local buffer (volatile-zeroed; plain stores at +8/+12
//! as in the C, the halfword at block +8 merged at +8) and
//! runs two callees on pointers into it, returning the
//! last one's result. Only the first argument is used.
//! The local buffer's stores at +8/+12 are plain in the C
//! and plain here; its zeroing is volatile in both.

#![no_std]

extern "C" {
    fn ext_081e9544(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08294370(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081e95cc(obj: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    if obj == 0 {
        return 0;
    }
    // Volatile guard reads through the caller's object:
    // the unsafe boundary, as in the C.
    let (flag16, kind) = unsafe {
        (
            core::ptr::read_volatile(obj.wrapping_add(16) as *const u8) as u32,
            core::ptr::read_volatile(obj.wrapping_add(4) as *const u8) as u32,
        )
    };
    if flag16 == 0 {
        return 0;
    }
    if kind != 0x20 {
        return 0;
    }
    // Volatile read of the object's inner pointer: the
    // unsafe boundary.
    let inner = unsafe { core::ptr::read_volatile(obj.wrapping_add(12) as *const u32) };
    if inner == 0 {
        return 0x03FFFFF1;
    }
    const BLOCK: u32 = 0x142304A0;
    // FFI copy call carrying the object's first word: the
    // unsafe boundary. The chain binds each ext_ name to
    // the stock callee.
    unsafe {
        let head = core::ptr::read_volatile(obj as *const u32);
        ext_08309de0(BLOCK, head, 6, kind);
    }
    // Volatile block stores from the inner record's
    // halfwords: the unsafe boundary.
    let half0 = unsafe {
        core::ptr::write_volatile(BLOCK.wrapping_add(16) as *mut u8, 1);
        let half2 = core::ptr::read_volatile(inner.wrapping_add(2) as *const u16);
        core::ptr::write_volatile(BLOCK.wrapping_add(8) as *mut u16, half2);
        let half0 = core::ptr::read_volatile(inner as *const u16) as u32;
        core::ptr::write_volatile(BLOCK.wrapping_add(6) as *mut u16, half0 as u16);
        half0
    };
    // FFI worker call and the store of its result into the
    // block: the unsafe boundary.
    unsafe {
        let head = core::ptr::read_volatile(obj as *const u32);
        let produced = ext_08294370(head, half0 & 0xFF, 6, 1);
        core::ptr::write_volatile(BLOCK.wrapping_add(12) as *mut u32, produced);
    }
    // The C's 24-byte stack array.
    let mut abuf = core::mem::MaybeUninit::<[u32; 6]>::uninit();
    let buf_ptr = abuf.as_mut_ptr() as *mut u8;
    // Volatile read of the block halfword at +8 and the
    // buffer's volatile zeroing: the unsafe boundary.
    let block_half8 = unsafe {
        let half8 = core::ptr::read_volatile(BLOCK.wrapping_add(8) as *const u16) as u32;
        let mut zp = buf_ptr;
        while zp < buf_ptr.add(24) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        half8
    };
    let buf_addr = buf_ptr as u32;
    // Plain buffer stores (plain in the C) and the two
    // final calls: the unsafe boundary.
    unsafe {
        core::ptr::write(buf_ptr.add(8) as *mut u32, 0);
        core::ptr::write(buf_ptr.add(12) as *mut u32, 0);
        core::ptr::write(buf_ptr.add(8) as *mut u16, block_half8 as u16);
        let head = core::ptr::read_volatile(obj as *const u32);
        ext_08309de0(buf_addr.wrapping_add(10), head, 6, block_half8);
        ext_081e9544(0, buf_addr.wrapping_add(4), 6, block_half8)
    }
}
