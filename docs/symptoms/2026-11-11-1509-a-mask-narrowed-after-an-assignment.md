# A mask narrowed after an assignment

Family: order

**Symptom:** the original tests a masked value as `and eax, 3; test al, al`, where `(rand() & 3) == 0` gives
`test al, 3`. Casts of the call or of the masked value (bool, int8, uint8, uint16, unsigned), `!`, `% 4` (signed or
unsigned), `== false`, inline helpers returning a narrow type, a mask held in a local and a narrow local assigned in the
condition all give `test al, 3`, `and al, 3` with a store, or the signed remainder's sequence
(`CAutomobile::VehicleDamage`, 6a7650, the front bumper's 1-in-4 bonnet test).

**Try:** assign the masked value to an int and cast the assignment: `(uint8)(nRand = CGeneral::GetRandomNumber() & 3)
== 0`, with `int32 nRand;` declared and not used otherwise. cl then keeps the int `and` and tests the byte. It's a
FAKEMATCH (#1689): the new valued local also changed the locals count, which turned the x terms of two dot products
round, and four `int nPadN = 0; nPadN++;` pads turned them back.
