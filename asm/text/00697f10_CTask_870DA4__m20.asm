.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
extern CVector__MagnitudeSqr:near
extern CVector__OperatorMinus:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZNK4CPed7IsAliveEv:near
extern sub_6973b0:near
public CTask_870DA4__m20
public loc_697f5b
public loc_697f8b
public loc_697fa2
public loc_697fe4
public loc_698026
public loc_698029
public loc_698039
public loc_69803c
public loc_698073
public loc_698087
public loc_69809b
public loc_6980ae
.text segment byte public use32 'CODE'
CTask_870DA4__m20:
sub esp, 0Ch
push esi
mov esi, ecx
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push edi
xor edi, edi
call dword ptr [eax + 010h]
cmp eax, 0386h
jg near ptr loc_697fe4
je short loc_697fa2
cmp eax, 0CAh
je short loc_697f5b
cmp eax, 02C0h
jne near ptr loc_6980ae
mov ecx, dword ptr [esp + 018h]
push ecx
push 0386h
mov ecx, esi
call near ptr sub_6973b0
mov edi, eax
pop edi
pop esi
add esp, 0Ch
ret 4
loc_697f5b:
mov eax, dword ptr [esp + 018h]
mov ecx, dword ptr [eax + 058Ch]
test ecx, ecx
je short loc_697f8b
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
je short loc_697f8b
push eax
push 02C0h
mov ecx, esi
call near ptr sub_6973b0
mov edi, eax
pop edi
pop esi
add esp, 0Ch
ret 4
loc_697f8b:
push eax
push 0386h
mov ecx, esi
call near ptr sub_6973b0
mov edi, eax
pop edi
pop esi
add esp, 0Ch
ret 4
loc_697fa2:
mov edi, dword ptr [esp + 018h]
movsx edx, byte ptr [edi + 0718h]
imul edx, edx, 01Ch
mov eax, dword ptr [edx + edi*1 + 05A0h]
push 1
push eax
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ecx, dword ptr [eax]
add esp, 8
cmp ecx, 1
push edi
mov ecx, esi
jne near ptr loc_698073
push 03FCh
call near ptr sub_6973b0
mov edi, eax
pop edi
pop esi
add esp, 0Ch
ret 4
loc_697fe4:
cmp eax, 03FCh
jne near ptr loc_6980ae
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
je near ptr loc_69809b
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je near ptr loc_69809b
lea ecx, [esi + 018h]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
jne near ptr loc_69809b
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_698026
add ecx, 030h
jmp short loc_698029
loc_698026:
lea ecx, [eax + 4]
loc_698029:
mov edi, dword ptr [esp + 018h]
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_698039
add eax, 030h
jmp short loc_69803c
loc_698039:
lea eax, [edi + 4]
loc_69803c:
push ecx
push eax
lea ecx, [esp + 010h]
call near ptr CVector__OperatorMinus
mov eax, dword ptr [esi + 0Ch]
lea ecx, [esp + 8]
mov dword ptr [esp + 010h], 0
mov dword ptr [esp + 018h], eax
call near ptr CVector__MagnitudeSqr
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 018h]
mov ecx, esi
push edi
fcompp
fnstsw ax
test ah, 041h
jne short loc_698087
loc_698073:
push 0516h
call near ptr sub_6973b0
mov edi, eax
pop edi
pop esi
add esp, 0Ch
ret 4
loc_698087:
push 0386h
call near ptr sub_6973b0
mov edi, eax
pop edi
pop esi
add esp, 0Ch
ret 4
loc_69809b:
mov ecx, dword ptr [esp + 018h]
push ecx
push 0516h
mov ecx, esi
call near ptr sub_6973b0
mov edi, eax
loc_6980ae:
mov eax, edi
pop edi
pop esi
add esp, 0Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
