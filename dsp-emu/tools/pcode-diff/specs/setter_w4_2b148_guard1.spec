# Setter w4 at file offset 0x2B148 (hal_audio_device_set_anc_w4), guard SET.
#   a10 = callee a2 = device index 2 ; a11 = callee a3 = value 0x55667788
#   guard word at 0x8428F26C (literal at 0x2B13C) := 1  => second setter skipped.
# Callees stubbed: 0x0803F068 (first, returns 0), 0x0803EFF4 (second, must NOT be hit).
image=/home/hatch/workspace/airreps/firmware/dsp0_s865_V310.1.865.10.CC.bin
function=0x2B148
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
reg.a10=0x2
reg.a11=0x55667788
reg.a12=0x12121212
reg.a13=0x13131313
reg.a14=0x14141414
reg.a15=0x15151515
mem.0x8428F26C=0x1
stub.0x0803F068=0x0
stub.0x0803EFF4=0x0
dump=0x8428F26C:4
max_steps=10000
