# Copies an object emits out of the original's order

Family: tools

**Symptom:** an untried slot in a file's run of copies has the bytes of a function the file's object already emits, but the
order alignment (symptom 0644) doesn't name it, because in the object that function sits outside the window between the
two anchors round the slot. `CPostEffects::RasterCreatePostEffects` (`700c90`) is a real function in PostEffects.cpp,
defined far down, yet the original's copy is among the head-run copies; `CEventDamage::SetHitZone` (`653040`) and
`CPointRoute::operator=` (`655e10`) in TaskCollisionResponse.cpp, the CVector2D operators (`677df0`-`677e30`) in
TaskJumpFall.cpp, `CBird`'s constructor (`711eb0`), `~CFollowLeaderOffSets` (`694690`) and seven of streaming.cpp's
(`4071f0`-`407220`, `4081a0`-`4081c0`) were all like this.

**Try:** compare each untried slot with every unaccepted function of the neighbouring objects, ignoring order, and keep
the names that are the only byte match and whose earliest-placed defining object (median matched address) is that file
(`/home/owner/.cache/gtasa-pc/helpers/nunt6/` `sweep3.py`, `sweep6.py` for all objects, `first.py`). Where two candidates
have the same bytes (`CPtrNode::GetPtr` / `CPtrList::GetHeadPtr`, the three `CPool::GetSize`), the object's relative order
still decides which is which. try-func checks the references, so a relocation-masked byte match that calls the wrong
target fails there (`655e10` calls `CPointRoute::From`, as both the copy constructor and `operator=` do; the copy
constructor is already accepted in TaskCar.cpp).
