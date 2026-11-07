.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CWorld24CameraToIgnoreThisObjectEP7CEntity:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN13CPedModelInfo25AnimatePedColModelSkinnedEP7RpClump:near
extern _ZN14CCollisionDataC2Ev:near
extern _ZN6CWorld13pIgnoreEntityE:byte
extern _ZN6CWorld14bIncludeBikersE:byte
extern _ZN6CWorld16bIncludeCarTyresE:byte
extern _ZN6CWorld16bIncludeDeadPedsE:byte
extern _ZN6CWorld17fWeaponSpreadRateE:byte
extern _ZN6CWorld19ms_nCurrentScanCodeE:byte
extern _ZN7CEntity11GetColModelEv:near
extern _ZN9CColModelC2Ev:near
extern _ZN9CColModelD2Ev:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZNK4CPed7IsAliveEv:near
extern _eh_handler_566ee0:near
extern fZero:byte
extern sub_40fc80:near
extern sub_417950:near
extern unk_858b8c:byte
extern unk_9655d0:byte
extern unk_b7cd60:byte
public sub_566ee0
public loc_566f8a
public loc_566fad
public loc_566fc6
public loc_566fd0
public loc_566fe0
public loc_567020
public loc_56703c
public loc_56707b
public loc_567097
public loc_5670ad
public loc_5670bc
public loc_5670fc
public loc_5670ff
public loc_567180
public loc_56719d
public loc_5671b7
public loc_567202
public loc_567261
public loc_56727e
public loc_5672bb
public loc_567337
public loc_567351
public loc_567390
public loc_56739d
public loc_5673ec
public loc_56740c
public loc_56740e
public loc_567475
public loc_567477
public loc_56748d
public loc_5674bc
public loc_5674c3
.text segment byte public use32 'CODE'
sub_566ee0:
push -1
push offset _eh_handler_566ee0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 011Ch
mov ecx, dword ptr [esp + 012Ch]
push ebp
push esi
mov esi, dword ptr [ecx]
push edi
mov edi, dword ptr [esp + 0144h]
mov eax, dword ptr [edi]
lea ecx, [esp + 024h]
mov dword ptr [esp + 014h], eax
mov byte ptr [esp + 012h], 0
mov byte ptr [esp + 011h], 0
mov byte ptr [esp + 013h], 0
call near ptr _ZN9CColModelC2Ev
xor ebp, ebp
lea ecx, [esp + 054h]
mov dword ptr [esp + 0130h], ebp
call near ptr _ZN14CCollisionDataC2Ev
mov al, byte ptr ds:[_ZN6CWorld16bIncludeCarTyresE]
test al, al
je short loc_566f8a
cmp esi, ebp
je near ptr loc_56748d
mov eax, dword ptr [esi]
mov dl, byte ptr [eax + 036h]
and dl, 7
cmp dl, 2
jne short loc_566f8a
lea eax, [esp + 054h]
lea ecx, [esp + 0B0h]
mov byte ptr [esp + 013h], 1
mov dword ptr [esp + 050h], eax
mov dword ptr [esp + 05Ch], ecx
mov word ptr [esp + 054h], 6
mov byte ptr [esp + 05Ah], 0
mov word ptr [esp + 056h], bp
mov word ptr [esp + 058h], bp
loc_566f8a:
cmp esi, ebp
je near ptr loc_56748d
mov al, byte ptr ds:[_ZN6CWorld16bIncludeDeadPedsE]
test al, al
je short loc_566fad
mov eax, dword ptr [esi]
mov dl, byte ptr [eax + 036h]
and dl, 7
cmp dl, 3
jne short loc_566fad
mov byte ptr [esp + 012h], 1
loc_566fad:
mov al, byte ptr ds:[_ZN6CWorld14bIncludeBikersE]
test al, al
je short loc_566fc6
mov eax, dword ptr [esi]
mov al, byte ptr [eax + 036h]
and al, 7
cmp al, 3
jne short loc_566fc6
mov byte ptr [esp + 011h], 1
loc_566fc6:
push ebx
mov ebx, dword ptr [esp + 0140h]
jmp short loc_566fe0
loc_566fd0:
mov esi, dword ptr [esp + 024h]
jmp short loc_566fe0
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_566fe0:
mov edi, dword ptr [esi]
mov dx, word ptr ds:[_ZN6CWorld19ms_nCurrentScanCodeE]
cmp word ptr [edi + 02Ch], dx
mov ecx, dword ptr [esi + 4]
mov dword ptr [esp + 024h], ecx
je near ptr loc_567477
cmp edi, dword ptr ds:[_ZN6CWorld13pIgnoreEntityE]
je near ptr loc_567477
test byte ptr [edi + 01Ch], 1
jne short loc_567020
mov al, byte ptr [esp + 016h]
test al, al
jne short loc_567020
mov al, byte ptr [esp + 015h]
test al, al
je near ptr loc_567477
loc_567020:
mov al, byte ptr [esp + 0154h]
test al, al
je short loc_56703c
push edi
call near ptr _ZN6CWorld24CameraToIgnoreThisObjectEP7CEntity
add esp, 4
test al, al
jne near ptr loc_567477
loc_56703c:
mov ax, word ptr ds:[_ZN6CWorld19ms_nCurrentScanCodeE]
mov dl, byte ptr [edi + 036h]
mov word ptr [edi + 02Ch], ax
mov ecx, dword ptr [esp + 018h]
mov al, byte ptr [edi + 01Ch]
and dl, 7
cmp dl, 3
mov dword ptr [esp + 01Ch], ecx
jne short loc_5670ad
test al, 1
jne short loc_567097
cmp dword ptr [edi + 0FCh], ebp
jne short loc_567097
mov al, byte ptr [esp + 016h]
test al, al
je short loc_56707b
mov ecx, edi
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je short loc_567097
loc_56707b:
mov al, byte ptr [esp + 015h]
test al, al
je near ptr loc_56727e
test dword ptr [edi + 0478h], 0100000h
je near ptr loc_56727e
loc_567097:
movsx eax, word ptr [edi + 022h]
mov edx, dword ptr [edi + 018h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
push edx
call near ptr _ZN13CPedModelInfo25AnimatePedColModelSkinnedEP7RpClump
jmp short loc_5670bc
loc_5670ad:
test al, 1
je near ptr loc_56727e
mov ecx, edi
call near ptr _ZN7CEntity11GetColModelEv
loc_5670bc:
mov esi, eax
cmp esi, ebp
je near ptr loc_56727e
mov ebp, dword ptr [esi + 02Ch]
test ebp, ebp
je near ptr loc_56727e
fld dword ptr ds:[_ZN6CWorld17fWeaponSpreadRateE]
mov dword ptr [esp + 010h], 0
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_56719d
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_5670fc
add eax, 030h
jmp short loc_5670ff
loc_5670fc:
lea eax, [edi + 4]
loc_5670ff:
fld dword ptr [eax + 8]
xor ecx, ecx
fsub dword ptr [ebx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ebx + 4]
fld dword ptr [eax]
fsub dword ptr [ebx]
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
fmul dword ptr ds:[_ZN6CWorld17fWeaponSpreadRateE]
fstp dword ptr [esp + 010h]
fld dword ptr [esi]
fsub dword ptr [esp + 010h]
fstp dword ptr [esi]
fld dword ptr [esi + 4]
fsub dword ptr [esp + 010h]
fstp dword ptr [esi + 4]
fld dword ptr [esi + 8]
fsub dword ptr [esp + 010h]
fstp dword ptr [esi + 8]
fld dword ptr [esp + 010h]
fadd dword ptr [esi + 0Ch]
fstp dword ptr [esi + 0Ch]
fld dword ptr [esp + 010h]
fadd dword ptr [esi + 010h]
fstp dword ptr [esi + 010h]
fld dword ptr [esp + 010h]
fadd dword ptr [esi + 014h]
fstp dword ptr [esi + 014h]
fld dword ptr [esp + 010h]
fadd dword ptr [esi + 024h]
fstp dword ptr [esi + 024h]
cmp word ptr [ebp], cx
jle short loc_56719d
xor edx, edx
nop
loc_567180:
mov eax, dword ptr [ebp + 8]
fld dword ptr [esp + 010h]
fadd dword ptr [eax + edx*1 + 0Ch]
lea eax, [eax + edx*1 + 0Ch]
inc ecx
add edx, 014h
fstp dword ptr [eax]
movsx eax, word ptr [ebp]
cmp ecx, eax
jl short loc_567180
loc_56719d:
mov eax, dword ptr [edi + 014h]
test eax, eax
jne short loc_5671b7
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [edi + 014h]
push ecx
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5671b7:
mov edx, dword ptr [esp + 0158h]
mov ecx, dword ptr [esp + 0150h]
mov eax, dword ptr [edi + 014h]
push edx
push ecx
mov ecx, dword ptr [esp + 014Ch]
lea edx, [esp + 020h]
push edx
push ecx
push esi
push eax
push ebx
call near ptr sub_417950
add esp, 01Ch
test al, al
je short loc_567202
mov edx, dword ptr [esp + 014Ch]
mov dword ptr [edx], edi
mov ecx, dword ptr ds:[unk_b7cd60]
mov eax, dword ptr ds:[unk_9655d0]
add ecx, eax
mov dword ptr ds:[unk_b7cd60], ecx
loc_567202:
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_56727e
fld dword ptr [esp + 010h]
xor ecx, ecx
fadd dword ptr [esi]
fstp dword ptr [esi]
fld dword ptr [esp + 010h]
fadd dword ptr [esi + 4]
fstp dword ptr [esi + 4]
fld dword ptr [esp + 010h]
fadd dword ptr [esi + 8]
fstp dword ptr [esi + 8]
fld dword ptr [esi + 0Ch]
fsub dword ptr [esp + 010h]
fstp dword ptr [esi + 0Ch]
fld dword ptr [esi + 010h]
fsub dword ptr [esp + 010h]
fstp dword ptr [esi + 010h]
fld dword ptr [esi + 014h]
fsub dword ptr [esp + 010h]
fstp dword ptr [esi + 014h]
fld dword ptr [esi + 024h]
fsub dword ptr [esp + 010h]
fstp dword ptr [esi + 024h]
cmp word ptr [ebp], cx
jle short loc_56727e
xor edx, edx
loc_567261:
mov eax, dword ptr [ebp + 8]
fld dword ptr [eax + edx*1 + 0Ch]
lea eax, [eax + edx*1 + 0Ch]
fsub dword ptr [esp + 010h]
inc ecx
add edx, 014h
fstp dword ptr [eax]
movsx eax, word ptr [ebp]
cmp ecx, eax
jl short loc_567261
loc_56727e:
mov al, byte ptr [esp + 017h]
test al, al
je near ptr loc_567477
mov edx, dword ptr [edi]
lea eax, [esp + 028h]
push eax
mov ecx, edi
call dword ptr [edx + 0ACh]
test al, al
je near ptr loc_567477
mov eax, dword ptr [edi + 014h]
test eax, eax
jne short loc_5672bb
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [edi + 014h]
push ecx
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5672bb:
mov edx, dword ptr [esp + 0158h]
mov eax, dword ptr [edi + 014h]
push edx
push 0
lea ecx, [esp + 024h]
push ecx
lea edx, [esp + 094h]
push edx
lea ecx, [esp + 038h]
push ecx
push eax
push ebx
call near ptr sub_417950
add esp, 01Ch
test al, al
je near ptr loc_567477
fld dword ptr [esp + 01Ch]
mov eax, dword ptr ds:[unk_b7cd60]
mov edx, dword ptr ds:[unk_9655d0]
fcomp dword ptr [esp + 018h]
add eax, edx
mov dword ptr ds:[unk_b7cd60], eax
fnstsw ax
test ah, 5
jp short loc_567337
mov eax, dword ptr [esp + 01Ch]
lea ecx, [esp + 088h]
push ecx
mov ecx, dword ptr [esp + 0148h]
mov dword ptr [esp + 01Ch], eax
call near ptr sub_40fc80
mov edx, dword ptr [esp + 014Ch]
mov dword ptr [edx], edi
jmp near ptr loc_567477
loc_567337:
mov eax, dword ptr [edi + 014h]
test eax, eax
jne short loc_567351
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [edi + 014h]
push eax
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_567351:
fld dword ptr [ebx + 018h]
mov eax, dword ptr [edi + 014h]
test eax, eax
fsub dword ptr [ebx + 8]
fld dword ptr [ebx + 014h]
fsub dword ptr [ebx + 4]
fld dword ptr [ebx + 010h]
fsub dword ptr [ebx]
fxch st(1)
fmul dword ptr [eax + 4]
fxch st(2)
fmul dword ptr [eax + 8]
faddp st(2), st(0)
fmul dword ptr [eax]
faddp st(1), st(0)
fstp dword ptr [esp + 020h]
jne short loc_567390
mov ecx, edi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [edi + 014h]
push ecx
lea ecx, [edi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_567390:
mov eax, dword ptr [edi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_56739d
lea ecx, [edi + 4]
loc_56739d:
fld dword ptr [esp + 090h]
fsub dword ptr [ecx + 8]
fld dword ptr [esp + 08Ch]
fsub dword ptr [ecx + 4]
fld dword ptr [esp + 088h]
fsub dword ptr [ecx]
fxch st(1)
fmul dword ptr [eax + 4]
fxch st(2)
fmul dword ptr [eax + 8]
faddp st(2), st(0)
fld st(0)
fmul dword ptr [eax]
faddp st(2), st(0)
fstp st(0)
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_5673ec
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_56740c
loc_5673ec:
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_567475
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_567477
jmp short loc_56740e
loc_56740c:
fstp st(0)
loc_56740e:
fld dword ptr [ebx + 018h]
fsub dword ptr [ebx + 8]
fld dword ptr [ebx + 014h]
fsub dword ptr [ebx + 4]
fld dword ptr [ebx + 010h]
fsub dword ptr [ebx]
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
fld dword ptr [esp + 020h]
fabs
fdiv st(0), st(1)
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_567477
mov edx, dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 0144h]
lea eax, [esp + 088h]
push eax
mov dword ptr [esp + 01Ch], edx
call near ptr sub_40fc80
mov ecx, dword ptr [esp + 014Ch]
mov dword ptr [ecx], edi
jmp short loc_567477
loc_567475:
fstp st(0)
loc_567477:
mov eax, dword ptr [esp + 024h]
xor ebp, ebp
cmp eax, ebp
jne near ptr loc_566fd0
mov edi, dword ptr [esp + 0148h]
pop ebx
loc_56748d:
fld dword ptr [esp + 014h]
mov dword ptr [esp + 050h], ebp
fcomp dword ptr [edi]
lea ecx, [esp + 024h]
mov dword ptr [esp + 0130h], 0FFFFFFFFh
fnstsw ax
test ah, 5
jp short loc_5674bc
mov edx, dword ptr [esp + 014h]
mov dword ptr [edi], edx
call near ptr _ZN9CColModelD2Ev
mov al, 1
jmp short loc_5674c3
loc_5674bc:
call near ptr _ZN9CColModelD2Ev
xor al, al
loc_5674c3:
mov ecx, dword ptr [esp + 0128h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
add esp, 0128h
ret
db 090h,090h,090h,090h,090h
.text ends
end
