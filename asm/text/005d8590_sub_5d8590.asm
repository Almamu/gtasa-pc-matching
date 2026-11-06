.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwEngineInstance:byte
extern _Z13RwFrameGetLTMP7RwFrame:near
extern _ZN7CVector9NormaliseEv:near
extern __ftol2:near
extern fOne:byte
extern fZero:byte
extern unk_858b1c:byte
extern unk_858b40:byte
extern unk_858c48:byte
public sub_5d8590
public loc_5d85a1
public loc_5d85a5
public loc_5d8670
public loc_5d868d
public loc_5d86d5
public loc_5d86f1
public loc_5d87b1
public loc_5d87d6
public loc_5d87da
public loc_5d87ea
public loc_5d8822
public loc_5d8837
public loc_5d884e
.text segment byte public use32 'CODE'
sub_5d8590:
mov eax, dword ptr [ecx + 03Ch]
sub esp, 044h
test eax, eax
push ebp
je short loc_5d85a1
mov eax, dword ptr [eax + 4]
push eax
jmp short loc_5d85a5
loc_5d85a1:
mov ecx, dword ptr [ecx + 4]
push ecx
loc_5d85a5:
call near ptr _Z13RwFrameGetLTMP7RwFrame
movsx edx, byte ptr [esi + 2]
mov dword ptr [esp + 024h], edx
mov ebp, eax
movsx eax, byte ptr [esi + 3]
fild dword ptr [esp + 024h]
mov dword ptr [esp + 024h], eax
fmul dword ptr ds:[unk_858c48]
lea ecx, [ebp + 030h]
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
fmul dword ptr ds:[unk_858b40]
mov dword ptr [esp + 02Ch], eax
mov eax, dword ptr ds:[_RwEngineInstance]
mov ax, word ptr [eax + 8]
fstp dword ptr [esp + 014h]
mov dword ptr [esp + 028h], edx
fild dword ptr [esp + 024h]
mov edx, dword ptr [edi]
add esp, 4
cmp word ptr [esi + 6], ax
fmul dword ptr ds:[unk_858c48]
mov dword ptr [esp + 02Ch], ecx
mov dword ptr [esp + 4], edx
fmul dword ptr ds:[unk_858b40]
fstp dword ptr [esp + 014h]
je near ptr loc_5d87ea
fld dword ptr ds:[fOne]
push ebx
fdiv dword ptr [esp + 018h]
mov word ptr [esi + 6], ax
fst dword ptr [esp + 010h]
fmul dword ptr [esp + 02Ch]
call near ptr __ftol2
fld dword ptr ds:[fOne]
fdiv dword ptr [esp + 014h]
mov ebx, eax
mov dword ptr [esp + 020h], ebx
fst dword ptr [esp + 0Ch]
fmul dword ptr [esp + 028h]
call near ptr __ftol2
test al, 1
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
fmul dword ptr [esp + 014h]
fsub dword ptr [esp + 028h]
fmul dword ptr [esp + 0Ch]
fabs
jne short loc_5d8670
fsubr dword ptr ds:[fOne]
loc_5d8670:
test bl, 1
fild dword ptr [esp + 020h]
fmul dword ptr [esp + 018h]
fsub dword ptr [esp + 02Ch]
fmul dword ptr [esp + 010h]
fabs
jne short loc_5d868d
fsubr dword ptr ds:[fOne]
loc_5d868d:
fadd st(0), st(1)
fstp dword ptr [esp + 024h]
fstp st(0)
fld dword ptr [edi + 4]
fld dword ptr [edi + 8]
fld dword ptr [esp + 010h]
fmul st(0), st(1)
call near ptr __ftol2
fld dword ptr [esp + 0Ch]
mov ebx, eax
fmul st(0), st(2)
mov dword ptr [esp + 01Ch], ebx
call near ptr __ftol2
test al, 1
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
fmul dword ptr [esp + 014h]
fsub st(0), st(2)
fmul dword ptr [esp + 0Ch]
fabs
jne short loc_5d86d5
fsubr dword ptr ds:[fOne]
loc_5d86d5:
fild dword ptr [esp + 01Ch]
test bl, 1
pop ebx
fmul dword ptr [esp + 014h]
fsub st(0), st(2)
fmul dword ptr [esp + 0Ch]
fabs
jne short loc_5d86f1
fsubr dword ptr ds:[fOne]
loc_5d86f1:
fadd st(0), st(1)
mov dword ptr [esp + 038h], 0
fstp dword ptr [esp + 01Ch]
fstp st(0)
fld dword ptr [esp + 024h]
fsub st(0), st(2)
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 028h]
fsub st(0), st(1)
fstp dword ptr [esp + 034h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 030h]
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 034h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_5d87b1
lea ecx, [ebp + 010h]
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 044h], ecx
lea ecx, [esp + 030h]
mov dword ptr [esp + 03Ch], edx
mov dword ptr [esp + 040h], eax
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 03Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 044h]
fmul dword ptr [esp + 038h]
fld dword ptr [esp + 030h]
fmul dword ptr [esp + 03Ch]
faddp st(1), st(0)
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 034h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_5d87b1
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 020h]
fabs
fsubr dword ptr [esp + 4]
fcom dword ptr ds:[fZero]
fst dword ptr [esp + 4]
fnstsw ax
test ah, 5
jp short loc_5d87da
fadd dword ptr ds:[fOne]
jmp short loc_5d87d6
loc_5d87b1:
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 020h]
fabs
fadd dword ptr [esp + 4]
fcom dword ptr ds:[fOne]
fst dword ptr [esp + 4]
fnstsw ax
test ah, 1
jne short loc_5d87da
fsub dword ptr ds:[fOne]
loc_5d87d6:
fst dword ptr [esp + 4]
loc_5d87da:
mov edx, dword ptr [esp + 024h]
fstp dword ptr [edi]
mov eax, dword ptr [esp + 028h]
mov dword ptr [edi + 4], edx
mov dword ptr [edi + 8], eax
loc_5d87ea:
add ebp, 020h
mov ecx, dword ptr [ebp]
mov edx, dword ptr [ebp + 4]
mov eax, dword ptr [ebp + 8]
mov dword ptr [esp + 040h], edx
fld dword ptr [esp + 040h]
mov dword ptr [esp + 03Ch], ecx
fadd dword ptr [esp + 03Ch]
mov dword ptr [esp + 044h], eax
pop ebp
fcom dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 5
jnp short loc_5d8822
fstp st(0)
fld dword ptr ds:[unk_858b1c]
jmp short loc_5d8837
loc_5d8822:
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_5d8837
fstp st(0)
fld dword ptr ds:[fZero]
loc_5d8837:
fld dword ptr [esp + 040h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_5d884e
fsubr dword ptr ds:[fOne]
loc_5d884e:
db 0D9h,044h,024h,00h ; fld dword ptr [esp]
mov eax, dword ptr [esp + 048h]
fchs
fstp dword ptr [eax]
fstp dword ptr [eax + 4]
mov al, 1
add esp, 044h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
