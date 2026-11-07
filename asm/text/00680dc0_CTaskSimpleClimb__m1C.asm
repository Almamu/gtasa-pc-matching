.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14SetOrientationEfff:near
extern CPlaceable__SetPositionVector:near
extern CVector__Magnitude:near
extern CVector__Scale:near
extern CVector__Scale_1:near
extern CVector__Sub:near
extern _Z19GetEventGlobalGroupv:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN10CPlayerPed16GetPadFromPlayerEv:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN16CEventSoundQuietC2EP7CEntityfiR7CVector:near
extern _ZN16CEventSoundQuietD2Ev:near
extern _ZN4CPad12JumpJustDownEv:near
extern _ZN4CPad14GetExitVehicleEv:near
extern _ZN4CPad7GetJumpEv:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN9CPhysical14ApplyMoveForceE7CVector:near
extern _ZN9CPhysical8GetSpeedE7CVector:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZNK4CPed8IsPlayerEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern __ftol2:near
extern _eh_handler_680dc0:near
extern _scaleVector:near
extern _vectorOpPlus:near
extern fOne:byte
extern g_blendDistInv_:byte
extern sub_67a320:near
extern sub_67dbe0:near
extern sub_6804d0:near
extern sub_680570:near
extern unk_858b1c:byte
extern unk_858b38:byte
extern unk_858c4c:byte
extern unk_858c58:byte
extern unk_858c84:byte
extern unk_858cc4:byte
extern unk_858ef4:byte
extern unk_8d2f1c:byte
extern unk_8d2f20:byte
extern unk_8d2f24:byte
extern unk_8d2f28:byte
extern unk_8d2f2c:byte
extern unk_8d2f30:byte
extern unk_8d2f8c:byte
extern unk_8d2f90:byte
extern unk_c18f78:byte
extern unk_c18f7c:byte
public CTaskSimpleClimb__m1C
public loc_680e0d
public loc_680e3a
public loc_680e7a
public loc_680e7d
public loc_680e8c
public loc_680e9a
public loc_680eaa
public loc_680ef2
public loc_680f34
public loc_680f37
public loc_680f3f
public loc_680f71
public loc_680f8c
public loc_680f9d
public loc_680fae
public loc_680fbf
public def_680F85
public loc_680fd4
public loc_68101c
public loc_68101f
public loc_6810be
public loc_6810c1
public loc_681103
public loc_681132
public loc_68114d
public loc_6811cc
public loc_681259
public loc_681265
public loc_6812f7
public loc_6812f9
public loc_681319
public loc_68134a
public loc_681394
public loc_681398
public loc_6813ae
public loc_6813e4
public loc_68143d
public loc_6814b1
public loc_6814bf
public loc_6814dd
public loc_6814f8
public loc_681516
public loc_68152a
public loc_681555
public loc_68155f
public def_6813DD
public loc_681591
public loc_681594
public loc_681598
public loc_68159f
public loc_6815bc
public loc_6815c9
public loc_6815f6
public loc_681617
public loc_681639
public loc_68164c
public loc_68164e
public jpt_680F85
public jpt_6813DD
.text segment byte public use32 'CODE'
CTaskSimpleClimb__m1C:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_680dc0
push eax
mov dword ptr fs:[0], esp
sub esp, 094h
push ebx
push ebp
push esi
mov esi, ecx
mov al, byte ptr [esi + 8]
test al, al
push edi
je short loc_680e0d
mov eax, dword ptr [esp + 0B4h]
mov ecx, dword ptr [eax + 0128h]
cmp ecx, dword ptr [esi + 024h]
db 0Fh,085h,04Eh,08h,00h,00h ; jne 0x68164c
mov dword ptr [eax + 0128h], 0
db 0E9h,03Fh,08h,00h,00h ; jmp 0x68164c
loc_680e0d:
mov ecx, dword ptr [esi + 024h]
test ecx, ecx
db 0Fh,084h,021h,08h,00h,00h ; je 0x681639
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 4
jne short loc_680e3a
mov eax, dword ptr [ecx + 01Ch]
db 084h,0C2h ; test dl, al
jne short loc_680e3a
test eax, 040000h
jne short loc_680e3a
test byte ptr [ecx + 040h], dl
db 0Fh,084h,0FFh,07h,00h,00h ; je 0x681639
loc_680e3a:
cmp dl, 2
jne short loc_680e7d
cmp dword ptr [ecx + 0594h], 6
jne short loc_680e7a
fld dword ptr [ecx + 04Ch]
fld dword ptr [ecx + 048h]
fld dword ptr [ecx + 044h]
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
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
db 0Fh,084h,0BFh,07h,00h,00h ; je 0x681639
loc_680e7a:
cmp dl, 2
loc_680e7d:
mov edi, dword ptr [esp + 0B4h]
jne short loc_680e8c
mov dword ptr [edi + 0128h], ecx
loc_680e8c:
mov eax, dword ptr [esi + 02Ch]
test eax, eax
je short loc_680e9a
mov al, byte ptr [esi + 9]
test al, al
je short loc_680eaa
loc_680e9a:
push edi
mov ecx, esi
call near ptr sub_67dbe0
push edi
mov ecx, esi
call near ptr sub_67a320
loc_680eaa:
mov edx, dword ptr [esi + 014h]
mov ebp, dword ptr [esi + 024h]
lea eax, [esi + 018h]
mov ecx, dword ptr [eax]
mov dword ptr [esp + 020h], edx
mov edx, dword ptr [eax + 4]
mov ebx, dword ptr [eax + 8]
mov dword ptr [esp + 054h], ecx
mov dword ptr [esp + 058h], edx
mov dword ptr [esp + 05Ch], ebx
mov al, byte ptr [ebp + 036h]
and al, 7
cmp al, 1
jbe short loc_680f3f
cmp al, 5
jae short loc_680f3f
mov eax, dword ptr [ebp + 014h]
test eax, eax
jne short loc_680ef2
mov ecx, ebp
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [ebp + 014h]
push ecx
lea ecx, [ebp + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_680ef2:
mov ebp, dword ptr [ebp + 014h]
lea edx, [esp + 054h]
push edx
lea eax, [esp + 018h]
push ebp
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov ebp, dword ptr [esi + 024h]
mov dword ptr [esp + 060h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 064h], edx
mov ebx, dword ptr [eax + 8]
mov dword ptr [esp + 068h], ebx
mov eax, dword ptr [ebp + 014h]
add esp, 0Ch
test eax, eax
je short loc_680f34
fld dword ptr [eax + 014h]
fld dword ptr [eax + 010h]
fchs
fxch st(1)
fpatan
jmp short loc_680f37
loc_680f34:
fld dword ptr [ebp + 010h]
loc_680f37:
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
loc_680f3f:
mov al, byte ptr [esi + 0Ah]
test al, al
mov byte ptr [esp + 013h], 0
je short loc_680f71
mov eax, dword ptr [esi + 02Ch]
test eax, eax
je short loc_680f71
fld dword ptr [eax + 018h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 044h
jp short loc_680f71
mov al, byte ptr [esi + 0Dh]
mov byte ptr [esp + 013h], 1
mov byte ptr [esi + 0Ah], 0
mov byte ptr [esi + 0Eh], al
loc_680f71:
mov al, byte ptr [esi + 0Eh]
test al, al
db 0Fh,08Eh,0B6h,01h,00h,00h ; jle 0x681132
movsx eax, al
dec eax
cmp eax, 5
db 077h,04Bh ; ja 0x680fd0
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x68166c]
dd offset jpt_680F85
loc_680f8c:
mov eax, dword ptr ds:[unk_8d2f1c]
fld dword ptr ds:[unk_8d2f20]
mov dword ptr [esp + 03Ch], eax
jmp short loc_680fd4
loc_680f9d:
mov eax, dword ptr ds:[unk_8d2f24]
fld dword ptr ds:[unk_c18f78]
mov dword ptr [esp + 03Ch], eax
jmp short loc_680fd4
loc_680fae:
mov eax, dword ptr ds:[unk_8d2f28]
fld dword ptr ds:[unk_8d2f2c]
mov dword ptr [esp + 03Ch], eax
jmp short loc_680fd4
loc_680fbf:
mov eax, dword ptr ds:[unk_8d2f30]
fld dword ptr ds:[unk_c18f7c]
mov dword ptr [esp + 03Ch], eax
jmp short loc_680fd4
def_680F85:
fld dword ptr [esp + 044h]
loc_680fd4:
fld dword ptr [esp + 020h]
mov dword ptr [esp + 02Ch], ecx
fsin
mov eax, dword ptr [edi + 014h]
test eax, eax
mov dword ptr [esp + 030h], edx
mov dword ptr [esp + 034h], ebx
fmul dword ptr [esp + 03Ch]
fsubr dword ptr [esp + 054h]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 020h]
fcos
fmul dword ptr [esp + 03Ch]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 034h]
fadd st(0), st(1)
fstp dword ptr [esp + 034h]
fstp st(0)
je short loc_68101c
add eax, 030h
jmp short loc_68101f
loc_68101c:
lea eax, [edi + 4]
loc_68101f:
fld dword ptr [esp + 034h]
mov dword ptr [esp + 048h], 0
fsub dword ptr [eax + 8]
mov dword ptr [esp + 04Ch], 0
mov dword ptr [esp + 050h], 0
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 030h]
mov edx, dword ptr [esp + 028h]
fsub dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
mov dword ptr [esp + 044h], edx
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 024h]
fsub dword ptr [eax]
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 040h], ecx
fstp dword ptr [esp + 014h]
mov eax, dword ptr [esp + 014h]
fld dword ptr [esp + 014h]
mov dword ptr [esp + 03Ch], eax
fmul dword ptr [esp + 014h]
mov eax, dword ptr [ebp + 01Ch]
test al, 4
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 024h]
faddp st(1), st(0)
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fstp dword ptr [esp + 038h]
jne short loc_681103
test eax, 040000h
jne short loc_681103
mov al, byte ptr [ebp + 036h]
and al, 7
cmp al, 1
jbe short loc_681103
cmp al, 5
jae short loc_681103
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_6810be
add eax, 030h
jmp short loc_6810c1
loc_6810be:
lea eax, [ebp + 4]
loc_6810c1:
push eax
lea eax, [esp + 030h]
push eax
lea ecx, [esp + 074h]
push ecx
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
lea ecx, [esp + 06Ch]
push ecx
mov ecx, ebp
mov dword ptr [edx + 8], eax
call near ptr _ZN9CPhysical8GetSpeedE7CVector
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 048h], edx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 04Ch], ecx
mov dword ptr [esp + 050h], edx
loc_681103:
mov al, byte ptr [esp + 013h]
test al, al
je near ptr loc_6811cc
lea eax, [esp + 02Ch]
push eax
mov ecx, edi
call near ptr CPlaceable__SetPositionVector
mov edx, dword ptr [esp + 048h]
mov eax, dword ptr [esp + 04Ch]
lea ecx, [edi + 044h]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 050h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
loc_681132:
mov al, byte ptr [esp + 013h]
test al, al
je near ptr loc_681394
mov al, byte ptr [esi + 0Eh]
cmp al, 4
je short loc_68114d
cmp al, 6
jne near ptr loc_681394
loc_68114d:
mov byte ptr [esi + 8], 1
mov ecx, dword ptr [edi + 046Ch]
and ecx, 0FFFFF9FFh
mov dword ptr [edi + 046Ch], ecx
cmp byte ptr [esi + 0Eh], 6
mov eax, dword ptr [edi + 014h]
mov ebp, ecx
db 0Fh,085h,072h,02h,00h,00h ; jne 0x6813e4
mov edx, dword ptr ds:[unk_8d2f90]
mov ecx, dword ptr ds:[unk_8d2f8c]
add eax, 010h
push eax
push edx
lea eax, [esp + 068h]
push eax
mov dword ptr [esp + 028h], ecx
call near ptr CVector__Scale
fld dword ptr [esp + 028h]
fadd dword ptr [eax + 8]
mov ecx, dword ptr [eax]
fld dword ptr [eax + 4]
mov eax, ecx
fstp dword ptr [esp + 024h]
lea edx, [edi + 044h]
mov dword ptr [edx], eax
mov dword ptr [esp + 020h], ecx
fstp dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 024h]
mov eax, dword ptr [esp + 028h]
mov dword ptr [edx + 4], ecx
and ebp, 0FFFFFFFEh
add esp, 0Ch
mov dword ptr [edx + 8], eax
or ebp, 2
db 0E9h,071h,02h,00h,00h ; jmp 0x68143d
loc_6811cc:
fld dword ptr [esp + 038h]
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 5
jp near ptr loc_681265
and dword ptr [edi + 046Ch], 0FFFFFFFEh
mov eax, dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
push eax
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 068h]
push edx
call near ptr _scaleVector
mov ebx, dword ptr [eax]
lea ecx, [edi + 044h]
mov edx, ecx
mov dword ptr [edx], ebx
mov ebx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ebx
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 8], eax
add esp, 0Ch
lea edx, [esp + 048h]
push edx
call near ptr _vectorOpPlus
mov eax, dword ptr [esi + 02Ch]
test byte ptr [eax + 02Eh], 1
jne near ptr loc_681394
cmp byte ptr [esi + 0Dh], 3
jne near ptr loc_681394
mov ebp, dword ptr [esp + 020h]
push ebp
lea ecx, [esp + 058h]
push ecx
push edi
mov ecx, esi
call near ptr sub_6804d0
test al, al
je short loc_681259
mov byte ptr [esi + 0Dh], 5
mov byte ptr [esi + 9], 1
jmp near ptr loc_681398
loc_681259:
mov eax, dword ptr [esi + 02Ch]
or byte ptr [eax + 02Eh], 1
jmp near ptr loc_681398
loc_681265:
fld dword ptr [esp + 028h]
mov eax, dword ptr [edi + 046Ch]
fmul dword ptr ds:[unk_858c84]
and eax, 0FFFFFFFEh
fld dword ptr [esp + 024h]
mov dword ptr [edi + 046Ch], eax
fmul dword ptr ds:[unk_858c84]
mov edx, dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fld dword ptr [esp + 014h]
push edx
fmul dword ptr ds:[unk_858c84]
lea eax, [esp + 018h]
push eax
lea ecx, [esp + 068h]
fstp dword ptr [esp + 01Ch]
push ecx
fstp dword ptr [esp + 024h]
fstp dword ptr [esp + 028h]
call near ptr _scaleVector
mov ecx, dword ptr [eax]
lea ebp, [edi + 044h]
mov edx, ebp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov ecx, ebp
mov dword ptr [edx + 8], eax
call near ptr CVector__Magnitude
fcom dword ptr ds:[unk_858cc4]
fnstsw ax
test ah, 041h
jne short loc_6812f7
fld dword ptr ds:[unk_858cc4]
push ecx
fdiv st(0), st(1)
mov ecx, ebp
fstp dword ptr [esp]
fstp st(0)
call near ptr CVector__Scale_1
jmp short loc_6812f9
loc_6812f7:
fstp st(0)
loc_6812f9:
lea ecx, [esp + 048h]
push ecx
mov ecx, ebp
call near ptr _vectorOpPlus
mov ebp, dword ptr [esi + 02Ch]
test byte ptr [ebp + 02Eh], 1
mov ebx, 081h
je short loc_681319
cmp word ptr [ebp + 02Ch], bx
jne short loc_681394
loc_681319:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858b38]
fmul dword ptr ds:[unk_858c4c]
call near ptr __ftol2
add word ptr [esi + 028h], ax
mov ax, word ptr [esi + 028h]
cmp ax, 03E8h
jg short loc_68134a
cmp word ptr [ebp + 02Ch], bx
jne short loc_681394
cmp ax, 01F4h
jle short loc_681394
loc_68134a:
mov edx, dword ptr [esi]
push 0
push 1
push edi
mov ecx, esi
mov byte ptr [esi + 0Ch], 1
call dword ptr [edx + 018h]
fld dword ptr [edi + 08Ch]
mov eax, dword ptr [edi + 014h]
fmul dword ptr ds:[unk_858ef4]
add eax, 010h
push eax
push ecx
lea eax, [esp + 068h]
fstp dword ptr [esp]
push eax
call near ptr CVector__Scale
mov edx, dword ptr [eax]
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
mov ecx, edi
call near ptr _ZN9CPhysical14ApplyMoveForceE7CVector
loc_681394:
mov ebp, dword ptr [esp + 020h]
loc_681398:
mov ecx, edi
xor ebx, ebx
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_6813ae
mov ecx, edi
call near ptr _ZN10CPlayerPed16GetPadFromPlayerEv
mov ebx, eax
loc_6813ae:
mov ecx, dword ptr [esi + 02Ch]
test ecx, ecx
db 0Fh,084h,0E6h,01h,00h,00h ; je 0x68159f
fld dword ptr [ecx + 018h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 044h
db 0Fh,08Ah,0D2h,01h,00h,00h ; jp 0x68159f
movsx eax, word ptr [ecx + 02Ch]
add eax, -080h
cmp eax, 5
db 0Fh,087h,093h,01h,00h,00h ; ja 0x681570
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x681684]
dd offset jpt_6813DD
loc_6813e4:
fld dword ptr [eax + 018h]
or ebp, 3
fmul dword ptr ds:[g_blendDistInv_]
fld dword ptr [eax + 014h]
fmul dword ptr ds:[g_blendDistInv_]
fld dword ptr [eax + 010h]
lea eax, [edi + 044h]
fmul dword ptr ds:[g_blendDistInv_]
fxch st(2)
fsub dword ptr ds:[unk_858c58]
fstp dword ptr [esp + 024h]
mov edx, dword ptr [esp + 024h]
fstp dword ptr [esp + 038h]
mov dword ptr [esp + 01Ch], edx
mov ecx, dword ptr [esp + 038h]
mov dword ptr [esp + 018h], ecx
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [esp + 018h]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
loc_68143d:
mov ecx, edi
mov dword ptr [edi + 046Ch], ebp
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_6814b1
lea edx, [esp + 014h]
push edx
push -1
push 042480000h
push edi
lea ecx, [esp + 088h]
mov dword ptr [esp + 024h], 0
mov dword ptr [esp + 028h], 0
mov dword ptr [esp + 02Ch], 0
call near ptr _ZN16CEventSoundQuietC2EP7CEntityfiR7CVector
lea eax, [esp + 078h]
push 0
push eax
mov dword ptr [esp + 0B4h], 0
call near ptr _Z19GetEventGlobalGroupv
mov ecx, eax
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 078h]
mov dword ptr [esp + 0ACh], 0FFFFFFFFh
call near ptr _ZN16CEventSoundQuietD2Ev
loc_6814b1:
mov eax, dword ptr [esi + 02Ch]
test eax, eax
je short loc_6814bf
mov dword ptr [eax + 01Ch], 0C1000000h
loc_6814bf:
mov ecx, dword ptr [edi + 0128h]
cmp ecx, dword ptr [esi + 024h]
jne near ptr loc_68164c
mov dword ptr [edi + 0128h], 0
jmp near ptr loc_68164c
loc_6814dd:
fld dword ptr [ecx + 020h]
mov edx, dword ptr [ecx + 014h]
fld dword ptr [edx + 010h]
fcompp
fnstsw ax
test ah, 044h
jp near ptr loc_68159f
jmp near ptr loc_681598
loc_6814f8:
fld dword ptr [ecx + 028h]
mov eax, dword ptr [ecx + 014h]
fadd dword ptr [ecx + 020h]
fld dword ptr [eax + 010h]
fcompp
fnstsw ax
test ah, 041h
jp near ptr loc_68159f
jmp near ptr loc_681598
loc_681516:
mov al, byte ptr [esi + 0Bh]
test al, al
jne short loc_681598
test ebx, ebx
je short loc_681598
mov ecx, ebx
call near ptr _ZN4CPad7GetJumpEv
jmp short loc_681594
loc_68152a:
fld dword ptr [ecx + 028h]
fadd dword ptr [ecx + 020h]
mov ecx, dword ptr [ecx + 014h]
fld dword ptr [ecx + 010h]
fcompp
fnstsw ax
test ah, 041h
jp short loc_68159f
mov al, byte ptr [esi + 0Bh]
test al, al
jne short loc_68155f
test ebx, ebx
je short loc_681555
mov ecx, ebx
call near ptr _ZN4CPad7GetJumpEv
test al, al
jne short loc_68155f
loc_681555:
push edi
mov ecx, esi
call near ptr sub_67dbe0
jmp short loc_68159f
loc_68155f:
inc byte ptr [esi + 0Dh]
push edi
mov ecx, esi
mov byte ptr [esi + 9], 1
call near ptr sub_67dbe0
jmp short loc_68159f
def_6813DD:
fld dword ptr [ecx + 020h]
mov edx, dword ptr [ecx + 014h]
fld dword ptr [edx + 010h]
fcompp
fnstsw ax
test ah, 044h
jp short loc_68159f
test ebx, ebx
je short loc_681591
mov ecx, ebx
call near ptr _ZN4CPad12JumpJustDownEv
test al, al
jne short loc_681598
loc_681591:
mov al, byte ptr [esi + 0Bh]
loc_681594:
test al, al
je short loc_68159f
loc_681598:
inc byte ptr [esi + 0Dh]
mov byte ptr [esi + 9], 1
loc_68159f:
test ebx, ebx
je short loc_6815bc
mov ecx, ebx
call near ptr _ZN4CPad14GetExitVehicleEv
test al, al
je short loc_6815bc
mov eax, dword ptr [esi]
push 0
push 1
push edi
mov ecx, esi
call dword ptr [eax + 018h]
jmp short loc_681617
loc_6815bc:
mov cl, byte ptr [esi + 0Eh]
cmp cl, 3
je short loc_6815c9
cmp cl, 5
jne short loc_6815f6
loc_6815c9:
mov eax, dword ptr [esi + 02Ch]
test eax, eax
je short loc_6815f6
test byte ptr [eax + 02Eh], 1
je short loc_6815f6
push ebp
lea ecx, [esp + 058h]
push ecx
push edi
mov ecx, esi
call near ptr sub_680570
test al, al
jne short loc_681617
mov edx, dword ptr [esi]
push 0
push 1
push edi
mov ecx, esi
call dword ptr [edx + 018h]
jmp short loc_681617
loc_6815f6:
cmp byte ptr [esi + 0Dh], 3
jne short loc_681617
cmp cl, 3
jge short loc_681617
push ebp
lea eax, [esp + 058h]
push eax
push edi
mov ecx, esi
call near ptr sub_6804d0
test al, al
je short loc_681617
mov byte ptr [esi + 0Dh], 5
loc_681617:
mov ecx, dword ptr [esp + 020h]
push ebp
mov edx, ecx
push 0
mov dword ptr [edi + 055Ch], ecx
push 0
mov ecx, edi
mov dword ptr [edi + 0558h], edx
call near ptr _ZN10CPlaceable14SetOrientationEfff
xor al, al
jmp short loc_68164e
loc_681639:
mov ecx, dword ptr [esp + 0B4h]
mov eax, dword ptr [esi]
push 0
push 1
push ecx
mov ecx, esi
call dword ptr [eax + 018h]
loc_68164c:
mov al, 1
loc_68164e:
mov ecx, dword ptr [esp + 0A4h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0A0h
ret 4
db 08Dh,049h,00h ; lea ecx, [ecx]
jpt_680F85:
dd offset loc_680f8c
dd offset loc_680f8c
dd offset loc_680f9d
dd offset loc_680fae
dd offset loc_680f9d
dd offset loc_680fbf
jpt_6813DD:
dd offset loc_68152a
dd offset loc_681516
dd offset loc_6814dd
dd offset loc_6814dd
dd offset def_6813DD
dd offset loc_6814f8
nop
nop
nop
nop
.text ends
end
