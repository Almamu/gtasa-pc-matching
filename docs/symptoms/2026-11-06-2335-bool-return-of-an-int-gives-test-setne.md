# A bool returned from an int or pointer: test/setne, and != 0 gives neg/sbb/neg

Family: order

**Symptom:** a `bool` function ends in `test eax, eax; setne al; ret`, and ours ends in `neg eax; sbb eax, eax; neg eax; ret`.

**Try:** drop the comparison and let the implicit conversion do it. `return fseek(fp, offset, origin) != 0;` gives the
`neg`, and `return fseek(fp, offset, origin);` gives the `setne`. Seen in `CFileMgr::Seek` (`538990`) and, for a pointer,
`CFileMgr::ReadLine` (`5389b0`), `return fgets(pLine, maxLen, fp);`.
