//! Shared volatile memory accessors for the S865 Rust ports
//! (Task JD). Before JD, ports each carried private copies
//! of these helpers — the census found one dominant body
//! per name across the tree (see RESULTS-JD). The copies
//! now live here once; ports import them with
//! `#[path = "shared/mod.rs"] mod shared;` and a `use`
//! line. Every helper is `#[inline(always)]`: the chain
//! refuses any extra defined symbol in a port's object
//! (RESULTS-IR4/IX), so a helper that survives out of
//! line fails the gate loudly, never silently.
//!
//! Each helper is one scoped raw operation, the v2
//! standard's sanctioned shape (docs/rust-idiom-standard.md
//! §5): the unsafe lives inside the helper, call sites
//! stay in safe code exactly as they were with the
//! private copies.
//!
//! The `_wide` forms are the second body variant the
//! census found under the same local names (a u32 return
//! or parameter where the dominant form uses the narrow
//! type); they are distinct functions here, and a port
//! whose copy was the wide variant imports the wide form
//! under its old local name with `as`.

// Each port uses only some of these; the rest are dead in
// that crate and eliminated — no symbol survives.
#![allow(dead_code)]

#[inline(always)]
pub fn read_byte(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[inline(always)]
pub fn read_word(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

#[inline(always)]
pub fn read_halfword(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

#[inline(always)]
pub fn read_halfword_wide(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

#[inline(always)]
pub fn write_byte(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

#[inline(always)]
pub fn write_byte_wide(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value as u8) }
}

#[inline(always)]
pub fn write_word(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[inline(always)]
pub fn write_halfword(addr: u32, value: u16) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value) }
}

#[inline(always)]
pub fn write_halfword_wide(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value as u16) }
}

#[inline(always)]
pub fn read_frame_byte(frame: *const u8, offset: usize) -> u32 {
    unsafe { core::ptr::read_volatile(frame.add(offset)) as u32 }
}

#[inline(always)]
pub fn read_frame_word(frame: *const u8, offset: usize) -> u32 {
    unsafe { core::ptr::read_volatile(frame.add(offset) as *const u32) }
}

#[inline(always)]
pub fn write_frame_byte(frame: *mut u8, offset: usize, value: u8) {
    unsafe { core::ptr::write_volatile(frame.add(offset), value) }
}

#[inline(always)]
pub fn write_frame_halfword(frame: *mut u8, offset: usize, value: u16) {
    unsafe { core::ptr::write_volatile(frame.add(offset) as *mut u16, value) }
}

#[inline(always)]
pub fn write_frame_word(frame: *mut u8, offset: usize, value: u32) {
    unsafe { core::ptr::write_volatile(frame.add(offset) as *mut u32, value) }
}
