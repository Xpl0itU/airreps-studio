//! S865 stock function at 0x082d5f30 — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ3
//! readability rewrite in `src/app/082d/app_fn_082d5f30.c`.
//!
//! What it does (traced from the body): walks a chain from
//! the head word at 0x0402445C + 32 (node1 = head[28],
//! node2 = node1[4], value = node2[4]) and returns the
//! head. If value is nonzero and differs from node1[252],
//! it forwards value to a callee and clears node2'[4]
//! (chain reloaded after the call, as in the C). It then
//! reads a hardware halfword at 0xB0010000 + 1544: if none
//! of the 0x6004 bits are set, one callee runs with the
//! original slots; otherwise a probe callee runs and, on
//! nonzero, a reset callee, and the final callee's second
//! and third slots become 0 and 0x6004. A final callee
//! always runs with (head, slot1, slot2, halfword).
//! Arguments 0, 2 and 3 are unused; argument 1 is the
//! forwarded slot.

#![no_std]

extern "C" {
    fn ext_08308f30(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083091d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309320(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309970(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082d5f30(_unused0: u32, slot: u32, _unused2: u32, _unused3: u32) -> u32 {
    // Volatile chain walk from the fixed head word: the
    // unsafe boundary, as in the C.
    let (head, node1, node2, value) = unsafe {
        let head = core::ptr::read_volatile((0x0402445C + 32) as *const u32);
        let node1 = core::ptr::read_volatile(head.wrapping_add(28) as *const u32);
        let node2 = core::ptr::read_volatile(node1.wrapping_add(4) as *const u32);
        let value = core::ptr::read_volatile(node2.wrapping_add(4) as *const u32);
        (head, node1, node2, value)
    };
    if value != 0 {
        // Volatile read of the node's tail word: the unsafe
        // boundary.
        let tail = unsafe { core::ptr::read_volatile(node1.wrapping_add(252) as *const u32) };
        if tail != value {
            // FFI forwarding call, then the chain reload
            // and the clear, as in the C: the unsafe
            // boundary.
            unsafe {
                ext_08309150(value, slot, node2, tail);
                let again1 = core::ptr::read_volatile(head.wrapping_add(28) as *const u32);
                let again2 = core::ptr::read_volatile(again1.wrapping_add(4) as *const u32);
                core::ptr::write_volatile(again2.wrapping_add(4) as *mut u32, 0);
            }
        }
    }
    // Volatile read of the hardware halfword: the unsafe
    // boundary.
    let hw = unsafe { core::ptr::read_volatile((0xB0010000u32 + 1544) as *const u16) } as u32;
    let mut slot1 = slot;
    let mut slot2 = node2;
    if (0x6004 & hw) == 0 {
        // FFI call on the clear-bits path: the unsafe
        // boundary. The chain binds each ext_ name to the
        // stock callee.
        unsafe {
            ext_08309970(head, slot, node2, hw);
        }
    } else {
        slot2 = 0x6004;
        // Volatile head reload and the probe call: the
        // unsafe boundary.
        let probe = unsafe {
            let again = core::ptr::read_volatile(head.wrapping_add(28) as *const u32);
            ext_08309320(again, slot, 0x6004, hw)
        };
        if probe != 0 {
            // Volatile head reload and the reset call: the
            // unsafe boundary.
            unsafe {
                let again = core::ptr::read_volatile(head.wrapping_add(28) as *const u32);
                ext_08308f30(again, 0, 0x6004, hw);
            }
            slot1 = 0;
        }
    }
    // FFI final call: the unsafe boundary.
    unsafe {
        ext_083091d0(head, slot1, slot2, hw);
    }
    head
}
