# Assigning erase's result reorders its argument

Family: order

**Symptom:** an out-of-line `vector::erase(iterator)` call whose argument set-up is the same three instructions in another
order: the original has `mov [esp + 18h], esp` / `mov [ecx], eax` / `lea eax, [esp + 18h]`, and cl gave
`mov [ecx], eax` / `lea eax, [esp + 18h]` / `mov [esp + 18h], esp`. Seen in `CPedAttractor::BroadcastArrival` (`5eef80`).
A fresh iterator variable for that loop changed nothing, and a `for` loop inlined the `erase`.

**Try:** `it = v.erase(it); break;`, the usual idiom, though the `break` makes the store dead: it matched.
