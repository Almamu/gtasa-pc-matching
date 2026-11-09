# A search loop's form sets the inline weights of the calls after it

Family: calls

**Symptom:** a tiny inline (`CNodeAddress::operator<`, the implicit constructors behind an array's `` `vector constructor
iterator' ``) is called out of line in the original (`call sub_420980`, `call vector_constructor_403D60`) but inlined by
cl in a function nowhere near a size limit, while other, bigger inlines later in the same function (`FindMaxSteerAngle`)
are inlined in both. In `CCarCtrl::SteerAICarWithPhysicsFollowPath_Racing` (435830, #27) the logging compiler
(docs/decompiling.md#the-logging-compiler) gave operator< `early=38 weighted=45` and the vector constructors `weighted=62`,
under `inlT=74`, with Android's `for (Link = 0; Adjacent[...] != NewNode; Link++) ;` link search before them. Adding code
before or after (dead statements, duplicated blocks) changed no weight: `weighted` follows the call site's estimated
frequency, not the function's size.

**Try:** the loop's form. `Link = 0; while (true) { if (Adjacent[...] == NewNode) break; Link++; }` made every call
after the loop colder (operator< 96 and 77, the vector constructors 123: all called, as in the original) and left
`FindMaxSteerAngle` at 57 (inlined); 0xd28 bytes became 0xcf8 against 0xd10, 206 differing lines 65. The same loop as
`for (Link = 0;; Link++) { if (...) break; }` kept the old weights. When an inline is called out of line in the original,
run the logging compiler on the unit and look at the `weighted` of that call site; then try other forms of the loops and
early returns before it.
