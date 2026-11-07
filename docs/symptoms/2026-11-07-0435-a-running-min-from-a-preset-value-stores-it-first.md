# A running minimum from a preset value stores the preset first

Family: floats

**Symptom:** the original stores constants to stack slots at the top of a block (`mov [esp+4], 1.0f`, `mov [esp], 100.0f`),
and each later minimum loads the constant, not the slot (`fld [100.0f]` / `fcomp st(1)` / `test ah, 5` / `jnp`), then
either stores the new value or just pops it. Ours, with Android's `Dist = CMaths::Min(DistToLine(...), 100.0f)` in
`CWeather::UpdateInTunnelness` (#87), compares the other way and stores the 100.0f in the branch.

**Try:** set the variables first and take the minimum against them: `RequestedInTunnelness = 1.0f; float DistFromTheLight =
100.0f;` ... `DistFromTheLight = CMaths::Min(DistFromTheLight, CCollision::DistToLine(...));` and
`RequestedInTunnelness = CMaths::Min(RequestedInTunnelness, DistFromTheLight / 100.0f);`. `cl` propagates the constant into
the compare, and the branch that keeps it needs no store. `CMaths::Min(100.0f, x)` gets the compare's order right but still
stores 100.0f in a branch.
