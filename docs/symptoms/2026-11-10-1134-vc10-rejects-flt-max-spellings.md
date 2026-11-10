# VC10 calls the shortest spellings of FLT_MAX "constant too big"

Family: floats

**Symptom:** a file that cl 13 compiles stops `dual.py` with `error C2177: constant too big` on a float literal at the
top of the float range. `tag.cpp`'s `3.4028235e38f` did this, and so did `3.40282347e+38f`, though both round to FLT_MAX's
bits (`0x7f7fffff`).

**Try:** `3.402823466e+38f`, float.h's own spelling of `FLT_MAX`. VC10 takes it, cl 13 gives the same bytes as before, and
both CTagManager functions that had stopped on it (49cc60, 49cde0) became dual.
