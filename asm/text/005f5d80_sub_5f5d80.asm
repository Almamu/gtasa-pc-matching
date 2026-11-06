.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN20CPedGeometryAnalyser21LiesInsideBoundingBoxERK4CPedRK7CVectorR7CEntity:near
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern __ftol2:near
extern fZero:byte
extern sub_5f5a30:near
extern unk_86c6a4:byte
extern unk_8d22b0:byte
extern unk_b7cd60:byte
public sub_5f5d80
public loc_5f5db2
public loc_5f5dc5
public loc_5f5dd0
public loc_5f5de7
public loc_5f5dea
public loc_5f5eb7
public loc_5f5ed8
public loc_5f5ee0
public loc_5f5ef7
public loc_5f5efa
public loc_5f5fcb
public loc_5f6036
public loc_5f60d2
public loc_5f60f8
public loc_5f60fe
.text segment byte public use32 'CODE'
sub_5f5d80:
mov eax, dword ptr [esp + 8]
mov edx, dword ptr [eax]
sub esp, 044h
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 05Ch]
mov ecx, esi
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
mov ecx, dword ptr [esp + 054h]
mov eax, dword ptr [ecx + 014h]
test eax, eax
push edi
lea ebx, [eax + 030h]
jne short loc_5f5db2
lea ebx, [ecx + 4]
loc_5f5db2:
mov eax, dword ptr [ecx + 047Ch]
add eax, 0E0h
mov dword ptr [esp + 05Ch], eax
xor ebp, ebp
jmp short loc_5f5dd0
loc_5f5dc5:
mov eax, dword ptr [esp + 05Ch]
mov ecx, dword ptr [esp + 058h]
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5f5dd0:
mov edi, dword ptr [eax + ebp*4]
test edi, edi
je near ptr loc_5f5eb7
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_5f5de7
add eax, 030h
jmp short loc_5f5dea
loc_5f5de7:
lea eax, [edi + 4]
loc_5f5dea:
fld dword ptr [eax]
fsub dword ptr [esi]
fld dword ptr [eax + 4]
fsub dword ptr [esi + 4]
fld dword ptr [eax + 8]
fsub dword ptr [esi + 8]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fld dword ptr ds:[unk_86c6a4]
fmul dword ptr ds:[unk_86c6a4]
fcompp
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 041h
fstp st(0)
jne near ptr loc_5f5eb7
push edi
push esi
push ecx
call near ptr _ZN20CPedGeometryAnalyser21LiesInsideBoundingBoxERK4CPedRK7CVectorR7CEntity
add esp, 0Ch
test al, al
je short loc_5f5eb7
mov edx, dword ptr [esp + 058h]
lea ecx, [esp + 060h]
push ecx
push edi
push esi
push edx
call near ptr sub_5f5a30
add esp, 010h
test al, al
jne short loc_5f5eb7
fld dword ptr [esi]
lea ecx, [esp + 01Ch]
fsub dword ptr [ebx]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esi + 4]
fsub dword ptr [ebx + 4]
fstp dword ptr [esp + 020h]
fld dword ptr [esi + 8]
fsub dword ptr [ebx + 8]
fstp dword ptr [esp + 024h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr ds:[unk_8d22b0]
fadd dword ptr [esp + 060h]
fld dword ptr [esp + 01Ch]
fmul st(0), st(1)
fld dword ptr [esp + 020h]
fmul st(0), st(2)
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
fmul st(0), st(2)
fstp dword ptr [esp + 024h]
fld dword ptr [esi]
fsub st(0), st(1)
fstp dword ptr [esi]
fstp st(0)
fstp st(0)
fld dword ptr [esi + 4]
fsub dword ptr [esp + 020h]
fstp dword ptr [esi + 4]
fld dword ptr [esi + 8]
fsub dword ptr [esp + 024h]
fstp dword ptr [esi + 8]
loc_5f5eb7:
inc ebp
cmp ebp, 010h
jl near ptr loc_5f5dc5
mov eax, dword ptr [esp + 058h]
mov eax, dword ptr [eax + 047Ch]
add eax, 0130h
mov dword ptr [esp + 05Ch], eax
xor ebp, ebp
jmp short loc_5f5ee0
loc_5f5ed8:
mov eax, dword ptr [esp + 05Ch]
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_5f5ee0:
mov edi, dword ptr [eax + ebp*4]
test edi, edi
je near ptr loc_5f5fcb
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_5f5ef7
add eax, 030h
jmp short loc_5f5efa
loc_5f5ef7:
lea eax, [edi + 4]
loc_5f5efa:
fld dword ptr [eax]
fsub dword ptr [esi]
fld dword ptr [eax + 4]
fsub dword ptr [esi + 4]
fld dword ptr [eax + 8]
fsub dword ptr [esi + 8]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fld dword ptr ds:[unk_86c6a4]
fmul dword ptr ds:[unk_86c6a4]
fcompp
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 041h
fstp st(0)
jne near ptr loc_5f5fcb
mov ecx, dword ptr [esp + 058h]
push edi
push esi
push ecx
call near ptr _ZN20CPedGeometryAnalyser21LiesInsideBoundingBoxERK4CPedRK7CVectorR7CEntity
add esp, 0Ch
test al, al
je short loc_5f5fcb
mov eax, dword ptr [esp + 058h]
lea edx, [esp + 060h]
push edx
push edi
push esi
push eax
call near ptr sub_5f5a30
add esp, 010h
test al, al
jne short loc_5f5fcb
fld dword ptr [esi]
lea ecx, [esp + 01Ch]
fsub dword ptr [ebx]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esi + 4]
fsub dword ptr [ebx + 4]
fstp dword ptr [esp + 020h]
fld dword ptr [esi + 8]
fsub dword ptr [ebx + 8]
fstp dword ptr [esp + 024h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr ds:[unk_8d22b0]
fadd dword ptr [esp + 060h]
fld dword ptr [esp + 01Ch]
fmul st(0), st(1)
fld dword ptr [esp + 020h]
fmul st(0), st(2)
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
fmul st(0), st(2)
fstp dword ptr [esp + 024h]
fld dword ptr [esi]
fsub st(0), st(1)
fstp dword ptr [esi]
fstp st(0)
fstp st(0)
fld dword ptr [esi + 4]
fsub dword ptr [esp + 020h]
fstp dword ptr [esi + 4]
fld dword ptr [esi + 8]
fsub dword ptr [esp + 024h]
fstp dword ptr [esi + 8]
loc_5f5fcb:
inc ebp
cmp ebp, 010h
jl near ptr loc_5f5ed8
fld dword ptr [ebx]
lea ecx, [esp + 010h]
fsub dword ptr [esi]
fstp dword ptr [esp + 010h]
fld dword ptr [ebx + 4]
fsub dword ptr [esi + 4]
fstp dword ptr [esp + 014h]
fld dword ptr [ebx + 8]
fsub dword ptr [esi + 8]
fstp dword ptr [esp + 018h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr ds:[unk_8d22b0]
xor ebp, ebp
fld dword ptr [esp + 010h]
fmul st(0), st(1)
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fmul st(0), st(1)
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
fmul st(0), st(1)
fstp dword ptr [esp + 018h]
fstp st(0)
fld dword ptr ds:[unk_86c6a4]
fdiv dword ptr ds:[unk_8d22b0]
call near ptr __ftol2
mov edi, eax
inc edi
loc_5f6036:
cmp ebp, edi
jge near ptr loc_5f60fe
fld dword ptr [ebx]
inc ebp
fsub dword ptr [esi]
fld dword ptr [ebx + 4]
fsub dword ptr [esi + 4]
fld dword ptr [ebx + 8]
fsub dword ptr [esi + 8]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fld dword ptr ds:[unk_86c6a4]
fmul dword ptr ds:[unk_86c6a4]
fcompp
fnstsw ax
test ah, 041h
jne near ptr loc_5f60f8
fld dword ptr [esp + 018h]
fmul st(0), st(1)
fxch st(2)
fmul dword ptr [esp + 014h]
faddp st(2), st(0)
fxch st(2)
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
fstp st(0)
test ah, 1
jne short loc_5f60fe
push 0
push 0
push 0
push 1
push 0
push 0
push 0
push 1
lea ecx, [esp + 078h]
push ecx
lea edx, [esp + 04Ch]
push edx
push esi
push ebx
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
mov eax, dword ptr ds:[unk_b7cd60]
add esp, 030h
and eax, 080000001h
jns short loc_5f60d2
dec eax
or eax, 0FFFFFFFEh
inc eax
loc_5f60d2:
cmp eax, 1
jne short loc_5f60fe
fld dword ptr [esp + 010h]
fadd dword ptr [esi]
fstp dword ptr [esi]
fld dword ptr [esp + 014h]
fadd dword ptr [esi + 4]
fstp dword ptr [esi + 4]
fld dword ptr [esp + 018h]
fadd dword ptr [esi + 8]
fstp dword ptr [esi + 8]
jmp near ptr loc_5f6036
loc_5f60f8:
fstp st(0)
fstp st(0)
fstp st(0)
loc_5f60fe:
pop edi
pop esi
pop ebp
pop ebx
add esp, 044h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
