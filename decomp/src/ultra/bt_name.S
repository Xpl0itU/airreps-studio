/*
 * bt_name.S — the ULTRA Bluetooth default name as a source data
 * definition (catalogue §3.4 / the BT-name rodata port).
 *
 * In the ULTRA profile the CM4 rodata occurrence of the stock
 * default name ("cc ultimate") reads "AirPods Pro". This file is
 * that string as ordinary source data: the segment build
 * (tools/build_segment.py, --baseline ultra150) places this section
 * at the per-model rodata address (865 0x0831788C, 705 0x0830F7A0)
 * through the generated linker script — the same placement mechanism
 * as every promoted function — and the residue carve leaves exactly
 * this 12-byte span out. No byte is written into a built image.
 * The NVDM occurrences of the name live in src/data/nvdm-defaults.json.
 */
    .section .rodata.bt_name, "a", %progbits
    .global bt_name_rodata
bt_name_rodata:
    .ascii "AirPods Pro\0"
    .size bt_name_rodata, .-bt_name_rodata
