# Jython-compatible Ghidra script: dump function entry points + extents.
# Output path passed as script arg 0.
import os
from ghidra.program.model.listing import Function

args = getScriptArgs()
out_path = args[0] if args else "/tmp/ghidra_functions.txt"
fm = currentProgram.getFunctionManager()
funcs = fm.getFunctions(True)
lines = []
for f in funcs:
    body = f.getBody()
    mn = body.getMinAddress().getOffset() if body else f.getEntryPoint().getOffset()
    mx = body.getMaxAddress().getOffset() if body else mn
    lines.append("0x%08x 0x%08x 0x%08x %s" % (f.getEntryPoint().getOffset(), mn, mx, f.getName()))
lines.sort()
fobj = open(out_path, "w")
fobj.write("\n".join(lines) + "\n")
fobj.close()
print("DUMPED %d functions to %s" % (len(lines), out_path))
# compiler spec clues
print("COMPILER: %s" % currentProgram.getCompilerSpec().getCompilerSpecID())
print("LANGUAGE: %s" % currentProgram.getLanguageID())
