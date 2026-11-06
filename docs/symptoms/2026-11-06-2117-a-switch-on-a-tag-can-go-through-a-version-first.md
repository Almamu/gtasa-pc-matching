# A switch on a tag can go through a version number first

Family: flow

**Symptom:** a function picks a loader by a four-character tag, and the original compares the tag against all but one value
for a number, `sete`s the last into 1 or 0, then counts that down with `dec eax / je` to each call:

```
cmp eax, 0324C4F43h / je ...      ; "COL2": 2
cmp eax, 0334C4F43h / je ...      ; "COL3": 3
xor ecx, ecx / cmp eax, 04C4C4F43h / sete cl   ; "COLL": 1, anything else 0
dec eax / je ... / dec eax / je ... / dec eax / je ...
```

`ClumpCollisionStreamRead` (`41b1d0`, #18) is like this, where Android has one switch on the tag that calls each loader.

**Try:** two switches, the first setting a version from the tag and the second calling by it, as Android's
`CFileLoader::LoadCollisionFile` does with its `iCollType`. Here it's 1 for `COLL`, 2 and 3, with 0 for an unknown tag, which
goes to the `default` of the second. That matched first time.
