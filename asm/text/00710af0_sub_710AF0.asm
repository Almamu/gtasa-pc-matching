.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern unk_8d5244:byte
extern unk_8d5248:byte
extern unk_8d524c:byte
public _sub_710AF0
public loc_710b01
.text segment byte public use32 'CODE'
_sub_710AF0:
mov eax, dword ptr [esp + 4]
sub esp, 0Ch
test eax, eax
jne short loc_710b01
xor al, al
add esp, 0Ch
ret
loc_710b01:
mov eax, dword ptr [eax + 4]
mov ecx, dword ptr [eax + 030h]
add eax, 030h
db 089h,04Ch,024h,00h ; mov dword ptr [esp], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 4], edx
mov eax, dword ptr [eax + 8]
db 08Dh,04Ch,024h,00h ; lea ecx, [esp]
mov dword ptr [esp + 8], eax
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esp + 8]
db 08Bh,04Ch,024h,00h ; mov ecx, dword ptr [esp]
mov edx, dword ptr [esp + 4]
mov dword ptr ds:[unk_8d524c], eax
mov dword ptr ds:[unk_8d5244], ecx
mov dword ptr ds:[unk_8d5248], edx
mov al, 1
add esp, 0Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
