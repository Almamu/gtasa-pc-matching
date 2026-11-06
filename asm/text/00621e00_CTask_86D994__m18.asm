.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__MagnitudeSqr:near
extern CVector__Sub:near
extern _ZN7CVector9NormaliseEv:near
extern fZero:byte
extern unk_86d9c0:byte
public CTask_86D994__m18
public loc_621e2e
public loc_621ea5
public loc_621eca
public loc_621ecd
public loc_621ed9
public loc_621edc
public loc_621f14
public loc_621f2c
public loc_621f41
public loc_621f45
.text segment byte public use32 'CODE'
CTask_86D994__m18:
mov eax, dword ptr [esp + 8]
sub esp, 018h
cmp eax, 2
push ebx
push esi
push edi
mov esi, ecx
jne short loc_621e2e
mov edx, dword ptr [esp + 030h]
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push edx
mov edx, dword ptr [esp + 02Ch]
push 2
push edx
call dword ptr [eax + 018h]
pop edi
pop esi
pop ebx
add esp, 018h
ret 0Ch
loc_621e2e:
cmp eax, 1
jne near ptr loc_621f41
mov edi, dword ptr [esp + 030h]
test edi, edi
mov ebx, dword ptr [esp + 028h]
je near ptr loc_621f2c
mov eax, dword ptr [edi]
mov ecx, edi
call dword ptr [eax + 4]
cmp eax, 1
jne near ptr loc_621f14
mov eax, dword ptr [esi + 010h]
test eax, eax
je near ptr loc_621f14
cmp dword ptr [edi + 014h], eax
jne near ptr loc_621f14
add eax, 044h
mov ecx, dword ptr [eax]
mov dword ptr [esp + 0Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 010h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 0Ch]
mov dword ptr [esp + 014h], eax
call near ptr CVector__MagnitudeSqr
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_621ea5
pop edi
fstp st(0)
pop esi
xor al, al
pop ebx
add esp, 018h
ret 0Ch
loc_621ea5:
fcomp dword ptr ds:[unk_86d9c0]
fnstsw ax
test ah, 5
jp short loc_621f14
lea ecx, [esp + 0Ch]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_621eca
add ecx, 030h
jmp short loc_621ecd
loc_621eca:
lea ecx, [eax + 4]
loc_621ecd:
mov eax, dword ptr [ebx + 014h]
test eax, eax
je short loc_621ed9
add eax, 030h
jmp short loc_621edc
loc_621ed9:
lea eax, [ebx + 4]
loc_621edc:
push ecx
push eax
lea ecx, [esp + 020h]
push ecx
call near ptr CVector__Sub
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 020h]
add esp, 0Ch
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 0Ch]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_621f45
loc_621f14:
mov edx, dword ptr [edi]
mov ecx, edi
call dword ptr [edx + 4]
cmp eax, 038h
jne short loc_621f2c
mov eax, dword ptr [esi + 010h]
test eax, eax
je short loc_621f2c
cmp dword ptr [edi + 014h], eax
je short loc_621f45
loc_621f2c:
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push edi
push 1
push ebx
call dword ptr [eax + 018h]
pop edi
pop esi
pop ebx
add esp, 018h
ret 0Ch
loc_621f41:
mov byte ptr [esi + 0Ch], 1
loc_621f45:
pop edi
pop esi
xor al, al
pop ebx
add esp, 018h
ret 0Ch
.text ends
end
