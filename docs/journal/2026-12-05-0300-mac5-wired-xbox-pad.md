# 2026-12-05: the wired Xbox Series pad on the Mac (sa_modern#4666)

**Done.** Looked into the user's report that the joypad (an Xbox Series X|S controller, 045e:0b12, on USB) didn't
work in the macOS build. It works with no change. macOS has its own driver for the wired pad (Apple's XboxGamepad
DriverKit extension, a HID gamepad), and the Game Controller framework offers it. The bundled SDL (sdl2-compat on
SDL3, no libusb) takes it through its MFi driver. A headless SDL program on the app's own libraries listed it about
90 ms after init and counted 150 of the user's presses. In a windowed run the game took it through the hot-plug path
(sa_modern#4641), since it arrives after `diPadInit`, and with the user at the Mac it drove the menus.

**Learned.** The user's earlier run had the pad connected badly: the kernel log shows its cable dropping at 02:19 and
02:23, around that run. SDL's HIDAPI Xbox drivers stay off for this pad on macOS, even with their hints on, so libusb
wouldn't help. The Game Controller framework needs the Cocoa event loop: SDL's `offscreen` driver sees no pad. The
app needs no Bluetooth usage description (no CoreBluetooth).

**Decided.** No code change. docs/macos-port.md says to replug the pad if it isn't seen. There's no wiki entry, since
there's no fix.
