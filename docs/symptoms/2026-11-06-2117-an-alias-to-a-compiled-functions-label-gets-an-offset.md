# An alias to a compiled function's label gets an offset

Family: tools

**Symptom:** after `--accept`, the source's file in `config/aliases/` has `_RwStreamRead,__rwStreamInitialize + 448` where
five other files have `_RwStreamRead,_Z12RwStreamReadP8RwStreamPvj`. Both are `7ec9d0`, but the name now has two labels, so
the build treats it as contested. `RwStreamRead` is compiled from `bastream.c`, so its asm label is defined by the linker
script, and the map shows it as `_Z12RwStreamReadP8RwStreamPvj = (__placed_f7ec9d0 + 0x0)`. `try-func.py`'s `MAP_LINE` only
reads a name that ends its line, so it doesn't see that label and names the address from the label before it.

**Try:** write the label the other files have in the alias by hand, then check that `build.py` still ends in `matches`. That's
what `CollisionPlugin.csv` (#18) has. Reading the script's assignments from the map would fix it for good.
