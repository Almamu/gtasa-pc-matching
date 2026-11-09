# Two factors of a product in two statements

Family: floats

**Symptom:** a product of an expression, a literal and a float global multiplies by the global first and the literal
second (`fmul [global]; fmul [__real]`), where the original has the literal first, and the tools report the two constants'
data as swapped. `MIN(1.0f, CMaths::Abs(fSpeed)) * 0.75f * fSkiddingFactor` in `CAEVehicleAudioEntity`'s
`GetVehicleDriveWheelSkidValue` and `GetVehicleNonDriveWheelSkidValue` (`4f5f30`, `4f6000`, #137); with the global first
in the source it came out the same.

**Try:** two statements, `fRatio = MIN(1.0f, CMaths::Abs(fSpeed)) * 0.75f; fRatio *= fSkiddingFactor;`, matched both. In
the same function `(x - 0.4f) / 0.6f * 0.75f` folds into one `fmul`, and `fRatio = (x - 0.4f) / 0.6f; fRatio *= 0.75f;`
keeps the original's `fmul [1/0.6]; fmul [0.75]`.
