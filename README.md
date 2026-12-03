# DIONYSUS

A standalone psytrance groovebox for the M-VAVE FM-1, built on [fm1-base](https://github.com/charlesvestal/fm1-base):
everything you need to play a whole set from the FM-1 alone.

- **Eight tracks:** KICK, a rolling BASS, HATS, CLAP/snare, FM PERC, a 303-style ACID with accent and slide, a
  talking, pitch-bending LEAD with chords, and FX (zaps, lasers, risers, squelches, bubbles, impacts, glitches). Each has
  eight sound knobs and its own level, pan, delay and reverb sends.
- **A step sequencer:** 16 steps a track, each its own length (polymeters), with notes, accents, slides, chance,
  ratchets and THROW steps (one note into the delay and the reverb). Swing. Live recording from the keys.
- **Generators** for FULL-ON, PROGRESSIVE, DARK/forest, GOA and DARK FULL-ON: MUTATE a track, write it a NEW pattern, or CLEAR it.
- **An arranger:** intro, build (snare roll, riser, filter rise, the gap), drop (fills, evolving acid and lead),
  break; jump to a build or a break when you like.
- **A set:** cue the next song and SEL mixes into it as a DJ would (this one breaks down, the next builds in, the
  tempo glides); SET mode plays a whole night by itself in the order you choose.
- **Performance:** mutes, solos, rolls (1/4 .. 1/32), tape stop, sweep, riser, delay throw, fills, the DJ filter.
- **Effects:** the kick's sidechain pump, a tempo-synced ping-pong delay, a reverb, drive, crush, width.
- **Two LFOs** synced to the bars (1/16 .. 16 bars), on 15 targets.
- **40 presets** (eight a style), an INIT song to write your own, 16 user slots. MIDI clock out, and in.
- **A neon screen:** a mandala tunnel that pulses with the kick, a glowing 8×16 pattern grid, piano rolls, meters,
  LFO waves, echoes, the pump, the arrangement and the set.

See the [manual](docs/MANUAL.md). Building and installing: the same as for any fm1-base app (`tools/build.py dionysus`).

MPL-2.0. M-VAVE and FM-1 are trademarks of their owners; DIONYSUS is not affiliated with M-VAVE.
