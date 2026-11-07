# `mov ecx, edi; dec ecx; jne` is a switch with one case

Family: flow

**Symptom:** a test of a local for 1 comes out as `mov ecx, edi; dec ecx; jne` in the original, where an `if (status == 1)`
gives `cmp edi, 1; jne`. `CIplStore::LoadIplBoundingBox` (405e00) and `CIplStore::LoadIpl` (4062ec) have it for the loader's
state, which Android's has as `else if (status == LOADING_INSTANCES)`.

**Try:** `switch (status) { case LOADING_INSTANCES: ...; break; }`. Both matched with nothing else changed.
