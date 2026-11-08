# A return test followed by an if-else puts one case's block out of line

Family: flow

**Symptom:** the original tests `cmp esi, 2; je <far>; cmp esi, 3; jne <return>; mov [index], 2` and falls into the shared
code, with the `mov [index], 1` block placed near the end of the function and jumping back. An `if / else if / else return`
chain or a `switch` gives both assignments inline (or `sub eax, 2; je; dec eax; jne`), and Android's ternary gives
`setne al; inc eax`. Seen in `CTrain::OpenDoor` (`6f6370`, #284), which picks the door's frame from `DoorID`.

**Try:** test for the return first and then assign in an if-else:
`if (DoorID != FRONT_LEFT_DOOR && DoorID != FRONT_RIGHT_DOOR) return; if (DoorID == FRONT_LEFT_DOOR) index = TRAIN_DOORLHS;
else index = TRAIN_DOORRHS;`. cl threads the first test's `je` straight to the left door's block, which it then lays out
after the rest. Writing the else first (`if (DoorID == FRONT_RIGHT_DOOR)`) or a default-then-override doesn't match.
