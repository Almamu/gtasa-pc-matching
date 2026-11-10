.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK19CPedGroupMembership9GetMemberEi:near
extern unk_c09928:byte
extern unk_c0bc08:byte
public _ZN10CPlayerPed24MakePlayerGroupDisappearEv
public loc_60a450
public loc_60a49b
.text segment byte public use32 'CODE'
_ZN10CPlayerPed24MakePlayerGroupDisappearEv:
push esi
push edi
mov edi, ecx
xor esi, esi
jmp short loc_60a450
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
nop
loc_60a450:
mov eax, dword ptr [edi + 0480h]
mov ecx, dword ptr [eax + 038h]
imul ecx, ecx, 02D4h
push esi
add ecx, offset unk_c09928
call near ptr _ZNK19CPedGroupMembership9GetMemberEi
test eax, eax
je short loc_60a49b
cmp byte ptr [eax + 0484h], 2
je short loc_60a49b
and dword ptr [eax + 01Ch], 0FFFFFF7Eh
mov ecx, dword ptr [eax + 0474h]
shr ecx, 0Eh
and cl, 1
mov byte ptr [esi + unk_c0bc08], cl
or dword ptr [eax + 0474h], 04000h
loc_60a49b:
inc esi
cmp esi, 7
jl short loc_60a450
pop edi
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
