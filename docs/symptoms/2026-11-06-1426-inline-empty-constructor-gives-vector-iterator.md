# An inline empty constructor still gets the vector iterators

Family: classes

**Symptom:** a constructor or destructor calls `__vector_constructor`/`__vector_destructor` with `_ZN5CRGBAC2Ev` and
`_ZN5CRGBAD2Ev`, out-of-line functions that are a bare `ret`, for an array member (`CHudColours::value`).

**Try:** Android's inline `CRGBA() {}` and `~CRGBA() {}` are enough: `cl` passes copies of them to `eh vector constructor
iterator` (`??_L`) and `eh vector destructor iterator` (`??_M`), and `try-func.py` aliases all four to the asm's labels.
`CHudColours::CHudColours` and `~CHudColours` matched that way, with no need to declare them out of line.
