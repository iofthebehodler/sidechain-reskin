// Made for OS 1.7.3 from this source's OS 1.7.0 form; every address the code uses is 1.7.3's; an address in a comment that the code does not use may still be 1.7.0's.
// Step R4b, the pack sidechain (version 9): Build G's duck unit with its tape JSON part replaced, and nothing else
// changed. Until base 26 the tape's save and load called op1f_duck_json_write and op1f_duck_json_read, from the places
// of the tape's file that 8 tracks (or, where it was away, this pack's J5g's unit for the sidechain without 8 tracks) held; base 26
// holds those places, and this pack keeps the ducks with the tape through level 7 (sidechain 9's values unit).
// In their place stand op1f_duck_values, the ducks as the same whole numbers op1f_duck_json_write put into the tape's
// member, and op1f_duck_take, the ducks taken from those numbers as op1f_duck_json_read took them from the member (the
// tag, G2's array renumbered, each value held to its range, a track never its own source, the defaults when the tape
// has none). The engine, the faces, the knobs, the page and the drawing are the elder's, line for line; what follows is
// the elder's description, which holds but for its paragraph on the tape JSON.
//
// Build G: the duck, a tape-level sidechain. Each track may name the track that ducks it: a hit on the source dips the
// target's gain by the amount, holds
// it, and lets it back over the release. The page lives under shift + mixer as a second face of the signal-flow
// screen (the mode-13 screen): shift + mixer again shows the stock flow screen, and again the duck page.
//
// Image G1: the engine, the faces, the knobs, the page. Image G2 (from the notes
// on G1c): the release shape cycled by a press of the orange knob (out, in, linear, S), bypass on a press of the
// blue knob, the target by the track keys on the page (the mixer key held + 1-4 for tracks 5-8, a tap of the
// mixer key leaving to the levels page), the beat source (the tape's tempo, a hit per division), the animation
// (the splash, the ripples, the bubbles from the beak, the idle bob and blink, the swim back; the stone for the
// beat source, whose hits are known ahead), the dive path starting ahead of the hit point by `pre`, and the
// settings saved with the tape as "op1f_duck". Image G2b (from G2's try on the unit): the detector
// heard right (two one-pole stages on the signed waveform at tone's cutoff before rectifying, where G1 to G2
// smoothed the rectified magnitude and no tone could tell a kick from a snare; an onset rule against a slow
// envelope in place of the fixed 6 dB re-arm, so a second kick fires), a hit during the hold restarting the hold
// instead of being swallowed, the detector's trace under the source digit with the sens gate through it and the
// hits above it, and the divisions in order (1/2, 1/4, 1/8, 1/16).
//
// What stock does, as read (sections 29.1, 30.1 and 31.1):
//   * The key dispatchers call the current controller's vtable: key-down 0x8c0b1ae8 -> [vtable + 0xc](this, event*)
//     (event[0] = the key; the knob presses are the keys 54-57, blue to orange), shifted key-down 0x8c0b1b58 ->
//     [+0x10](this, event*), key-up 0x8c0b1b8c -> [+0x14](this, key), the encoders 0x8c0b13f8 -> [+0x18](this,
//     index + 4 while shift is held (0x8fc24ca4), delta); a non-zero return consumes the key, zero sends it to the
//     fallback. The signal-flow controller's vtable at 0x8401004c holds the base class's return-0 stubs and an empty
//     encoder handler (0x8c0c1018); the profile's four "word" edits (group build-g1) point those slots at the
//     handlers below. The fallback's mixer key switches with 0x8c0bce20(3) and writes 3 to the main-mode word
//     0x84012458; its track keys switch back to the main mode and re-send the key there.
//   * The tape block driver writes 0x7fffffff into the four hold-to-solo words at 0x11905aa8 every block (0 for the
//     tracks a held track key solos out) and read_block's gain section multiplies them into tracks 1-4's ramped gains;
//     the module's read_block wrapper (build_b_play.cpp) calls op1f_duck_block_gains() before stock's read_block and
//     op1f_duck_detect() after it, and ext_gain_targets multiplies op1f_duck_gain[] into tracks 5-8.
//   * The tape's samples are 32-bit fixed point, 1.31 (the gains multiply them as Q31 fractions): 0 dB is 0x7fffffff.
//   * The tape's tempo is the float at 0x8490c8fc (the getter 0x8fc9ca18 the JSON writer uses for
//     "tempobpmdecimal", bpm x 10 rounded; the loader's default 1200); the tape position in 1/64 frames at
//     0x11905a18. A track change goes through the selected-track word 0x11905a08 and a tape-model notify
//     0x8fca1ed2(0x8c0c1dd0()), as build_b_record.cpp does for tracks 5-8, with stock's two conditions (the
//     transport mode at 0x11905a04 not 1, the clips idle 0x8d4ed6e4()).
//   * An svg node's matrix is nine 22.10 words at node + 4 (x' = m0 x + m3 y + m6, y' = m1 x + m4 y + m7, the third
//     column 0, 0, 1024; confirmed on the device by G1b's diagnostic lines); 0x8c03dbbe(node, matrix) stores them;
//     a node's display byte is at +0x5c; the needle transform comes from 0x8fc2facc(anchor x, anchor y - 1024, value).
//   * The tape JSON: the writer's retarget op1f_tape_json_set_mixer (Build B's mixer unit) and the loader's continuation
//     op1f_tape_json_loaded call op1f_duck_json_write / op1f_duck_json_read through weak references; the json API
//     (12-byte values; from-int 0x8c083b1c, a null 0x8c085ba8(&v, 0), an array after the first push, push 0x8c085d54, destroy 0x8c0844e0,
//     the db set 0x8d4f24dc(2, key, &v); has 0x8c085068, get 0x8c084f74, at 0x8c084ee0, int 0x8c084840) as B3d uses it.
//
// The artwork: the served signalflow.svg carries the stock drawing in the group `flow` and the
// page in `duck`; the module shows one and hides the other. The page's nodes carry ids with the prefix dk (listed in
// the tool); unit lines (0,0)-(1,0), unit circles and origin dots take their place through matrices built here.
//
// J5g: the duck stands by itself. The three names it took from the
// tape's units are optional, the source knob walks the tracks the tape has here (four on the original firmware's
// tape), a stored source the tape has no track for shows as off and is kept, and the hooks that call this unit
// when the tape's units are away are in J5g's unit for the sidechain without 8 tracks. With the tape's units there nothing changes.
//
// Audio thread: op1f_duck_block_gains, op1f_duck_detect (no logging, no floats, integer division by shift-subtract).
// GUI thread: the handlers, op1f_duck_screen (per update of the signal-flow screen), op1f_duck_frame (per frame),
// the JSON functions.

#include "build_g_duck_tables.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef int i32;
typedef short i16;

typedef void (*LogFn)(int level, const char* file, int line, const char* format, ...);
typedef void* (*FindNodeFn)(void* screen, const char* id, int optional);   // 0x8fc25cc0: 0 when optional and missing
typedef void (*ApplyMatrixFn)(void* node, const u32* matrix);               // 0x8c03dbbe
typedef void (*BoundsFn)(void* node, i32* box);                             // a node's vtable slot 3: min x, max x, min y, max y (22.10)
typedef int (*ShiftHeldFn)();                                               // 0x8fc24ca4: non-zero while shift is held
typedef u32 (*FloatAddFn)(u32 a, u32 b);                                    // ROM 0x040218e2
typedef u32 (*FloatMulFn)(u32 a, u32 b);                                    // ROM 0x04021ac0
typedef i32 (*FloatToIntFn)(u32 a);                                         // ROM 0x04020fd8
typedef u32 (*DbToAmpFn)(u32 db);                                           // 0x8f0061a8: 10 ^ (db / 20)
typedef i32 (*ToFixedFn)(u32 amp);                                          // 0x8fc356a0: ((amp x 1.4) - 1) x 1024
typedef void (*ModeSwitchFn)(int mode);                                     // 0x8c0bce20
typedef int (*IntFn)();
typedef void* (*ObjectFn)();
typedef void (*NotifyFn)(void* object);
typedef void* (*JsonRootFn)();                                              // 0x8d4f2b80: the tape db's root object
typedef int (*JsonHasFn)(void* json, const char* key);                      // 0x8c085068
typedef void* (*JsonGetFn)(void* json, const char* key);                    // 0x8c084f74: the member (a reference)
typedef void* (*JsonAtFn)(void* json, int index);                           // 0x8c084ee0: the array element (a reference)
typedef int (*JsonIntFn)(void* json);                                       // 0x8c084840
typedef void (*JsonCtorFn)(void* json, int kind);                           // 0x8c085ba8(json, kind): 0 a null, an array after the first push (kind 6 is an array; H1g)
typedef void (*JsonFromIntFn)(void* json, int value);                       // 0x8c083b1c
typedef void (*JsonPushFn)(void* array, void* value);                       // 0x8c085d54
typedef void (*JsonDtorFn)(void* json);                                     // 0x8c0844e0
typedef void (*DbSetFn)(int db, const char* key, void* value);              // 0x8d4f24dc

struct Slot {                 // tape_chunks.cpp slot descriptor (build_b_play.cpp)
    u8 valid;
    u8 stale;
    u8 write_pending;
    u8 pad;
    u16 dirty_tracks;
    i16 logical_chunk;
    u16 index;
    u16 pad2;
    i32 frame_pos;
    u8* data;
};
typedef Slot* (*SlotForLogicalFn)(int logical);                             // 0x8fc21280

#define STOCK_LOG ((LogFn)0x8c053a20u)
#define STOCK_FIND_NODE ((FindNodeFn)0x8fc25cc0u)
#define STOCK_APPLY_MATRIX ((ApplyMatrixFn)0x8c03dbbeu)
#define STOCK_SHIFT_HELD ((ShiftHeldFn)0x8fc24ca4u)
#define STOCK_FLOAT_ADD ((FloatAddFn)0x040218e2u)
#define STOCK_FLOAT_MUL ((FloatMulFn)0x04021ac0u)
#define STOCK_FLOAT_TO_INT ((FloatToIntFn)0x04020fd8u)
#define STOCK_DB_TO_AMP ((DbToAmpFn)0x8f0061a8u)
#define STOCK_METER_FIXED ((ToFixedFn)0x8fc356a0u)
#define STOCK_SLOT_FOR_LOGICAL ((SlotForLogicalFn)0x8fc21280u)
#define STOCK_MODE_SWITCH ((ModeSwitchFn)0x8c0bce20u)
#define STOCK_CLIPS_IDLE ((IntFn)0x8d4ed6e4u)
#define STOCK_TAPE_MODEL ((ObjectFn)0x8c0c1dd0u)
#define STOCK_NOTIFY ((NotifyFn)0x8fca1ed2u)
#define STOCK_JSON_ROOT ((JsonRootFn)0x8d4f2b80u)
#define STOCK_JSON_HAS ((JsonHasFn)0x8c085068u)
#define STOCK_JSON_GET ((JsonGetFn)0x8c084f74u)
#define STOCK_JSON_AT ((JsonAtFn)0x8c084ee0u)
#define STOCK_JSON_INT ((JsonIntFn)0x8c084840u)
#define STOCK_JSON_CTOR ((JsonCtorFn)0x8c085ba8u)
#define STOCK_JSON_FROM_INT ((JsonFromIntFn)0x8c083b1cu)
#define STOCK_JSON_PUSH ((JsonPushFn)0x8c085d54u)
#define STOCK_JSON_DTOR ((JsonDtorFn)0x8c0844e0u)
#define STOCK_DB_SET ((DbSetFn)0x8d4f24dcu)
#define METER_SMOOTH_GAIN (*(volatile i32*)0x84c9752cu)
#define MODE_WORD (*(volatile i32*)0x8400f978u)
#define MAIN_MODE_WORD (*(volatile i32*)0x84012458u)
#define SOLO_WORDS ((volatile i32*)0x11905aa8u)
#define POSITION64 (*(volatile i32*)0x11905a18u)
#define SELECTED_TRACK (*(volatile i32*)0x11905a08u)
#define TRANSPORT_MODE (*(volatile i32*)0x11905a04u)
#define TEMPO_FLOAT (*(volatile u32*)0x8490c8fcu)

// The three names the duck takes from the tape's units. Since J5g each is
// optional: where the units that add tracks 5 to 8 are away (the pack `sidechain` without the pack `8 tracks`), the
// duck works on the original firmware's four tracks with answers of its own: four tracks, stock's selected-track
// word, and a copy of the two-instruction stub (J5g's stubs for the sidechain without 8 tracks). With those units there, their own three
// are used, as since G1.
extern "C" void __attribute__((weak)) op1f_matrix_call(i32 x, i32 y, i32 value, u32* matrix) asm("op1f_matrix_call");   // build_e_screens.s
extern "C" int __attribute__((weak)) op1f_gui_selected_track() asm("op1f_gui_selected_track");                           // build_b_record.cpp: 0-7
extern "C" u32 __attribute__((weak)) op1f_cache_tracks asm("op1f_cache_tracks");                                         // build_b_cache.cpp: 8, or 4 after the fallback
extern "C" void __attribute__((weak)) op1f_duck_matrix_call(i32 x, i32 y, i32 value, u32* matrix) asm("op1f_duck_matrix_call");   // J5g's stubs for the sidechain without 8 tracks

enum {
    TRACKS = 8,
    STOCK_TRACKS = 4,
    PARAMS = 10,                        // source, amount, hold, release, sens, attack, tone, pre, shape, div
    KNOB_PARAMS = 8,                    // the knob indices 0-7
    CARD_SHAPE = 8,                     // the card's name index for the shape (the orange press)
    CARD_BYPASS = 9,                    // the blue press
    CARD_DIV = 10,                      // shift + blue with the beat source
    CARDS = 11,
    SOURCE_BEAT = 9,                    // the source knob's position after the eight tracks
    SHAPES = 4,                         // out, in, linear, S
    DIVS = 4,                           // 1/2, 1/4, 1/8, 1/16 (G2b; G2 had 1/4, 1/8, 1/16, 1/2)
    DIV_DEFAULT = 1,                    // 1/4
    TONE_DEFAULT = 20,                  // about 93 Hz: the kick's band, the snare's body above it
    MODE_SIGNALFLOW = 13,
    MODE_MIXER = 3,
    KEY_MIXER = 5,
    KEY_TRACK_1 = 6,
    KEY_TRACK_4 = 9,
    KEY_KNOB_1 = 54,                    // the knob presses: 54 blue .. 57 orange
    KEY_KNOB_4 = 57,
    DETENT = 1024,                      // the encoder's delta per detent (B3b)
    CHUNK_FRAMES = 16384,
    CHUNK_BYTES = 0x20000,
    CHUNKS_PER_TRACK = 969,
    NODE_DISPLAY = 0x5c,
    VTABLE_BOUNDS = 3,
    MATRIX_WORDS = 9,
    FIXED_ONE = 1024,                   // 22.10
    GAIN_ONE = 32768,                   // the envelope's gain, Q15
    LEVEL_MAX = 32767,                  // the detector's 16-bit magnitude scale: 0 dB
    ENV_RELEASE_Q15 = 2294,             // the fast envelope's fall per block: a 20 ms time constant
    SLOW_Q15 = 316,                     // the slow envelope's step per block: 150 ms both ways
    SLOW_SHIFT = 4,                     // the slow envelope kept x16 for precision
    SMOOTH_KEEP = 921,
    FLOAT_6 = 0x40c00000,               // 6.0f
    FLOAT_3_3 = 0x40533333,             // 3.3f
    FLOAT_10 = 0x41200000,              // 10.0f
    FLOAT_HALF = 0x3f000000,            // 0.5f
    VECTOR_BEGIN_OFFSET = 4,            // the VU vector's first float is at [vector + 4]
    CARD_FRAMES = 70,                   // the parameter card stays about 1.2 s after the last knob move
    SPLASH_FRAMES = 9,
    RIPPLE_FRAMES = 54,
    ARROW_FRAMES = 6,
    SWIM_FRAMES = 24,
    BUBBLES = 6,
    BUBBLE_EVERY = 7,
    STONE_FLIGHT_FRAMES = 13230,        // 0.3 s of tape at 44.1 kHz: the stone is in the air that long before a beat
    JSON_NOTIFY_FRAMES = 30,            // a change reaches the tape's JSON at most twice a second
    JSON_VALUES = 11,                   // per track: the ten parameters and the bypass
    JSON_TAG_G2 = TRACKS * JSON_VALUES,         // 88: G2's array (the divisions 1/4, 1/8, 1/16, 1/2; tone a smoothing)
    JSON_TAG_G2B = TRACKS * JSON_VALUES + 1,    // 89: G2b's array (the divisions in order; tone a filter)
    TRACE_COLUMNS = 60,                 // the detector's trace: one column per frame, about a second
    HIT_DOTS = 8,
    FACE_DUCK = 0,
    FACE_FLOW = 1,
    PHASE_REST = 0,
    PHASE_ATTACK = 1,
    PHASE_HOLD = 2,
    PHASE_RELEASE = 3
};

static const char LOG_FILE[] = "../src/gui/op1f_duck.cpp";

// ---- the parameters ----------------------------------------------------------------------------------------

struct Params { u8 source, amount, hold, release, sens, attack, tone, pre, shape, div; };   // 0..99; source 0 = off, 1..8 a track, 9 the beat
static const Params DEFAULTS = { 0, 50, 25, 40, 50, 0, TONE_DEFAULT, 0, 0, DIV_DEFAULT };
static Params params[TRACKS] = {
    { 0, 50, 25, 40, 50, 0, TONE_DEFAULT, 0, 0, DIV_DEFAULT }, { 0, 50, 25, 40, 50, 0, TONE_DEFAULT, 0, 0, DIV_DEFAULT },
    { 0, 50, 25, 40, 50, 0, TONE_DEFAULT, 0, 0, DIV_DEFAULT }, { 0, 50, 25, 40, 50, 0, TONE_DEFAULT, 0, 0, DIV_DEFAULT },
    { 0, 50, 25, 40, 50, 0, TONE_DEFAULT, 0, 0, DIV_DEFAULT }, { 0, 50, 25, 40, 50, 0, TONE_DEFAULT, 0, 0, DIV_DEFAULT },
    { 0, 50, 25, 40, 50, 0, TONE_DEFAULT, 0, 0, DIV_DEFAULT }, { 0, 50, 25, 40, 50, 0, TONE_DEFAULT, 0, 0, DIV_DEFAULT },
};
static u8 bypass[TRACKS];

static u8 param_of(const Params& p, u32 index) {
    switch (index) {
    case 0: return p.source;
    case 1: return p.amount;
    case 2: return p.hold;
    case 3: return p.release;
    case 4: return p.sens;
    case 5: return p.attack;
    case 6: return p.tone;
    case 7: return p.pre;
    case 8: return p.shape;
    default: return p.div;
    }
}

static void copy_params(Params& d, const Params& s);

static void set_param(Params& p, u32 index, u8 value) {
    switch (index) {
    case 0: p.source = value; break;
    case 1: p.amount = value; break;
    case 2: p.hold = value; break;
    case 3: p.release = value; break;
    case 4: p.sens = value; break;
    case 5: p.attack = value; break;
    case 6: p.tone = value; break;
    case 7: p.pre = value; break;
    case 8: p.shape = value; break;
    default: p.div = value; break;
    }
}

static void copy_params(Params& d, const Params& s) {   // field by field: a struct assignment would call memcpy, which the module has not
    for (u32 k = 0; k < PARAMS; ++k) set_param(d, k, param_of(s, k));
}

// duck-tracks-begin
// J5g: the duck on four tracks or on eight. These two functions are all that knows the difference; with eight
// tracks both answer what the code did before them (a test runs them on the PC against the walk of G2).

// The source knob's value after `steps` clicks: off (0), the tracks the tape has here (1 to `tracks`, never the
// track the duck is on), the beat (SOURCE_BEAT). With four tracks the values 5 to 8 are stepped over, and a value
// a tape brought from a unit with eight tracks leaves for the next one below it, or for the beat.
static int source_step(int value, int steps, u32 track, u32 tracks) {
    for (int k = steps; k > 0; --k) {
        ++value;
        if (value == (int)track + 1) ++value;
        if (value > (int)tracks && value < SOURCE_BEAT) value = SOURCE_BEAT;
        if (value > SOURCE_BEAT) value = SOURCE_BEAT;
    }
    for (int k = steps; k < 0; ++k) {
        --value;
        if (value > (int)tracks && value < SOURCE_BEAT) value = (int)tracks;
        if (value == (int)track + 1) --value;
        if (value < 0) value = 0;
    }
    return value;
}

// A stored source as the page shows it: a track the tape has here, the beat, or off. The stored value is kept: a
// tape's duck that listens to track 6 shows off on four tracks, is not heard (the detector reads the tracks there
// are), and is as it was when the tape is loaded with eight tracks again.
static u32 source_live(u32 source, u32 tracks) {
    return (source <= tracks || source == SOURCE_BEAT) ? source : 0;
}
// duck-tracks-end

static u32 udiv(u32 n, u32 d) {              // restoring shift-subtract division (no libgcc routine); d == 0 yields 0
    if (d == 0) return 0;
    u32 q = 0, r = 0;
    for (int i = 31; i >= 0; --i) {
        r = (r << 1) | ((n >> i) & 1u);
        if (r >= d) { r -= d; q |= 1u << i; }
    }
    return q;
}

static i32 floor_of(const Params& p) {       // the gain at the bottom of the dip, Q15: amount 99 ducks to silence
    return GAIN_ONE - (i32)udiv((u32)GAIN_ONE * p.amount, 99u);
}

// The release's progress f(u) in Q15 for u in Q15: out 1 - (1 - u)^2, in u^2, linear u, S 3u^2 - 2u^3.
static i32 shape_curve(i32 u, u32 shape) {
    if (u < 0) u = 0;
    if (u > GAIN_ONE) u = GAIN_ONE;
    i32 u2 = (u * u) >> 15;
    switch (shape) {
    case 1: return u2;
    case 2: return u;
    case 3: { i32 u3 = (u2 * u) >> 15; return 3 * u2 - 2 * u3; }
    default: { i32 r = GAIN_ONE - u; return GAIN_ONE - ((r * r) >> 15); }
    }
}

// ---- the engine (audio thread) -----------------------------------------------------------------------------

struct Env { u8 phase; u16 pos; u16 len; i32 gain; i32 start; i32 floor_; };
static Env env[TRACKS] = {
    { 0, 0, 1, GAIN_ONE, GAIN_ONE, GAIN_ONE }, { 0, 0, 1, GAIN_ONE, GAIN_ONE, GAIN_ONE }, { 0, 0, 1, GAIN_ONE, GAIN_ONE, GAIN_ONE }, { 0, 0, 1, GAIN_ONE, GAIN_ONE, GAIN_ONE },
    { 0, 0, 1, GAIN_ONE, GAIN_ONE, GAIN_ONE }, { 0, 0, 1, GAIN_ONE, GAIN_ONE, GAIN_ONE }, { 0, 0, 1, GAIN_ONE, GAIN_ONE, GAIN_ONE }, { 0, 0, 1, GAIN_ONE, GAIN_ONE, GAIN_ONE },
};
// The detector of one source track: the two filter stages on the signed waveform (1.31, halved twice for headroom),
// the fast envelope (the block's peak, a 20 ms fall), the slow envelope (150 ms), the armed flag, and the peak the
// page has not read yet.
struct Det { i32 y1, y2; i32 env; i32 slow16; u8 armed; volatile i32 gui_peak; };
static Det det[TRACKS];                      // per source track
static volatile u32 hit_serial[TRACKS];      // counts the hits of each target, for the page's animation
static volatile u32 beat_period[DIVS];       // frames per hit of each division, from the tape's tempo (the frame hook writes them)
static u32 beat_index[DIVS];                 // the last hit index seen per division
static i32 beat_last_frame = -1;

extern "C" i32 op1f_duck_gain[TRACKS - STOCK_TRACKS] asm("op1f_duck_gain");   // Q31 (1.0 = 0x7fffffff), read by build_b_play.cpp for tracks 5-8
i32 op1f_duck_gain[TRACKS - STOCK_TRACKS] = { 0x7fffffff, 0x7fffffff, 0x7fffffff, 0x7fffffff };
extern "C" u32 op1f_duck_blocks asm("op1f_duck_blocks");     // blocks with at least one duck active
extern "C" u32 op1f_duck_hits asm("op1f_duck_hits");         // detector and beat hits that started or restarted a dive
extern "C" u32 op1f_duck_missed asm("op1f_duck_missed");     // frames the detector wanted from a slot that was missing or loading
extern "C" u32 op1f_duck_guarded asm("op1f_duck_guarded");   // hits that fell into an attack and were ignored
u32 op1f_duck_blocks, op1f_duck_hits, op1f_duck_missed, op1f_duck_guarded;
extern "C" u32 op1f_duck_stops asm("op1f_duck_stops");       // G2e: envelopes put to rest by the frame hook because the tape stopped inside a dive
u32 op1f_duck_stops;
static volatile u32 block_serial;            // G2e: counts every block of the engine, duck active or not; the frame hook watches it
static i32 gain_min_q15 = GAIN_ONE;          // since the last log line

static inline i32 mult_t(i32 a, i32 b) {     // R = Ra * Rb (T): fraction multiply, truncated
    i32 r;
    asm("%0 = %1 * %2 (T);" : "=d"(r) : "d"(a), "d"(b));
    return r;
}

// J5g: how many tracks the tape has here: eight when the tape's units are there and their cache has its eight
// regions; else four (their cache's fallback, or no such units: the original firmware's tape).
static u32 tracks_here() {
    return (&op1f_cache_tracks != 0 && op1f_cache_tracks >= TRACKS) ? (u32)TRACKS : (u32)STOCK_TRACKS;
}

static i32 q31_of(i32 gain_q15) {
    return gain_q15 >= GAIN_ONE ? 0x7fffffff : gain_q15 << 16;
}

// One block of the envelope of target t: the fire-once law, attack from the gain at the hit down to the floor,
// the hold, the release back to 1 along the track's shape (the drawn path).
static void advance(Env& e, const Params& p) {
    switch (e.phase) {
    case PHASE_ATTACK:
        ++e.pos;
        if (e.pos >= e.len) {
            e.phase = PHASE_HOLD;
            e.pos = 0;
            e.len = DUCK_HOLD_BLOCKS[p.hold];
            e.gain = e.floor_;
        } else {
            e.gain = e.start - (i32)udiv((u32)(e.start - e.floor_) * e.pos, e.len);
        }
        break;
    case PHASE_HOLD:
        ++e.pos;
        e.gain = e.floor_;
        if (e.pos >= e.len) {
            e.phase = PHASE_RELEASE;
            e.pos = 0;
            e.len = DUCK_RELEASE_BLOCKS[p.release];
        }
        break;
    case PHASE_RELEASE:
        ++e.pos;
        if (e.pos >= e.len) {
            e.phase = PHASE_REST;
            e.pos = 0;
            e.gain = GAIN_ONE;
        } else {
            i32 u = (i32)udiv((u32)e.pos << 15, e.len);
            e.gain = e.floor_ + (((GAIN_ONE - e.floor_) * shape_curve(u, p.shape)) >> 15);
        }
        break;
    default:
        e.gain = GAIN_ONE;
        break;
    }
}

// A hit for target t: during its attack ignored (counted); during its hold the hold starts over (a second kick
// keeps the dip down); otherwise a dive from the current gain.
static void dive(u32 t) {
    Env& e = env[t];
    const Params& p = params[t];
    if (e.phase == PHASE_ATTACK) { ++op1f_duck_guarded; return; }
    if (e.phase == PHASE_HOLD) {
        e.pos = 0;
        ++hit_serial[t];
        ++op1f_duck_hits;
        return;
    }
    e.start = e.gain;
    e.floor_ = floor_of(p);
    e.phase = PHASE_ATTACK;
    e.pos = 0;
    e.len = DUCK_ATTACK_BLOCKS[p.attack];
    ++hit_serial[t];
    ++op1f_duck_hits;
}

static void hit(u32 source) {                // the source track (0-7) fired: every target listening to it dives
    for (u32 t = 0; t < TRACKS; ++t)
        if (params[t].source == source + 1 && !bypass[t]) dive(t);
}

static void beat_hit(u32 div) {              // the beat of one division fell: every target on it dives
    for (u32 t = 0; t < TRACKS; ++t)
        if (params[t].source == SOURCE_BEAT && params[t].div == div && !bypass[t]) dive(t);
}

// The beat source: the tape position in frames against the division's period; a hit when the hit index changes
// while the tape moves (a stopped tape fires nothing, a wind fires once per jump).
static void beats() {
    i32 frame = POSITION64 >> 6;
    if (frame == beat_last_frame) return;
    int moved = beat_last_frame >= 0;
    beat_last_frame = frame;
    u32 used = 0;
    for (u32 t = 0; t < TRACKS; ++t)
        if (params[t].source == SOURCE_BEAT && !bypass[t]) used |= 1u << params[t].div;
    for (u32 d = 0; d < DIVS; ++d) {
        u32 period = beat_period[d];
        if (!period) continue;
        u32 index = udiv((u32)(frame < 0 ? 0 : frame), period);
        if ((used & (1u << d)) && moved && index != beat_index[d]) beat_hit(d);
        beat_index[d] = index;
    }
}

// Before stock's read_block: this block's gains, from the envelopes advanced by one block, into the hold-to-solo
// words of tracks 1-4 (stock has just rewritten them: 0x7fffffff, or 0 for a soloed-out track) and the module's
// gain words of tracks 5-8.
extern "C" void op1f_duck_block_gains() asm("op1f_duck_block_gains");
extern "C" void op1f_duck_block_gains() {
    ++block_serial;                                                         // G2e: the frame hook sees the engine running
    beats();
    int active = 0;
    for (u32 t = 0; t < TRACKS; ++t) {
        Env& e = env[t];
        const Params& p = params[t];
        if (p.source == 0 || bypass[t]) {
            e.phase = PHASE_REST;
            e.gain = GAIN_ONE;
        } else {
            advance(e, p);
            active = 1;
        }
        i32 q31 = q31_of(e.gain);
        if (t < STOCK_TRACKS) {
            if (e.gain < GAIN_ONE) SOLO_WORDS[t] = mult_t(SOLO_WORDS[t], q31);
        } else {
            op1f_duck_gain[t - STOCK_TRACKS] = q31;
        }
        if (e.gain < gain_min_q15) gain_min_q15 = e.gain;
    }
    if (active) ++op1f_duck_blocks;
}

// After stock's read_block: the detector over this block's frames [w0 + 9, w0 + 9 + n) of every source track in
// use, shifted ahead by the lookahead, read from the chunk cache (a missing or loading slot is silence, counted), at
// most 64 frames examined per source whatever the speed. Each frame's signed mono sample passes two one-pole
// low-pass stages at tone's cutoff (so a snare's body and crack are taken down before anything is measured), is
// rectified, and the block's peak feeds the fast envelope; a hit is an onset: the fast envelope above the sens
// threshold and 3.5 dB above the slow envelope; the detector re-arms when the fast envelope falls back to within
// 2 dB of the slow one or under half the threshold.
extern "C" void op1f_duck_detect(int speed, int w0) asm("op1f_duck_detect");
extern "C" void op1f_duck_detect(int speed, int w0) {
    int n = speed >> 21;
    if (n < 0) n = -n;
    if (n == 0) return;
    u32 regions = tracks_here();
    for (u32 s = 0; s < TRACKS; ++s) {
        const Params* owner = 0;                                            // the first target listening to source s
        for (u32 t = 0; t < TRACKS; ++t) {
            if (params[t].source == s + 1 && !bypass[t]) { owner = &params[t]; break; }
        }
        if (!owner || s >= regions) continue;
        Det& d = det[s];
        i32 first = w0 + 9 + (speed < 0 ? -(i32)owner->pre * 9 : (i32)owner->pre * 9);   // the lookahead, up to 20 ms
        u32 stride = ((u32)n + 63u) >> 6;
        i32 k = DUCK_TONE_K31[owner->tone];
        if (stride > 1) {                                                   // a wind: the coefficient per examined frame
            u32 lim = udiv(0x7fffffffu, stride);
            k = (u32)k > lim ? 0x7fffffff : k * (i32)stride;
        }
        i32 peak = 0;
        i32 logical_seen = -1;
        const u8* data = 0;
        for (u32 i = 0; i < (u32)n; i += stride) {
            i32 f = first + (i32)i;
            i32 x = 0;
            if (f >= 0) {
                i32 logical = f >> 14;
                if (logical < CHUNKS_PER_TRACK) {
                    if (logical != logical_seen) {
                        logical_seen = logical;
                        Slot* slot = STOCK_SLOT_FOR_LOGICAL(logical);
                        data = (slot && slot->valid) ? slot->data + s * CHUNK_BYTES : 0;
                    }
                    if (data) {
                        const i32* fr = (const i32*)data + 2 * (f & (CHUNK_FRAMES - 1));
                        x = (fr[0] >> 2) + (fr[1] >> 2);                    // mono, half scale: headroom for the differences
                    } else {
                        ++op1f_duck_missed;
                    }
                }
            }
            d.y1 += mult_t(x - d.y1, k);
            d.y2 += mult_t(d.y1 - d.y2, k);
            i32 a = (d.y2 < 0 ? -d.y2 : d.y2) >> 14;                        // back to the 16-bit scale
            if (a > peak) peak = a;
        }
        if (peak > LEVEL_MAX) peak = LEVEL_MAX;
        if (peak >= d.env) d.env = peak;                                    // the fast envelope: instant up, 20 ms down
        else d.env -= (d.env * ENV_RELEASE_Q15) >> 15;
        d.slow16 += (((d.env << SLOW_SHIFT) - d.slow16) * SLOW_Q15) >> 15;   // the slow envelope, 150 ms, kept x16
        i32 slow = d.slow16 >> SLOW_SHIFT;
        if (d.env > d.gui_peak) d.gui_peak = d.env;
        i32 threshold = DUCK_THRESHOLD[owner->sens];
        if (!d.armed) {
            if (d.env > threshold && d.env > slow + (slow >> 1)) { d.armed = 1; hit(s); }
        } else if (d.env < (threshold >> 1) || d.env < slow + (slow >> 2)) {
            d.armed = 0;
        }
    }
}

// ---- the faces and the keys (GUI thread) --------------------------------------------------------------------

static volatile u8 face = FACE_DUCK;
static u32 card_frames;
static u32 card_index;                       // the card's name: 0-7 the knobs, 8 shape, 9 bypass, 10 div
static u8 card_value;
static i32 detent_acc;
static u32 detent_index = 99;
static u8 mixer_held, mixer_used;
static u8 json_dirty;
static u32 json_notify_frame;
static u32 frame_counter;
static u32 seen_block_serial;                // G2e: the engine's block count at the last frame
static u8 idle_frames;                       // G2e: frames in a row without a block of the engine
extern "C" u32 op1f_duck_knob_moves asm("op1f_duck_knob_moves");
extern "C" u32 op1f_duck_face_toggles asm("op1f_duck_face_toggles");
extern "C" u32 op1f_duck_key_selects asm("op1f_duck_key_selects");     // track selections from the page
extern "C" u32 op1f_duck_json_saves asm("op1f_duck_json_saves");
extern "C" u32 op1f_duck_json_loads asm("op1f_duck_json_loads");
u32 op1f_duck_knob_moves, op1f_duck_face_toggles, op1f_duck_key_selects, op1f_duck_json_saves, op1f_duck_json_loads;

static void show_card(u32 index, u8 value) {
    card_index = index;
    card_value = value;
    card_frames = CARD_FRAMES;
    json_dirty = 1;
}

static u32 selected_track() {
    u32 t = &op1f_gui_selected_track != 0 ? (u32)op1f_gui_selected_track() : (u32)SELECTED_TRACK;   // J5g: the tape units' getter reads this same word
    return t < TRACKS ? t : 0;
}

// A track change from the page, as build_b_record.cpp selects tracks 5-8: stock's two conditions, the word, the
// tape model's notify (the screens follow, the JSON is written).
static void select_track(u32 track) {
    if (track >= TRACKS) return;
    if (track >= STOCK_TRACKS && tracks_here() < TRACKS) return;
    if (TRANSPORT_MODE == 1 || !STOCK_CLIPS_IDLE()) return;
    SELECTED_TRACK = (i32)track;
    STOCK_NOTIFY(STOCK_TAPE_MODEL());
    ++op1f_duck_key_selects;
}

// The four vtable slots of the signal-flow controller (profile group build-g1). On the flow face every key goes to
// the fallback as stock had it; shift + mixer toggles the face on both; the duck face takes the knobs and their
// presses, the track keys and the mixer key (held for tracks 5-8, tapped to leave to the levels page).
extern "C" int op1f_duck_key_down(void* self, const int* event) asm("op1f_duck_key_down");
extern "C" int op1f_duck_key_down(void*, const int* event) {
    if (face != FACE_DUCK || !event) return 0;
    int key = event[0];
    if (key == KEY_MIXER) { mixer_held = 1; mixer_used = 0; return 1; }
    if (key >= KEY_TRACK_1 && key <= KEY_TRACK_4) {
        u32 track = (u32)(key - KEY_TRACK_1);
        if (mixer_held) { track += STOCK_TRACKS; mixer_used = 1; }
        select_track(track);
        return 1;
    }
    if (key >= KEY_KNOB_1 && key <= KEY_KNOB_4) {
        u32 t = selected_track();
        if (key == KEY_KNOB_1) {                                            // blue: bypass and back
            bypass[t] = (u8)(bypass[t] ? 0 : 1);
            show_card(CARD_BYPASS, bypass[t]);
        } else if (key == KEY_KNOB_4) {                                     // orange: the release's shape
            params[t].shape = (u8)((params[t].shape + 1) % SHAPES);
            show_card(CARD_SHAPE, params[t].shape);
        }
        return 1;
    }
    return 0;
}

extern "C" int op1f_duck_key_shift(void* self, const int* event) asm("op1f_duck_key_shift");
extern "C" int op1f_duck_key_shift(void*, const int* event) {
    if (event && event[0] == KEY_MIXER) {
        face = face == FACE_DUCK ? FACE_FLOW : FACE_DUCK;
        ++op1f_duck_face_toggles;
        return 1;
    }
    return 0;
}

extern "C" int op1f_duck_key_up(void* self, int key) asm("op1f_duck_key_up");
extern "C" int op1f_duck_key_up(void*, int key) {
    if (face != FACE_DUCK) return 0;
    if (key == KEY_MIXER && mixer_held) {
        mixer_held = 0;
        if (!mixer_used) {                                                  // a tap: to the mixer, as the fallback's key-down does
            STOCK_MODE_SWITCH(MODE_MIXER);
            MAIN_MODE_WORD = MODE_MIXER;
        }
        return 1;
    }
    return 0;
}

extern "C" int op1f_duck_encoder(void* self, int index, int delta) asm("op1f_duck_encoder");
extern "C" int op1f_duck_encoder(void*, int index, int delta) {
    if (face != FACE_DUCK || (u32)index >= KNOB_PARAMS) return 0;
    if ((u32)index != detent_index) { detent_index = (u32)index; detent_acc = 0; }
    detent_acc += delta;
    int steps = 0;
    while (detent_acc >= DETENT) { detent_acc -= DETENT; ++steps; }
    while (detent_acc <= -DETENT) { detent_acc += DETENT; --steps; }
    u32 t = selected_track();
    Params& p = params[t];
    static const u8 mapping[8] = {0, 5, 2, 3, 4, 7, 1, 6};
    u32 which = mapping[index];
    if (which == 4 && p.source == SOURCE_BEAT) which = 9;                   // shift + blue with the beat: the division
    int value = param_of(p, which);
    if (which == 0) {                                                       // the source: off, the tracks there are (never the track itself), the beat
        value = source_step(value, steps, t, tracks_here());
    } else if (which == 9) {
        value += steps;
        if (value < 0) value = 0;
        if (value >= DIVS) value = DIVS - 1;
    } else {
        value += steps;
        if (value < 0) value = 0;
        if (value > 99) value = 99;
    }
    set_param(p, which, (u8)value);
    show_card(which == 9 ? (u32)CARD_DIV : which, (u8)value);
    if (steps) ++op1f_duck_knob_moves;
    return 1;
}

// Every frame (from the first frame hook's measuring unit's frame hook): away from the signal-flow screen the next entry lands on the
// duck face and the mixer key's hold is forgotten; the card's timer runs here; the beat periods come from the
// tape's tempo (the float at 0x8490c8fc, as the JSON writer rounds it to tenths); a change reaches the tape's JSON
// through the tape model's notify, at most twice a second.
extern "C" void op1f_duck_frame() asm("op1f_duck_frame");
extern "C" void op1f_duck_frame() {
    ++frame_counter;
    if (MODE_WORD != MODE_SIGNALFLOW) { face = FACE_DUCK; mixer_held = 0; }
    if (card_frames) --card_frames;
    // G2e: the tape stopped inside a dive. The L1 tape driver skips read_block at speed 0 (its test at 0x11a081e4),
    // so the engine's block function does not run and an envelope keeps its phase, position and gain: the duck
    // stayed under water on a pause and the next play went on with the old dive. With no block for two frames
    // (a playing tape gives about twelve per frame) the audio thread is idle, and every envelope not at rest
    // is put to rest from here, its gain with it; the page sees the phase change and swims the duck home.
    if (block_serial == seen_block_serial) {
        if (idle_frames < 255) ++idle_frames;
        if (idle_frames >= 2) {
            for (u32 t = 0; t < TRACKS; ++t) {
                Env& e = env[t];
                if (e.phase == PHASE_REST) continue;
                e.gain = GAIN_ONE;
                e.pos = 0;
                e.phase = PHASE_REST;
                if (t >= STOCK_TRACKS) op1f_duck_gain[t - STOCK_TRACKS] = 0x7fffffff;
                ++op1f_duck_stops;
            }
        }
    } else {
        seen_block_serial = block_serial;
        idle_frames = 0;
    }
    i32 bpm10 = STOCK_FLOAT_TO_INT(STOCK_FLOAT_ADD(STOCK_FLOAT_MUL(TEMPO_FLOAT, FLOAT_10), FLOAT_HALF));
    if (bpm10 < 200) bpm10 = 200;                                           // 20 bpm at the least: a sane period
    if (bpm10 > 9990) bpm10 = 9990;
    u32 quarter = udiv(26460000u, (u32)bpm10);                              // frames per beat: 44100 x 60 x 10 / (bpm x 10)
    beat_period[0] = quarter << 1;                                          // 1/2
    beat_period[1] = quarter;                                               // 1/4
    beat_period[2] = quarter >> 1;                                          // 1/8
    beat_period[3] = quarter >> 2;                                          // 1/16
    if (json_dirty && frame_counter - json_notify_frame >= JSON_NOTIFY_FRAMES) {
        json_dirty = 0;
        json_notify_frame = frame_counter;
        STOCK_NOTIFY(STOCK_TAPE_MODEL());
    }
}

// ---- minimal envelope skin (GUI thread) ---------------------------------------------------
#include "build_duck_skin.h"
enum { SKIN_N = 28, SKIN_X0 = 29, SKIN_X1 = 451, SKIN_TOP = 103, SKIN_BOTTOM = 212, SKIN_GAIN_BOTTOM = SKIN_BOTTOM - 14 };
static void* duck_screen;
static u8 *skin_flow, *skin_old, *skin_page, *skin_marker;
static u8* skin_label[3][4];
static u8* skin_track[8];
static u8* skin_glyph[4][7][24];
static u8* skin_visible[4][7];
static i32 skin_glyph_x[4][7];
static u8 *skin_fill[SKIN_N], *skin_tri[SKIN_N], *skin_edge[SKIN_N], *skin_join[SKIN_N+1];
static u8 *skin_pfill[SKIN_N], *skin_ptri[SKIN_N];
static i32 det_log_max;
static u32 skin_key = 0xffffffffu;
static int skin_face = -1, skin_page_key = -1;
extern "C" u32 op1f_duck_frames asm("op1f_duck_frames");
u32 op1f_duck_frames;
static u8* skin_node(void* screen, const char* id) { return (u8*)STOCK_FIND_NODE(screen,id,1); }
static void show(u8* n,int yes) { if(n) n[NODE_DISPLAY]=(u8)(yes!=0); }
static void matrix(u8* n,i32 a,i32 b,i32 c,i32 d,i32 x,i32 y) {
    if(!n) return;
    u32 m[9]={(u32)a,(u32)b,0,(u32)c,(u32)d,0,(u32)x,(u32)y,FIXED_ONE};
    STOCK_APPLY_MATRIX(n,m);
}
static void move(u8* n,i32 x,i32 y) { matrix(n,FIXED_ONE,0,0,FIXED_ONE,x,y); }
static char digit(u32 n) { return (char)('0'+n); }
static void two(char* p,u32 n) { u32 q=udiv(n,10); p[0]=digit(q);p[1]=digit(n-q*10); }
static u8* numbered(void* screen,char kind,u32 n) { char id[6]={'s','c',kind,'0','0',0};two(id+3,n);return skin_node(screen,id); }
static u8* prefixed_numbered(void* screen,char a,char b,char kind,u32 n) { char id[6]={a,b,kind,'0','0',0};two(id+3,n);return skin_node(screen,id); }
static void skin_setup(void* screen) {
    duck_screen=screen;skin_flow=skin_node(screen,"flow");skin_old=skin_node(screen,"duck");skin_page=skin_node(screen,"dkclean");skin_marker=skin_node(screen,"scmarker");
    skin_key=0xffffffffu;skin_face=-1;skin_page_key=-1;
    for(u32 p=0;p<3;++p)for(u32 c=0;c<4;++c) {
        char id[6]={'s','c','l',digit(p),digit(c),0};
        skin_label[p][c]=(p!=2||c==0)?skin_node(screen,id):0;show(skin_label[p][c],0);move(skin_label[p][c],(14-(i32)c*9)*FIXED_ONE,9*FIXED_ONE);
    }
    for(u32 c=0;c<4;++c)for(u32 k=0;k<7;++k) {
        skin_visible[c][k]=0;skin_glyph_x[c][k]=-1;
        const char* set=GLYPH_SETS[c][k];
        for(u32 j=0;set[j]&&j<24;++j){char id[8]={'s','c','g',digit(c),digit(k),'0','0',0};two(id+5,j);skin_glyph[c][k][j]=skin_node(screen,id);show(skin_glyph[c][k][j],0);}
    }
    for(u32 i=0;i<SKIN_N;++i){skin_fill[i]=numbered(screen,'f',i);skin_tri[i]=numbered(screen,'t',i);skin_edge[i]=numbered(screen,'e',i);skin_pfill[i]=prefixed_numbered(screen,'s','h','f',i);skin_ptri[i]=prefixed_numbered(screen,'s','h','t',i);}
    for(u32 i=0;i<=SKIN_N;++i)skin_join[i]=numbered(screen,'j',i);
    for(u32 i=0;i<8;++i){char id[5]={'s','c','n',digit(i+1),0};skin_track[i]=skin_node(screen,id);show(skin_track[i],0);}
    show(skin_marker,0);
}
static char* append(char* out,const char* in) {while(*in)*out++=*in++;*out=0;return out;}
static char* number(char* out,u32 n) {
    char tmp[5];u32 k=0;do{u32 q=udiv(n,10);tmp[k++]=digit(n-q*10);n=q;}while(n&&k<5);
    while(k) { *out++=tmp[--k]; } *out=0;return out;
}
static void value_num(char* out,u32 n,const char* suffix){append(number(out,n),suffix);}
static u32 block_ms(u32 n){return udiv(n*64000u+22050u,44100u);}
static void skin_text(u32 c,const char* str) {
    u32 len=0;while(str[len]&&len<7)++len;
    // Glyph advance = 24 px * 1233/2048, approximately 14.45 px.
    const i32 adv=14797;
    i32 start=(74+(i32)c*111)*FIXED_ONE-(i32)(len*adv)/2;
    for(u32 k=0;k<7;++k){u8* next=0; if(k<len&&str[k]!=' '){const char* set=GLYPH_SETS[c][k];for(u32 j=0;set[j]&&j<24;++j)if(set[j]==str[k]){next=skin_glyph[c][k][j];break;}}
        if(next!=skin_visible[c][k]){show(skin_visible[c][k],0);show(next,1);skin_visible[c][k]=next;skin_glyph_x[c][k]=-1;}
        i32 x=start+(i32)k*adv;if(next&&x!=skin_glyph_x[c][k]){move(next,x,72*FIXED_ONE);skin_glyph_x[c][k]=x;}
    }
}
struct SkinPath {i32 start,attack_end,hold_end,end,low;};
static SkinPath skin_path(const Params& p,int on){
    SkinPath g;
    // Each duration has its own fixed nonlinear visual scale; no phase competes for space.
    g.start=(79-(i32)udiv(30u*p.pre,99u))*FIXED_ONE;
    u32 a=DUCK_ATTACK_BLOCKS[p.attack], h=DUCK_HOLD_BLOCKS[p.hold], r=DUCK_RELEASE_BLOCKS[p.release];
    // Minimum attack is a one-pixel drop; keep all maxima inside the 480px canvas.
    u32 aw=1+udiv(44u*(a-1),33u);
    u32 hw=4+udiv(96u*h*799u,679u*(h+120u));
    u32 rw=8+udiv(212u*r*1538u,1358u*(r+180u));
    g.attack_end=g.start+(i32)(aw*FIXED_ONE);
    g.hold_end=g.attack_end+(i32)(hw*FIXED_ONE);
    g.end=g.hold_end+(i32)(rw*FIXED_ONE);
    g.low=SKIN_TOP*FIXED_ONE+(on?(i32)udiv((u32)((SKIN_GAIN_BOTTOM-SKIN_TOP)*FIXED_ONE)*p.amount,99u):0);
    return g;
}
static i32 interp(i32 a,i32 b,u32 k,u32 n){return a+(i32)udiv((u32)(b-a)*k,n);}
static i32 gain_y(i32 gain){if(gain<0)gain=0;if(gain>GAIN_ONE)gain=GAIN_ONE;return SKIN_GAIN_BOTTOM*FIXED_ONE-((gain*(SKIN_GAIN_BOTTOM-SKIN_TOP))>>5);}
static void skin_segment_fill(u8** fill,u8** tri,u32 i,i32 x1,i32 y1,i32 x2,i32 y2){
    i32 w=x2-x1, low=y1>y2?y1:y2, base=SKIN_BOTTOM*FIXED_ONE;
    i32 left=x1-(i?FIXED_ONE/2:0), right=x2+(i+1<SKIN_N?FIXED_ONE/2:0);
    i32 rect_top=low>SKIN_TOP*FIXED_ONE+FIXED_ONE/2?low-FIXED_ONE/2:low;
    show(fill[i],base>rect_top);if(base>rect_top)matrix(fill[i],right-left,0,0,base-rect_top,left,rect_top);
    show(tri[i],y1!=y2);if(y1<y2)matrix(tri[i],w+FIXED_ONE,0,0,y2-y1,left,y1);else if(y2<y1)matrix(tri[i],-w-FIXED_ONE,0,0,y1-y2,right,y2);
}
static void skin_segment(u32 i,i32 x1,i32 y1,i32 x2,i32 y2){
    skin_segment_fill(skin_fill,skin_tri,i,x1,y1,x2,y2);
    i32 w=x2-x1;
    matrix(skin_edge[i],w,y2-y1,0,FIXED_ONE,x1,y1);move(skin_join[i],x1,y1);
}
static void skin_graph(const SkinPath& g,u32 shape){
    i32 top=SKIN_TOP*FIXED_ONE;
    skin_segment(0,SKIN_X0*FIXED_ONE,top,g.start,top);
    skin_segment(1,g.start,top,g.attack_end,g.low);
    skin_segment(2,g.attack_end,g.low,g.hold_end,g.low);
    i32 x=g.hold_end,y=g.low;
    for(u32 k=1;k<=24;++k){i32 nx=interp(g.hold_end,g.end,k,24);i32 u=(i32)udiv(k<<15,24);i32 ny=g.low-(((g.low-top)>>5)*shape_curve(u,shape)>>10);skin_segment(k+2,x,y,nx,ny);x=nx;y=ny;}
    skin_segment(27,g.end,top,SKIN_X1*FIXED_ONE,top);move(skin_join[28],SKIN_X1*FIXED_ONE,top);
}
static void skin_progress(const SkinPath& g,u32 shape,i32 px){
    for(u32 i=0;i<SKIN_N;++i){show(skin_pfill[i],0);show(skin_ptri[i],0);}
    if(px<=SKIN_X0*FIXED_ONE) return;
    if(px>SKIN_X1*FIXED_ONE) px=SKIN_X1*FIXED_ONE;
    i32 top=SKIN_TOP*FIXED_ONE;
    i32 xs[SKIN_N+1], ys[SKIN_N+1];
    xs[0]=SKIN_X0*FIXED_ONE; ys[0]=top;
    xs[1]=g.start; ys[1]=top;
    xs[2]=g.attack_end; ys[2]=g.low;
    xs[3]=g.hold_end; ys[3]=g.low;
    for(u32 k=1;k<=24;++k){i32 nx=interp(g.hold_end,g.end,k,24);i32 u=(i32)udiv(k<<15,24);i32 ny=g.low-(((g.low-top)>>5)*shape_curve(u,shape)>>10);xs[k+3]=nx;ys[k+3]=ny;}
    xs[28]=SKIN_X1*FIXED_ONE; ys[28]=top;
    for(u32 i=0;i<SKIN_N;++i){
        i32 x1=xs[i], y1=ys[i], x2=xs[i+1], y2=ys[i+1];
        if(px<=x1) break;
        if(px>=x2){ skin_segment_fill(skin_pfill,skin_ptri,i,x1,y1,x2,y2); }
        else {
            u32 frac = udiv((u32)(px-x1)<<10,(u32)(x2-x1));
            i32 py = y1 + ((y2-y1)*(i32)frac >> 10);
            skin_segment_fill(skin_pfill,skin_ptri,i,x1,y1,px,py);
            break;
        }
    }
}
extern "C" void op1f_duck_screen(u8* screen,const u8* vector,const u32* ext_db) asm("op1f_duck_screen");
extern "C" void op1f_duck_screen(u8* screen,const u8*,const u32*) {
    if(duck_screen!=(void*)screen)skin_setup(screen);
    if(!skin_flow||!skin_page)return; // no replacement artwork: do not operate on stock nodes
    int f=face;if(f!=skin_face){show(skin_flow,f==FACE_FLOW);show(skin_old,0);show(skin_page,f==FACE_DUCK);skin_face=f;}
    if(f!=FACE_DUCK)return;
    ++op1f_duck_frames;
    u32 t=selected_track();const Params& p=params[t];u32 src=source_live(p.source,tracks_here());int on=src&&!bypass[t];
    int shift=STOCK_SHIFT_HELD()!=0, beat=src==SOURCE_BEAT;
    int pk=shift?(beat?2:1):0;
    if(pk!=skin_page_key){for(u32 j=0;j<3;++j)for(u32 c=0;c<4;++c)show(skin_label[j][c],j==0?pk==0:(j==1?pk!=0&&!(pk==2&&c==0):pk==2&&c==0));skin_page_key=pk;}
    char a[9],b[9],c[9],d[9];
    if(!shift){
        char* q=a;if(bypass[t])q=append(q,"BYP");else if(!src)q=append(q,"OFF");else if(beat)q=append(q,"BEAT");else q=number(q,src);
        value_num(b,block_ms(DUCK_ATTACK_BLOCKS[p.attack])," ms");value_num(c,block_ms(DUCK_HOLD_BLOCKS[p.hold])," ms");
        if(card_frames&&card_index==CARD_SHAPE){const char* const shapes[]={"OUT","IN","LIN","S"};append(d,shapes[card_value&3]);}else value_num(d,block_ms(DUCK_RELEASE_BLOCKS[p.release])," ms");
    }else{
        if(beat){const char* const divs[]={"1/2","1/4","1/8","1/16"};append(a,divs[p.div&3]);}
        else{u32 db=udiv(60u*(99u-p.sens)+49,99);char* q=a;if(db)*q++='-';value_num(q,db," dB");}
        value_num(b,udiv((u32)p.pre*9000u+22050u,44100u)," ms");value_num(c,udiv((u32)p.amount*100u+49,99u),"%");value_num(d,TONE_HZ[p.tone]," Hz");
    }
    skin_text(0,a);skin_text(1,b);skin_text(2,c);skin_text(3,d);
    // Dedicated neutral digits sit above the graph in draw order, inside the visible 224px capture.
    for(u32 i=0;i<8;++i){show(skin_track[i],i==t);if(i==t)move(skin_track[i],423*FIXED_ONE,197*FIXED_ONE);}
    SkinPath g=skin_path(p,on);
    u32 key=(u32)p.attack|((u32)p.hold<<7)|((u32)p.release<<14)|((u32)p.amount<<21)|((u32)p.shape<<28)|((u32)(on!=0)<<30);
    // Pre has its own cache word to avoid hash collisions with the timing and amount fields.
    static u32 last_pre=100;
    if(key!=skin_key||last_pre!=p.pre){skin_graph(g,p.shape);skin_key=key;last_pre=p.pre;}
    if(on&&!beat){i32 level=det[src-1].gui_peak;det[src-1].gui_peak=0;if(level>det_log_max)det_log_max=level;}
    // Read only the existing audio-thread envelope; no audio or persistence changes.
    const Env& e=env[t];u32 phase=e.phase,len=e.len?e.len:1,pos=e.pos;if(pos>len)pos=len;
    i32 x=g.start,y=gain_y(e.gain);
    if(phase==PHASE_ATTACK)x=interp(g.start,g.attack_end,pos,len);
    else if(phase==PHASE_HOLD)x=interp(g.attack_end,g.hold_end,pos,len);
    else if(phase==PHASE_RELEASE)x=interp(g.hold_end,g.end,pos,len);
    else y=SKIN_TOP*FIXED_ONE;
    skin_progress(g,p.shape,on?x:SKIN_X0*FIXED_ONE);
    move(skin_marker,x,y);show(skin_marker,0);
}

// ---- the tape's member, through the pack's card (GUI thread, from sidechain 9's values unit) ---------------

// "op1f_duck": [the tag, then per track source, amount, hold, release, sens, attack, tone, pre, shape, div, bypass].
// The tag is 89 since G2b (88 was G2's array, whose divisions ran 1/4, 1/8, 1/16, 1/2 and whose tone was a smoothing).
// The ducks as those numbers, into `out` (room for 89): what op1f_duck_json_write put into the tape's member. Answers
// how many.
extern "C" int op1f_duck_values(int* out) asm("op1f_duck_values");
extern "C" int op1f_duck_values(int* out) {
    int i = 0;
    out[i++] = JSON_TAG_G2B;
    for (u32 t = 0; t < TRACKS; ++t) {
        for (u32 k = 0; k < PARAMS; ++k) out[i++] = param_of(params[t], k);
        out[i++] = bypass[t];
    }
    return i;
}

static u8 clamp_param(u32 k, int v) {
    int top = k == 0 ? SOURCE_BEAT : (k == 8 ? SHAPES - 1 : (k == 9 ? DIVS - 1 : 99));
    if (v < 0) v = 0;
    if (v > top) v = top;
    return (u8)v;
}

// The member's element `i`, as the library answered op1f_duck_json_read for an element past the array's end: 0.
static int element(const int* values, int count, int i) {
    return i < count ? values[i] : 0;
}

// The tape's ducks from the member's numbers (`count` of them; 0 when the tape has no member, or one that is not a list
// of whole numbers), or the defaults when the tape has none (a tape switch never carries the previous tape's ducks
// over). A G2 array keeps its meaning: its divisions are renumbered into G2b's order and its tone, a smoothing that
// filtered nothing, is replaced by the default. What op1f_duck_json_read did with the member, number for number.
extern "C" void op1f_duck_take(const int* values, int count) asm("op1f_duck_take");
extern "C" void op1f_duck_take(const int* values, int count) {
    int loaded = 0;
    if (count > 0) {
        int tag = element(values, count, 0);
        if (tag == JSON_TAG_G2 || tag == JSON_TAG_G2B) {
            int i = 1;
            for (u32 t = 0; t < TRACKS; ++t) {
                Params p;
                for (u32 k = 0; k < PARAMS; ++k) set_param(p, k, clamp_param(k, element(values, count, i++)));
                if (p.source == t + 1) p.source = 0;                           // never the track itself
                if (tag == JSON_TAG_G2) {
                    p.div = (u8)((p.div + 1) & 3);                             // 1/4 1/8 1/16 1/2 -> 1/2 1/4 1/8 1/16
                    p.tone = TONE_DEFAULT;
                }
                u8 by = (u8)(element(values, count, i++) ? 1 : 0);
                copy_params(params[t], p);
                bypass[t] = by;
            }
            loaded = tag;
        }
    }
    if (!loaded) {
        for (u32 t = 0; t < TRACKS; ++t) { copy_params(params[t], DEFAULTS); bypass[t] = 0; }
    }
    skin_key = 0xffffffffu;
    ++op1f_duck_json_loads;
    STOCK_LOG(3, LOG_FILE, 4, "duck settings %s the tape json (tag %d, track 1 <- %u)", loaded ? "loaded from" : "absent from, defaults;", loaded, params[0].source);
}

// ---- the log line (GUI thread, from the first frame hook's measuring unit) -------------------------------------------------------

static char label[160];

static char* put(char* q, const char* s) {
    while (*s) *q++ = *s++;
    return q;
}

static char* put_u32(char* q, u32 v) {
    char tmp[12];
    int n = 0;
    do { u32 d = udiv(v, 10u); tmp[n++] = (char)('0' + (v - d * 10u)); v = d; } while (v);
    while (n) *q++ = tmp[--n];
    return q;
}

// "track 3 <- 1 amt 50 hold 25 rel 40 sens 50 att 0 tone 20 pre 0 shp 0 div 1, gain min 0.42, det max 1234" for
// the selected track; the minimum and the detector's maximum are reset for the next line.
extern "C" const char* op1f_duck_label() asm("op1f_duck_label");
extern "C" const char* op1f_duck_label() {
    u32 t = selected_track();
    const Params& p = params[t];
    char* q = label;
    q = put(q, "track ");
    q = put_u32(q, t + 1);
    q = put(q, " <- ");
    if (p.source == SOURCE_BEAT) q = put(q, "beat"); else if (p.source) q = put_u32(q, p.source); else q = put(q, "off");
    if (bypass[t]) q = put(q, " (bypassed)");
    q = put(q, " amt "); q = put_u32(q, p.amount);
    q = put(q, " hold "); q = put_u32(q, p.hold);
    q = put(q, " rel "); q = put_u32(q, p.release);
    q = put(q, " sens "); q = put_u32(q, p.sens);
    q = put(q, " att "); q = put_u32(q, p.attack);
    q = put(q, " tone "); q = put_u32(q, p.tone);
    q = put(q, " pre "); q = put_u32(q, p.pre);
    q = put(q, " shp "); q = put_u32(q, p.shape);
    q = put(q, " div "); q = put_u32(q, p.div);
    q = put(q, ", gain min 0.");
    u32 permille = (u32)((gain_min_q15 * 1000) >> 15);
    if (permille > 999) permille = 999;
    if (permille < 100) *q++ = '0';
    if (permille < 10) *q++ = '0';
    q = put_u32(q, permille);
    q = put(q, ", det max ");
    q = put_u32(q, (u32)(det_log_max < 0 ? 0 : det_log_max));
    *q = 0;
    gain_min_q15 = GAIN_ONE;
    det_log_max = 0;
    return label;
}
