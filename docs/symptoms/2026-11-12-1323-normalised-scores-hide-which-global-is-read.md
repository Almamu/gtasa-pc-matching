# Normalised instruction counts hide which global an instruction reads

Family: tools

**Symptom:** a variant scores closer by nd.py's normalised count but try-func reports a data problem
(`m_VectorToSun went to b7ca4c before, and to b7ca54 here`): the normalisation replaces relocated constants, so working
out DisplacementY before DisplacementX in CShadows::StoreShadowForPole (70c750) looked 4 instructions closer while it read
the sun vector's y where the original reads x. Likewise an accessor that drops a null test the original has
(`m_pMat->GetTranslate()` for `GetPosition()` in CTaskComplexSmartFleePoint::ControlSubTask) can score closer because the
registers around it happen to line up.

**Try:** count try-func's `went to ... here` lines into the score (`helpers/gp3a/sv.py` adds one per line), and read the
diff of any winner before keeping it.
