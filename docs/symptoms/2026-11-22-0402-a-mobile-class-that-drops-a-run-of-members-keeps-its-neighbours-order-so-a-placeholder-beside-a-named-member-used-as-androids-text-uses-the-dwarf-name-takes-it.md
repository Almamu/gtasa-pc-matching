# A mobile class that drops a run of members keeps its neighbours' order, so a placeholder beside a named member that's used where Android's text uses the DWARF name takes that name

Family: classes

**Symptom:** a PC class has `m_fieldXX` placeholders whose offsets don't match any of libGTASA's `DW_TAG_member`s. The
mobile class dropped or added members (CMenuManager has no map, legend or mouse members of PC's), so the DWARF's
offsets are no help. A real name should replace an invented one when it turns up (CONTRIBUTING.md's "Names stay
honest"), but only where the match is one to one.

**Try:** pair by the neighbours, not the offset. Where mobile dropped a run of members, the members on either side of
the gap are still in the same order. A placeholder that sits right before or after a member we've already named, in
the same place as a DWARF member next to that same name, is that member, as long as PC's code uses it wherever
Android's text uses the DWARF name. ivf (#3784) renamed five CMenuManager members this way (Frontend.h:145-201), with
the same bytes:

- `m_field21` (0x21) to `m_PrefsDisplayHud` (the DWARF's 0x19), the member after `m_PrefsUseVibration` in both, typed
  `bool8` as the DWARF has it (it was `int8`). MENUOPT_HUD_MODE toggles it, and CHud::Draw tests it with
  `CTheScripts::bDisplayHud`, as Android's WidgetPlayerInfo.cpp:163 and Frontend.cpp:1355 do;
- `m_field4a` to `m_PrefsShowLegend` (the DWARF's 0x2d), between `m_PrefsShowSubtitles` and `m_PrefsUseWideScreen` in
  both, after PC's own legend groups (`m_field45[5]`);
- `m_field78` and `m_field7c` to `InOptionsMenu` and `OS_Language`, the two members ahead of
  `m_PrefsKeyboardLanguage` in both, where mobile drops the map members between `ExitToOS` and them;
- `m_field31` to `m_DisplayControllerOnFoot`, which MENUOPT_ONOFF_CONTDISPLAY toggles and the constructor clears (Android
  Frontend.cpp:1364, :109).

A layout fit alone isn't enough. CCam's `field_2c`..`field_8c` fit mobile's `m_fDimensionOfHighestNearCar`,
`m_fMinDistAwayFromCamWhenInterPolating` and `m_fPedBetweenCameraHeightOffset` by the gaps, but PC's Init stores them in
another order than Android's text, so ivf left them as placeholders. `m_field2c` (a blip) is likely the DWARF's
`waypoint_blip` after `m_PrefsDisplayHud`, but PC has `m_field24` and `_pad28` between them, so it stays a lead.
Splitting a pad into the DWARF's members (`_pad9c[0x10]` is exactly gpJpgTex, m_bStartUpFrontEndRequestedForPads,
ScreenXOffset and ScreenYOffset) costs member symbols in every unit that reads the header, so price it with cwprobe
first. Renaming a member costs none and doesn't change the layout.
