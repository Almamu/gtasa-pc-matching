# A constant times an inline division by a constant is folded

Family: floats

**Symptom:** the original has `fld ms_fTimeStep / fmul 0.02 / fld 0.5 / fmul st(0), st(1)`, keeping
`GetTimeStepInSeconds()` on the FP stack for a later use, and yours multiplies `ms_fTimeStep` by one constant. In
`CBirds::Update` (`712330`, #301), `CMaths::Min(1.0f, 0.5f * CTimer::GetTimeStepInSeconds())` (`ms_fTimeStep / 50.0f`)
folded `0.5f` and `1/50` together, whichever side `0.5f` was on.

**Try:** a `float` local for `GetTimeStepInSeconds()`, used only in the `Min`, stops the fold, and the second use
(`Coors += Speed * CTimer::GetTimeStepInSeconds()`, left as a call) then shares the value on the stack. Using the local
there too spills one more product of the `CVector` to memory than the original does. Marked FAKEMATCH (#691).
