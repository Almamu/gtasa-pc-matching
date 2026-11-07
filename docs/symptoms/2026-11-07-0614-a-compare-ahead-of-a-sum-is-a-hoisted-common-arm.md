# A compare ahead of unrelated arithmetic is a hoisted common arm

Family: order

**Symptom:** `fld r; fcomp 0.0` comes first, the sum and `fsqrt` it has nothing to do with come after, with `fnstsw`, `test ah, 5` mixed
into them, and the jump (`jnp`) comes after the `fdivr`, with the result on the x87 stack across it.

**Try:** both arms of the `if` doing that work, so that cl moves the common part above the branch but keeps the compare first:

```cpp
if (emissionInfo->radius < 0.0f)
{
    scale = 1.0 / sqrt(randX * randX + randY * randY + randZ * randZ);
}
else
{
    scale = 1.0 / sqrt(randX * randX + randY * randY + randZ * randZ);
    scale = (0.0f + (rand() % 10000) * 0.0001f) * scale;
}
```

`scale = ...; if (radius >= 0.0f) scale *= ...;` computes the sum first and tests after, with `test ah, 1`. Seen in
`FxEmitter_c::CreateParticle`.
