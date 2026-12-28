# OFS-SE - OpenFunscripter Sashimi Edition

[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg?style=flat-square)](https://www.gnu.org/licenses/gpl-3.0)

Creates `.funscript` files. (NSFW)

A fork of [OpenFunscripter](https://github.com/OpenFunscripter/OFS) 3.2,
which is no longer maintained. Everything below is new since 3.2. The
original is GPLv3, and [LICENSE](LICENSE) carries over to this fork unchanged.

Built on OpenGL, SDL2, ImGui, libmpv and the other libraries vendored under
[`lib/`](lib) - see [lib/VENDORED.md](lib/VENDORED.md) for the exact upstream
revision each one came from.

The TCode device output is ported from
[MultiFunPlayer](https://github.com/Yoooi0/MultiFunPlayer) by Yoooi, which is
MIT licensed. Its licence is in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

![OFS-SE, with the 3D simulator driven by stroke, roll and pitch](docs/screenshots/simulator-3d.png)

## What's new

### Scripting to music

- **Script to audio** - open an mp3, m4a, aac, ogg, opus, flac, wav, wma or
  aiff and script it against its waveform, which is drawn as soon as the file
  opens. The waveform also stays in sync when zooming and panning, short
  sound effects, like the ones in SFX packs, open fine, and so do files named
  in Japanese or other non-English characters.
- **Tempo detection** - measures BPM per chapter, splits a mix into tracks
  where the music changes, finds the downbeat, and treats dotted or triplet
  readings as the same tempo. A chapter's tempo can be counted double or half
  time, or set by hand, and is kept when measuring again.
- **Tempo grid** - follows the chapter under the playhead, with points
  snapping to it when placed with the mouse.
- **Beat fill** - writes strokes along the beat across a chapter or a whole
  mix, either a plain stroke or a passage saved as a pattern and stamped at
  any tempo.
- **Depth from loudness** - scales the selected strokes by how loud the audio
  is under them, so a quiet verse is scripted shallower than the drop.
- **Beat ticks and a bass waveform** - marks where each hit lands, with the
  option to see only the low end, where the beat usually is. The *Beats*
  toggle next to *Grid* snaps points onto the ticks.
- **One channel** - show the waveform of the left or right channel alone,
  for binaural audio with the sounds on one side and voices on the other.
- **Chapters** - mark a song's structure by hand or have it found, move a
  boundary from either side, and rename every chapter from where it falls and
  its tempo.

![Beat fill writing strokes along the beat of an audio file](docs/screenshots/beat-fill.png)

![A chapter measured at 120 BPM, with the tempo grid on the timeline](docs/screenshots/tempo.png)

### Editing

- **Tracks** - every loaded script is a track with its own lane on the
  timeline. The Tracks panel lists them: show or hide each one, add an axis
  track like twist or roll in one click, or a machine's whole set at once,
  load files, remove a track, and drag a track's grip to change the order.
  The main track stays on top, since exports and devices treat it as the
  stroke.
- **Edit several tracks at once** - the track you're on is always edited.
  Check other tracks and they're edited along with it, even after you switch
  away: new points, Select All, the move keys, dragging points, delete and
  the clipboard act on all of them, and the tracks stay in step.
- **Copy between windows** - open OFS-SE twice and copy points from one into
  the other. With several tracks copied, each goes into the matching one.
- **Selections** - drag a selection as one piece; extend, simplify and
  invert keep it selected; invert works on one or two points as well.
- **Right click menu** on the timeline with the edits that apply to the
  selection.
- **Multi-axis generator** - generate twist, roll and pitch from the
  selected stroke points, with a preview before applying.
- **Script check** - lists the strokes a device cannot follow, slows them
  down, and exports a copy within the limits you set.
- **No video needed** - start a script on a blank timeline of a chosen
  length.
- **Preview videos** - *File → Export → Export preview video* makes a clip
  for sharing: the video with the simulator, a strip of the tracks and the
  heatmap over it, any of them switched off. MP4 with the sound, or an
  animated WebP or GIF. It renders in the background while you keep working.
- **Funscript 2.0 and 1.1** - full read and write support for the latest
  funscript formats.
- Fixes for points silently lost while dragging, and for Simplify carrying
  one selection's spacing into the next.

![The multi-axis generator previewing roll and pitch from a stroke](docs/screenshots/multi-axis.png)

![Script check listing strokes too fast for a device](docs/screenshots/script-check.png)

### Devices

- **OSR2 and SR6** over serial, wifi or Bluetooth, driving all six axes from
  their own scripts, with travel limits, a speed cap and an auto-home per axis.
  Pick SSR1, OSR2 or SR6 (with or without twist) to turn on just the axes it
  has.
- **Intiface Central** - plays the script on anything Intiface supports.
- Device playback is new and has not been tested on every device, firmware
  or connection, so the first Connect shows a note on trying it safely
  before anything moves.

![The devices panel sending TCode over wifi, with limits per axis](docs/screenshots/devices.png)

### 3D simulator

- A 3D model of a stroker, moved by every loaded axis at once: stroke,
  surge, sway, twist, roll and pitch, matching how a TCode machine moves.
- Cutaway view, turnable camera, fit to the video, and a toggle back to the
  2D bars, which can be dragged longer or wider when unlocked.
- One simulator setup for every project, kept with your settings, instead of
  a separate one saved in each project.
- **Top and side views** - *Views* swaps the single view for two, from above
  and from the side or front, each with the handles that read best in it. The
  knob on the tip sets two axes at once: roll and pitch from above, stroke and
  roll from the front, stroke and pitch from the side.
- Roll, pitch, surge and sway move about as far as a real machine does, and
  the rod is firm, with the sleeve shading darker where it's pressed. Both
  can be set in the simulator settings.
- Pose the model with handles (experimental): drag the case, twist ring, tip
  or floor square and a point lands on each axis you moved. A guide on the
  floor shows which way the tip leans and which way the front faces.
- **Puppet recording** - arm *Record* under the model, play the video, and
  hold a handle while you move it in time with the action. Every axis it
  moves is recorded until you let go, simplified, and written over what was
  there, as one undo. A connected machine follows your hand while you do it.
  Recording mode's *3D model* input does the same.
- Axes are read from file names: `name.roll.funscript` is roll, and the
  script named after the video is the stroke. Video names with dots of their
  own, like `Site.com - clip.mp4`, work.

### Interface

- **Sashimi theme** - monochrome grey with pink as the single highlight
  colour, set as the default. Stock Dark and Light are still under
  *Options → Preferences → Application*. The palette lives in
  [`OFS-lib/UI/OFS_SashimiTheme.h`](OFS-lib/UI/OFS_SashimiTheme.h). The
  heatmap and tempo subdivision colours are left alone, since they carry
  meaning.
- **Heatmap** coloured to match EroScripts. The timeline's lines can use
  those colours, the original OFS ones, a muted set, one plain colour, or
  your own, in *Preferences → Timeline*.
- A toolbar for the choices made most while scripting, segmented bars for
  modes, playback controls on the time bar's row, and a Preferences window
  with a sidebar.
- Menus show each item's shortcut and close with Escape; the keys window is
  a table of actions and their bindings, and rebinding works again.
- **Trackpads** - two fingers up and down zoom the timeline smoothly, and
  sideways move through time. Shift with a mouse wheel does the same.
- **Layouts** - save where your panels are, and which are open, under a name
  in *View → Layouts*, and switch between them. *Reset to default layout*
  puts everything back.

![Speed map](./data/speed-map.png)

### Reliability

- A crash handler that writes a symbolised stack trace, and a watchdog that
  dumps the main thread's stack if it hangs.
- Settings are saved a few seconds after they change, not only on a clean
  exit, so a crash doesn't lose them.
- A UI test driver: scripts in [`tools/uitest`](tools/uitest) drive the real
  app and check what comes out. `tools\ui-test-all.ps1` runs the ones that
  cover what changed.

## Translating

Chinese (Simplified) and Japanese come with the app; pick them under *Options →
Preferences → Application → Language*. They were translated with AI and
haven't been checked by native speakers yet, so corrections are very welcome.

Translations are CSV files in the `lang` folder, which *Options → Preferences
→ Application* opens. Rows keyed like `ABOUT` are the original OFS strings.
Most of the newer text is translated by its English instead: a row
`#TEXT,"English text","translation"`. To get those rows, load your
translation, open the panels and menus you want to cover, then click *Save
text to translate*. It writes `text-to-translate.csv` with every piece of
text seen so far and any translation it already has; fill in the third
column and add the rows to the end of your translation file.
`tools/extract-text.py` lists every such text from the code, and
`tools/check-translation.py` checks a file for missing rows and broken
format codes.

## How this was built

I set the direction for this fork, tested every change, and made the design,
safety and scope calls. Claude (Anthropic's AI) wrote most of the code under
my direction, and the commits that it worked on say so.

## How to build

Dependencies are vendored. On Windows the first configure also downloads
libmpv and 7-Zip's extractor; the libmpv archive is checked against its
hash and downloaded again if it arrives cut off.

```
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_POLICY_VERSION_MINIMUM=3.5
cmake --build build --config Release --target OFS-SE
```

The app is written to `bin/Release/OFS-SE.exe`.

`CMAKE_POLICY_VERSION_MINIMUM` is required because SDL2, glm, bitsery and json
declare a `cmake_minimum_required` below 3.5, which CMake 4 rejects outright.

On Linux, `./build_linux.sh` builds it into `bin/OFS-SE`; the packages it needs
are listed at the top of the script. It is checked on Ubuntu 24.04, but there
is no ready-made Linux download.
