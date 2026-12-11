/* SPDX-License-Identifier: GPL-3.0-only */
/* EDIT > PARTS (1.2.0; LANES / LANES 2 before): a DRUM track's eight sounds as a table, each one's DECAY, TUNE and
 * LEVEL, 1..100 % on the knobs' steps 1 4 7 .. 100 (a detent is 3 %; a value off them, a LEVEL of an older sound,
 * goes to the next one first).
 *   KNOB 1 PART (BD SD CP CH OH TM RS CB, the grid's names: CG CL CY for a kit's swaps), KNOB 2 DECAY, 3 TUNE, 4 LEVEL.
 * DECAY and TUNE are the sound's own (eng_drum.c drum_pt: 52 % the kit as designed, added to TUNE / DECY's and the
 * matrix's DCYxx / TUNxx; a knob gesture one undo, SAVE held, as FM6's operator bytes; not automatable or lockable),
 * LEVEL is P_LN0..P_LN7 as on LANES (square law, 100 % as designed; automatable, MIDI LEARN).
 * The black keys 1..8 are the sounds, as on SEQ's drum grid: a press picks it (and plays it), all eight lit, the one
 * picked breathing; the other keys play as anywhere (seq.c keyboard_block: song.grid 4).
 * The table (graph_parts): a row per sound, its values and a bar each (DECAY / TUNE: a tick at 52 %), the sound picked
 * on a raised row, the value the knob just turned in the accent.
 * HOME (KNOBS) on a DRUM track: KNOB 1..4 are PARTS' four too (ui_input.c, ui_draw.c), the panel as it was.
 * Included by ui_graph.c (after ui_fm6op.c); the cards: ui_draw.c, the knobs: ui_input.c edit_param */
#define PT_STEPS 33                                  /* 1 4 7 .. 100: 34 values */
static int parts_on(void)                            /* the PARTS page shown: its keys and LEDs */
{
    return !ui.home && !ui.menu && !ui.confirm && cur_page()->graph == GR_PARTS && drum_track(TSEL);
}
static int parts_home(void) { return ui.home && drum_track(TSEL); }   /* HOME's knobs are PARTS' */
static uint32_t lv_pct(int32_t raw) { raw = clamp(raw, 0, 127); return ((uint32_t)raw * 100u + 63u) / 127u; }
static int16_t lv_raw(uint32_t pct) { return (int16_t)((pct * 127u + 50u) / 100u); }
/* field f (0 DECAY, 1 TUNE, 2 LEVEL) of track t's sound l, in % */
static uint32_t parts_val(const track_t *t, uint32_t f, uint32_t l)
{
    l &= 7u;
    return f < 2u ? dp_pct(drum_pt[trk_index(t) % NTRK][f][l]) : lv_pct(t->p[P_LN0 + l]);
}
/* pct moved by steps detents on the steps 1 4 7 .. 100 (off them: the next one is the first detent); 0 stays 0 down */
static uint32_t parts_step(uint32_t pct, int32_t steps)
{
    int32_t v = (int32_t)pct, below = v < 1 ? -1 : (v - 1) / 3, on = v >= 1 && (v - 1) % 3 == 0, i;
    if (!steps || (v < 1 && steps < 0))
        return pct;
    i = steps > 0 ? below + steps : (on ? below : below + 1) + steps;
    return 1u + 3u * (uint32_t)clamp(i, 0, PT_STEPS);
}
/* KNOB slot turned by steps, on PARTS or on HOME (a DRUM track) */
static void parts_knob(uint32_t slot, int32_t steps)
{
    track_t *t = TSEL;
    uint32_t l = parts_sel & 7u, tr = trk_index(t) % NTRK, f = slot - 1u, v;
    if (!steps || !drum_track(t))
        return;
    if (slot == 0u) {                                /* PART: one per detent, as MOD's SLOT */
        parts_sel = (uint8_t)clamp((int32_t)l + (steps > 0 ? 1 : -1), 0, 7);
        return;
    }
    v = parts_step(parts_val(t, f, l), accel(EN_K1 + slot, steps, PT_STEPS));
    if (f < 2u) {                                    /* DECAY, TUNE: the sound's own (one undo per gesture) */
        if (v == dp_pct(drum_pt[tr][f][l]))
            return;
        edit_undo_take(t, 0x2000u | slot << 3 | l, UNDO_SOUND);
        drum_pt[tr][f][l] = (uint8_t)v;
        motion_undo_done(t);
        return;
    }
    t->p[P_LN0 + l] = lv_raw(v);                     /* LEVEL: the parameter (automation, MIDI LEARN) */
    motion_capture(t, P_LN0 + l, t->p[P_LN0 + l]);
    ml_knob(t, P_LN0 + l);
}
/* the black keys 1..8 pressed: the last one's sound */
static void parts_keys(uint32_t pressed)
{
    uint32_t k;
    for (k = 0; k < 27u; k++)
        if (((pressed >> k) & 1u) && key_black(k) && key_place(k) < NLANE)
            parts_sel = (uint8_t)key_place(k);
}
/* the key LEDs: the eight sound keys lit, the one picked breathing (*br) */
static uint32_t parts_leds(uint32_t *br)
{
    uint32_t k, m = 0;
    for (k = 0; k < 27u; k++)
        if (key_black(k) && key_place(k) < NLANE) {
            if (key_place(k) == (parts_sel & 7u)) {
                if (br)
                    *br |= 1u << k;
            } else {
                m |= 1u << k;
            }
        }
    return m;
}
/* card c of PARTS' four: label, value, unit, the gauge (0..1000), icon; 1 = on (not DIM) */
static void parts_card(uint32_t c, const char **lb, char *val, const char **u, int32_t *r, uint32_t *ic)
{
    static const char *const LB[4] = {"PART", "DECAY", "TUNE", "LEVEL"};
    const track_t *t = TSEL;
    uint32_t l = parts_sel & 7u, v;
    *lb = LB[c & 3u];
    if (!(c & 3u)) {
        str_cpy(val, drum_lane_abbr(t, l), 4);
        *u = "";
        *r = (int32_t)l * 1000 / 7;
        *ic = ICON_DRUM;
        return;
    }
    v = parts_val(t, (c & 3u) - 1u, l);
    fmt_int(val, (int32_t)v);
    *u = "%";
    *r = v ? ((int32_t)v - 1) * 1000 / 99 : 0;
    *ic = (c & 3u) == 3u ? param_icon(track_desc(t, P_LN0 + l), t->p[P_LN0 + l]) :
          param_icon(track_desc(t, (c & 3u) == 1u ? P_E3 : P_E1), 64);   /* (DECY's, TUNE's) */
}
static uint32_t parts_sig(const track_t *t)          /* what the table shows besides the parameters */
{
    uint32_t h = (parts_sel + 1u) * 40503u + (ui.hot_t ? ui.hot_col + 1u : 0u) * 65537u;
    return fnv(h, drum_pt[trk_index(t) % NTRK], sizeof drum_pt[0]);
}

/* the table: a header (the knob just turned's in the accent), then a row per sound: its name, DECAY TUNE LEVEL as a
 * figure and a bar (DECAY / TUNE: a tick where the kit is as designed) */
#define PT_ROW 13
#define PT_Y0 16
static const int16_t PT_X[3] = {44, 106, 168};      /* a value's cell: the figure to x + 20, the bar x + 24 .. + 60 */
static void graph_parts(const track_t *t, uint16_t c)
{
    static const char *const HD[4] = {"PART", "DECAY", "TUNE", "LEVEL"};
    uint32_t l, f;
    int hot = ui.hot_t && ui.hot_col < 4u;
    GFX_HOOK_ALIGN(0, 2, 0, 2 + 13, AL_V, "parts header centred up/down");
    cv_text_on(10, 2 + CAP_IN(S, 13), &AF_S, HD[0], hot && ui.hot_col == 0u ? T_ACCENT : T_MID, T_SURF);
    for (f = 0; f < 3u; f++)
        cv_text_in(PT_X[f], 2 + CAP_IN(S, 13), 62, &AF_S, HD[f + 1u], hot && ui.hot_col == f + 1u ? T_ACCENT : T_MID,
                   T_SURF);
    for (l = 0; l < NLANE; l++) {
        int32_t y = PT_Y0 + (int32_t)l * PT_ROW;
        int sel = l == (parts_sel & 7u);
        uint16_t row = sel ? T_RAISE : T_SURF;
        char b[6];
        if (sel)
            cv_rrect(6, y, 228, PT_ROW, 3, T_RAISE, T_SURF);
        GFX_HOOK_ALIGN(0, y, 0, y + PT_ROW, AL_V, "parts row text centred up/down");
        cv_text_on(10, y + CAP_IN(S, PT_ROW), &AF_S, drum_lane_abbr(t, l), sel ? T_ACCENT : T_MID, row);
        for (f = 0; f < 3u; f++) {
            uint32_t v = parts_val(t, f, l);
            int32_t x = PT_X[f], w = v ? ((int32_t)v * 36 + 50) / 100 : 0;
            uint16_t fc = sel && hot && ui.hot_col == f + 1u ? T_ACCENT : c;
            fmt_int(b, (int32_t)v);
            cv_text_on(x + 20 - text_w(&AF_S, b), y + CAP_IN(S, PT_ROW), &AF_S, b, sel ? T_TEXT : T_MID, row);
            cv_rect(x + 24, y + 6, 36, 1, T_GRID);   /* the bar's track */
            if (w)
                cv_rect(x + 24, y + 5, w, 3, fc);
            if (f < 2u)                              /* the kit as designed */
                cv_rect(x + 24 + ((int32_t)DP_DEF * 36 + 50) / 100, y + 3, 1, 7, v == DP_DEF ? fc : T_MID);
        }
    }
}
