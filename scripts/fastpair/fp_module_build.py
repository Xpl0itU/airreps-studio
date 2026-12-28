"""Build the Fast Pair module for the harness (Task JZ).

Compiles src/fastpair/*.c for TARGET_865 and links it at the S865
carve slot, in two identity modes:
  - with_identity=True: a forced-include header carrying the
    clearly-labelled TEST identity - the published Linux kernel
    SMP debug key pair (net/bluetooth/smp.c, test_debug_key;
    public spec test vectors, not a real model identity) as the
    anti-spoofing key, and test model ID 0x000001;
  - with_identity=False: no identity (the production default when
    no identity file is provisioned).
Returns (elf_path, {symbol: address}).
"""
import os
import subprocess
import sys

GCC_DIR = os.path.expanduser(
    "~/workspace/airreps/mp-build/toolchains/gcc15/bin")
GCC = os.path.join(GCC_DIR, "arm-none-eabi-gcc")
NM = os.path.join(GCC_DIR, "arm-none-eabi-nm")
READELF = os.path.join(GCC_DIR, "arm-none-eabi-readelf")
REPO = os.path.expanduser("~/workspace/airreps/fork-rewrite")
FP_SRC = os.path.join(REPO, "decomp/src/fastpair")
FP_INC = os.path.join(REPO, "decomp/src/include")
WORK = os.path.expanduser("~/workspace/airreps/work/jz-probes/fpbuild")

SLOT_BASE = 0x0822BDD8
SLOT_LEN = 12616

# Linux kernel net/bluetooth/smp.c debug key pair (CONFIG_BT_SELFTEST_SMP
# test vectors; little-endian serialisations in the kernel arrays).
DEBUG_SK_LE = bytes([
    0xbd, 0x1a, 0x3c, 0xcd, 0xa6, 0xb8, 0x99, 0x58,
    0x99, 0xb7, 0x40, 0xeb, 0x7b, 0x60, 0xff, 0x4a,
    0x50, 0x3f, 0x10, 0xd2, 0xe3, 0xb3, 0xc9, 0x74,
    0x38, 0x5f, 0xc5, 0xa3, 0xd4, 0xf6, 0x49, 0x3f])
DEBUG_PK_LE = bytes([
    0xe6, 0x9d, 0x35, 0x0e, 0x48, 0x01, 0x03, 0xcc,
    0xdb, 0xfd, 0xf4, 0xac, 0x11, 0x91, 0xf4, 0xef,
    0xb9, 0xa5, 0xf9, 0xe9, 0xa7, 0x83, 0x2c, 0x5e,
    0x2c, 0xbe, 0x97, 0xf2, 0xd2, 0x03, 0xb0, 0x20,
    0x8b, 0xd2, 0x89, 0x15, 0xd0, 0x8e, 0x1c, 0x74,
    0x24, 0x30, 0xed, 0x8f, 0xc2, 0x45, 0x63, 0x76,
    0x5c, 0x15, 0x52, 0x5a, 0xbf, 0x9a, 0x32, 0x63,
    0x6d, 0xeb, 0x2a, 0x65, 0x49, 0x9c, 0x80, 0xdc])
TEST_MODEL_ID = 0x000001


def _run(cmd):
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        raise RuntimeError("FAILED %s\n%s" % (" ".join(cmd), r.stderr))
    return r.stdout


def build_module(with_identity, tag):
    os.makedirs(WORK, exist_ok=True)
    cflags = ["-mcpu=cortex-m4", "-mthumb", "-Os", "-fno-builtin",
              "-ffreestanding", "-ffunction-sections",
              "-fdata-sections", "-Wall", "-Wextra",
              "-DTARGET_865", "-I" + FP_INC, "-I" + FP_SRC]
    if with_identity:
        gen = os.path.join(WORK, "test_identity.h")
        priv_be = list(reversed(DEBUG_SK_LE))  # API boundary is BE
        with open(gen, "w") as f:
            f.write("/* TEST identity for the harness: the published "
                    "Linux kernel SMP debug key pair and test model "
                    "ID 0x000001. Not a real model identity. */\n"
                    "#include <stdint.h>\n"
                    "#define FP_IDENTITY_PROVISIONED 1\n"
                    "#define FP_MODEL_ID_VALUE 0x000001u\n"
                    "static const uint8_t fp_antispoof_privkey[32] = {"
                    + ", ".join(str(b) for b in priv_be) + "};\n")
        cflags += ["-include", gen]
    objs = []
    for name in ("fastpair.c", "fastpair_crypto.c"):
        obj = os.path.join(WORK, "%s_%s.o" % (name, tag))
        _run([GCC] + cflags + ["-c", os.path.join(FP_SRC, name),
                               "-o", obj])
        objs.append(obj)
    order = "\n        ".join(
        "*(%s)" % s for s in (
            ".text.fp_atci_stub", ".text.fp_init",
            ".text.fp_handle_key_pairing", ".text.fp_handle_passkey",
            ".text.fp_handle_account_key",
            ".text.fp_handle_additional_data",
            ".text.fp_build_service_data", ".text.fp_gatt_enroll",
            ".text.fp_gatt_unenroll", ".text.fp_gatt_form_node",
            ".text.fp_adv_acquire", ".text"))
    script = (
        "MEMORY { FP_FLASH (rx) : ORIGIN = %#x, LENGTH = %#x }\n"
        "SECTIONS {\n"
        "    .text %#x : {\n        %s\n"
        "        *(.rodata*)\n        . = ALIGN(4);\n"
        "    } > FP_FLASH\n"
        "    .bss (NOLOAD) : { *(.bss) *(.bss.*) *(.data) *(.data.*) }"
        " > FP_FLASH\n"
        "    /DISCARD/ : { *(.ARM.exidx*) *(.ARM.attributes*) "
        "*(.comment*) *(.note*) }\n}\n"
        % (SLOT_BASE, SLOT_LEN, SLOT_BASE, order))
    ldfile = os.path.join(WORK, "module_%s.ld" % tag)
    with open(ldfile, "w") as f:
        f.write(script)
    elf = os.path.join(WORK, "module_%s.elf" % tag)
    _run([GCC, "-T", ldfile] + objs + ["-nostdlib",
                                       "-Wl,--build-id=none",
                                       "-o", elf])
    syms = {}
    for line in _run([NM, elf]).splitlines():
        parts = line.split()
        if len(parts) == 3:
            try:
                syms[parts[2]] = int(parts[0], 16)
            except ValueError:
                pass
    return elf, syms


def load_module(h, elf):
    """Place the module's PROGBITS sections at their VMAs in the
    harness and zero its NOBITS (.bss) range."""
    out = _run([READELF, "-S", "-W", elf])
    data = open(elf, "rb").read()
    for line in out.splitlines():
        # [Nr] Name Type Addr Off Size ES Flg Lk Inf Al
        parts = line.replace("[", " ").replace("]", " ").split()
        if len(parts) < 8 or parts[0] == "Nr":
            continue
        try:
            _nr = int(parts[0])
        except ValueError:
            continue
        name, typ = parts[1], parts[2]
        addr, off, size = (int(parts[3], 16), int(parts[4], 16),
                           int(parts[5], 16))
        if addr == 0 or size == 0:
            continue
        if typ == "PROGBITS":
            h.wr(addr, data[off:off + size])
        elif typ == "NOBITS":
            h.wr(addr, b"\x00" * size)
    return True
