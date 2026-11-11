# Parentheses round a header getter's division

Family: floats

**Symptom:** a function that inlines small packed-coordinate getters (`return iX / 4.0f;`) is a few bytes off in many
places at once, each time an integer copy or load scheduled on the other side of an x87 load or store, and nothing in the
function itself moves it.

**Try:** brackets round the getter's whole return expression, `return (iX / 4.0f);`. In setpieces.h this matched
`CSetPiece::Update` (499a80, eight swapped pairs, 45 bytes); in pathfind.h `CCarPathLink::GetCoorsX/Y` with
`return (CoorsX / 8.0f);` matched `CAutoPilot::ModifySpeed` (41b980) and `CCarCtrl::SteerAICarWithPhysicsFollowPath_Racing`
(435830, then down to 145 bytes), and let `CCarCtrl::DealWithBend_Racing` (428040) match without the FAKEMATCH
brackets it needed round its own `GetCoorsX()` call. Both full builds kept matching. Two more headers since: train.h's
`CTrainNode::GetCoorsX/Y/Z` (`return (CoorX / 8.0f);`) matched `CTrain::FindCoorsFromPositionOnTrack` (6f59e0, 147
bytes, Android's text), and cargen.h's `CCarGenerator::GetX/Y/Z` matched `CCarGenerator::CheckForBlockage` (6f32e0) and
let `CheckIfWithinRangeOfAnyPlayers` (6f2f40) drop the written-out, bracketed coordinates it needed. The parentheses greedy can't see
inside headers: try each getter by hand (a small header variant runner is in
`/home/owner/.cache/gtasa-pc/helpers/nctl1/`).
