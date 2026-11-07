.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN19CPedGroupMembership12RemoveMemberEi:near
extern _ZN10CPedGroups20ScriptReferenceIndexE:byte
extern sub_5f7350:near
extern unk_c098e0:byte
extern unk_c09928:byte
extern unk_c0afc8:byte
public _ZN10CPedGroups4InitEv
public loc_5fb8d0
public loc_5fb8e6
public loc_5fb8f4
public loc_5fb90c
.text segment byte public use32 'CODE'
_ZN10CPedGroups4InitEv:
push ebx
push ebp
push esi
push edi
xor ebx, ebx
mov edi, offset unk_c09928
jmp short loc_5fb8d0
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5fb8d0:
mov al, byte ptr [ebx + unk_c098e0]
test al, al
je short loc_5fb90c
mov byte ptr [ebx + unk_c098e0], 0
xor esi, esi
lea ebp, [edi + 4]
loc_5fb8e6:
cmp dword ptr [ebp], 0
je short loc_5fb8f4
push esi
mov ecx, edi
call near ptr _ZN19CPedGroupMembership12RemoveMemberEi
loc_5fb8f4:
inc esi
add ebp, 4
cmp esi, 8
jl short loc_5fb8e6
lea ecx, [edi + 028h]
call near ptr sub_5f7350
mov byte ptr [edi + 02C8h], 0
loc_5fb90c:
mov word ptr [ebx*2 + _ZN10CPedGroups20ScriptReferenceIndexE], 1
add edi, 02D4h
inc ebx
cmp edi, offset unk_c0afc8
jl short loc_5fb8d0
pop edi
pop esi
pop ebp
pop ebx
ret
db 090h,090h,090h,090h,090h,090h
.text ends
end
