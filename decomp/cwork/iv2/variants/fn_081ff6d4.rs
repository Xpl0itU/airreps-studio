//! S865 stock function at 0x081ff6d4 — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ3
//! readability rewrite in `src/app/081f/app_fn_081ff6d4.c`.
//!
//! What it does (traced from the body): walks a linked list
//! whose head pointer is the word at 0x14231F50. A null
//! head takes a reporting call and returns 0. Otherwise,
//! after a second reporting call, it iterates the nodes
//! (next pointer at node + 0, payload at node + 0xC): when
//! the first argument is nonzero, a filter callee may veto
//! the node; unvetoed nodes are built into the record at
//! frame + 988 of its 2048-byte frame (first 1024 bytes
//! zeroed, header word 0xFFFFFFFF at frame + 996) by two
//! callees. It returns 0. Arguments 1 and 2 are unused;
//! the fourth is the reporting context.

#![no_std]

extern "C" {
    fn ext_081ff3cc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c1e6(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c214(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081ff6d4(filter: u32, _unused1: u32, _unused2: u32, ctx: u32) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]); the walk builds its small
    // record at frame + 984 and passes frame + 988 to the
    // callees, exactly as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let frame_ptr = frame.as_mut_ptr() as *mut u8;
    // Volatile zeroing of the frame's first 1024 bytes,
    // the chain's frame model: the unsafe boundary.
    unsafe {
        let mut zp = frame_ptr;
        while zp < frame_ptr.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let frame_addr = frame_ptr as u32;
    // Volatile read of the list head pointer: the unsafe
    // boundary.
    let head = unsafe { core::ptr::read_volatile(0x14231F50 as *const u32) };
    if head == 0 {
        // FFI reporting call on the empty path: the unsafe
        // boundary. The chain binds each ext_ name to the
        // stock callee.
        unsafe {
            ext_08309260(0x08338C50, 0x0605FDF8, 0, ctx);
        }
        return 0;
    }
    // FFI reporting call: the unsafe boundary.
    unsafe {
        ext_08309260(0x08338C50, 0x0605FE39, 0, ctx);
    }
    // Volatile read of the first node pointer: the unsafe
    // boundary.
    let mut node = unsafe { core::ptr::read_volatile(head.wrapping_add(8) as *const u32) };
    while node != 0 {
        let payload = node.wrapping_add(0x0C);
        let mut build = true;
        if filter != 0 {
            // FFI filter call: the unsafe boundary.
            let veto = unsafe { ext_0820c214(payload, filter, 6, head) };
            if veto != 0 {
                build = false;
            }
        }
        if build {
            // FFI record-build calls and the volatile
            // header store, in the C's order: the unsafe
            // boundary.
            unsafe {
                let rec = frame_addr.wrapping_add(988);
                ext_0820c1e6(rec, payload, 6, head);
                core::ptr::write_volatile(frame_ptr.add(996) as *mut u32, 0xFFFFFFFF);
                ext_081ff3cc(rec, payload, 6, head);
            }
        }
        // Volatile read of the next node pointer: the
        // unsafe boundary.
        node = unsafe { core::ptr::read_volatile(node as *const u32) };
    }
    0
}
