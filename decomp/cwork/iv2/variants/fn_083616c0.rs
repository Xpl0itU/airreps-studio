//! S865 stock function at 0x083616c0 — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ
//! readability rewrite in `src/app/0836/app_fn_083616c0.c`.
//!
//! What it does (traced from the body): builds a request
//! in a 48-byte local buffer (volatile-zeroed). A guard
//! byte at object + 325 equal to 0xFF returns the object
//! pointer at once. A first callee runs with the pointer
//! at object + 216 plus 0x6C, buffer + 8, the third
//! argument and the guard byte; a second callee's result
//! is the running result, with buffer + 16 as its out slot.
//! The plain word read back at buffer + 16 above 3, or the
//! flag bit 0x10 of the byte at object + 1, returns that
//! result early. Otherwise the buffer is extended at +32
//! (the word at inner + 112, the halfword at inner + 108 at
//! +36, 2 at +40, 0x04E2 at +44; inner = the pointer at
//! object + 216) and the second callee reruns with tag
//! 0x04E2 and out slot buffer + 24; two more callees run
//! (the byte at object + 3, then a final one over the
//! buffer slots and object + 0x90, after storing that byte
//! at buffer + 0), the flag bit 0x10 is set in the byte at
//! object + 1, and the last result is returned. Arguments
//! 1 and 3 are unused. The buffer's field stores and the
//! read-back at +16 are plain in the C and plain here; its
//! zeroing is volatile in both.

#![no_std]

extern "C" {
    fn ext_0834bc10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834c2fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e814(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835ea44(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_083616c0(obj: u32, _unused1: u32, word2: u32, _unused3: u32) -> u32 {
    // Volatile read of the guard byte: the unsafe
    // boundary, as in the C.
    let guard = unsafe { core::ptr::read_volatile(obj.wrapping_add(325) as *const u8) } as u32;
    if guard == 0xFF {
        return obj;
    }
    // The C's 48-byte buffer, 4-aligned here ([u32; 12]);
    // the word at buffer + 16 is read back after the second
    // call, as in the C.
    let mut buf = core::mem::MaybeUninit::<[u32; 12]>::uninit();
    let buf_ptr = buf.as_mut_ptr() as *mut u8;
    // Volatile zeroing of the buffer: the unsafe boundary.
    unsafe {
        let mut zp = buf_ptr;
        while zp < buf_ptr.add(48) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let buf_addr = buf_ptr as u32;
    // Volatile read of the inner pointer and the first two
    // calls: the unsafe boundary. The chain binds each
    // ext_ name to the stock callee.
    let mut result = unsafe {
        let inner = core::ptr::read_volatile(obj.wrapping_add(216) as *const u32);
        ext_0835e814(inner.wrapping_add(0x6C), buf_addr.wrapping_add(8), word2, guard);
        ext_0835ea44(
            obj.wrapping_add(0x90),
            buf_addr.wrapping_add(8),
            buf_addr.wrapping_add(16),
            guard,
        )
    };
    // Plain read-back of the count word (plain in the C):
    // the unsafe boundary.
    let count = unsafe { core::ptr::read(buf_ptr.add(16) as *const u32) };
    if count > 3 {
        return result;
    }
    // Volatile read of the flag byte: the unsafe boundary.
    let flags = unsafe { core::ptr::read_volatile(obj.wrapping_add(1) as *const u8) } as u32;
    if (flags & 0x10) != 0 {
        return result;
    }
    // Volatile reads through the inner pointer and the
    // plain buffer extension stores (plain in the C): the
    // unsafe boundary.
    unsafe {
        let inner = core::ptr::read_volatile(obj.wrapping_add(216) as *const u32);
        let word112 = core::ptr::read_volatile(inner.wrapping_add(112) as *const u32);
        let half108 = core::ptr::read_volatile(inner.wrapping_add(108) as *const u16) as u32;
        core::ptr::write(buf_ptr.add(36) as *mut u16, half108 as u16);
        core::ptr::write(buf_ptr.add(32) as *mut u32, word112);
        core::ptr::write(buf_ptr.add(40) as *mut u32, 2);
        core::ptr::write(buf_ptr.add(44) as *mut u16, 0x04E2u16);
    }
    // FFI rerun of the second callee with the tag: the
    // unsafe boundary.
    result = unsafe {
        ext_0835ea44(
            obj.wrapping_add(0x90),
            buf_addr.wrapping_add(32),
            buf_addr.wrapping_add(24),
            0x04E2,
        )
    };
    // Volatile byte read and the third call: the unsafe
    // boundary.
    result = unsafe {
        let byte3 = core::ptr::read_volatile(obj.wrapping_add(3) as *const u8) as u32;
        ext_0834bc10(byte3, buf_addr.wrapping_add(32), buf_addr.wrapping_add(24), 0x04E2)
    };
    // Volatile byte re-read, its plain buffer store, and
    // the final call: the unsafe boundary.
    result = unsafe {
        let byte3 = core::ptr::read_volatile(obj.wrapping_add(3) as *const u8) as u32;
        core::ptr::write(buf_ptr as *mut u32, byte3);
        ext_0834c2fc(
            buf_addr.wrapping_add(24),
            buf_addr.wrapping_add(32),
            obj.wrapping_add(0x90),
            buf_addr.wrapping_add(40),
        )
    };
    // Volatile set of the flag bit in the object's byte:
    // the unsafe boundary.
    unsafe {
        let flags = core::ptr::read_volatile(obj.wrapping_add(1) as *const u8) as u32;
        core::ptr::write_volatile(obj.wrapping_add(1) as *mut u8, (flags | 0x10) as u8);
    }
    result
}
