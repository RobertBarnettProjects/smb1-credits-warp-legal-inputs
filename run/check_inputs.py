"""Check an .fm2 for illegal D-pad presses: Left+Right or Up+Down on the same controller and frame.

usage: python check_inputs.py smb1-credits-warp-legal-inputs.fm2
"""
import sys

BUTTONS = "RLDUTSBA"  # order used by .fm2
lines = [l.strip() for l in open(sys.argv[1]) if l.startswith("|")]
bad, last = [], 0
for n, line in enumerate(lines):
    for pad, text in enumerate(line.split("|")[2:4], 1):
        held = {BUTTONS[i] for i, c in enumerate(text) if c != "."}
        if held:
            last = n
        if {"L", "R"} <= held or {"U", "D"} <= held:
            bad.append((n, pad, text))
print(f"{len(lines)} input lines, last button press on line {last}")
print(f"illegal frames (L+R or U+D): {len(bad)}")
for b in bad[:20]:
    print("  line %d, controller %d: %s" % b)
sys.exit(bool(bad))
