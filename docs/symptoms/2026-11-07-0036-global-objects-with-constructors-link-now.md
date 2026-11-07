# Global objects with constructors link now

Family: tools

**Symptom:** a symptom or a comment says a global with a constructor, or an array of them, has to stay declared, because its dynamic
initialiser fails the link with `_TEXT_HA overlaps .bss` or an undefined reference from `.text$yd`.

**Try:** define it, as the build now sets `.CRT$XCU`, `.text$yc` and `.text$yd` aside like the rest of what's compiled and not placed.
The asm's initialisers are the ones that run. Tried with an array and a `static` of a class with a constructor and destructor: the
exact executable, and the non-matching build links.
