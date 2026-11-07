# A divide and a multiply by constants kept apart by a statement

Family: floats

**Symptom:** the original multiplies by `1/1000` and then by `100` (two `fmul`s), where `x / 1000.0f * 100.0f` in one
expression compiles to one `fmul` by the folded constant (`CMenuManager::SaveStatsToFile`).

**Try:** the division in the local's initialisation and the multiply in the next statement:
`float perc_value = atoi(StatsString) / 1000.0f; perc_value = CMaths::Min(perc_value * 100.0f, 100.0f);` matched. See also
`*a-statement-break-stops-constants-folding*`.
