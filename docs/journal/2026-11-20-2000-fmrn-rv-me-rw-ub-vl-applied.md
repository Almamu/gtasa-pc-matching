# 2026-11-20: fmrn, sub-classes RV, ME, RW, UB and VL applied (gtasa-windows-matching#16)

**Done:** the maintainer accepted five of fmrn's gtasa-windows-matching#16 sub-classes as the original's source (2026-11-20). Their 20
tags become plain notes naming the sub-class, and CONTRIBUTING.md's "Accepted as the original's" list gains them.
sa_modern#795, sa_modern#529, sa_modern#2486, sa_modern#3460 and sa_modern#3467 have no tags left and close.

- **RV (10 sites), PC's own code excludes mobile's form:**
  - sa_modern#3489's five RwRGBA colours: ClothesBuilder, glass, PostEffects, skidmarks and clouds;
  - PlayGunSounds' reciprocal;
  - CWeather::Update's bPlayerClimbing;
  - sa_modern#2933's Xaxis (Shadows.cpp);
  - sa_modern#3324's nFoundBoats (boat.cpp) and actualNumHardwareChannels (AEAudioHardwarePC.cpp).
- **ME (4), mobile edited the function there:**
  - sa_modern#3489's fCamOrientation (TaskPlayer.cpp);
  - sa_modern#2197's offsets at the top of DrawCrossHairs;
  - sa_modern#795's CLAMP8 and its txd locals.
- **RW (3), libGTASA's RW build isn't PC's SDK objects:** sa_modern#529 (rpskin.c), sa_modern#2486 (bacamera.c), sa_modern#3467 (bageomet.c).
- **UB (2), brackets libGTASA's columns can't see:** sa_modern#3460 (PedGeometryAnalyser.cpp), sa_modern#2808's whole-product bracket
  (Main.cpp).
- **VL (1), Android's own unused declaration:** sa_modern#3489's IsFollower `b`.

**Left tagged:** sa_modern#2197's zero store in both arms, which is a pad. Class CS (sa_modern#2238, sa_modern#2244, gtasa-windows-matching#5) and sa_modern#3324's
TargetCoors stay as debt.

**Gates:** see the pull request. Only comments change.
