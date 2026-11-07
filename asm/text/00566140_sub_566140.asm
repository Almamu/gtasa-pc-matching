.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CWorld24CameraToIgnoreThisObjectEP7CEntity:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN14CCollisionDataC2Ev:near
extern _ZN6CWorld19ms_nCurrentScanCodeE:byte
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CMatrix12SetTranslateEfff:near
extern _ZN7CMatrixD2Ev:near
extern _ZN9CColModelC2Ev:near
extern _ZN9CColModelD2Ev:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZNK7CEntity14GetBoundCentreEv:near
extern _eh_handler_566140:near
extern sub_4185c0:near
extern unk_b9b250:byte
public sub_566140
public loc_566260
public loc_5662a5
public loc_56632b
public loc_566392
public loc_566398
public loc_5663a0
public loc_5663cd
public loc_5663e6
.text segment byte public use32 'CODE'
sub_566140:
push -1
push offset _eh_handler_566140
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 0CCh
push ebx
push ebp
xor ebx, ebx
push esi
push edi
mov dword ptr [esp + 0D4h], ebx
mov dword ptr [esp + 0D8h], ebx
lea ecx, [esp + 020h]
mov dword ptr [esp + 0E4h], ebx
call near ptr _ZN9CColModelC2Ev
lea ecx, [esp + 064h]
mov byte ptr [esp + 0E4h], 1
call near ptr _ZN14CCollisionDataC2Ev
fld dword ptr [esp + 0FCh]
mov eax, ebx
fchs
mov dword ptr [esp + 038h], eax
fst dword ptr [esp + 020h]
mov eax, dword ptr [esp + 0FCh]
fst dword ptr [esp + 024h]
mov ecx, ebx
fstp dword ptr [esp + 028h]
mov dword ptr [esp + 03Ch], ecx
mov edx, ebx
mov dword ptr [esp + 040h], edx
mov edx, eax
lea ecx, [esp + 064h]
mov dword ptr [esp + 04Ch], ecx
mov ecx, eax
mov dword ptr [esp + 02Ch], edx
mov dword ptr [esp + 034h], ecx
mov dword ptr [esp + 044h], eax
mov dword ptr [esp + 030h], eax
mov edx, ebx
mov dword ptr [esp + 050h], edx
mov edx, dword ptr [esp + 0FCh]
mov ecx, ebx
mov eax, ebx
mov dword ptr [esp + 058h], ecx
mov ecx, dword ptr [esp + 0F8h]
mov dword ptr [esp + 054h], eax
push ecx
mov dword ptr [esp + 060h], edx
mov edx, dword ptr [esp + 0F8h]
lea eax, [esp + 054h]
mov dword ptr [esp + 070h], eax
mov eax, dword ptr [esp + 0F4h]
push edx
mov dword ptr [esp + 018h], ebx
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], ebx
push eax
lea ecx, [esp + 0A0h]
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 024h], ebx
mov word ptr [esp + 070h], 1
call near ptr _ZN7CMatrix12SetTranslateEfff
mov ecx, dword ptr [esp + 0ECh]
mov ebp, dword ptr [ecx]
cmp ebp, ebx
je near ptr loc_5663a0
mov ax, word ptr ds:[_ZN6CWorld19ms_nCurrentScanCodeE]
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_566260:
mov esi, dword ptr [ebp]
cmp word ptr [esi + 02Ch], ax
mov ebp, dword ptr [ebp + 4]
je near ptr loc_566398
mov word ptr [esi + 02Ch], ax
cmp esi, dword ptr [esp + 0100h]
je near ptr loc_566392
test byte ptr [esi + 01Ch], 1
je near ptr loc_566392
cmp byte ptr [esp + 0104h], bl
je short loc_5662a5
push esi
call near ptr _ZN6CWorld24CameraToIgnoreThisObjectEP7CEntity
add esp, 4
test al, al
jne near ptr loc_566392
loc_5662a5:
lea edx, [esp + 010h]
push edx
mov ecx, esi
call near ptr _ZNK7CEntity14GetBoundCentreEv
fld dword ptr [esp + 0F8h]
fsub dword ptr [eax + 8]
fld dword ptr [esp + 0F4h]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 0F0h]
fsub dword ptr [eax]
movsx eax, word ptr [esi + 022h]
mov eax, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [eax + 014h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fstp st(3)
fstp st(0)
fstp st(0)
fsqrt
fst dword ptr [esp + 01Ch]
fld dword ptr [eax + 024h]
fld dword ptr [esp + 0FCh]
fadd st(0), st(1)
fxch st(1)
fxch st(2)
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_566392
cmp dword ptr [esi + 014h], ebx
jne short loc_56632b
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_56632b:
mov edi, dword ptr [esi + 014h]
push ebx
push ebx
push ebx
push offset unk_b9b250
mov ecx, esi
call near ptr _ZN7CEntity11GetColModelEv
push eax
push edi
lea edx, [esp + 038h]
push edx
lea eax, [esp + 0B0h]
push eax
call near ptr sub_4185c0
add esp, 020h
cmp eax, ebx
jne near ptr loc_5663e6
mov cl, byte ptr [esi + 036h]
and cl, 7
cmp cl, 2
jne short loc_566392
mov eax, dword ptr [esi + 0590h]
cmp eax, ebx
jne short loc_566392
cmp eax, 4
jne short loc_566392
mov ecx, esi
call near ptr _ZN7CEntity11GetColModelEv
fld dword ptr [esp + 0FCh]
fadd dword ptr [eax + 0Ch]
fcomp dword ptr [esp + 01Ch]
fnstsw ax
test ah, 041h
je short loc_5663e6
loc_566392:
mov ax, word ptr ds:[_ZN6CWorld19ms_nCurrentScanCodeE]
loc_566398:
cmp ebp, ebx
jne near ptr loc_566260
loc_5663a0:
lea ecx, [esp + 020h]
mov dword ptr [esp + 04Ch], ebx
mov byte ptr [esp + 0E4h], bl
call near ptr _ZN9CColModelD2Ev
lea ecx, [esp + 094h]
mov dword ptr [esp + 0E4h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
xor eax, eax
loc_5663cd:
mov ecx, dword ptr [esp + 0DCh]
pop edi
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 0D8h
ret
loc_5663e6:
lea ecx, [esp + 020h]
mov dword ptr [esp + 04Ch], ebx
mov byte ptr [esp + 0E4h], bl
call near ptr _ZN9CColModelD2Ev
lea ecx, [esp + 094h]
mov dword ptr [esp + 0E4h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
mov eax, esi
jmp short loc_5663cd
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
