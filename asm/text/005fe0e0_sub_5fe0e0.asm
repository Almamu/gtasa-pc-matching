.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RtQuatRotate:near
extern _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi:near
extern _Z29GetAnimHierarchyFromSkinClumpP7RpClump:near
extern _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy:near
extern _ZN7CEntity13UpdateRwFrameEv:near
extern _ZN7CMatrix12SetTranslateEfff:near
extern _ZN7CMatrix7RotateXEf:near
extern _ZN7CMatrix7RotateYEf:near
extern _ZN7CMatrixC2EP11RwMatrixTagb:near
extern _ZN7CMatrixD2Ev:near
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZNK12CTaskManager13GetActiveTaskEv:near
extern _ZNK7CMatrix8UpdateRWEv:near
extern __CIasin:near
extern _eh_handler_5fe0e0:near
extern _radToDeg:byte
extern ClumpOffset:byte
extern fOne:byte
extern fZero:byte
extern sub_411a80:near
extern unk_858c58:byte
extern unk_86c310:byte
extern unk_86c870:byte
extern unk_86c874:byte
extern unk_86c878:byte
extern unk_86c87c:byte
extern unk_86c880:byte
extern unk_86c884:byte
extern unk_86c888:byte
extern unk_86c88c:byte
extern unk_86c890:byte
extern unk_86c894:byte
extern unk_86c898:byte
extern unk_86c89c:byte
extern unk_86c8a0:byte
extern unk_86c8a4:byte
extern unk_8d2344:byte
extern unk_c0afc0:byte
public sub_5fe0e0
public loc_5fe13a
public loc_5fe13c
public loc_5fe15c
public loc_5fe17f
public loc_5fe1be
public loc_5fe1d9
public loc_5fe1db
public loc_5fe1fb
public loc_5fe224
public loc_5fe23b
public loc_5fe23d
public loc_5fe25d
public loc_5fe275
public loc_5fe28c
public loc_5fe28e
public loc_5fe2a7
public loc_5fe2a9
public loc_5fe356
public loc_5fe382
public loc_5fe3ff
public loc_5fe47b
public loc_5fe488
public loc_5fe4d3
public loc_5fe51d
public loc_5fe521
public loc_5fe599
public loc_5fe5a6
public loc_5fe5f1
public loc_5fe63b
public loc_5fe63f
public loc_5fe686
public loc_5fe688
public loc_5fe773
public loc_5fe79f
public loc_5fe898
.text segment byte public use32 'CODE'
sub_5fe0e0:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_5fe0e0
push eax
mov dword ptr fs:[0], esp
sub esp, 0A4h
push ebx
push ebp
push esi
mov esi, ecx
mov eax, dword ptr [esi]
mov eax, dword ptr [eax + 018h]
mov ecx, dword ptr ds:[ClumpOffset]
mov ebp, dword ptr [eax + ecx*1]
push edi
push eax
call near ptr _Z29GetAnimHierarchyFromSkinClumpP7RpClump
mov edx, dword ptr [esi]
mov ecx, dword ptr [edx + 0530h]
add esp, 4
xor bl, bl
cmp ecx, 036h
mov edi, eax
je short loc_5fe13a
cmp ecx, 037h
je short loc_5fe13a
test dword ptr [edx + 0474h], 0100000h
je short loc_5fe13c
loc_5fe13a:
mov bl, 1
loc_5fe13c:
fld dword ptr [esi + 0Ch]
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 041h
je short loc_5fe15c
fld dword ptr [esi + 0Ch]
fcomp dword ptr ds:[unk_86c310]
fnstsw ax
test ah, 5
jp short loc_5fe1db
loc_5fe15c:
cmp ecx, 036h
je short loc_5fe1db
cmp ecx, 037h
je short loc_5fe1db
mov eax, dword ptr [edx + 0534h]
fld dword ptr ds:[unk_86c878]
cmp eax, 4
jne short loc_5fe17f
fstp st(0)
fld dword ptr ds:[unk_86c87c]
loc_5fe17f:
fld dword ptr ds:[fOne]
fsub dword ptr ds:[unk_86c880]
fmul st(0), st(1)
fld dword ptr ds:[unk_86c880]
fmul dword ptr [esi + 010h]
faddp st(1), st(0)
fstp dword ptr [esp + 010h]
mov eax, dword ptr [esp + 010h]
fstp st(0)
mov dword ptr [esi + 010h], eax
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_86c870]
fcom dword ptr [esi + 0Ch]
fnstsw ax
test ah, 5
jp short loc_5fe1be
fstp dword ptr [esi + 0Ch]
jmp short loc_5fe1db
loc_5fe1be:
fstp st(0)
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_86c874]
fcom dword ptr [esi + 0Ch]
fnstsw ax
test ah, 041h
jne short loc_5fe1d9
fstp dword ptr [esi + 0Ch]
jmp short loc_5fe1db
loc_5fe1d9:
fstp st(0)
loc_5fe1db:
fld dword ptr [esi + 014h]
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 041h
je short loc_5fe1fb
fld dword ptr [esi + 014h]
fcomp dword ptr ds:[unk_86c310]
fnstsw ax
test ah, 5
jp short loc_5fe23d
loc_5fe1fb:
mov eax, dword ptr [edx + 0530h]
cmp eax, 036h
je short loc_5fe23d
cmp eax, 037h
je short loc_5fe23d
fld dword ptr [esi + 014h]
fcomp dword ptr ds:[unk_86c884]
fnstsw ax
test ah, 041h
jne short loc_5fe224
mov ecx, dword ptr ds:[unk_86c884]
mov dword ptr [esi + 014h], ecx
loc_5fe224:
fld dword ptr ds:[unk_86c884]
fchs
fcom dword ptr [esi + 014h]
fnstsw ax
test ah, 041h
jne short loc_5fe23b
fstp dword ptr [esi + 014h]
jmp short loc_5fe23d
loc_5fe23b:
fstp st(0)
loc_5fe23d:
fld dword ptr [esi + 018h]
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 041h
je short loc_5fe25d
fld dword ptr [esi + 018h]
fcomp dword ptr ds:[unk_86c310]
fnstsw ax
test ah, 5
jp short loc_5fe28e
loc_5fe25d:
fld dword ptr [esi + 018h]
fcomp dword ptr ds:[unk_86c888]
fnstsw ax
test ah, 041h
jne short loc_5fe275
mov eax, dword ptr ds:[unk_86c888]
mov dword ptr [esi + 018h], eax
loc_5fe275:
fld dword ptr ds:[unk_86c888]
fchs
fcom dword ptr [esi + 018h]
fnstsw ax
test ah, 041h
jne short loc_5fe28c
fstp dword ptr [esi + 018h]
jmp short loc_5fe28e
loc_5fe28c:
fstp st(0)
loc_5fe28e:
test bl, bl
je near ptr loc_5fe356
mov edx, dword ptr [edx + 018h]
xor edi, edi
cmp edx, edi
je short loc_5fe2a7
mov eax, dword ptr [edx + 4]
add eax, 010h
jmp short loc_5fe2a9
loc_5fe2a7:
xor eax, eax
loc_5fe2a9:
push edi
push eax
lea ecx, [esp + 074h]
call near ptr _ZN7CMatrixC2EP11RwMatrixTagb
mov dword ptr [esp + 0BCh], edi
mov dword ptr [esp + 064h], edi
mov dword ptr [esp + 068h], edi
push 03F800000h
push edi
push edi
lea ecx, [esp + 030h]
mov byte ptr [esp + 0C8h], 1
call near ptr _ZN7CMatrix12SetTranslateEfff
fld dword ptr [esi + 0Ch]
push ecx
fchs
lea ecx, [esp + 028h]
fstp dword ptr [esp]
call near ptr _ZN7CMatrix7RotateXEf
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esp + 028h]
call near ptr _ZN7CMatrix7RotateYEf
lea edx, [esp + 024h]
push edx
lea ecx, [esp + 070h]
call near ptr sub_411a80
fld dword ptr [esp + 0A4h]
fsub dword ptr ds:[fOne]
lea ecx, [esp + 06Ch]
fstp dword ptr [esp + 0A4h]
call near ptr _ZNK7CMatrix8UpdateRWEv
mov ecx, dword ptr [esi]
call near ptr _ZN7CEntity13UpdateRwFrameEv
lea ecx, [esp + 024h]
mov byte ptr [esp + 0BCh], 0
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 06Ch]
mov dword ptr [esp + 0BCh], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
jmp near ptr loc_5fe898
loc_5fe356:
fld dword ptr [esi + 0Ch]
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 041h
je short loc_5fe382
fld dword ptr [esi + 0Ch]
fcomp dword ptr ds:[unk_86c310]
fnstsw ax
test ah, 5
jnp short loc_5fe382
mov dword ptr [esi + 0Ch], 0
jmp near ptr loc_5fe773
loc_5fe382:
push 2
push edi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
mov ecx, dword ptr [ebp + 010h]
lea eax, [eax + eax*2]
mov ebx, dword ptr [ecx + eax*8 + 010h]
mov ecx, dword ptr [esi]
mov eax, dword ptr [ecx + 047Ch]
add esp, 8
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
test eax, eax
je short loc_5fe3ff
mov edx, dword ptr [esi]
mov eax, dword ptr [edx + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
mov edx, dword ptr [eax]
mov ecx, eax
call dword ptr [edx + 010h]
cmp eax, 0403h
jne short loc_5fe3ff
fld dword ptr [esi + 0Ch]
push 1
fmul dword ptr ds:[_radToDeg]
push ecx
fstp dword ptr [esp]
push offset unk_8d2344
push ebx
call near ptr _RtQuatRotate
mov eax, dword ptr [esi]
mov ecx, dword ptr [eax + 0470h]
add esp, 010h
or ecx, 04000h
mov dword ptr [eax + 0470h], ecx
jmp near ptr loc_5fe773
loc_5fe3ff:
fld dword ptr [esi + 0Ch]
push 1
fchs
push ecx
fmul dword ptr ds:[_radToDeg]
fmul dword ptr ds:[unk_86c898]
fstp dword ptr [esp]
push offset unk_8d2344
push ebx
call near ptr _RtQuatRotate
mov eax, dword ptr [esi]
mov ecx, dword ptr [eax + 0470h]
or ecx, 04000h
push 033h
push edi
mov dword ptr [eax + 0470h], ecx
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
mov ebx, eax
push edi
shl ebx, 6
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
add ebx, eax
mov eax, dword ptr [ebx + 018h]
mov dword ptr [esp + 02Ch], eax
fld dword ptr [esp + 02Ch]
add esp, 01Ch
call near ptr __CIasin
mov al, byte ptr ds:[unk_c0afc0]
test al, al
fstp dword ptr [esp + 010h]
je short loc_5fe47b
fld dword ptr [esp + 010h]
fabs
fmul dword ptr [esi + 0Ch]
fmul dword ptr ds:[unk_86c8a0]
jmp short loc_5fe488
loc_5fe47b:
fld dword ptr ds:[unk_86c8a0]
fmul dword ptr [esi + 0Ch]
fmul dword ptr [esp + 010h]
loc_5fe488:
mov ebx, dword ptr [ebp + 010h]
fstp dword ptr [esp + 014h]
push 033h
push edi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
mov edx, dword ptr [esp + 01Ch]
push 2
push edx
lea ecx, [eax + eax*2]
mov ebx, dword ptr [ebx + ecx*8 + 010h]
push offset unk_8d2344
push ebx
call near ptr _RtQuatRotate
fld dword ptr [esp + 028h]
fmul dword ptr [esi + 0Ch]
add esp, 018h
fchs
fld dword ptr ds:[fZero]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_5fe4d3
fstp st(0)
fld dword ptr ds:[fZero]
loc_5fe4d3:
fmul dword ptr ds:[unk_86c89c]
mov ebx, dword ptr [ebp + 010h]
push 034h
push edi
fstp dword ptr [esp + 01Ch]
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
mov ecx, dword ptr [esp + 01Ch]
push 2
push ecx
lea eax, [eax + eax*2]
mov ebx, dword ptr [ebx + eax*8 + 010h]
push offset unk_8d2344
push ebx
call near ptr _RtQuatRotate
fld dword ptr ds:[fZero]
fcomp dword ptr [esp + 028h]
add esp, 018h
fnstsw ax
test ah, 041h
jne short loc_5fe51d
fld dword ptr ds:[fZero]
jmp short loc_5fe521
loc_5fe51d:
fld dword ptr [esp + 010h]
loc_5fe521:
fmul dword ptr [esi + 0Ch]
mov ebx, dword ptr [ebp + 010h]
push 035h
push edi
fmul dword ptr ds:[unk_86c8a4]
fstp dword ptr [esp + 01Ch]
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
lea edx, [eax + eax*2]
mov eax, dword ptr [esp + 01Ch]
mov ebx, dword ptr [ebx + edx*8 + 010h]
push 2
push eax
push offset unk_8d2344
push ebx
call near ptr _RtQuatRotate
push 029h
push edi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
mov ebx, eax
push edi
shl ebx, 6
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
mov ecx, dword ptr [ebx + eax*1 + 018h]
add ebx, eax
mov dword ptr [esp + 034h], ecx
fld dword ptr [esp + 034h]
add esp, 024h
call near ptr __CIasin
mov al, byte ptr ds:[unk_c0afc0]
test al, al
fstp dword ptr [esp + 010h]
je short loc_5fe599
fld dword ptr [esp + 010h]
fabs
fmul dword ptr [esi + 0Ch]
fmul dword ptr ds:[unk_86c8a0]
jmp short loc_5fe5a6
loc_5fe599:
fld dword ptr ds:[unk_86c8a0]
fmul dword ptr [esi + 0Ch]
fmul dword ptr [esp + 010h]
loc_5fe5a6:
mov ebx, dword ptr [ebp + 010h]
fstp dword ptr [esp + 014h]
push 029h
push edi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
lea edx, [eax + eax*2]
mov eax, dword ptr [esp + 01Ch]
mov ebx, dword ptr [ebx + edx*8 + 010h]
push 2
push eax
push offset unk_8d2344
push ebx
call near ptr _RtQuatRotate
fld dword ptr [esp + 028h]
fmul dword ptr [esi + 0Ch]
add esp, 018h
fchs
fld dword ptr ds:[fZero]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_5fe5f1
fstp st(0)
fld dword ptr ds:[fZero]
loc_5fe5f1:
fmul dword ptr ds:[unk_86c89c]
mov ebx, dword ptr [ebp + 010h]
push 02Ah
push edi
fstp dword ptr [esp + 01Ch]
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
mov edx, dword ptr [esp + 01Ch]
push 2
push edx
lea ecx, [eax + eax*2]
mov ebx, dword ptr [ebx + ecx*8 + 010h]
push offset unk_8d2344
push ebx
call near ptr _RtQuatRotate
fld dword ptr ds:[fZero]
fcomp dword ptr [esp + 028h]
add esp, 018h
fnstsw ax
test ah, 041h
jne short loc_5fe63b
fld dword ptr ds:[fZero]
jmp short loc_5fe63f
loc_5fe63b:
fld dword ptr [esp + 010h]
loc_5fe63f:
fmul dword ptr [esi + 0Ch]
mov ebx, dword ptr [ebp + 010h]
push 02Bh
push edi
fmul dword ptr ds:[unk_86c8a4]
fstp dword ptr [esp + 01Ch]
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
mov ecx, dword ptr [esp + 01Ch]
push 2
push ecx
lea eax, [eax + eax*2]
mov ebx, dword ptr [ebx + eax*8 + 010h]
push offset unk_8d2344
push ebx
call near ptr _RtQuatRotate
mov eax, dword ptr [esi]
mov eax, dword ptr [eax + 018h]
xor ebx, ebx
add esp, 018h
cmp eax, ebx
je short loc_5fe686
mov eax, dword ptr [eax + 4]
add eax, 010h
jmp short loc_5fe688
loc_5fe686:
xor eax, eax
loc_5fe688:
push ebx
push eax
lea ecx, [esp + 02Ch]
call near ptr _ZN7CMatrixC2EP11RwMatrixTagb
mov dword ptr [esp + 0BCh], 2
mov dword ptr [esp + 0ACh], ebx
mov dword ptr [esp + 0B0h], ebx
push ebx
push ebx
push ebx
lea ecx, [esp + 078h]
mov byte ptr [esp + 0C8h], 3
call near ptr _ZN7CMatrix12SetTranslateEfff
fld dword ptr ds:[unk_86c894]
fmul dword ptr [esi + 0Ch]
push ecx
lea ecx, [esp + 070h]
fchs
fstp dword ptr [esp]
call near ptr _ZN7CMatrix7RotateXEf
lea edx, [esp + 06Ch]
push edx
lea ecx, [esp + 028h]
call near ptr sub_411a80
fld dword ptr [esi + 0Ch]
fsin
mov eax, dword ptr [esi]
mov eax, dword ptr [eax + 014h]
lea ecx, [esp + 024h]
fmul dword ptr ds:[unk_86c88c]
fld st(0)
fmul dword ptr [eax + 018h]
fld st(1)
fmul dword ptr [eax + 014h]
fxch st(2)
fmul dword ptr [eax + 010h]
fld dword ptr [esp + 054h]
fadd st(0), st(1)
fstp dword ptr [esp + 054h]
fstp st(0)
fld dword ptr [esp + 058h]
fadd st(0), st(2)
fstp dword ptr [esp + 058h]
fstp st(1)
fld dword ptr [esi + 014h]
fcos
fdivr dword ptr ds:[unk_86c890]
fsub dword ptr ds:[unk_86c890]
fld dword ptr [esp + 05Ch]
fadd st(0), st(2)
fadd st(0), st(1)
fstp dword ptr [esp + 05Ch]
fstp st(0)
fstp st(0)
call near ptr _ZNK7CMatrix8UpdateRWEv
mov ecx, dword ptr [esi]
call near ptr _ZN7CEntity13UpdateRwFrameEv
lea ecx, [esp + 06Ch]
mov byte ptr [esp + 0BCh], 2
call near ptr _ZN7CMatrixD2Ev
lea ecx, [esp + 024h]
mov dword ptr [esp + 0BCh], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
loc_5fe773:
fld dword ptr [esi + 014h]
fcomp dword ptr ds:[unk_858c58]
fnstsw ax
test ah, 041h
je short loc_5fe79f
fld dword ptr [esi + 014h]
fcomp dword ptr ds:[unk_86c310]
fnstsw ax
test ah, 5
jnp short loc_5fe79f
mov dword ptr [esi + 014h], 0
jmp near ptr loc_5fe898
loc_5fe79f:
push 02Bh
push edi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
mov edx, dword ptr [ebp + 010h]
mov ebx, eax
lea ecx, [ebx + ebx*2]
mov eax, dword ptr [edx + ecx*8 + 010h]
push edi
mov dword ptr [esp + 020h], eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
shl ebx, 6
fld dword ptr [eax + ebx*1 + 024h]
add eax, ebx
fld dword ptr [eax + 020h]
fpatan
mov ecx, dword ptr [esi]
fsub dword ptr [ecx + 0558h]
fstp dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 01Ch]
push edx
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fld st(0)
fcos
add esp, 010h
push 1
push ecx
mov ecx, dword ptr [esp + 01Ch]
lea eax, [esp + 020h]
mov dword ptr [esp + 020h], 0
fstp dword ptr [esp + 024h]
fsin
fstp dword ptr [esp + 028h]
fld dword ptr [esi + 014h]
fmul dword ptr ds:[_radToDeg]
fstp dword ptr [esp]
push eax
push ecx
call near ptr _RtQuatRotate
push 035h
push edi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
mov ebx, eax
mov eax, dword ptr [ebp + 010h]
lea edx, [ebx + ebx*2]
mov ebp, dword ptr [eax + edx*8 + 010h]
push edi
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
shl ebx, 6
fld dword ptr [eax + ebx*1 + 024h]
add eax, ebx
fld dword ptr [eax + 020h]
fpatan
mov ecx, dword ptr [esi]
fsub dword ptr [ecx + 0558h]
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
push edx
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fld st(0)
fcos
add esp, 020h
push 1
fstp dword ptr [esp + 020h]
fsin
fstp dword ptr [esp + 024h]
fld dword ptr [esi + 014h]
fmul dword ptr ds:[_radToDeg]
push ecx
lea eax, [esp + 020h]
fstp dword ptr [esp]
push eax
push ebp
call near ptr _RtQuatRotate
mov eax, dword ptr [esi]
mov ecx, dword ptr [eax + 0470h]
add esp, 010h
or ecx, 04000h
mov dword ptr [eax + 0470h], ecx
loc_5fe898:
mov eax, dword ptr [esi + 01Ch]
mov ecx, dword ptr [esp + 0B4h]
pop edi
and eax, 0FFFFFFF7h
mov dword ptr [esi + 01Ch], eax
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 0B0h
ret
db 090h,090h,090h,090h,090h,090h
.text ends
end
