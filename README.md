# Super Mario Bros. credits warp with legal inputs

A tool-assisted run of Super Mario Bros. (NES) that starts at power-on and reaches the ending in 1:07.5, using the World 1-2 memory glitch and
only legal inputs that are physically possible on a real controller, meaning no Left+Right or Up+Down presses together in any frame. 

The time is 4,055 frames, counted from frame 40 as the published runs do, to the moment the game enters its ending. From power-on it is 1:08.1.
"THANK YOU MARIO!" appears 3 frames later, and the rest of the closing text over the next 6 seconds or so.

![The ending](media/ending.png)

[Video](media/run.mp4) (60 fps, shows both controllers, no sound) | [Input file](run/smb1-credits-warp-legal-inputs.fm2)

| | |
|---|---|
| Ending mode starts | frame 4095 |
| Time | 4,055 frames, about 1:07.5, from frame 40 (4,095 frames, about 1:08.1, from power-on) |
| Illegal D-pad frames | 0 on both controllers |
| Controllers | both (controller 2 also uses Start and Select, which an original Famicom's second controller does not have) |
| Memory edits, savestates | none |

The published versions of this warp are faster, but they press Left+Right (3,389 frames, about 0:56.4, is the fastest I could find).
On 27 December 2026 I found no other published version of this warp without L+R and U+D. Please correct me if this is wrong.

## Check it yourself

You need your own ROM: Super Mario Bros. (World), MD5 of the data after the 16-byte header `8e3630186e35d477231bf8fd50e54cdd`.

1. `python run/check_inputs.py run/smb1-credits-warp-legal-inputs.fm2` counts illegal frames.
2. `replay/mesen_replay.lua` replays the run in [Mesen 2](https://www.mesen.ca/). Instructions are at the top of the file.

## How it works

1. **1-1 and the start of 1-2.** Based on the published runs, but heavily reworked to remove Left+Right. World 1-2 starts 21 frames later than in the 3,389-frame run.
2. **The memory glitch.** Three fireball kills, a coin and a brick within a few frames overfill the game's list of screen updates. The overflow writes a bad value into a byte
   that should only ever be 0 or 1 (it picks which of two slots a hit block uses). The published runs use L+R for the quick turns this needs.
   Here Mario bumps a wall instead: the game remembers his speed for jump height even after he stops, so he gets a high jump from a standstill.
3. **The wait.** The takeover runs through the game's sound counters as if they were code, so they must hold particular values. Mario waits for one of them to come round,
   then starts running from exactly 115 pixels from the left edge of the screen, which puts the next enemies in the right rhythm. The other counters are set by the timing of the coin, the block and the pause in step 4.
4. **The takeover.** Three more fireball kills happen at chosen positions, because the game stores where each enemy died and those bytes get run as code.
   Then a coin, a block hit, a pause to freeze the sound counters, and a second block hit. From there the game runs the controller bytes as code.
5. **The ending.** Only button pairs a real D-pad allows can be used as code. One pair adds 1 to a byte; setting Mario's X position byte to 6 turns the same pair into "times 2".
   That builds an indirect jump whose target is set by button presses and the frame counter. Eleven jumps into the game's own code set World 8, turn the screen on, line up the text and start the ending.

## Limits

- Tested in Mesen 2.1.1 only. **Not tested in a second emulator or on a real console.** In Mesen it also works with power-on memory set to all ones or random values, and with random CPU/PPU alignment (7 runs).
- It needs frame-perfect presses on two controllers, so it is not something a person could realistically play. "Legal" here means that every press is possible on a real D-pad.
- It is not proven to be the fastest possible.

## Credits

- **Mikola Lysenko** ([ratnes](https://github.com/mikolalysenko/ratnes)) for the World 1-2 credits warp.
- **AIOvernight** for the 3,417 and 3,389-frame runs. Parts of World 1-1 and the start of 1-2 are taken or adapted from their inputs, and the memory glitch follows the 3,389 route.
  From just after the glitch to the ending, the inputs are new.
- The run was found using Claude, which wrote the simulator and search tools.

## Licence

The code and documentation are under the [MIT licence](LICENSE). It does not cover the game's graphics in the video and picture, which belong to Nintendo,
or the parts of the input file that come from AIOvernight's runs.

Super Mario Bros. is a trademark of Nintendo. This is an unofficial fan project and includes no game ROM.
