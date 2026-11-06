.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN7CVector9NormaliseEv:near
extern fZero:byte
public sub_509ce0
public loc_509d5b
.text segment byte public use32 'CODE'
sub_509ce0:
sub esp, 018h
push ebx
mov ebx, ecx
push esi
mov dword ptr [esp + 8], 0
mov ecx, dword ptr [esp + 8]
lea esi, [ebx + 01B4h]
mov dword ptr [esp + 0Ch], 0
mov edx, dword ptr [esp + 0Ch]
mov eax, esi
mov dword ptr [eax], ecx
mov dword ptr [esp + 010h], 03F800000h
mov ecx, dword ptr [esp + 010h]
push edi
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
lea edi, [ebx + 0190h]
mov ecx, edi
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [edi]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_509d5b
fld dword ptr [ebx + 0194h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_509d5b
mov dword ptr [edi], 038D1B717h
mov dword ptr [ebx + 0194h], 038D1B717h
loc_509d5b:
push esi
lea edx, [esp + 01Ch]
push edi
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 018h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 0Ch]
mov dword ptr [esp + 014h], eax
call near ptr _ZN7CVector9NormaliseEv
push edi
lea ecx, [esp + 010h]
push ecx
lea edx, [esp + 020h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esi], ecx
mov edx, dword ptr [eax + 4]
add esp, 0Ch
mov dword ptr [esi + 4], edx
mov eax, dword ptr [eax + 8]
pop edi
mov dword ptr [esi + 8], eax
pop esi
pop ebx
add esp, 018h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
