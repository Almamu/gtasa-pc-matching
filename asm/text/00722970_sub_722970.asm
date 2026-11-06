.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern unk_8595ec:byte
extern unk_c7f15c:byte
extern unk_c7f174:byte
extern unk_c7f85c:byte
public sub_722970
public loc_722980
public loc_722990
.text segment byte public use32 'CODE'
sub_722970:
mov edx, dword ptr [esp + 4]
xor ecx, ecx
mov eax, offset unk_c7f15c
jmp short loc_722980
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_722980:
cmp dword ptr [eax], edx
je short loc_722990
add eax, 038h
inc ecx
cmp eax, offset unk_c7f85c
jl short loc_722980
ret
loc_722990:
fld dword ptr [esp + 8]
imul ecx, ecx, 038h
fmul dword ptr ds:[unk_8595ec]
fld st(0)
fcos
add ecx, offset unk_c7f174
fstp dword ptr [ecx]
fsin
fstp dword ptr [ecx + 4]
jmp near ptr _ZN7CVector9NormaliseEv
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
