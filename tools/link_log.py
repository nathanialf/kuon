#!/usr/bin/env python3
"""link_log.py <exit status of the linker> <its log>: what the build shows of mwldps2's messages.

The second reading of Sony's libraries (docs/DECISIONS.md, "The SDK is defined
twice in the link") brings a warning for each definition it ignores: those are
counted. Every other message is printed as it stands. The log stays beside the
ELF. Exits with the linker's status.
"""
import re
import sys
from pathlib import Path

AGAIN = re.compile(r"Linker Warning:.* multiply defined in .*Ignoring the definition in lib\w+\.a\(", re.S)

status, log = int(sys.argv[1]), Path(sys.argv[2])
messages = [m for m in re.split(r"(?m)^(?=### )", log.read_text(errors="replace")) if m.strip()]
other = [m for m in messages if not AGAIN.search(m)]
print("".join(other), end="")
if len(messages) > len(other):
    print(f"link: {len(messages) - len(other)} definitions of an archive ignored, the name has one already ({log})")
sys.exit(status)
