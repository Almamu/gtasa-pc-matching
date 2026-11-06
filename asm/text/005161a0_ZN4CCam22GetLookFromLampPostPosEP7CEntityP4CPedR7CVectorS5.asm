.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z11bIsLampPosti:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN6CWorld18FindObjectsInRangeERK7CVectorfbPssPP7CEntitybbbbb:near
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZmlRK7CMatrixRK7CVector:near
extern unk_858c20:byte
extern unk_858c80:byte
extern unk_8cc8d8:byte
public _ZN4CCam22GetLookFromLampPostPosEP7CEntityP4CPedR7CVectorS5_
public loc_5161f0
public loc_51620d
public loc_516227
public loc_516261
public loc_516264
public loc_5162e8
public loc_5163c8
public loc_5163eb
.text segment byte public use32 'CODE'
_ZN4CCam22GetLookFromLampPostPosEP7CEntityP4CPedR7CVectorS5_:
sub esp, 080h
push ebp
push esi
mov esi, dword ptr [esp + 094h]
push 1
push 1
xor ebp, ebp
push ebp
push ebp
push ebp
lea eax, [esp + 05Ch]
push eax
push 0Fh
lea ecx, [esp + 024h]
push ecx
push 1
push 041F00000h
push esi
mov dword ptr [esp + 040h], ebp
call near ptr _ZN6CWorld18FindObjectsInRangeERK7CVectorfbPssPP7CEntitybbbbb
add esp, 02Ch
cmp word ptr [esp + 8], bp
mov dword ptr [esp + 010h], 0461C4000h
jle near ptr loc_5163eb
push ebx
push edi
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5161f0:
movsx ebx, bp
mov edi, dword ptr [esp + ebx*4 + 050h]
mov eax, dword ptr [edi + 01Ch]
test al, 4
lea ebx, [esp + ebx*4 + 050h]
jne short loc_51620d
test eax, 040000h
je near ptr loc_5163c8
loc_51620d:
mov eax, dword ptr [edi + 014h]
test eax, eax
jne short loc_516227
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [edi + 014h]
push edx
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_516227:
mov eax, dword ptr [edi + 014h]
fld dword ptr [eax + 028h]
fcomp dword ptr ds:[unk_858c20]
fnstsw ax
test ah, 041h
jne near ptr loc_5163c8
mov edi, dword ptr [ebx]
movsx ecx, word ptr [edi + 022h]
push ecx
call near ptr _Z11bIsLampPosti
add esp, 4
test al, al
je near ptr loc_5163c8
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_516261
add eax, 030h
jmp short loc_516264
loc_516261:
lea eax, [edi + 4]
loc_516264:
fld dword ptr [eax]
fsub dword ptr [esi]
fld dword ptr [eax + 4]
fsub dword ptr [esi + 4]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fst dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858c80]
fnstsw ax
test ah, 041h
jne near ptr loc_5163c8
fld dword ptr ds:[unk_8cc8d8]
fsub dword ptr [esp + 014h]
fabs
fcomp dword ptr [esp + 018h]
fnstsw ax
test ah, 5
jp near ptr loc_5163c8
mov ecx, edi
call near ptr _ZN7CEntity11GetColModelEv
mov edi, dword ptr [ebx]
add eax, 0Ch
mov edx, dword ptr [eax]
mov dword ptr [esp + 020h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 024h], ecx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 028h], edx
mov eax, dword ptr [edi + 014h]
test eax, eax
jne short loc_5162e8
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [edi + 014h]
push eax
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5162e8:
mov edi, dword ptr [edi + 014h]
lea ecx, [esp + 020h]
push ecx
lea edx, [esp + 048h]
push edi
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 02Ch], ecx
fld dword ptr [esp + 02Ch]
fsub dword ptr [esi]
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 030h], edx
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 044h]
mov ecx, dword ptr [esp + 044h]
fld dword ptr [esp + 030h]
mov dword ptr [esp + 034h], eax
fsub dword ptr [esi + 4]
mov dword ptr [esp + 038h], ecx
add esp, 0Ch
lea ecx, [esp + 02Ch]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 028h]
mov edx, dword ptr [esp + 03Ch]
fsub dword ptr [esi + 8]
mov dword ptr [esp + 030h], edx
fstp dword ptr [esp + 040h]
mov eax, dword ptr [esp + 040h]
mov dword ptr [esp + 034h], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 02Ch]
fadd dword ptr [esi]
push 1
push 1
push 0
fstp dword ptr [esp + 038h]
push 0
fld dword ptr [esp + 040h]
push 0
fadd dword ptr [esi + 4]
push 0
push 1
lea ecx, [esp + 048h]
fstp dword ptr [esp + 04Ch]
push ecx
fld dword ptr [esp + 054h]
lea edx, [esp + 040h]
fadd dword ptr [esi + 8]
push edx
fstp dword ptr [esp + 058h]
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je short loc_5163c8
fld dword ptr ds:[unk_8cc8d8]
mov eax, dword ptr [ebx]
fsub dword ptr [esp + 014h]
mov edx, dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 0A0h]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 028h]
mov dword ptr [esp + 01Ch], eax
mov eax, dword ptr [esp + 024h]
fabs
mov dword ptr [ecx + 4], eax
fstp dword ptr [esp + 018h]
mov dword ptr [ecx + 8], edx
loc_5163c8:
inc ebp
cmp bp, word ptr [esp + 010h]
jl near ptr loc_5161f0
mov eax, dword ptr [esp + 01Ch]
test eax, eax
pop edi
pop ebx
je short loc_5163eb
pop esi
mov al, 1
pop ebp
add esp, 080h
ret 010h
loc_5163eb:
pop esi
xor al, al
pop ebp
add esp, 080h
ret 010h
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
