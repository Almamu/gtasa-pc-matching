# A case that repeats the default gets its table slot in value order only with its own return

Family: flow

**Symptom:** a switch with a byte index table in front of its jump table, where the run of unused values goes to a middle slot
of the original's table (`00 01 02 03 04 04 ... 05 06`), and ours puts them in the last slot (`00 01 02 03 09 09 ... 04 05`).
Both slots' targets are the default's block. `CClothes::GetTextureDependency` did this, with nine tattoo values.

**Try:** list those values as cases with a `return` of their own, even though it's the default's: `case ...TATTOOS9: return
CLOTHES_MAX_MODELS; default: return CLOTHES_MAX_MODELS;`. The two returns merge into one block. Writing the cases on `default:`,
or as `break` with the `return` after the switch, leaves the slot last.
