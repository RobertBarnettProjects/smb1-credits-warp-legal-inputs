# Tools

The C and Python programs used for the main steps, for reference. They are research code: they expect RAM
dumps and intermediate files that are not included, so they will not run as they are.

- `cpu.h`: small, fast SMB simulator (one call = one game frame). Checked against Mesen's RAM.
- `post1f.c`, `ws4.c`: shortest legal waits after the memory glitch, with Mario and the enemies in the right phase.
- `post12.c`, `nfin4.c`, `mkroute.c`: search for the legal takeover and join it to the rest.
- `census.c`: tries every legal button pair while the controllers are running as code.
- `tab.c`, `solve.c`, `mkfin.c`: table of what each ROM address does when called, shortest plan to the ending, and the button presses for it.
- `draw_controllers.py`: draws the two small controllers on the recorded game frames for the video.
- `lagmap.c`, `mkl.py`: turn game frames into `.fm2` lines, allowing for frames the console drops.

No game ROM or RAM dump is included. You need your own copy of the game.
