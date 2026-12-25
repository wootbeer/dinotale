# Changelog

## Unreleased

- The background wiggle (issue #16): backgrounds and sprites are drawn at
  full resolution, not on the N64's 320x240 pixels, so the cut-out edges of
  hills, trees and the fence no longer jump about as the camera moves and
  settles. They look less blocky too.
- Debug builds (not the released ones) crashed right after Start Game, on
  Windows with an Abort/Retry/Ignore box.
- Security: installing a mod from a `.zip` could write files outside the
  `mods` folder, if the zip was made to do that. Only the files' names are
  used now, never the folders in the zip.
- Mods inside a folder in a `.zip` can be installed.
- RT64 texture packs (`.rtz`) load now. The Mods tab could install them, but
  the game then skipped them. They can be turned on, off and reordered
  while playing; where two packs change the same texture, the higher one in
  the list is used.
- Texture packs and mods with names in other alphabets: on Windows a name
  the system's language can't show could stop the game from starting.
- Settings > Graphics > Smooth Camera (on by default): the picture follows
  the camera eased over two frames, so the backgrounds glide instead of
  wiggling when Yoshi starts walking or stops. The game's own camera logic
  is unchanged. The same fix as Mega Man DOS Duo's.
- 1-1's white fence no longer slides against the ground as the camera moves
  and settles, and other sprites keep in step with the ground too.

## 0.1.10

- Custom Codes set from the command line (`--set custom_codes=...`) with a
  code that can't work no longer closes the game at start; the code is
  skipped and listed in the console.
- Windows: with DS4Windows running (and HidHide not hiding the real
  controller), the game no longer risks closing on launch: SDL's own
  PlayStation controller driver is left off while DS4Windows runs. From Turok:
  Rage Wars Recompiled.
- Settings > About: the version, credits and licenses, and a link to the
  author's GitHub and the project page.

## 0.1.9

- A Restart button in the menu's header, between Quit and Close (and a
  Restart choice when quitting): the game closes and starts again, with the
  same command line. Handy after a setting that takes effect on the next
  start. From Sin and Punishment Recompiled.
- Settings > Cheats: Black and White Yoshi always there to pick, any Yoshi
  colour in any mode (Practice included), infinite health, any course on
  each page, every Trial course open.
- Settings > Hacks: GameShark codes to switch on, and Custom Codes for your
  own, with a GameShark Button for 88/89 codes.
- Jungle Hut's treehouses (page 4): the blue blocks no longer rocks and bobs against
  itself and the wall as the camera moves (issue #28). The zoomed-out
  treehouse put each block on whole pixels at its own moment.
- Portable by default: a new install keeps its settings, saves and mods in
  the game's own folder. An install that already has them in
  AppData\Local\dinotale or ~/.config/dinotale keeps using that.
- Command-line options: `--rom <file>` picks the ROM, `--play` skips the
  launcher, and most settings can be set (`--aspect expand`,
  `--fullscreen`, `--screen-filter crt`, any setting with `--set`), for
  that run or saved with `--save-settings`. `--help` lists them.
- Lossless Scaling frame generation: a Vulkan correctness fix (from
  BattleTanx: Global Assault Recompiled), so it doesn't rely on the graphics
  driver accepting empty shader inputs. The generated frames are the same.

## 0.1.8

- New setting, Graphics > Frame Generation: Lossless Scaling's frame
  generation (LSFG 3.1), built in, with your own Lossless.dll (Load
  Lossless.dll). 2x, 3x or 4x the frame rate, Quality or Performance. Needs
  Vulkan, which choosing it switches to. RT64's own interpolation stays the
  default.
- No more empty `rt64` folder in AppData\Local (Windows) or `.rt64` in
  ~/.config (Linux): the renderer kept nothing there, and in portable mode
  everything now stays in the game's folder.

## 0.1.7

- New setting, Graphics > Texture Filtering: Sharp draws sprites, the HUD and
  backgrounds with sharp pixels instead of the game's smooth filtering
  (3D scenery, like the title screen's backdrop, stays smooth).
- Expand: after the page turn into 4-1's second area (and other areas whose
  view starts left of the layer's edge), the left of the screen is no longer
  black.

## 0.1.6

- Expand: 5-4's stilt Shy Guys keep their stilts at the left edge of the
  wider screen too (things no longer vanish in the left strip).
- The green of chalkboards and message boxes (results, options) reaches the
  bottom of the frame instead of leaving a black band.

## 0.1.5

- Expand: water reflections (4-2), goo (2-3) and the page-turn transition
  cover the whole wide screen.
- The Graphics API setting (Auto, D3D12, Vulkan) is shown in the graphics
  options. If the game crashes in the graphics driver on Windows, try Vulkan.
- Expand: no more flashing strip at the right edge after a teleport (and
  at a level's start): the backgrounds are filled all the way across.
- Message boxes and clouds (images drawn in strips) have no lines at the
  joins, and their edges no longer wiggle as they move.
- Fixed lines through the clouds on the continue / game over screen.
- Less wobble in moving scenery: 1-1's picket fence and fruit are calmer,
  and hills and clouds move smoothly when Yoshi jumps.
- Expand: things no longer vanish at the edge of the 4:3 area: enemies like
  5-4's bob-ombs stay until they leave the wider screen, and the stilt Shy
  Guys' stilts show across it.

## 0.1.4

- Windows: larger thread stacks, for random crashes in NVIDIA's graphics
  driver (`nvwgf2umx.dll`).
- Expand in a window wider than 16:9: black bars at the sides instead of
  smeared, flickering edges.
- Fixed lines through rotated sprites (3-3's tilting platforms, 4-3's balls,
  6-1's cogwheels).

## 0.1.3

- Expand: Yoshi walks smoothly to the edge of the wider screen instead of
  jumping out from the 4:3 edge, and can no longer walk off the left end of
  a level at its start.

## 0.1.2

- Fixed blocks of wrong background tiles in 4-1 (and anywhere the game
  draws background tiles with the RDP), in every aspect ratio.
- Expand: the zoomed-out treehouse in 4-1 fills the whole wider screen.

## 0.1.1

- The game can be picked inside a `.zip` or `.7z` archive.
- Expand: Yoshi can walk all the way to the edge of the screen where the
  camera stops (an invisible wall used to stop him short, e.g. in 3-2).
- Hybrid and Expand are marked experimental in the settings.
- The Resolution setting's description says what each option renders at.
- Screen filters (Settings > Graphics > Screen Filter): CRT (flat, no
  curve), Scanlines, LCD, and the xBR, xBRZ and HQ2x pixel-art upscalers.
- Hybrid Dimming slider (Settings > Graphics): how dark Hybrid's stretched
  sides are, from 0% (not dimmed) up; the default is the 0.1.0 look.
- crash_log.txt names the module and thread a crash happened in.

## 0.1.0

First release.

- Yoshi's Story (USA) runs natively on PC, recompiled with N64Recomp
  and rendered with RT64. Bring your own copy of the game.
- Aspect ratios: Original, Stretch, Hybrid and Expand (true widescreen up
  to 16:9, showing more of each level).
- HUD Placement setting for Expand.
- Saves, keyboard and controller input, audio.
- Windows and Linux builds. The Linux build is new; Steam Deck reports welcome.

Still being tested: later pages and boss fights, especially in Expand.
