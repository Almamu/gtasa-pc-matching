# Wrapping a draft in `#ifdef` can break a function that inlines it

Family: calls

**Symptom:** a function that matched stops matching once another one goes under `#ifdef NONMATCHING`, with a call where it had inline
code. `CTaskSimpleHoldEntity::FinishAnimHoldEntityCB` (`691740`) inlines `PlayAnim`, and lost it, 73 bytes off. A second function
in the file failed with it, as both shared a constant the first one no longer reached the same way.

**Try:** run `try-func.py` on the file after wrapping, and leave out of the `#ifdef` any draft that something accepted inlines. It
isn't linked either way.
