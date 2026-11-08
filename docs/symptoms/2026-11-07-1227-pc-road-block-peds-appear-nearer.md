# PC makes road-block peds nearer than Android

Family: game

**Symptom:** `CCarCtrl::RemoveDistantCars` (`42cd10`) matches Android's code but for one constant: the distance from the
player's centre of the world under which a road-block car gets its peds is `54.5f` (`425a0000` at `858ff4`), where
Android has `75.5f`.

**Try:** use PC's `54.5f`. Read the `__real@` rows of a function written from Android before trusting its constants.
