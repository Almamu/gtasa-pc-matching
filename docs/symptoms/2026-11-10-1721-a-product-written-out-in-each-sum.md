# A product written out in each sum

Family: floats

**Symptom:** the original works out `vecLight * fExtrude` once, `fst`s it into a temporary, copies that through integer
registers into a second slot (`mov edx, [esp+18h] / mov [esp+0c8h], edx`), and then adds a slot to each point. With a
named `CVector vecExtrude = vecLight * fExtrude;` and `vecFar = vecWorld + vecExtrude;`, cl `fstp`s the product straight
into the local, and the function comes out 0x52 bytes smaller. Seen in `sub_70fae0` (#300), in the triangle loop's else branch
and in the edge loop. In the edge loop the product is hoisted out of the loop either way, but the copies aren't.

**Try:** write the product out in each sum: `CVector vecFarA = vecWorldA + vecLight * fExtrude;` and so on. cl reuses
the product, keeps the temporaries' copies, and the instructions match.
