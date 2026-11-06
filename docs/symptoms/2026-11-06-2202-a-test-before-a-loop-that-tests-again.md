# A count tested twice before its loop

Family: flow

**Symptom:** the original tests a loop's count twice in a row: `test eax, eax`, `je` to the end, then the loop's own
`xor edi, edi`, `test eax, eax`, `jbe` to the end. cl folds Android's plain `for (j = 0; j < curNode->numOutputs; j++)`
into the second test alone. Seen in `PipelineTopSort` (`8067b0`), whose SDK object (48 build 9044) has the game's bytes.

**Try:** an explicit `if (curNode->numOutputs != 0)` around the `for` gives both tests with cl 13 too (#373).
