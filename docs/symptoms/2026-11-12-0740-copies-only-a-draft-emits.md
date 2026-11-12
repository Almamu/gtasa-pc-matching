# Copies only a draft emits

Family: tools

**Symptom:** an untried getter or setter sits in a file's run of copies and the file's object doesn't define anything
with its bytes, but the same file's object from `build.py --nonmatching` (`build/src-nonmatching/*.obj`) does: the only
code that uses it is a draft inside `#ifdef NONMATCHING`. Seen in script13.cpp (`479d30`-`479d70`, from
`ProcessCommands2500To2599`), script11.cpp (`470070`, `4700b0`-`4700d0`, `470130`), script9.cpp (`492e10`-`492f80`),
script6.cpp, script7.cpp, Events.cpp (`4abb80`, from `CEventDamage::ComputeDamageAnim`), player.cpp (`56da50`, from
`CPlayerInfo::Process`) and carai.cpp (`41bd20`-`41bf50`, `41ca40`, `41cc30`, from `CCarAI::UpdateCarAI`).

**Try:** run the order alignment / unique-bytes sweep over the `--nonmatching` objects too
(`/home/owner/.cache/gtasa-pc/helpers/nunt5/`, `OBJDIR=build/src-nonmatching`), then take the draft out of `#ifdef
NONMATCHING` (it stays recorded as a draft, so its asm is still what's linked) and accept the copies. Run `try-func.py` on
the whole unit first: in all eight files every matched function stayed matched with the draft compiled. carai.cpp's draft
also needed its draft-only declarations un-gated in two headers (`carai.h`, `TaskBasic.h`'s `CTaskComplexSequence::Contains`
inline); the full build still matched, so declarations used only by a compiled draft didn't move the count-fragile
functions this time. A copy two drafts emit (`CTaskComplexEnterCar::GetTargetVehicle`, script11.cpp and player.cpp) is the
first file's: the later one's slot holds something else with the same bytes.
