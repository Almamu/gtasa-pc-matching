.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN9CTxdStore11ms_pTxdPoolE:byte
public _ZN9CTxdStore16GetParentTxdSlotEi
public loc_40838a
.text segment byte public use32 'CODE'
_ZN9CTxdStore16GetParentTxdSlotEi:
mov ecx, dword ptr ds:[_ZN9CTxdStore11ms_pTxdPoolE]
mov edx, dword ptr [ecx + 4]
mov eax, dword ptr [esp + 4]
cmp byte ptr [edx + eax*1], 0
jns short loc_40838a
xor eax, eax
movsx eax, word ptr [eax + 6]
ret
loc_40838a:
mov ecx, dword ptr [ecx]
lea eax, [eax + eax*2]
lea eax, [ecx + eax*4]
movsx eax, word ptr [eax + 6]
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
