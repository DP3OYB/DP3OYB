# Custom firmware changes

---

## v1.2.2

### The update loader has DP3OYB's own identity

**Files:** `firmware/loader/loader.c`, `tools/build.py`

During an install the FM-1 runs the update loader from the new package. That loader still identified itself over USB as `ota-FM-1_900`, Felucca's identity, so in update mode the FM-1 looked like it was installing Felucca. It now identifies as `ota-FM-1_50509`, built from the same identity as the firmware (FM-1_50509), so the two can't drift apart again. Installers find the loader by the `ota-FM-1` prefix, so installing works as before. Tested on a real FM-1.

---

## v1.2.1

### GLO hold layer: key boxes and LEDs

**Files:** `firmware/src/ui_layer.c`

- In the key map, a PART key's box (T1 to T6) and a DRUM key's box (the eight parts) is filled with TEXT while its part plays. A muted part shows an X instead.
- A key being held is filled with REC rather than ACCENT.
- A track with no notes, or a drum part no step plays, has its key LED slow-pulse, in time with the FUNC and SOLO keys.
- A DRUM key now mutes its part whether or not the part has steps. Steps added later stay muted until the part is unmuted.

### STEP RECORD: SELECT moves the step

**Files:** `firmware/src/ui_input.c`, `firmware/src/ui_draw.c`

While step record is on, the SELECT knob moves the step that is recorded next: turning right moves forward (fewer steps left), turning left moves back. It stops at the first and last steps. SELECT does not change the tempo meanwhile; GLO + SELECT still does. The step being recorded is marked under the footer's step strip with the playhead's mark, drawn in REC.

---

## v1.2.0

### EDIT > PARTS: per-part LEVEL, DECAY and TUNE

**Files:** `firmware/src/ui_parts.c` (new), `firmware/src/eng_drum.c`, `firmware/src/params.c`, `firmware/src/ui.c`, `firmware/src/ui_input.c`, `firmware/src/project.c`, `firmware/src/upreset.c`

On DRUM tracks, the LANES and LANES 2 pages are replaced by one page, PARTS. It shows a table of the eight parts (BD SD CP CH OH TM RS CB) with DECAY, TUNE and LEVEL for each. K1 picks the part, K2 sets DECAY, K3 sets TUNE and K4 sets LEVEL, from 1 to 100 % in steps of 3. DECAY and TUNE start at 52 %, which is the kit as designed. Black keys 1 to 8 also pick a part: all eight are lit and the picked one breathes. On a DRUM track, HOME > KNOBS uses the same four knobs. The values are saved in projects and user presets, and loading a factory preset resets them.

### DRUM keyboard: black keys play the eight parts

**Files:** `firmware/src/eng_drum.c`, `firmware/src/seq.c`

At the centre octave, black keys 1 to 8 now play BD SD CP CH OH TM RS CB on every kit, which matches PARTS and the drum grid. The white keys play the remaining GM drum sounds once each, from low to high. OCT - and OCT + keep the chromatic GM map. When recording from PARTS or the grid, the sequencer now stores the part that sounded rather than the plain keyboard note. MIDI notes are unchanged.

### Mod matrix

**Files:** `firmware/src/mod.c`, `firmware/src/params.c`

- New destinations MOD1 to MOD4 modulate the other slots' amounts.
- SRC and DST lists are in A to Z order, with OFF first.
- On DRUM tracks there are per-part destinations DCYBD to DCYCB and TUNBD to TUNCB.
- Fixed: 2RATE and 1FADE as destinations had no effect in some cases.

### GLO hold layer redesigned

**Files:** `firmware/src/ui_layer.c`, `firmware/src/ui_input.c`

The keys are now in four groups: PART (F3 to A#3), FUNC (C4 to D#4: LEARN, FILL, TAP, STOP), SOLO (F4 to A#4) and DRUM lane mutes (C5 to G5). DRUM lane mutes have moved here from EDIT and work on the selected DRUM track, or the last-selected one. UNMUTE ALL is removed. The screen draws the key map.

### 2ND CORE on by default

**Files:** `firmware/src/ui.c`, `firmware/src/menu_items.c`, `firmware/src/main.c`

MENU > 2ND CORE now defaults to ON. A unit that had it set to OFF keeps that setting.

### Fixes

- RESTORE LAST never worked, because the autosave did not fit its storage area. It now has room of its own (`storage.c`).
- Saved favourites and UI settings were wiped by the settings migration. Settings were also reset on every boot when the stored palette was out of range (`settings_persist.c`, `panel.c`).
- Backups read project slots from the wrong cache and missed slot E (`editor_backup.c`, `web/fm1backup.js`).
- MIDI IN channels for T5 and T6 were lost in saved projects. MIDI LEARN entries on T5 and T6 were corrupted (`project.c`, `midi_learn.c`).
- Old-format project import read the wrong tracks (`project.c`).
- T5 and T6 were muted the first time the FX layer was used (`perform.c`).
- Very short MIDI drum notes could be silenced (`voice.c`).
- REC did not arm while another layer was held, and tap-then-hold on REC could start playback (`ui_input.c`).
- The FX layer drew the T5 and T6 mute cells off-screen. Other layout fixes were made on TRACKS, MIXER and the splash (`ui_layer.c`, `ui_draw.c`).
- Added missing HELP hints for 1LFO, 1LFO AMT, 2LFO, TRIGS and TRACKS.
- The test suite was brought up to date and passes in full.

---

## v1.1.9

### Moving-average scope on every page

**Files:** `firmware/src/ui_graph.c`

The oscilloscope (HOME, EDIT, LFO and MENU > LARGE's strip) is now a colourful area chart of two moving averages of the output: a fast one (4 samples) and a slow one (24 samples), both drawn as THEME lines, centred on each point and still locked to a rising zero crossing and auto-scaled. The band between the two averages is filled TEXT. When both averages are above zero, the space from the zero line to the nearer one is filled REC; when both are below, ACCENT. Where they straddle zero the band alone is drawn. The band shows the sound's high-frequency content; the REC and ACCENT areas show the body of the wave.

On the ENV pages the envelope is now an outline (THEME curve and baseline) instead of a solid REC fill, and the same chart is drawn inside it, centred and scaled to the envelope's height at each point.

### DRUM lane mutes skip the sequencer's hits

**Files:** `firmware/src/seq.c`, `firmware/src/eng_drum.c`

Muting a DRUM lane (hold EDIT, black keys 1 to 8) used to silence the lane's audio output, which cut sounds off mid-hit and left fragments when toggled while playing. It now stops the sequencer from triggering the lane instead: a hit already sounding rings out naturally, and unmuting brings the lane back on its next step with a whole hit. The keys and MIDI still play a muted lane, so it can be played by hand while it is out of the pattern.

---

## v1.1.8

### Page navigation bar on FX, SEL and EDIT

**Files:** `firmware/src/ui_graph.c`, `firmware/src/gfx.c`, `firmware/src/icons.c`

The arrow bar from the ENV and LFO pages now appears on every page of the FX, SEL (SCL) and EDIT buttons, at the same height and in the same style: each page of the family is a box on the bar, the current one filled red with its name in red. Only the pages that exist for the selected track's engine are listed (EDIT shows 5 to 8 depending on the engine). With more than five pages the names alternate above and below the bar so they stay readable.

The page graphs move down to sit under the bar. Graphs that fit keep their full size; taller ones (FX faders, slicer steps, chord keys, sample and slice waveforms, OP ENV) are scaled down vertically, with all text kept at its normal size. The FM6 algorithm charts use smaller operator boxes and row spacing so they fit without squashing the numbers.

### Footer: engine and sound stacked, larger page name

**Files:** `firmware/src/ui_draw.c`

The engine name and sound name in the bottom left are now stacked (engine above, sound below, left-aligned) instead of side by side. The page name and number in the bottom right now use the same larger font as the SAVE slot list, making the current page easier to read at a glance.

---

## v1.1.7

### Boot screen shows the correct version

**Files:** `firmware/src/ui_draw.c`

The power-on splash screen showed a hardcoded "1.1.4" regardless of the installed version. It now reads the same version string as the menu and editor, so it always matches the installed firmware.

---

## v1.1.6

### Clean header during notifications

**Files:** `firmware/src/ui_draw.c`

When a timed notification appears in the header (e.g. "LOADED", "RETRIG ON", "NO SAMPLE"), the header is now completely cleared for the duration of the message. All other header elements — track icon, slot letter, BPM, REC mark, step countdown, page label — are hidden, leaving only the notification text on a blank background.

### Page label hidden during long-press layers

**Files:** `firmware/src/ui_draw.c`

The page label bitmap in the top-right corner of the header is now suppressed whenever a long-press layer menu is open (FX, GLO, EDIT, SEQ, etc.). Previously the label from the originating page remained visible while the layer menu was active.

---

## v1.1.5

### Page label bitmaps

**Files:** `firmware/src/ui_draw.c`

A pixel-art label for the active button family now appears in the top-right corner of the header on every page. Labels are provided for all ten button families: HOME, ENV, LFO, FX, SEL (Scale/Chord), EDIT, GLO, SAVE, ARP, and SEQ. Each label is rendered in the accent colour and drawn atomically as part of the header canvas so there is no flicker on page transitions.

### Header clean-up

**Files:** `firmware/src/ui_draw.c`

Three elements removed from the header to free space for the page label bitmaps and reduce visual clutter:

- **Battery meter**: the battery icon and charge indicator have been removed.
- **Play / Stop symbols**: the transport icons in the header centre have been removed. Transport state is still reflected by the sequencer step light and the REC LED.
- **BPM position**: the BPM readout is shifted 30 px to the left, centred on x 90 instead of x 120.

### OCT LED brightness as octave indicator

**Files:** `firmware/src/ui_input.c`

The "OCT ±N" text that previously appeared in the header has been removed. The OCT+ and OCT− LEDs now encode the current octave shift through brightness:

| Shift | OCT LED |
|-------|---------|
| 0 (home) | off |
| ±1 | mid brightness |
| ±2 | full brightness |
| ±3 | rapid blink (~6 Hz) |

The existing HOLD (OCT+ breathe) and RETRIG (OCT− breathe) states are preserved; the brightness encoding only applies during normal play.

### Step record is per-track

**Files:** `firmware/src/ui.c`, `firmware/src/ui_input.c`

Step record mode (`song.step_mode`) is now automatically deactivated when switching tracks. Each track requires its own double-tap REC to enter step record, preventing unintended step-record entry after a track switch.

### TRACKS page: K2 changed from PAN to QNTZ

**Files:** `firmware/src/ui_draw.c`

On the TRACKS page (HOME page 2/3), knob 2 now controls **QNTZ** (quantise: OFF or ON) instead of PAN. ON is the default.

---

## v1.1.4

### Glide sequencing

**Files:** `firmware/src/seq.c`, `firmware/src/ui_input.c`

Glides now record in both realtime and step recording modes.

**Realtime recording:** when the GLIDE knob (k1 on the VOICE page) is non-zero, every recorded note automatically receives the SF_SLIDE flag. The existing glide-speed parameter controls the portamento time on playback, as it does during live play.

**Step recording:** pressing OCT− while holding a note (or just after pressing it) marks the *previous* step as a glide step, so playback slides into the note you are entering. OCT− released alone still inserts a TIE. The header shows **GLIDE** when the flag is applied, alongside the existing **TIE**, **REST**, and **SKIP** banners.

### Step record quality-of-life fixes

**Files:** `firmware/src/ui_input.c`, `firmware/src/ui_tools.c`

- **Overwrite clears trailing TIEs:** writing a new note to a step now removes any contiguous TIE run that follows it, preventing phantom held-note artefacts.
- **OCT+ long-press skips the step:** holding OCT+ for more than 500 ms advances the cursor without touching the step's content (**SKIP**); a short tap still writes **REST**.
- **OCT− glide order-independent:** the OCT− glide gesture works whether OCT− is pressed before or while holding the note.
- **P-CLR resets the step cursor:** clearing the pattern (SEQ hold → P-CLR) resets the step-record cursor to step 1. Stopping step recording without clearing leaves the cursor in place so recording resumes where it left off.

### Glide visuals

**Files:** `firmware/src/ui_draw.c`, `firmware/src/ui_graph.c`

Glide steps are now visually distinct across all step views:

- **Piano roll (SEQ pages 1–2):** the slide line between glide notes is 2 px wide and drawn in the theme colour instead of the previous 1 px grey line.
- **64-step footer bar:** glide steps render in the theme colour, distinct from normal (white), accented (orange), and ratcheted (red) steps.
- **TRACKS page (HOME page 2):** a 2 px connecting tail in green extends from each glide note to the next step cell on melodic (non-drum) tracks.

---

## v1.1.3

### Load blank project from empty slot

**Files:** `firmware/src/ui_input.c`, `firmware/src/ui.c`

Pressing LOAD (k3) on an empty project slot now loads a blank project — equivalent
to MENU → SYSTEM → CLEAR ALL — instead of showing "EMPTY SLOT" and doing nothing.
If there are unsaved changes, the existing "CLEAR ALL?" confirmation dialog appears
first; otherwise the blank project loads immediately.

The OCT+ LED now breathes and the [OCT+] hint displays in accent colour whenever
LOAD is the picked column, including on empty slots.

This makes starting a new project from the PROJECT page a single action: select an
empty slot with k1 and press LOAD.

### UI de-cluttering

**Files:** `firmware/src/ui_draw.c`, `firmware/src/ui_layer.c`

Four visual elements removed to reduce clutter:

- **Footer engine icon**: the icon to the left of the engine name on every page has
  been removed. The engine and sound text shifts 3 px left, in line with the track
  number bubble and the content area.
- **EDIT sub-menu icons**: the engine icons inside the EDIT hold layer's key cells
  have been removed. Engine names are now centred in each cell and shown in full
  (`PHASE` not `PHAS`, `SAMPLE` not `SMPL`, `VOICE` not `VOCL`, etc.).
- **Header metronome**: the metronome icon in the header centre has been removed.
  The BPM number is centred directly after the play/stop icon.
- **SONG page SEC icon**: the song-disc icon in the SEC (k1) column of the SONG
  arranger page has been removed.

---

## v1.1.2

### Realtime recording wrap-around visual fix

**Files:** `firmware/src/ui_draw.c`

The 64-step footer bar did not show TIE steps that wrapped across the pattern boundary. After recording a note held from step 9 of a 16-step pattern for the full 16 steps, the wrapped TIE steps at positions 0–8 were invisible (dim stubs) even though audio played correctly.

**Root cause:** `draw_foot64` tracked `last_voices` only forward through the loop. When the loop started at step 0, `last_voices` was 0, so wrapped TIE steps (steps 0–8) drew as dim stubs. The separate mono/poly code paths also caused inconsistent appearance across track types.

**Fix:** Unified all non-drum tracks into one code path. For any TIE step where `last_voices` is 0, `pr_src` scans backward through the pattern (wrapping via `% len`) to find the source note. This seeds `last_voices` correctly for wrapped TIE steps. All tracks now render identically as individual per-step vstack markers.

---

## v1.1.1

### Realtime recording wrap-around fix

**Files:** `firmware/src/seq.c`

A note held across the pattern boundary during realtime recording was cut short.
For example, holding a note from step 9 of a 16-step pattern — audible for the full
16-step loop — only played back as 8 steps.

**Root cause:** `seq_hold` on TIE and NOTE steps was computed from `next_tie`
(whether the adjacent step in memory is already ST_TIE). On the first recording
pass the adjacent steps are not yet TIE steps — `rec_hold` writes each TIE one
step ahead of the sequencer — so `seq_hold` dropped to 0 at the last pre-wrap TIE,
the sequencer released the note before the wrap, and the wrap-around TIEs fired with
`seq_n = 0` and had no effect.

**Fix:** when a live hold is in progress (`rh_n > 0`), `seq_hold` is kept on:

- **TIE steps**: hold unless the _next_ step is `rh_start` (the note-on step, which
  re-fires there naturally).
- **NOTE steps**: hold on the note-on step itself (`idx == rh_start`) so its first
  TIE can extend it on the first pass.

This bridges the gap between the last in-memory TIE and the step `rec_hold` is
about to write, so the note sounds continuously through the wrap on the first recording
pass and all subsequent playback passes.

---

## v1.1.0

### EDIT button regression fix

**Files:** `firmware/src/ui_input.c`

The slot copy feature introduced a regression: `btn_hold` returned `BT_TAP` on every EDIT
release regardless of which page was active, causing `name_rename()` to fire on all pages
and preventing access to EDIT menu pages unless the sequencer was running. Fixed by guarding
the tap/hold handler with the same `GR_USER || GR_SLOTS` check used for `hold_ok`, so EDIT
navigates normally on all other pages.

### Slot copy (USER and PROJECT pages)

**Files:** `firmware/src/ui_input.c`, `firmware/src/ui_name.c`, `firmware/src/ui.c`, `firmware/src/ui_draw.c`

Hold **EDIT** (~700 ms) on the USER 1/5 page to duplicate the current user preset to the
first empty slot past it (wraps around). Same gesture on PROJECT 4/5 duplicates the
current project. The name screen opens pre-filled with the source name truncated to 10
characters and `01` appended. Save or edit the name to confirm; press **BACK** to cancel.

- **EDIT tap** (unchanged) → rename the current slot
- **EDIT hold** (new) → copy the current slot to the next empty slot
- Shows `EMPTY SLOT` message if no free slot exists
- TAP / HOLD badge added to the EDIT footer keycap on USER and PROJECT pages
- Footer keycap label changed from **NAME** to **RENAME** to reflect tap behaviour

### LFO2 phase fix

**Files:** `firmware/src/seq.c`

LFO2's `PHS` parameter was ignored when SYNC + TRIG were both active. The grid-trig
reset path hardcoded `lfo2_ph = 0` instead of applying `P_L2PHASE`, and the PLAY-start
anchor omitted LFO2 entirely. Both paths now apply the correct phase encoding
`(uint16_t)((uint32_t)p[P_L2PHASE] << 9)`, making LFO2 behave consistently with LFO1.

---

## v1.0.9

### Step record mode

**Files:** `firmware/src/ui_input.c`, `firmware/src/core.h`

Adds a step record mode for entering notes and rests one step at a time without the
sequencer running. Double-tap **REC** to enter step record; the REC LED breathes while
active. Each key press on the keyboard writes a note to the cursor step and advances
to the next. The mode auto-terminates when the cursor wraps past the last step.

- `song.step_mode` — uint8_t flag toggled by double-tap REC; persisted in song state
- In step record, **OCT−** immediately writes a TIE event at the cursor and advances
- In step record, **OCT+** immediately writes a REST event at the cursor and advances
- Cursor wrap past the last step exits step record automatically
- Single tap **REC** while in step record exits the mode and arms live record normally
- Octave change is locked in step record (OCT±  are repurposed for TIE / REST)

### Per-track octave setting

**Files:** `firmware/src/core.h`, `firmware/src/ui_input.c`, `firmware/src/ui_draw.c`,
`firmware/src/seq.c`, `firmware/src/eng_drum.c`, `firmware/src/eng_slice.c`

The keyboard octave shift is now remembered independently per track rather than being
a single global value.

- `song.octave` changed from `int8_t` to `int8_t octave[NTRK]` — one slot per track
- Switching tracks restores that track's last-used octave setting immediately
- Range remains −3 to +3; OCT± and the both-pressed reset all operate on the selected track

### Auto-load last project on startup

**Files:** `firmware/src/project.c`, `firmware/src/settings_persist.c`

The last project that was saved or explicitly loaded is restored automatically when the
device powers on, without requiring the user to navigate to the PROJECT page.

- `persist_t.last_slot` — 1-indexed slot index (0 = none) written to flash on every
  save or load via `persist_set_last_slot()`; persisted in PER5 settings block
- On power-on, `autosave_boot()` restores `proj_cur` from `last_slot` after the
  autosave image is loaded; if no autosave image exists the project is loaded directly
- Settings magic bumped to `PER5` (`0x50455235`); older PER4 / PER3 / PER2 / PER1
  images are migrated cleanly with `last_slot = 0` (no auto-load until a save occurs)

---

Changes to base Felucca firmware (v1.9.0). All changes are additive or behavioural
extensions — no existing features were removed or broken.

---

## Note hold mode

**Files:** `firmware/src/seq.c`, `firmware/src/ui_input.c`

Adds a per-track note hold mode. While hold is active, key-off events are deferred
rather than sent, so notes ring on after keys are released. Toggling hold off releases
all deferred notes for that track.

- `kb_hold[NTRK]` — per-track hold flag
- `kb_held_mask` — bitmask of keys whose note-off is deferred
- `kb_hold_toggle()` — toggles hold for the selected track; fires deferred key-offs on
  deactivation
- Re-pressing a held key cancels its deferred note-off and re-triggers normally
- **UI:** double-tap OCT+ to toggle; OCT+ LED breathes while hold is active on the
  selected track; "HOLD ON" / "HOLD OFF" message shown

---

## Envelope retrigger mode

**Files:** `firmware/src/voice.c`, `firmware/src/ui_input.c`

Adds a per-track envelope retrigger mode. When active and SUS is at 0 %, the ADSR
decay stage restarts the attack automatically once the envelope reaches silence, as
long as the note is still gated. This creates a repeating gate / tremolo effect. The
retrigger rate is controlled by DEC.

- `env_retrig[NTRK]` — per-track retrig flag
- `env_retrig_toggle()` — toggles retrig for the selected track
- Check in `env_tick()` stage 2: when retrig on, SUS = 0, gate held, and
  `env < (1 << 12)` — resets env to 0 and returns to stage 1
- Works on all engines including DRUM (which now processes through the ADSR — see below)
- **UI:** double-tap OCT− to toggle; OCT− LED breathes while retrig is active on the
  selected track; "RETRIG ON" / "RETRIG OFF" message shown

---

## ATK, DEC, SUS, REL as modulation matrix destinations

**Files:** `firmware/src/mod.c`, `firmware/src/params.c`

Adds the four ADSR envelope parameters as destinations in the LFO/modulation matrix
(MOD page DST). Allows LFO, velocity, aftertouch, and other sources to modulate the
envelope shape in real time.

- `MD_ATK`, `MD_DEC`, `MD_SUS`, `MD_REL` appended to the destination enum after
  `MD_TIME` (append-only: existing saved values are unaffected)
- `MD_ENV(d)` macro identifies ADSR destinations
- `mod_param()` maps them to `P_ATK` / `P_DEC` / `P_SUS` / `P_REL`
- Guards in `mod_slot()` and `mod_begin()` updated to pass `MD_ENV(d)` through (the
  previous `d >= MD_DEPTH` gate would have blocked them)
- `N_MDST[]` extended with `"ATK"`, `"DEC"`, `"SUS"`, `"REL"`; `_Static_assert`
  keeps the name array and enum in sync

---

## HOME button opens MIXER first; HOME screen numbered in sequence

**Files:** `firmware/src/ui.c`, `firmware/src/ui_draw.c`, `firmware/src/ui_graph.c`

Pressing HOME from any page now lands on the MIXER page directly rather than the HOME
screen. The cycle is: any page → MIXER → ENGINE → HOME screen → MIXER → …

Previously any non-HOME page went to the HOME screen first, requiring two presses to
reach MIXER.

The page number counter in the footer now includes the HOME screen as the final step in
the FAM_TRK sequence. For the analog engine (2 FAM_TRK pages): MIXER shows "1/3", OSC
shows "2/3", and the HOME screen shows "HOME 3/3". The count increments automatically
for engines with more FAM_TRK pages.

---

## Drums process through the ADSR envelope

**File:** `firmware/src/eng_drum.c`

Previously the DRUM engine bypassed the ADSR entirely (the voice envelope was forced
to full immediately on note-on and in `drum_amp`). The ADSR now shapes drum amplitude,
allowing ATK / DEC / SUS / REL to control the hit's amplitude contour across all drum
lanes as a unit.

- `drum_note_on`: removed `v->env = 1 << 24` override — the ADSR attack now runs from
  0, as with synth engines
- `drum_amp`: returns `adsr` instead of `32767`; removed the `v->env = 1 << 24`
  override — the ADSR envelope is the amplitude multiplier
- Side effect: envelope retrigger (above) now works on drums; with SUS = 0 the standard
  `env_tick` retrig path fires, so DEC controls the retrigger rate and DECY independently
  controls the drum voice's internal decay timbre
