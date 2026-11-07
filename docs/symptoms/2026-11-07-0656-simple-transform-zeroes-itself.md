# CSimpleTransform's default constructor zeroes it

Family: classes

**Symptom:** a CSimpleTransform local has its four floats cleared before use (CEntity::GetIsBoundingBoxOnScreen), but CPlaceable's
constructor, written with SetTranslate and SetHeading on top of a zeroing constructor, grows from 0x20 to 0x26 bytes and the link stops
with "cannot move location counter backwards".

**Try:** let the constructor zero it and leave only `m_pMat = NULL` in CPlaceable's body, which gives the original's bytes in both.
