import re, sys
src = open('decomp/cwork/boot-ho/cand/boot_08006424.c').read()
# keep from HELPERS start (first "static inline" or the marker) - simpler: drop the leading comment block
start = src.index('static int _shc') if 'static int _shc' in src else src.index('static inline')
body = src[start:]
# remove the section attribute line complexity: keep as is; add trace at labels
def tr(m):
    lab = m.group(1)
    return (f'{lab}:\n    fprintf(stderr, "{lab} r0=%08x r1=%08x r2=%08x r3=%08x r4=%08x r5=%08x r6=%08x ip=%08x lr=%08x fN%d fZ%d fC%d fV%d\\n",'
            f' r0, r1, r2, r3, r4, r5, r6, r12, lr_, fN, fZ, fC, fV);')
body = 'uint32_t ext_08006592(uint32_t, uint32_t, uint32_t, uint32_t);' + chr(10) + body
body = re.sub(r'(?m)^(L[0-9a-f]{8}):', tr, body)
body = body.replace('__attribute__((section(".text.func_08006424"), used))\n', '')
out = ('#include <stdio.h>' + chr(10) + '#include <stdint.h>' + chr(10)
       + '#include <stddef.h>' + chr(10) + body + '''
uint32_t ext_08006592(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08006592(uint32_t a, uint32_t b, uint32_t c, uint32_t d){ return a; }
int main(void){
    uint32_t r = boot_08006424(0xcfu, 0xabu, 0x4eu, 0x6du);
    fprintf(stderr, "RET r0=%08x\\n", r);
    return 0;
}
''')
open('decomp/cwork/boot-hp/trace_cand.c','w').write(out)
print("written")
