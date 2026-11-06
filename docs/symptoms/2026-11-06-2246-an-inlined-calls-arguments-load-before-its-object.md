# An inlined call's arguments can load before its object

Family: order

**Symptom:** the global holding an object is loaded after an argument of an inlined member function, or the two the other way
round.

**Try:** A local for the index moves it. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. With `int get(int i,
int k) { return cell[i] + k; }` on `extern Tab *tab`, `tab->get(ga, gb)` loads `ga` and then `tab`, and `int i = ga; int k =
gb; return tab->get(i, k);` loads `tab` and then `ga`, with the two locals in either order. It depends on the shape, though:
`tab->put(ra->w, rb->x)`, whose arguments need a pointer loaded first, gives the same bytes with locals, in either order, and
loads `tab` last.
