# A switch with no default leaves its variable unset, and the asm reads whatever slot cl picks

Family: game

**Symptom:** a switch that sets a local in each case has, on its default path, a load from an unrelated stack slot
(an argument the function still uses), as if the local were set from it. Seen in `CVehicle::ProcessOpenDoor`
(`6d56c0`, #22): the door switch's default is `mov edi, [esp+24h]`, `fCurrTime`'s slot, and the anim switch's
`JUMPOUT` and `CLOSE_DOOR_ROLLING` cases compare `fCurrTime` with slots nothing wrote on the path where the vehicle's
anim group isn't in their list.

**Try:** leave the variable unset there: no `default:` in the door switch (Android's sets `FRONT_LEFT_DOOR`), and the
door times set only in the group switch's cases. cl gives exactly those loads. The function matched that way, with
the door cases written left front, left rear, right front, right rear: the blocks come out in source order, and the
jump table doesn't say which order that was.
