// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Copyright (c) 2026 Yey Boats Project. See LICENSE and COMMERCIAL.md.

// midl/test/generated.test.ts
import { test, expect } from "vitest";
import { readFileSync } from "node:fs";
import { fileURLToPath } from "node:url";
import { dirname, join } from "node:path";
import { validateManifestStructure } from "../src/index";
import type { Manifest } from "../src/types";

const genDir = join(dirname(fileURLToPath(import.meta.url)), "..", "..", "schemas", "gen");
const load = (cls: string): Manifest =>
  JSON.parse(readFileSync(join(genDir, `yb-midl-capabilities.${cls}.json`), "utf8"));

const CLASSES = ["square-480", "landscape-800x480", "landscape-1024x600", "round-360", "landscape-400x300"];

test.each(CLASSES)("generated manifest %s is structurally valid", (cls) => {
  expect(validateManifestStructure(load(cls))).toEqual([]);
});

test("square-480 advertises the 11 element types and correct limits", () => {
  const m = load("square-480");
  const types = m.elements.map((e) => e.type).sort();
  expect(types).toEqual(
    ["autopilot", "bar", "button", "clinometer", "compass", "gauge", "single-value", "text", "trend", "windrose", "windsteer"].sort(),
  );
  const c = m.classes.find((x) => x.id === "square-480")!;
  // square-480 → 3×3 grid, maxTiles 9 (catalog commit 39f9684).
  expect(c.maxTiles).toBe(9);
  expect(c.maxDepth).toBe(3);
  expect(m.midl).toMatch(/^\d+\.\d+\.\d+$/);
});

test("landscape-400x300 advertises the small-landscape budget", () => {
  const c = load("landscape-400x300").classes.find((x) => x.id === "landscape-400x300")!;
  expect([c.width, c.height, c.maxTiles, c.maxDepth]).toEqual([400, 300, 6, 3]);
});

test("round-360 advertises a constrained tile budget", () => {
  const m = load("round-360");
  const c = m.classes.find((x) => x.id === "round-360")!;
  // Round face: circular clipping leaves less usable area than square/landscape
  // classes of similar diagonal — 2×2 grid, maxTiles 4 (catalog wave5).
  expect(c.maxTiles).toBe(4);
  expect(c.maxDepth).toBe(2);
  expect(c.width).toBe(360);
  expect(c.height).toBe(360);
});

test("dial elements carry glyphs, non-dial elements do not", () => {
  const m = load("square-480");
  const compass = m.elements.find((e) => e.type === "compass")!;
  const numeric = m.elements.find((e) => e.type === "single-value")!;
  expect(compass.glyphs && compass.glyphs.length).toBeGreaterThan(0);
  expect(numeric.glyphs).toBeUndefined();
});

// midl#22: the catalog must advertise exactly the source / action kinds the
// firmware implements (instruments include/midl_kinds.h SOURCES /
// ACTION_KINDS), so the manager's validation agrees with the device manifest.
test.each(CLASSES)("%s advertises the firmware's source and action kinds (const, put)", (cls) => {
  const m = load(cls);
  expect([...(m.sources ?? [])].sort()).toEqual(["const", "local", "signalk"]);
  expect([...(m.actionKinds ?? [])].sort()).toEqual(["command", "nav", "put"]);
});
