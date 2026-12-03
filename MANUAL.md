# DIONYSUS — manual

DIONYSUS is a psytrance groovebox: eight tracks, a step sequencer, generators, an arranger and a set mode, so the FM-1
can play a whole night on its own, and you can play it.

## The panel

| Control | What it does |
|---|---|
| PLAY | start / stop (from the top of the arrangement) |
| PRESET | cue the next song: the 40 presets, INIT, then the 16 user slots. Stopped, the song comes in at once |
| SEL | mix into the cued song (this one breaks down for 8 bars, the next builds in for 8 and drops; the tempo glides). Nothing cued: a fill |
| SAVE | cut to the cued song on the next bar. Held 1.5 s: save this song (to the cued user slot, else the user slot it came from, else the first empty one) |
| ALGO | the selected track |
| SELECT | the tempo |
| K1..K4 | the page's four knobs |
| HOME | PERFORM: the keys perform (below) |
| SEQ | STEP: the keys are the selected track's steps |
| ARP | KEYS: the keys play the selected track |
| EDIT | SOUND 1 / SOUND 2 of the selected track (press again) |
| ENV | MIX of the selected track: level, pan, delay, reverb |
| LFO | LFO 1 / LFO 2 |
| FX | DELAY / REVERB / PUMP / OUT (press again) |
| GLO | SONG / ARRANGE / SET (press again) |
| REC | live record: KEYS' notes go into the selected track's steps, on the nearest step |
| OCT- / OCT+ | KEYS: the octave. STEP: the selected track's pattern nudged a step earlier / later |

## The keys

**PERFORM** (HOME). White keys 1..8 mute the eight tracks (KICK BASS HATS CLAP PERC ACID LEAD FX; lit = playing).
White keys 9..16 are held effects: ROLL 1/4, ROLL 1/8, ROLL 1/16, ROLL 1/32, TAPE STOP, SWEEP (a high-pass rising over
two bars), RISER (noise rising and a snare roll over two bars; let go: the impact), THROW (everything into the delay).
Black keys 1..8 solo a track (press again: unsolo). Black 9: a FILL. Black 10: jump to a BUILD (four bars, then the
drop). Black 11: jump to a BREAK.

**STEP** (SEQ). The 16 white keys are the selected track's steps: lit the playhead and the accented steps, half-lit
the steps on. Tap a step: on / off. Hold a step and turn the knobs: K1 its NOTE, K2 ACC/SLD (accent, slide (on ACID, BASS and LEAD the pitch bends into the next note), and THROW:
on BASS PERC ACID LEAD that note goes into the delay and the reverb; on HATS the open hat, on CLAP the snare, on FX its
TYPE 2), K3 its CHANCE (100, 75, 50, 25 %), K4 its RATCHET (1..4 hits in the step). Black keys 1..8 select the track;
black 9 MUTATE (a few steps changed in the track's style), black 10 NEW (a new pattern in the style), black 11 CLEAR.
The knobs, no step held: the track's LENGTH (1..16: polymeters), TRANSPOSE (every note a semitone), SWING, EVOLVE.

**KEYS** (ARP). All 27 keys play the selected track; C4 is the song's key. With REC on, what you play is written into
its steps.

## The tracks and their sounds

| Track | SOUND 1 | SOUND 2 |
|---|---|---|
| KICK | TUNE, PUNCH (the pitch drop's depth), DECAY, CLICK | DRIVE, SWEEP (the drop's time), TAIL, TONE |
| BASS | CUTOFF, RESO, ENV, DECAY | DRIVE, WAVE (saw .. square), SUB, GATE |
| HATS | TONE, CLOSED (decay), OPEN (decay), METAL | BRIGHT, HUMAN, SPREAD, GRIT |
| CLAP | TONE, DECAY, SNAP (clap .. snare), SPREAD | BODY, BURSTS, DRIVE, HP |
| PERC | PITCH, FM, DECAY, SWEEP | RATIO, NOISE, FM DEC, SPREAD |
| ACID | CUTOFF, RESO, ENVMOD, DECAY | ACCENT, DRIVE, WAVE, SLIDE |
| LEAD | CUTOFF, DETUNE, DECAY, TALK (a vowel, oo .. ah, opening with the envelope: the growling, talking lead) | CHORD (one, fifth, triad, octave), ATTACK, RESO, ENV |
| FX | TYPE, LENGTH, PITCH, SWEEP | RESO, NOISE, FM, TYPE 2 |

FX types: ZAP, LASER, RISE, DOWN, SQUELCH, BUBBLE, IMPACT, GLITCH.

## The effects

- **DELAY**: TIME (1/16, 1/8T, 1/8, 3/16, 1/4T, 1/4, 3/8, on the tempo), FEEDBK, TONE (darker as it repeats), LEVEL.
  Each track sends to it by its MIX page's DELAY; THROW steps and the THROW key send all the way.
- **REVERB**: SIZE, DAMP, LEVEL, WIDTH.
- **PUMP**: the kick's sidechain on the bass, perc, acid, lead, FX and both returns: PUMP (how deep), RELEASE; DRIVE
  and CRUSH on the whole.
- **OUT**: the DJ FILTER (left of the middle a low-pass, right a high-pass), RESO, WIDTH, LEVEL.

## The LFOs

Each: TARGET (ACID CUT, ACID RES, ACID ENV, BASS CUT, LEAD CUT, LEAD DET, PERC PIT, PERC FM, HAT DEC, FX PITCH, DLY FB,
DLY SEND, DJ FILT, PAN, REVERB), RATE (1/16 .. 16 BARS, on the song's bars), DEPTH (both ways), SHAPE (SINE, TRI,
SAW, RAMP, SQUARE, S&H).

## Songs, the arrangement, the set

**SONG**: TEMPO, SYNC (OWN: its own clock; MIDI: an external MIDI clock leads, with its Start, Stop, Continue), KEY,
SCALE (PHRYGIAN, PHRYG DOM, AEOLIAN, DORIAN, HARM MIN, HUNGARIAN). SWING is on the STEP page.
**ARRANGE**: AUTO (the arranger on / off), SECTIONS (SHORT, NORMAL, LONG), EVOLVE (how much the drops change), STYLE
(the style the generators write in: FULL-ON, PROGRESSIVE, DARK, GOA, DARK FULL-ON).

With AUTO on a song goes INTRO (16 bars: kick, hats, FX; then perc and clap), BUILD (8: the bass and the rest come
in; the last two bars a snare roll, a riser and a rising filter; the last beat a gap), DROP (32: everything; a fill
every 8 bars; every 8 bars a track may mutate, and a new drop may bring a new acid or lead line), BREAK (16: kick and
bass out, the lead, acid and FX in the delay and reverb), then BUILD, DROP, BREAK again. A track you mute or unmute by
hand is yours from then on: AUTO leaves it be until the next song.

**SET**: SET (on: songs follow each other by themselves), DROPS (after how many drops a song moves on), CHANGE (MIX:
the DJ's mix; CUT: on the bar), ORDER: JOURNEY (a night: progressive, then full-on, goa, dark full-on, and dark), STYLE (the same
style's next), USER (your songs), SHUFFLE. Cue a song yourself any time and it plays next.

## The presets

FULL-ON: SOLAR FLARE, HYPERSPACE, MAYA, ORBITAL, GALACTIC, TRIBE, SUNRISE, VORTEX.
PROGRESSIVE: LUCID, DRIFT, PRISM, AURA, SILK, MIRAGE, NAUTILUS, ECLIPSE.
DARK: NIGHT BOG, MYCELIUM, BANSHEE, GOBLIN, SWAMP, OWL, ROOTS, HEXAGON.
GOA: ANJUNA, KALI, LOTUS 303, NAGA, SADHU, TEMPLE, MANTRA, GANESH.
DARK FULL-ON: MUTANT, TOXIC, SHAPESHIFT, PARANOIA, HALLUCINATE, GREMLIN, MINDBENDER, SPORE: full-on's drive with dark
psy's grit: a gritty rolling bass, a dirty acid, a talking lead that bends into its notes, the phrygian dominant and
the Hungarian minor, about 146 BPM.
INIT: every track empty, the arranger off: write your own. Save it (SAVE held) and it is a user song, in the set too.

## MIDI

DIONYSUS sends MIDI clock, Start and Stop on USB while it leads. With the SONG page's SYNC on MIDI it follows a MIDI
clock instead (USB or the TRS jack): its tempo, Start, Stop, Continue; the header's EXT is lit while one comes. Notes
in play the selected track.

## The screen

The colours are the style's: FULL-ON cyan and magenta, PROGRESSIVE teal and violet, DARK blood red and purple, GOA
orange and gold, DARK FULL-ON toxic green and violet. PERFORM is a mandala tunnel: a ring goes out with every kick, a star turns with the tempo, the sound
draws itself around it, eight petals flash as their tracks hit; it strobes in a roll, slows in a tape stop, spirals in
a riser. STEP shows all eight tracks' patterns with their playheads; SOUND the selected track's notes as a piano roll;
MIX the meters; LFO its wave; DELAY the echoes; REVERB its rings; PUMP the sidechain's gain; OUT the DJ filter;
SONG, ARRANGE and SET the arrangement and the songs coming.
