import re
src = open('decomp/cwork/boot-ho/cand/boot_08006424.c').read()
start = src.index('static int _shc')
body = src[start:]
body = body.replace('__attribute__((section(".text.func_08006424"), used))\n',
                    '__attribute__((section(".text.func_08006424"), used))\n')
def tr(m):
    lab = m.group(1)
    return (f'{lab}:\n    {{ unsigned _ti = tr_buf[0]; tr_buf[_ti+1] = 0x{lab[1:]}u; tr_buf[_ti+2] = r0;'
            f' tr_buf[_ti+3] = r1; tr_buf[_ti+4] = r4; tr_buf[_ti+5] = r5; tr_buf[_ti+6] = r6; tr_buf[0] = _ti + 6; }}')
body = re.sub(r'(?m)^(L[0-9a-f]{8}):', tr, body)
hdr = ('#include <stdint.h>\n#include <stddef.h>\n'
       '__attribute__((section(".text.func_08006424"))) uint32_t tr_buf[1024];\n'
       'uint32_t ext_08006592(uint32_t, uint32_t, uint32_t, uint32_t);\n')
open('decomp/cwork/boot-hp/trace_arm.c','w').write(hdr + body)
print("ok")
