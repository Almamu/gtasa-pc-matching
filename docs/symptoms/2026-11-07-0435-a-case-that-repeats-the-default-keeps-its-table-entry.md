# A case that repeats the default keeps its table entry

Family: flow

**Symptom:** the original's jump table starts at 0 (`cmp eax, 4` / `ja default` / `jmp [eax*4 + table]`, five entries,
the first going to the default's block), where ours has `dec eax` / `cmp eax, 3` and a four-entry table.
`CWeather::FindWeatherTypesList` (0x72a520, #87) and its inlined copies in `ForecastWeather` and
`SetWeatherToAppropriateTypeNow`; Android has cases 1 to 4 and a `default:`.

**Try:** a case for 0 with its own `return`, before a `default:` that returns the same: `case WEATHER_REGION_DEFAULT: return
WeatherTypesListDefault; default: return WeatherTypesListDefault;`. `case WEATHER_REGION_DEFAULT: default:` on one body is
dropped from the table like no case at all. The opposite of `*a-case-the-default-covers-makes-a-jump-table*`, where an
extra case turned compares into a table.
