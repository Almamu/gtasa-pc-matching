# Android's const tables in clouds.cpp are writable data here

Family: data

**Symptom:** the bytes match, but `try-func.py` reports `data at 90 of .rdata goes to 8d55ec, in a section that's the other
kind` for `StarCoorsX`, and the same for `LowCloudsX/Y/Z`, `StarCoorsY`, `StarSizes` and `BowRed/Green/Blue`, which Android
declares `static const`. In this build they're in `.data`.

**Try:** drop the `const` (`static float StarCoorsX[9] = {...}`); `CClouds::Render` then matched.
