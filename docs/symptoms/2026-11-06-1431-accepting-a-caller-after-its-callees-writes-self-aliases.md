# Accepting a caller after its callees writes aliases to themselves

Family: tools

**Symptom:** after `--accept`ing `PipelineConstructor` and the other callbacks, then linking, then accepting
`PipelinePluginAttach` (which takes their addresses), `build.py` fails with `gta_sa.ld:<line>: syntax error`. The accept wrote
rows like `?PipelineConstructor@@YAPAXPAXHH@Z,_?PipelineConstructor@@YAPAXPAXHH@Z` to `config/aliases/` and
`_?PipelineConstructor@@YAPAXPAXHH@Z,__placed_f72fb50,0` to `config/labels/`: the map now names the address after the compiled
function, and the tool took that, with an underscore in front, for the asm's label.

**Try:** delete those rows by hand (a function compiled in the same build needs neither), and `build.py` matches. Accepting
the caller before linking the callees in, or all of them in one go, may avoid it, but that's untested.
