.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CCheat23IsPopulationCheatActiveEv:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CStreaming11RemoveModelEi:near
extern unk_8e4c00:byte
extern unk_8e4c20:byte
extern unk_8e4cc6:byte
extern unk_8e4cd0:byte
public sub_40b340
public loc_40b357
public loc_40b383
public loc_40b38e
public loc_40b391
.text segment byte public use32 'CODE'
sub_40b340:
cmp dword ptr ds:[unk_8e4c20], -1
je short loc_40b38e
call near ptr _ZN6CCheat23IsPopulationCheatActiveEv
test al, al
jne short loc_40b38e
mov edx, offset unk_8e4c00
loc_40b357:
mov ecx, dword ptr [edx]
test ecx, ecx
jl short loc_40b383
lea eax, [ecx + ecx*4]
shl eax, 2
cmp byte ptr [eax + unk_8e4cd0], 1
jne short loc_40b383
test byte ptr [eax + unk_8e4cc6], 6
jne short loc_40b383
mov eax, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
cmp word ptr [eax + 8], 0
je short loc_40b391
loc_40b383:
add edx, 4
cmp edx, offset unk_8e4c20
jl short loc_40b357
loc_40b38e:
xor al, al
ret
loc_40b391:
push ecx
call near ptr _ZN10CStreaming11RemoveModelEi
add esp, 4
mov al, 1
ret
db 090h,090h,090h
.text ends
end
