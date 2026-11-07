.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPedGroups20ScriptReferenceIndexE:byte
public sub_4810c0
public loc_4810dd
.text segment byte public use32 'CODE'
sub_4810c0:
mov cl, byte ptr [esp + 8]
or eax, 0FFFFFFFFh
cmp cl, 8
jne short loc_4810dd
mov ecx, dword ptr [esp + 4]
movzx eax, word ptr [ecx*2 + _ZN10CPedGroups20ScriptReferenceIndexE]
shl eax, 010h
or eax, ecx
loc_4810dd:
ret
db 090h,090h
.text ends
end
