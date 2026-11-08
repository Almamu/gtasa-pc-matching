# A class without its own operator delete gets the global one aliased to its label

Family: tools

**Symptom:** after `--accept`, `config/aliases/<unit>.csv` has a row mapping a global function to a class member's label,
such as `??3@YAXPAX@Z,_ZN16CPedIntelligencedlEPv`, and nothing failed: `delete m_pPedIntelligence` in `CPed::~CPed`
(`5e8620`, #23) compiled to a call to the global `operator delete`, which went to the original's call target, and
`try-func.py` recorded that target as the global's alias. From then on every `delete` of anything in that unit links to
`CPedIntelligence::operator delete`.

**Try:** when the original calls a class's `operator new`/`delete` (`_ZN...nwEj`, `_ZN...dlEPv` labels), declare them in
the class (`static void *operator new(size_t); static void operator delete(void *);`), remove the bad row by hand and
`--accept` again: the row becomes `??3CPedIntelligence@@SAXPAX@Z,...`. Read new alias rows for `??2@`/`??3@` and other
global names going to a class's label.
