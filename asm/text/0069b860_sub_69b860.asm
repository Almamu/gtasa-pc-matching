.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN6CPools14ms_pObjectPoolE:byte
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern _ZN7CVector9NormaliseEv:near
extern sub_5a1b60:near
extern sub_699ff0:near
extern unk_858b4c:byte
extern unk_858ce8:byte
extern unk_858ef0:byte
extern unk_c1a318:byte
extern unk_c1a31c:byte
extern unk_c1a43c:byte
public sub_69b860
public loc_69b8a0
public loc_69b996
public loc_69b9c2
public loc_69b9c8
public loc_69b9cc
public loc_69b9d4
public loc_69b9f0
public loc_69ba43
public loc_69ba46
public loc_69bb0c
public loc_69bb0e
public loc_69bb16
.text segment byte public use32 'CODE'
sub_69b860:
sub esp, 0158h
push ebx
push ebp
mov ebp, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
push esi
push edi
xor eax, eax
mov dword ptr ds:[unk_c1a318], 0
mov ecx, 6
mov edi, offset unk_c1a43c
rep stosd
mov ebx, dword ptr [ebp + 8]
test ebx, ebx
je near ptr loc_69b9d4
mov ecx, ebx
imul ecx, ecx, 0A18h
jmp short loc_69b8a0
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_69b8a0:
mov eax, dword ptr [ebp + 4]
mov dl, byte ptr [ebx + eax*1 - 1]
dec ebx
sub ecx, 0A18h
test dl, dl
mov dword ptr [esp + 01Ch], ecx
js near ptr loc_69b9cc
mov esi, dword ptr [ebp]
add esi, ecx
je near ptr loc_69b9cc
mov eax, dword ptr [esi + 0590h]
test eax, eax
jne near ptr loc_69b9cc
fld dword ptr [esi + 04Ch]
fld dword ptr [esi + 048h]
fld dword ptr [esi + 044h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fcomp dword ptr ds:[unk_858b4c]
fnstsw ax
test ah, 5
jp near ptr loc_69b9cc
movsx edx, word ptr [esi + 022h]
mov eax, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [eax + 014h]
fld dword ptr [edx + 014h]
fcomp dword ptr ds:[unk_858ce8]
fnstsw ax
test ah, 5
jp near ptr loc_69b9cc
xor eax, eax
mov dword ptr [esp + 02Ch], 0
mov ecx, 6
lea edi, [esp + 0150h]
rep stosd
mov ecx, dword ptr [esp + 0178h]
push ecx
mov ecx, dword ptr [esi + 014h]
lea eax, [edx + 0Ch]
push eax
mov eax, dword ptr [esp + 0174h]
push edx
add edx, 018h
push edx
push ecx
mov ecx, dword ptr [esp + 0184h]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 0194h]
mov dword ptr [edx + 4], ecx
lea ecx, [esp + 04Ch]
push ecx
mov dword ptr [edx + 8], eax
call near ptr sub_699ff0
mov eax, dword ptr [esp + 050h]
add esp, 024h
test eax, eax
jle short loc_69b9c8
mov edx, eax
mov eax, dword ptr ds:[unk_c1a318]
lea ecx, [esp + 030h]
loc_69b996:
cmp eax, 018h
jge short loc_69b9c2
lea eax, [eax + eax*2]
lea eax, [eax*4 + unk_c1a31c]
mov esi, ecx
mov edi, dword ptr [esi]
mov dword ptr [eax], edi
mov edi, dword ptr [esi + 4]
mov esi, dword ptr [esi + 8]
mov dword ptr [eax + 4], edi
mov dword ptr [eax + 8], esi
mov eax, dword ptr ds:[unk_c1a318]
inc eax
mov dword ptr ds:[unk_c1a318], eax
loc_69b9c2:
add ecx, 0Ch
dec edx
jne short loc_69b996
loc_69b9c8:
mov ecx, dword ptr [esp + 01Ch]
loc_69b9cc:
test ebx, ebx
jne near ptr loc_69b8a0
loc_69b9d4:
mov ebp, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
mov edi, dword ptr [ebp + 8]
test edi, edi
je near ptr loc_69bb16
mov ebx, edi
imul ebx, ebx, 019Ch
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_69b9f0:
mov ecx, dword ptr [ebp + 4]
mov al, byte ptr [edi + ecx*1 - 1]
dec edi
sub ebx, 019Ch
test al, al
js near ptr loc_69bb0e
mov esi, dword ptr [ebp]
add esi, ebx
je near ptr loc_69bb0e
mov edx, dword ptr [esi + 014h]
fld dword ptr [edx + 028h]
fcomp dword ptr ds:[unk_858ef0]
fnstsw ax
test ah, 041h
jne near ptr loc_69bb0e
mov ecx, esi
call near ptr sub_5a1b60
test al, al
je near ptr loc_69bb0e
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_69ba43
add eax, 030h
jmp short loc_69ba46
loc_69ba43:
lea eax, [esi + 4]
loc_69ba46:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 010h], ecx
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 016Ch]
mov dword ptr [esp + 014h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 018h], eax
fld st(0)
fld dword ptr [esp + 014h]
fsub dword ptr [esp + 0170h]
fst dword ptr [esp + 01Ch]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr [esp + 0178h]
fnstsw ax
test ah, 5
jp short loc_69bb0c
mov ecx, dword ptr [esp + 01Ch]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 018h]
mov dword ptr [esp + 024h], ecx
fsub dword ptr [esp + 0174h]
lea ecx, [esp + 020h]
fstp dword ptr [esp + 028h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 020h]
fadd dword ptr [esp + 010h]
mov eax, dword ptr ds:[unk_c1a318]
cmp eax, 018h
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
jge short loc_69bb0e
mov ecx, dword ptr [esp + 010h]
lea edx, [eax + eax*2]
lea eax, [edx*4 + unk_c1a31c]
mov edx, dword ptr [esp + 014h]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 018h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
inc dword ptr ds:[unk_c1a318]
jmp short loc_69bb0e
loc_69bb0c:
fstp st(0)
loc_69bb0e:
test edi, edi
jne near ptr loc_69b9f0
loc_69bb16:
pop edi
pop esi
pop ebp
pop ebx
add esp, 0158h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
