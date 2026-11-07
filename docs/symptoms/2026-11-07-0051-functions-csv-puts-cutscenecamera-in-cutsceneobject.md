# Four of CutsceneObject.cpp's functions are cutscenecamera.cpp's

Family: game

**Symptom:** issue #211 lists `sub_5b2090`, `sub_5b2330`, `sub_5b24a0` and `sub_5b24d0` under `Game/Objects/CutsceneObject.cpp`,
but the next function, `CCam::Process_FlyBy`, is `Game/Core/cutscenecamera.cpp`'s, and these are its neighbours in Android's
file: `FindSplinePathPositionVector`, `FindSplinePathPositionFloat`, `CCamera::DeleteCutSceneCamDataMemory` and
`CCamera::LoadPathSplines`, which `CCutsceneMgr`'s `LoadCutsceneData_postload` and `DeleteCutsceneData_overlay` and
`Process_FlyBy` call.

**Try:** they're in `src/Game/Core/cutscenecamera.cpp`, and `config/matched/` records the source, so `config/functions.csv` can
stay as it is. Placeholder units after a file's labelled functions are worth checking against the next file's Android source.
