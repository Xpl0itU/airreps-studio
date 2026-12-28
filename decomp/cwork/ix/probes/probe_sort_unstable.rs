#![no_std]
#[no_mangle]
pub extern "C" fn probe_sort_unstable(seed: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut arr = [0u32; 8];
    for (k, v) in arr.iter_mut().enumerate() {
        *v = seed.wrapping_mul(31).wrapping_add(k as u32);
    }
    arr.sort_unstable();
    arr[0].wrapping_add(arr[7])
}
