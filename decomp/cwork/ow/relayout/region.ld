ext_081fdb8e = 0x81fdb8e;
ext_081ff2dc = 0x81ff2dc;
ext_081ff350 = 0x81ff350;
ext_082030dc = 0x82030dc;
ext_08203db8 = 0x82045b8;
ext_08203dc8 = 0x82045f8;
ext_08203dd8 = 0x8204626;
ext_08221a30 = 0x8221a30;
ext_08221b84 = 0x8221b84;
SECTIONS {
  .text.fn_08203db8 0x82045b8 : { *(.text.fn_08203db8) }
  .text.fn_08203dc8 . : { *(.text.fn_08203dc8) }
  .text.fn_08203dd8 . : { *(.text.fn_08203dd8) }
  .text.fn_08203df0 . : { *(.text.fn_08203df0) }
  .text.ret_const_0_app_20 . : { *(.text.ret_const_0_app_20) }
  .text.fn_08203e44 . : { *(.text.fn_08203e44) }
  /DISCARD/ : { *(.ARM.attributes) *(.comment) *(.note*) }
}
