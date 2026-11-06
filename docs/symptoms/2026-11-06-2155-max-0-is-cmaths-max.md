# max_0 looks like CMaths::Max

Family: calls

**Symptom:** `try-func.py` says `?Max@CMaths@@SAMMM@Z went to max_0`, with the bytes right. `CMaths::Max(0.0f, (-DotPr - 0.5f) * 2.0f)`
isn't inlined, and the call lands on `max_0` (`420800`, under `Game/Control/carai.cpp`), which 36 asm files name. The name check is
case sensitive and `max_0` has neither `Max` nor `CMaths` in it.

**Try:** **unconfirmed**, as the function was left as a draft for another reason: a second label at that address with Android's
name (`_ZN6CMaths3MaxEff`), which leaves those files alone. In a draft, alias it by hand as `?Max@CMaths@@SAMMM@Z,_max_0`, with the
underscore, as the label has one.
