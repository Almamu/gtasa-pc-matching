# An else arm laid out after a later switch's default

Family: flow

**Symptom:** the last arm of an `if` / `else if` / `else` chain (`mov ebx, 2 / jmp join`) sits after the default case of a
`switch` further down, between it and the other cases, and the arm before it falls into the join. Yours keeps it in line
and jumps over it from the arm before. Seen in `CBirds::Update` (`712330`, #301), where Android's middle arm also caps a
count: `else if (WeatherRegion == DESERT) { Type = VULTURE; Num = MIN(Num, 3 - NumberOfBirds); } else Type = PIGEON;`.

**Try:** move the extra statement out of the chain, so that each arm only sets the variable, and test it after:
`if (Type == VULTURE) Num = MIN(...)`. `cl` threads the test into the vulture arm, and the bytes and layout matched. Setting
`Type = PIGEON` before the chain, and nesting the desert test inside the `else`, didn't.
