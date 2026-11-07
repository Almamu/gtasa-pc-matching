# Stores in reverse order are a chained assignment

Family: order

**Symptom:** a zero goes to `+0x4c`, `+0x48`, `+0x44`, the last member first, and the flag read before it stays in `al` through
the stores. In `CHeli::BlowUpCar` Android has `m_vecMoveSpeed = CVector(0.0f, 0.0f, 0.0f)`, which builds a temporary, and three
assignments in order store `x` first and lose `al`. In `CBoat::CBoat`, `m_fxSysProp[1]` is stored before `m_fxSysProp[0]`.

**Try:** `m_vecMoveSpeed.x = m_vecMoveSpeed.y = m_vecMoveSpeed.z = 0.0f;`, and `m_fxSysProp[0] = m_fxSysProp[1] = NULL;`.
