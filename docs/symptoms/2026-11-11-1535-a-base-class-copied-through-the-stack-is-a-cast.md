# A base class copied through the stack is a cast to it

Family: classes

**Symptom:** a derived object's base part is assigned to a member of the base's type, and the original copies it twice
with `rep movsd`: into a stack slot the base's size first, and from there to the member. A plain assignment
(`m_bounds = r_colModel;`) copies once, straight across. Seen in `CColAccel::addCacheCol` (`5b2c20`, #710), where a
`CBoundingBox bounds = r_colModel;` local had matched.

**Try:** the cast to the base by value, `m_bounds = (CBoundingBox)r_colModel;`, which makes the temporary. It's what
Android's source has now, and it matched.
