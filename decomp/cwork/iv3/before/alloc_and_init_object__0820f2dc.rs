//! S865 stock function at 0x0820f2dc — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/0820/app_fn_0820f2dc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: full (mechanics) — allocates an
//! object through the allocator callee and stores its
//! pointer through the out-pointer argument (a null
//! out-pointer, or a failed allocation, runs the
//! assert-style callee first). The object's pointer
//! is re-read from the out-pointer before every field
//! write, exactly as in the C: a byte 6 at +18 and a
//! five-entry function table at +32..+48. Returns the
//! object pointer, or the assert callee's result when
//! the allocation failed.

#![no_std]

extern "C" {
    fn ext_08221fd0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267e20(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn alloc_and_init_object__0820f2dc(
    out_ptr: u32,
    a1: u32,
    a2: u32,
    a3: u32,
) -> u32 {
    // FFI calls and volatile accesses over the new
    // object and the out-pointer: the unsafe boundary
    // (raw addresses of unprovable extent).
    unsafe {
        if out_ptr == 0 {
            ext_08267e20(0x0607341C + 0x51, 0x0607341C, 0xE0, a3);
        }
        let obj = ext_08221fd0(1, a1, a2, a3);
        core::ptr::write_volatile(out_ptr as *mut u32, obj);
        let mut ret = obj;
        if obj == 0 {
            ret = ext_08267e20(0x06073471 + 0x51, 0x06073471, 0xE3, a3);
        }
        // The C re-reads the object pointer from the
        // out-pointer before each field write.
        let load = || core::ptr::read_volatile(out_ptr as *const u32) as *mut u8;
        core::ptr::write_volatile(load().add(18), 6);
        let methods: [u32; 5] = [0x08210425, 0x08210379, 0x0820FC81, 0x0820FE65, 0x0820EED1];
        for (i, m) in methods.iter().enumerate() {
            core::ptr::write_volatile(load().add(32 + 4 * i) as *mut u32, *m);
        }
        ret
    }
}
