import fcntl
from pathlib import Path

held = 0
total = 0
for f in sorted((Path.home() / ".cache/ae2run-slots").glob("slot-*.lock")):
    total += 1
    fh = open(f, "a+")
    try:
        fcntl.flock(fh, fcntl.LOCK_EX | fcntl.LOCK_NB)
        fh.close()
    except BlockingIOError:
        held += 1
print(f"slots held: {held} of {total}")
