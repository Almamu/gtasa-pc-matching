.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CVector9NormaliseEv:near
extern unk_85aae4:byte
public sub_4ace80
public loc_4acee6
.text segment byte public use32 'CODE'
sub_4ace80:
sub esp, 0Ch
mov eax, dword ptr [esp + 010h]
add ecx, 018h
mov edx, dword ptr [ecx]
push esi
mov esi, dword ptr [eax + 014h]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 0Ch], ecx
lea ecx, [esp + 4]
add esi, 010h
mov dword ptr [esp + 4], edx
mov dword ptr [esp + 8], eax
mov dword ptr [esp + 0Ch], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 8]
fmul dword ptr [esi + 4]
fld dword ptr [esp + 0Ch]
fmul dword ptr [esi + 8]
faddp st(1), st(0)
fld dword ptr [esp + 4]
fmul dword ptr [esi]
pop esi
faddp st(1), st(0)
fchs
fcomp dword ptr ds:[unk_85aae4]
fnstsw ax
test ah, 041h
jne short loc_4acee6
mov al, 1
add esp, 0Ch
ret 4
loc_4acee6:
xor al, al
add esp, 0Ch
ret 4
db 090h,090h
.text ends
end
