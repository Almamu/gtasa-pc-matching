# cl divides before it multiplies by a constant, unless the product is parenthesised

Family: floats

**Symptom:** the original multiplies by a constant and then divides by a variable (`fmul dword ptr [16383.0f]; fdiv
dword ptr [esp + 0x1c]`), and the compiled code does the division first (`fdiv dword ptr [esp + 0x1c]; fmul dword ptr
[16383.0f]`), from `a * 16383.0f / b`, in `CAEAudioHardware::RescaleChannelVolumes` (`4d8990`).

**Try:** parenthesise the product: `((6.4f - x * 0.8f) * 16383.0f) / fTotalCompressableVolume` gives the original's
order, where the same expression without the outer parentheses, which C++ already evaluates left to right, comes out
with the division first. Seen with both 3.0f and 6.4f as the first constant.
