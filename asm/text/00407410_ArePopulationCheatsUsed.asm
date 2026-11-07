.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern unk_969157:byte
extern unk_969158:byte
extern unk_969159:byte
extern unk_96915a:byte
extern unk_96915c:byte
extern unk_96915d:byte
extern unk_969176:byte
extern unk_96917b:byte
public _ZN6CCheat23IsPopulationCheatActiveEv
public loc_40745b
.text segment byte public use32 'CODE'
_ZN6CCheat23IsPopulationCheatActiveEv:
mov al, byte ptr ds:[unk_969157]
test al, al
jne short loc_40745b
mov al, byte ptr ds:[unk_969158]
test al, al
jne short loc_40745b
mov al, byte ptr ds:[unk_969159]
test al, al
jne short loc_40745b
mov al, byte ptr ds:[unk_96915a]
test al, al
jne short loc_40745b
mov al, byte ptr ds:[unk_96915c]
test al, al
jne short loc_40745b
mov al, byte ptr ds:[unk_96915d]
test al, al
jne short loc_40745b
mov al, byte ptr ds:[unk_969176]
test al, al
jne short loc_40745b
mov al, byte ptr ds:[unk_96917b]
test al, al
jne short loc_40745b
xor al, al
ret
loc_40745b:
mov al, 1
ret
db 090h,090h
.text ends
end
