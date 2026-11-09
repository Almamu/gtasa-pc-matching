# A Min of a magnitude, evaluated twice, with the constant first

Family: calls

**Symptom:** the original calls `CVector::Magnitude` (`4082c0`), compares it with `fcomp [0.1]; test ah, 41h; jne`,
loads `0.1` on one side and calls `Magnitude` again on the other, where `CMaths::Min(m_vecMoveSpeed.Magnitude(), 0.1f)`
(Android's) pushes both and calls the out-of-line Min. Seen in `CQuadBike::ProcessAI` (`6ce460`, #280), both lean blocks.

**Try:** the `MIN` macro with the constant first, `MIN(0.1f, m_vecMoveSpeed.Magnitude())`: the macro evaluates the call
twice, and `0.1f < x` is the `test ah, 41h` form. In the same function the in-air (`nNoOfContactWheels == 0`) case came
first in the asm where Android tests the wheels first: write the if/else the other way round.
