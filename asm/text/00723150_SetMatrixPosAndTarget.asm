.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN7CMatrix16SetTranslateOnlyEfff:near
extern _ZN7CVector9NormaliseEv:near
public SetMatrixPosAndTarget
.text segment byte public use32 'CODE'
SetMatrixPosAndTarget:
sub esp, 0Ch
mov eax, dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 018h]
mov edx, dword ptr [esp + 014h]
push ebx
push esi
mov esi, dword ptr [esp + 018h]
push edi
push eax
push ecx
push edx
mov ecx, esi
call near ptr _ZN7CMatrix16SetTranslateOnlyEfff
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 020h]
lea ebx, [esi + 010h]
mov eax, ebx
fstp dword ptr [esp + 0Ch]
mov ecx, dword ptr [esp + 0Ch]
fld dword ptr [esp + 030h]
mov dword ptr [eax], ecx
fsub dword ptr [esp + 024h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 034h]
mov edx, dword ptr [esp + 010h]
fsub dword ptr [esp + 028h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
mov dword ptr [eax + 8], ecx
mov ecx, ebx
call near ptr _ZN7CVector9NormaliseEv
lea edi, [esi + 020h]
mov dword ptr [esp + 020h], 0
mov eax, dword ptr [esp + 020h]
mov dword ptr [esp + 024h], 0
mov ecx, dword ptr [esp + 024h]
mov edx, edi
mov dword ptr [edx], eax
mov dword ptr [edx + 4], ecx
push ebx
mov dword ptr [esp + 02Ch], 03F800000h
mov eax, dword ptr [esp + 02Ch]
lea ecx, [esp + 024h]
push edi
push ecx
mov dword ptr [edx + 8], eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov edx, esi
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov ecx, esi
mov dword ptr [edx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
push esi
lea ecx, [esp + 024h]
push ebx
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov dword ptr [edi], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edi + 4], ecx
mov edx, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [edi + 8], edx
pop edi
pop esi
pop ebx
add esp, 0Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
