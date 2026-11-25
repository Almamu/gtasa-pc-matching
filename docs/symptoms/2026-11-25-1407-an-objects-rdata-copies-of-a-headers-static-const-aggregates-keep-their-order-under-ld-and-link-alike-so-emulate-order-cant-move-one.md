# An object's `.rdata` copies of a header's static const aggregates keep their order under ld and LINK alike, so `--emulate-order` can't move one

Family: tools

**Symptom:** a readable form that reads a header's `static const` aggregate (a colour table such as
COLMISSIONTORUS) gives the function's code exactly (try-func 0 failed), but build.py fails in `.rdata`: a few bytes
of another function's constants land in each other's places, because the unit's private copies of the header's
aggregates come out in another order. Seen in CTheScripts::AddScriptCheckpoint (4935a0, script9.cpp:569, #4010):
Android's form fails at `.rdata` 85a32f/85a333, the alpha bytes, with the torus copy first.

**Try:** don't look for a link-side fix. hdr (2026-11-25, #4131) found that an object's `.rdata` copies of a header's
static const aggregates come in the reverse of their first reads, and that ld and LINK 7.0 both keep one object's
`.rdata` as one run. `link7.py --emulate-order` reorders sections, not the items inside one. The tagged form gives 0
bytes off under `link7.py --emulate-order --emulate-copies` for the whole file, with 327 of 331 objects' `.rdata` in
place. So a form that reads the aggregates in another order than the original's text did is blocked by data order,
whatever its code, and #4010 stays tagged.

hdr also left a lead for #3258 (Streaming.h:319, streaming.cpp:153): with RemoveTxd's body in Streaming.h,
CStreaming::RequestModel (4087e0) differs under `/Yu`, but streaming.cpp is 0 failed built with `GTASA_PCH=0`. A
force-included logging compile has `go=0` for RequestTxd in both placements (early 14, weighted 140 and 524, flags
18ea), so the precompiled header turns off the inliner's refusal to expand into a recursive caller. Like pchm's
units ([11-25-0139](2026-11-25-0139-seventeen-units-come-out-in-the-originals-order-only-with-yu-of-an-empty-precompiled-header-so-they-look-built-outside-the-games-header.md)),
the original's streaming.cpp may have been built without Streaming.h precompiled.
