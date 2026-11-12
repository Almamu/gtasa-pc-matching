# A float copy kept in its own slot means the source is written again after

Family: locals

**Symptom:** the original copies a float into a second slot (`mov edx, [esp+0x1c]; mov [esp+0x48], edx`) and reads the
copy later, where ours reads the source: Android's `const float blur_delta = CurrentShakeForce; ... InterValue =
CurrentShakeForce * 0.1f;` in CCamera::Process (52b730). cl propagates a copy whose source never changes again.

**Try:** write the source again after the copy, as `CurrentShakeForce *= 0.1f;` (then use it in place of InterValue):
the copy and the frame size (0xa0) came back.
