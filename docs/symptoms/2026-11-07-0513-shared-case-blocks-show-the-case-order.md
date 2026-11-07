# Case blocks two switches share show the case order

Family: flow

**Symptom:** two switches on the same kind of value (`DrawControllerBound`'s on-foot and in-car tables of `CONT_*` actions,
each setting `OptionToDisplay`) have their case blocks in another order than Android's, and identical blocks (`mov esi, -1`,
`mov esi, 0x2f`) are shared between the two.

**Try:** order the cases by where the original's blocks are: blocks come in the order their first case appears in the source,
and a block both switches have sits with the switch laid out first, so its position says where it is in that one. Both of
`DrawControllerBound`'s switches matched with one order for both (`CONVERSATION_YES` and the group controls before the
movement, the look actions before the turret ones), which isn't Android's.
