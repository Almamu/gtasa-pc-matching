# A call nested in an argument is made after the other arguments are pushed

Family: order

**Symptom:** the original makes a call and then pushes all of the next call's arguments, while ours pushes most of them
first and makes the call in the middle. `C_PcSave::PopulateSlotInfo` (`619140`) calls `CText::Get("FEC_SLC")`, then pushes
`InsertNumberInString`'s eight arguments.

**Try:** Android's `InsertNumberInString(TheText.Get("FEC_SLC"), SlotIndex + 1, -1, ..., name)` pushes `name`, the five
`-1`s and `SlotIndex + 1`, and only then calls `Get` for the first argument. A local set from the call on the line before
matches (FAKEMATCH #568), and the natural form is still to be found.
