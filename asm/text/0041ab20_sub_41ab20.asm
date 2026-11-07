.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CWorld24CameraToIgnoreThisObjectEP7CEntity:near
extern _ZN10CColSphere3SetEfRK7CVectorhhh:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN6CWorld13pIgnoreEntityE:byte
extern _ZN6CWorld19ms_nCurrentScanCodeE:byte
extern _ZNK7CEntity14GetBoundCentreEv:near
extern sub_419f00:near
extern unk_b992c0:byte
public sub_41ab20
public loc_41ab60
public loc_41ac26
public loc_41ac33
.text segment byte public use32 'CODE'
sub_41ab20:
mov eax, dword ptr [esp + 8]
mov ecx, dword ptr [esp + 4]
and eax, 0Fh
shl eax, 4
and ecx, 0Fh
add eax, ecx
sub esp, 020h
push ebx
lea eax, [eax + eax*2]
lea eax, [eax*4 + unk_b992c0]
push ebp
mov ebp, dword ptr [eax]
xor bl, bl
test ebp, ebp
je near ptr loc_41ac33
push esi
push edi
mov edi, dword ptr [esp + 040h]
jmp short loc_41ab60
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_41ab60:
mov esi, dword ptr [ebp]
mov ax, word ptr ds:[_ZN6CWorld19ms_nCurrentScanCodeE]
cmp word ptr [esi + 02Ch], ax
je near ptr loc_41ac26
push esi
mov word ptr [esi + 02Ch], ax
call near ptr _ZN6CWorld24CameraToIgnoreThisObjectEP7CEntity
add esp, 4
test al, al
jne near ptr loc_41ac26
cmp dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], esi
je near ptr loc_41ac26
movsx edx, word ptr [esi + 022h]
mov eax, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ecx, dword ptr [eax + 014h]
mov edx, dword ptr [ecx + 024h]
push 0FFh
push 0
push 0
lea eax, [esp + 01Ch]
push eax
mov ecx, esi
mov dword ptr [esp + 048h], edx
call near ptr _ZNK7CEntity14GetBoundCentreEv
mov ecx, dword ptr [esp + 044h]
push eax
push ecx
lea ecx, [esp + 030h]
call near ptr _ZN10CColSphere3SetEfRK7CVectorhhh
fld dword ptr [edi]
fsub dword ptr [esp + 01Ch]
fld dword ptr [edi + 4]
fsub dword ptr [esp + 020h]
fld dword ptr [edi + 8]
fsub dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fadd dword ptr [edi + 0Ch]
fld st(1)
fmul st(0), st(2)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fld st(4)
fmul st(0), st(5)
faddp st(1), st(0)
fld st(1)
fmul st(0), st(2)
fcompp
fstp st(0)
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 041h
fstp st(0)
jne short loc_41ac26
mov edx, dword ptr [esp + 048h]
mov eax, dword ptr [esp + 044h]
push esi
push edx
push eax
call near ptr sub_419f00
add esp, 0Ch
test al, al
je short loc_41ac26
mov bl, 1
loc_41ac26:
mov ebp, dword ptr [ebp + 4]
test ebp, ebp
jne near ptr loc_41ab60
pop edi
pop esi
loc_41ac33:
pop ebp
mov al, bl
pop ebx
add esp, 020h
ret
db 090h,090h,090h,090h,090h
.text ends
end
