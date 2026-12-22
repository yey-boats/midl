// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 Yey Boats Project. See LICENSE and COMMERCIAL.md.

#pragma once
// Single source of truth for the YB-MIDL capability catalog.
// Plain C++17 data only — no Arduino/ESP/LVGL deps — so the host
// generator (tools/yb_midl_gen/gen.cpp) can include it directly.
#include <cstddef>

namespace yb_midl_catalog {

inline constexpr const char *MIDL_VERSION = "1.0.0";
inline constexpr int MAX_MARKERS_PER_DIAL = 12;

struct ElementType {
    const char *token;            // MIDL element type token
    const char *widget_kind;      // firmware WidgetKind name (for dispatch-covers-catalog)
    const char *const *bindings;  // null-terminated
    const char *const *attrs;     // null-terminated
    bool has_glyphs;
};

inline constexpr const char *B_VALUE[] = {"value", nullptr};
inline constexpr const char *B_VALUE_DIR[] = {"value", "dir", nullptr};
inline constexpr const char *B_NONE[] = {nullptr};

// Attribute (style/format) tokens advertised per element. Marine SVG-renderer
// extensions are additive: `side` (format) on numeric/wind readouts; `sectors`,
// `hull`, `shape` (style) on dials; `center` (style) on bars. Firmware and
// older renderers ignore unknown attrs (capability layer tolerates them).
inline constexpr const char *A_NUM[] = {"title", "format", "size", "unit", "color", "side", nullptr};
inline constexpr const char *A_RANGE[] = {"title", "size",   "unit",  "color",
                                          "range", "zones",  "center", nullptr};
inline constexpr const char *A_BASIC[] = {"title", "size", "color", nullptr};
inline constexpr const char *A_DIAL[] = {"title", "size",  "color",
                                         "sectors", "hull", "shape", nullptr};
inline constexpr const char *A_WIND[] = {"title", "format", "size",  "unit",  "color",
                                         "side",  "sectors", "hull", "shape", nullptr};
// trend: `format` (unit/decimals of the hero value and the y labels), `range`
// (fixed y range in display units; absent = auto) and `history` (time window +
// aggregation, see HISTORY_* below and docs/specs/2026-11-15-trend-history.md).
inline constexpr const char *A_TREND[] = {"title", "format", "size", "unit",
                                          "color", "range",  "history", nullptr};
// clinometer (heel/pitch attitude dial): `format` carries format.decimals;
// `color` and `zones` are optional style overrides — `zones` doubles as the
// port/stbd heel-angle bands, `range` bounds the arc (e.g. max heel degrees).
inline constexpr const char *A_CLIN[] = {"title", "format", "size", "unit",
                                         "color", "zones",  "range", nullptr};

inline constexpr ElementType ELEMENTS[] = {
    {"single-value", "Numeric", B_VALUE, A_NUM, false},
    {"text", "Text", B_VALUE, A_BASIC, false},
    {"gauge", "Gauge", B_VALUE, A_RANGE, false},
    {"bar", "Bar", B_VALUE, A_RANGE, false},
    {"compass", "Compass", B_VALUE_DIR, A_DIAL, true},
    {"windrose", "WindRose", B_VALUE_DIR, A_WIND, true},
    {"trend", "Trend", B_VALUE, A_TREND, false},
    {"autopilot", "Autopilot", B_VALUE, A_BASIC, false},
    {"button", "Button", B_NONE, A_BASIC, false},
    // Heel arc with port/stbd bands + pitch secondary; binds
    // navigation.attitude roll (value). No glyphs — it is not a marker dial.
    {"clinometer", "Clinometer", B_VALUE, A_CLIN, false},
    // Heading-up wind-steering composite (firmware windsteer:: painter): a
    // semicircular compass with no-go/target layline sectors, a HDG/COG/CTS/TWD
    // marker ring and wind/speed tiles. Binds apparent wind like `windrose`
    // (value = AWS, dir = AWA); below the full-screen threshold the firmware
    // and the web renderers draw the windrose stand-in.
    {"windsteer", "WindSteer", B_VALUE_DIR, A_WIND, true},
};
inline constexpr size_t ELEMENT_COUNT = sizeof(ELEMENTS) / sizeof(ELEMENTS[0]);

inline constexpr const char *GLYPHS[] = {
    "triangle",      "diamond",        "circle",      "bar",
    "cross",         "chevron_in",     "chevron_out", "chevron_left",
    "chevron_right", "chevron_double", nullptr,
};
inline constexpr size_t GLYPH_COUNT = (sizeof(GLYPHS) / sizeof(GLYPHS[0])) - 1;

// `local` advertises onboard sensor/diagnostic ids (the firmware system
// screens bind local sensor ids, e.g. net.ip, sys.heap); `signalk` is the
// network source; `const` is a literal value (labels, fixed readouts).
// Additive — adding a source kind only widens what validates.
// Keep in step with the firmware's midl::kinds::SOURCES / ACTION_KINDS
// (instruments include/midl_kinds.h), which the device embeds in its served
// manifest (midl#22). `computed` is in the language but not implemented.
inline constexpr const char *SOURCES[] = {"signalk", "local", "const", nullptr};
inline constexpr size_t SOURCE_COUNT = (sizeof(SOURCES) / sizeof(SOURCES[0])) - 1;

// `put` writes a value to a SignalK path. Its target must be a SignalK path:
// 2+ segments of [A-Za-z0-9_-] separated by single dots, at most
// ACTION_TARGET_MAX chars (firmware midl::kinds::put_target_ok). The semantic
// pass enforces this (ts/src/semantic.ts, py/.../semantic.py).
inline constexpr const char *ACTION_KINDS[] = {"nav", "command", "put", nullptr};
inline constexpr size_t ACTION_KIND_COUNT = (sizeof(ACTION_KINDS) / sizeof(ACTION_KINDS[0])) - 1;

// Longest action target the firmware stores (midl::kinds::ACTION_TARGET_MAX,
// a 96-byte buffer incl. NUL). Longer put targets are rejected, never truncated.
inline constexpr size_t ACTION_TARGET_MAX = 95;

inline constexpr int FONTS[] = {14, 20, 28, 48};
inline constexpr size_t FONT_COUNT = sizeof(FONTS) / sizeof(FONTS[0]);

// `sun`, `red-night` and `classic` are palette-only themes (no new capability
// surface) — same element/attr set, different firmware color palette.
inline constexpr const char *THEMES[] = {"day", "night", "high-contrast", "red-night", "classic", "sun", nullptr};
inline constexpr size_t THEME_COUNT = (sizeof(THEMES) / sizeof(THEMES[0])) - 1;

inline constexpr const char *PRESETS[] = {"full", "hero-split", nullptr};
inline constexpr size_t PRESET_COUNT = (sizeof(PRESETS) / sizeof(PRESETS[0])) - 1;

// Trend history capability (manifest top-level "history"). The device keeps
// per-screen time-bucketed series in RAM only (lost on reboot): `points`
// buckets per chart (step = window / points), at most `max_series` recorded
// trend tiles per screen, windows up to HISTORY_MAX_WINDOW_S. HISTORY_WINDOWS
// are the values the editor offers; any duration in [60 s, max] validates.
inline constexpr int HISTORY_MIN_WINDOW_S = 60;
inline constexpr int HISTORY_MAX_WINDOW_S = 86400;
inline constexpr bool HISTORY_BACKFILL = true;
inline constexpr const char *HISTORY_WINDOWS[] = {"10m", "30m", "1h", "6h", "24h", nullptr};

struct ResClass {
    const char *id;
    int width, height, cols, rows, max_tiles, max_depth;
    int history_points, history_max_series;
};
inline constexpr ResClass CLASSES[] = {
    {"square-480", 480, 480, 3, 3, 9, 3, 120, 6},
    {"landscape-800x480", 800, 480, 3, 2, 6, 3, 120, 6},
    {"landscape-1024x600", 1024, 600, 3, 2, 6, 4, 120, 6},
    // Round face: circular clipping leaves far less usable corner area than a
    // square/landscape panel of similar diagonal, so tile budget and nesting
    // depth are constrained well below square-480 (2x2 grid, max 4 tiles).
    {"round-360", 360, 360, 2, 2, 4, 2, 90, 2},
    // Small landscape (4.2" 400x300, e.g. the ZECTRIX NOTE4C four-colour
    // e-paper). Half the 800x480 area: at most 3 columns x 2 rows, rows of
    // three only at full height, nesting depth 3 (a column of rows).
    {"landscape-400x300", 400, 300, 3, 2, 6, 3, 100, 2},
};
inline constexpr size_t CLASS_COUNT = sizeof(CLASSES) / sizeof(CLASSES[0]);

// Find a class by id; returns nullptr if unknown.
inline const ResClass *find_class(const char *id) {
    for (size_t i = 0; i < CLASS_COUNT; ++i) {
        const char *a = CLASSES[i].id;
        const char *b = id;
        while (*a && *b && *a == *b) {
            ++a;
            ++b;
        }
        if (*a == '\0' && *b == '\0') return &CLASSES[i];
    }
    return nullptr;
}

}  // namespace yb_midl_catalog
