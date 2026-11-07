.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
public CEntity__isBreakable?
public _ZN6CGlass13IsObjectGlassEP7CEntity
public loc_46a783
public loc_46a786
public loc_46a79d
.text segment byte public use32 'CODE'
CEntity__isBreakable?:
_ZN6CGlass13IsObjectGlassEP7CEntity:
mov eax, dword ptr [esp + 4]
mov cl, byte ptr [eax + 036h]
and cl, 7
cmp cl, 4
jne short loc_46a783
movsx edx, word ptr [eax + 022h]
mov ecx, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [ecx]
call dword ptr [eax + 4]
test eax, eax
jne short loc_46a786
loc_46a783:
xor al, al
ret
loc_46a786:
mov ax, word ptr [eax + 012h]
and ax, 07800h
cmp ax, 02000h
je short loc_46a79d
cmp ax, 02800h
je short loc_46a79d
xor eax, eax
ret
loc_46a79d:
mov eax, 1
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
