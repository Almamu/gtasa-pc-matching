# EH states number objects as they're built

Family: classes

**Symptom:** the `mov [esp + n], state` stores of a function with destructors have other numbers, or there are more or fewer
of them.

**Try:** Count the objects, in order of construction. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. With a
class with a constructor and a destructor, `D a; f();` is state 0 after the constructor and -1 before the destructor. `D a; D
b; f();` goes 0, 1, 0, -1, with the middle two stored as `mov BYTE PTR`. A block doesn't reuse a number: `{ D a; f(); } { D
b; f(); }` goes 0, -1, 1, -1, all whole dwords. A temporary has one if something can throw while it lives: `take(D()); f();`
goes 0, -1, while `make(); f();` destroys the result at once and has none. `use(make())` has state 0 for the argument. A
struct with no destructor adds nothing.
