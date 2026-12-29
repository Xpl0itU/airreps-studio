//! S865 stock function at 0x083616c0 — Rust port (Task IR3),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ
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

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_0834bc10(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0834c2fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835e814(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0835ea44(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses.
#[inline(always)]
fn read_byte(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[inline(always)]
fn read_word(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[inline(always)]
fn read_halfword(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

#[inline(always)]
fn write_byte(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

// Plain buffer accesses (plain in the C): one raw
// operation each.
#[inline(always)]
fn read_buf_word(buf: *mut u8, offset: usize) -> u32 {
    unsafe { core::ptr::read(buf.add(offset) as *const u32) }
}

#[inline(always)]
fn write_buf_word(buf: *mut u8, offset: usize, value: u32) {
    unsafe { core::ptr::write(buf.add(offset) as *mut u32, value) }
}

#[inline(always)]
fn write_buf_halfword(buf: *mut u8, offset: usize, value: u16) {
    unsafe { core::ptr::write(buf.add(offset) as *mut u16, value) }
}

#[no_mangle]
pub extern "C" fn fn_083616c0(obj: u32, _unused1: u32, word2: u32, _unused3: u32) -> u32 {
    let guard = read_byte(obj.wrapping_add(325));
    if guard == 0xFF {
        return obj;
    }
    // The C's 48-byte buffer, 4-aligned here ([u32; 12]);
    // the word at buffer + 16 is read back after the second
    // call, as in the C.
    let mut buf = core::mem::MaybeUninit::<[u32; 12]>::uninit();
    let buf_ptr = buf.as_mut_ptr() as *mut u8;
    // Buffer zeroing: one scoped block for the compound
    // raw operation (the volatile byte loop the C uses; a
    // zeroed array literal is chain-refused).
    unsafe {
        let mut zp = buf_ptr;
        while zp < buf_ptr.add(48) {
            core::ptr::write_volatile(zp as *mut u32, 0);
            zp = zp.add(4);
        }
    }
    let buf_addr = buf_ptr as u32;
    let inner = read_word(obj.wrapping_add(216));
    unsafe { ext_0835e814(inner.wrapping_add(0x6C), buf_addr.wrapping_add(8), word2, guard) };
    let mut result = unsafe {
        ext_0835ea44(
            obj.wrapping_add(0x90),
            buf_addr.wrapping_add(8),
            buf_addr.wrapping_add(16),
            guard,
        )
    };
    if read_buf_word(buf_ptr, 16) > 3 {
        return result;
    }
    let flags = read_byte(obj.wrapping_add(1));
    if (flags & 0x10) != 0 {
        return result;
    }
    let inner = read_word(obj.wrapping_add(216));
    let word112 = read_word(inner.wrapping_add(112));
    let half108 = read_halfword(inner.wrapping_add(108));
    write_buf_halfword(buf_ptr, 36, half108 as u16);
    write_buf_word(buf_ptr, 32, word112);
    write_buf_word(buf_ptr, 40, 2);
    write_buf_halfword(buf_ptr, 44, 0x04E2);
    result = unsafe {
        ext_0835ea44(
            obj.wrapping_add(0x90),
            buf_addr.wrapping_add(32),
            buf_addr.wrapping_add(24),
            0x04E2,
        )
    };
    let byte3 = read_byte(obj.wrapping_add(3));
    result = unsafe { ext_0834bc10(byte3, buf_addr.wrapping_add(32), buf_addr.wrapping_add(24), 0x04E2) };
    let byte3 = read_byte(obj.wrapping_add(3));
    write_buf_word(buf_ptr, 0, byte3);
    result = unsafe {
        ext_0834c2fc(
            buf_addr.wrapping_add(24),
            buf_addr.wrapping_add(32),
            obj.wrapping_add(0x90),
            buf_addr.wrapping_add(40),
        )
    };
    let flags = read_byte(obj.wrapping_add(1));
    write_byte(obj.wrapping_add(1), (flags | 0x10) as u8);
    result
}
