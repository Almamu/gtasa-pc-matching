# A vtable entry's label has to carry the virtual's name

Family: tools

**Symptom:** every byte of an inline event constructor or `CloneEditable` matches, and `try-func.py` still ends in `DIFFERS`, listing
`86d124: ?GetEventType@CEventPlayerCommandToGroupGather@@UBEHXZ went to CEventPlayerCommandToGroupGather__getId` and nothing else. The
vtable is followed from anything that refers to it, and `__getId` doesn't contain `GetEventType`. The same goes for
`CEventPlayerCommandToGroup__getId`, whose class is really the Attack one.

**Try:** add the Itanium name as a second label, by hand in the asm of that function, before accepting it (`public
_ZNK32CEventPlayerCommandToGroupGather12GetEventTypeEv`, and the label under the old one), then run a full `build.py` so that the
map has it. `sub_`, `dummy_` and `unk_` labels are placeholders and need none, and constructors and destructors aren't checked.
