-- Replays the run in Mesen 2. It only feeds the controllers: it never writes to game memory and loads no savestates.
-- 1. Set FM2 below to the full path of the .fm2 file (use forward slashes).
-- 2. In Mesen: Debug > Script Window > Settings: allow access to I/O and OS functions.
-- 3. Start the script BEFORE the game starts (or run: Mesen.exe --debug.scriptwindow.allowioosaccess=true rom.nes mesen_replay.lua).
--    The run begins at power-on, so reload the ROM (Game > Power Cycle) if the script was started late.
local FM2 = "C:/path/to/run/smb1-credits-warp-legal-inputs.fm2"

local pads = {}
local file = io.open(FM2, "r")
if not file then
  emu.displayMessage("Replay", "Cannot open the .fm2 file: check the FM2 path at the top of the script")
  error("Cannot open " .. FM2 .. " - check the FM2 path at the top of the script")
end
for line in file:lines() do
  if line:sub(1, 1) == "|" then
    local a, b = line:match("^|[^|]*|([^|]*)|([^|]*)|")
    local function bits(s)
      local n = 0
      for i = 1, 8 do if s:sub(i, i) ~= "." then n = n | (1 << (i - 1)) end end
      return n
    end
    pads[#pads + 1] = {bits(a), bits(b)}
  end
end

local cb, high, shift, cur, done = emu.callbackType, false, {[0x4016] = 0, [0x4017] = 0}, {0, 0}, false
local last = 0
local function frame() return emu.getState()["ppu.frameCount"] end
local function rd(a) return emu.read(a, emu.memType.nesInternalRam) end

emu.addMemoryCallback(function(_, v)
  local h = (v & 1) ~= 0
  if high and not h then
    cur = pads[frame() + 1] or {0, 0}
    shift[0x4016], shift[0x4017] = cur[1], cur[2]
  end
  high = h
end, cb.write, 0x4016)

emu.addMemoryCallback(function(a, v)
  local open_bus = v & 0xE0
  if high then return open_bus end
  local b = shift[a]
  shift[a] = ((b << 1) | 1) & 0xFF
  return open_bus | (b >> 7)
end, cb.read, 0x4016, 0x4017)

local names = {"Right", "Left", "Down", "Up", "Start", "Select", "B", "A"}
local function show(v)
  local s = ""
  for i = 1, 8 do if v & (1 << (i - 1)) ~= 0 then s = s .. names[i] .. " " end end
  return s
end

emu.addEventCallback(function()
  if frame() < last then done = false end  -- power cycled: start again
  last = frame()
  if rd(0x770) == 2 and rd(0x75F) == 7 and not done then
    done = true
    emu.log("World 8 ending mode reached at frame " .. frame())
  end
  emu.drawString(4, 214, done and "Ending reached" or ("Frame " .. frame()), 0xFFFF00, 0x40000000)
  emu.drawString(4, 224, "P1: " .. show(cur[1]), 0xFFFFFF, 0x40000000)
  emu.drawString(128, 224, "P2: " .. show(cur[2]), 0xFFFFFF, 0x40000000)
end, emu.eventType.endFrame)
