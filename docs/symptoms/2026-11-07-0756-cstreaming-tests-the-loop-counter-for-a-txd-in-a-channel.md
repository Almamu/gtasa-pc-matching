# CStreaming tests its loop counter where it means the model

Family: game

**Symptom:** `sub_409a90`, which says whether a txd is used by a requested model, has `cmp esi, offset unk_8f8378` and
`cmp esi, offset unk_8fd198` in the loop over the two channels' `currentLoading`, where it needs the model's index.

`esi` walks `ms_channel[1].currentLoading`, and those two addresses are 20000 and 25000 entries past its start: the range of
txds. cl has turned a comparison of the loop's counter into pointers, so the source compares `i`, not `index`, with
`RESOURCE_ID_TXD` and `RESOURCE_ID_COL`. As `i` is under 16 that's never true, so a parent txd in a channel never counts, unlike
one in the request list.

**Try:** when an address in a comparison is close to an array the loop walks, work out how many entries past it it is. That's the
number the source compared with.
