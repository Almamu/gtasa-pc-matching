# Zeroing a vector's components leaves no temporary

Family: locals

**Symptom:** the original stores three immediate zeros straight into a local `CVector` (`[esp+1c]`, `[esp+24]`, `[esp+20]`,
x then z then y), where `vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f)` builds a temporary, copies it through registers and makes
the frame 4 bytes bigger, which moves every slot after it (`CProjectileInfo::AddProjectile`'s bomb and flare cases).
Three separate `vecMoveSpeed.x = 0.0f;` statements leave no temporary but store in another order.

**Try:** one chained assignment, `vecMoveSpeed.x = vecMoveSpeed.y = vecMoveSpeed.z = 0.0f;`, which gave the frame, the x, z, y
order and the match. The same function's `Update` still goes through a temporary for `pProj->m_vecMoveSpeed = CVector(0,0,0)`,
so the original had both forms.
