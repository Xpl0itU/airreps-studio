# Coefficient setter at file offset 0x2B0D8 (hal_audio_device_set_anc_w1).
# Caller-window inputs (see PcodeDiffHarness.java header):
#   a10 = callee a2 = device index 3
#   a11 = callee a3 = value 0xAABBCCDD
#   a1 via caller_sp; a12..a15 distinctive patterns to expose rotation.
# Callee 0x0806DBF8 stubbed, canned return 0x12345678.
image=/home/hatch/workspace/airreps/firmware/dsp0_s865_V310.1.865.10.CC.bin
function=0x2B0D8
callinc=2
sentinel=0x0BADF00D
caller_sp=0x84300000
reg.a0=0xA0A0A0A0
reg.a2=0x22222222
reg.a3=0x33333333
reg.a4=0x44444444
reg.a5=0x55555555
reg.a6=0x66666666
reg.a7=0x77777777
reg.a9=0x99999999
reg.a10=0x3
reg.a11=0xAABBCCDD
reg.a12=0x12121212
reg.a13=0x13131313
reg.a14=0x14141414
reg.a15=0x15151515
stub.0x0806DBF8=0x12345678
max_steps=10000
