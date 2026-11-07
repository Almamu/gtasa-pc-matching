.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__MagnitudeSqr:near
extern CVector__Scale_0:near
extern CVector__Sub:near
extern _Z30RpAnimBlendClumpGetAssociationP7RpClumpj:near
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZmlRK7CMatrixRK7CVector:near
extern _max:near
extern _max_0:near
extern _vectorOpPlus:near
extern dotProduct:near
extern dummy_4EEA80:near
extern fZero:byte
extern sub_5dec10:near
extern sub_601d70:near
extern sub_645700:near
extern sub_685000:near
extern unk_858620:byte
extern unk_858b90:byte
extern unk_858ca0:byte
extern unk_85a5c4:byte
extern unk_86fc78:byte
public _ZN28CTaskComplexWalkAlongsidePed14ControlSubTaskEP4CPed
public loc_68519e
public loc_6851a9
public loc_6851f1
public loc_6851f6
public loc_685203
public loc_685212
public loc_685215
public loc_685288
public loc_68533b
public loc_685391
public loc_685400
public loc_68545e
public loc_6854bc
public loc_685506
public loc_68550c
public loc_685567
public loc_68556d
public loc_685575
public loc_68558b
public loc_6855e1
.text segment byte public use32 'CODE'
_ZN28CTaskComplexWalkAlongsidePed14ControlSubTaskEP4CPed:
sub esp, 03Ch
push ebx
push esi
mov esi, ecx
mov eax, dword ptr [esi + 0Ch]
xor ebx, ebx
cmp eax, ebx
jne short loc_6851a9
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [esp + 048h]
mov eax, dword ptr [ecx]
push ebx
push 1
push edx
call dword ptr [eax + 018h]
test al, al
je short loc_68519e
pop esi
xor eax, eax
pop ebx
add esp, 03Ch
ret 4
loc_68519e:
mov eax, dword ptr [esi + 8]
pop esi
pop ebx
add esp, 03Ch
ret 4
loc_6851a9:
push edi
mov edi, dword ptr [esp + 04Ch]
mov eax, dword ptr [edi + 018h]
push ebx
push eax
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
mov ecx, dword ptr [esi + 0Ch]
mov edx, dword ptr [ecx + 018h]
push ebx
push edx
mov dword ptr [esp + 020h], eax
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
mov dword ptr [esp + 028h], eax
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 047Ch]
add esp, 010h
call near ptr sub_601d70
cmp eax, 4
je short loc_6851f1
cmp eax, 6
je short loc_6851f1
cmp eax, 7
mov byte ptr [esp + 0Eh], bl
jne short loc_6851f6
loc_6851f1:
mov byte ptr [esp + 0Eh], 1
loc_6851f6:
mov eax, dword ptr [edi + 014h]
cmp eax, ebx
lea ecx, [eax + 030h]
jne short loc_685203
lea ecx, [edi + 4]
loc_685203:
mov eax, dword ptr [esi + 0Ch]
mov edx, dword ptr [eax + 014h]
cmp edx, ebx
je short loc_685212
lea eax, [edx + 030h]
jmp short loc_685215
loc_685212:
add eax, 4
loc_685215:
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 030h]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fstp dword ptr [esp + 034h]
fld dword ptr [eax + 8]
mov edx, dword ptr [esp + 034h]
fsub dword ptr [ecx + 8]
mov ecx, dword ptr [esp + 030h]
mov dword ptr [esp + 028h], edx
mov dword ptr [esp + 024h], ecx
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 028h]
mov eax, dword ptr [esp + 038h]
fmul dword ptr [esp + 028h]
mov dword ptr [esp + 02Ch], eax
fld dword ptr [esp + 024h]
mov dword ptr [esp + 02Ch], 0
fmul dword ptr [esp + 024h]
faddp st(1), st(0)
fst dword ptr [esp + 020h]
fld dword ptr [esi + 010h]
fld st(0)
fmul st(0), st(1)
fxch st(1)
fxch st(2)
fcompp
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_685288
pop edi
pop esi
xor eax, eax
pop ebx
add esp, 03Ch
ret 4
loc_685288:
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
mov byte ptr [esp + 04Ch], bl
mov byte ptr [esp + 0Dh], bl
call dword ptr [edx + 010h]
cmp eax, 038Bh
jne near ptr loc_6855e1
mov eax, dword ptr [edi + 047Ch]
lea ecx, [esi + 014h]
mov ebx, ecx
mov ecx, dword ptr [ebx]
mov edx, dword ptr [ebx + 4]
push ebp
mov ebp, dword ptr [eax + 0274h]
mov eax, dword ptr [esi + 8]
cmp ebp, 8
mov ebp, dword ptr [ebx + 8]
lea ebx, [eax + 044h]
mov dword ptr [ebx], ecx
mov dword ptr [ebx + 4], edx
mov dword ptr [ebx + 8], ebp
mov dword ptr [eax + 020h], 040400000h
mov eax, dword ptr [edi + 047Ch]
push 038Ah
lea ecx, [eax + 4]
setg byte ptr [esp + 017h]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov ebx, eax
mov eax, dword ptr [edi + 047Ch]
push 0384h
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
mov dword ptr [esp + 020h], eax
je near ptr loc_68558b
test ebx, ebx
jne near ptr loc_68558b
mov ecx, dword ptr [esi + 0Ch]
mov edx, dword ptr [ecx + 014h]
lea eax, [esi + 014h]
push eax
push edx
lea eax, [esp + 03Ch]
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
mov ebx, dword ptr [edi + 014h]
add esp, 0Ch
test ebx, ebx
lea eax, [ebx + 030h]
jne short loc_68533b
lea eax, [edi + 4]
loc_68533b:
push eax
lea ecx, [esp + 038h]
push ecx
lea edx, [esp + 048h]
push edx
call near ptr CVector__Sub
mov al, byte ptr [esp + 01Eh]
add esp, 0Ch
test al, al
mov dword ptr [esp + 048h], 0
je near ptr loc_685575
test ebx, ebx
fld dword ptr [esp + 038h]
mov ebp, dword ptr [esi + 0Ch]
mov eax, dword ptr [ebp + 014h]
fmul dword ptr [eax + 014h]
lea ecx, [ebx + 030h]
fld dword ptr [esp + 03Ch]
fmul dword ptr [eax + 018h]
faddp st(1), st(0)
fld dword ptr [esp + 034h]
fmul dword ptr [eax + 010h]
faddp st(1), st(0)
fchs
fstp dword ptr [esp + 018h]
jne short loc_685391
lea ecx, [edi + 4]
loc_685391:
add eax, 010h
push eax
push ecx
call near ptr dotProduct
fadd dword ptr [esp + 020h]
add esp, 8
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp near ptr loc_685575
lea ecx, [esp + 040h]
call near ptr CVector__MagnitudeSqr
fstp dword ptr [esp + 018h]
mov ebx, dword ptr [esp + 014h]
test ebx, ebx
je near ptr loc_685575
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 5
jp short loc_685400
mov ebp, dword ptr [ebp + 014h]
push 040000000h
add ebp, 010h
lea eax, [esp + 044h]
push ebp
push eax
call near ptr CVector__Scale_0
add esp, 0Ch
push eax
lea ecx, [esp + 038h]
call near ptr _vectorOpPlus
loc_685400:
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[unk_858620]
fnstsw ax
test ah, 5
jp short loc_68545e
fld dword ptr [ebx + 024h]
push ecx
fsub dword ptr ds:[unk_85a5c4]
fstp dword ptr [esp]
push 03F59999Ah
call near ptr _max_0
fstp dword ptr [ebx + 024h]
mov ebx, dword ptr [esp + 024h]
add esp, 8
test ebx, ebx
mov byte ptr [esp + 050h], 1
je near ptr loc_685575
fld dword ptr [ebx + 024h]
push ecx
fadd dword ptr ds:[unk_85a5c4]
fstp dword ptr [esp]
push 03FA00000h
call near ptr _max
add esp, 8
jmp near ptr loc_68556d
loc_68545e:
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[unk_858620]
fnstsw ax
test ah, 041h
jne short loc_6854bc
fld dword ptr [ebx + 024h]
push ecx
fadd dword ptr ds:[unk_85a5c4]
fstp dword ptr [esp]
push 03FA00000h
call near ptr _max
fstp dword ptr [ebx + 024h]
mov ebx, dword ptr [esp + 024h]
add esp, 8
test ebx, ebx
mov byte ptr [esp + 050h], 1
je near ptr loc_685575
fld dword ptr [ebx + 024h]
push ecx
fsub dword ptr ds:[unk_85a5c4]
fstp dword ptr [esp]
push 03F59999Ah
call near ptr _max_0
add esp, 8
jmp near ptr loc_68556d
loc_6854bc:
mov ecx, dword ptr [ebx + 024h]
mov dword ptr [esp + 014h], ecx
push ebx
mov ecx, edi
call near ptr sub_5dec10
mov edx, dword ptr [ebx + 024h]
mov ecx, dword ptr [esp + 014h]
push 03C54FDF4h
mov eax, edx
push eax
push ecx
mov dword ptr [esp + 024h], edx
call near ptr dummy_4EEA80
fld dword ptr [esp + 020h]
add esp, 0Ch
test al, al
jne short loc_68550c
fcomp dword ptr [esp + 018h]
fld dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jne short loc_685506
fsub dword ptr ds:[unk_85a5c4]
jmp short loc_68550c
loc_685506:
fadd dword ptr ds:[unk_85a5c4]
loc_68550c:
fstp dword ptr [ebx + 024h]
mov ebx, dword ptr [esp + 01Ch]
test ebx, ebx
mov byte ptr [esp + 050h], 1
je short loc_685575
mov edx, dword ptr [ebx + 024h]
mov ecx, dword ptr [esi + 0Ch]
push ebx
mov dword ptr [esp + 018h], edx
call near ptr sub_5dec10
mov eax, dword ptr [ebx + 024h]
mov edx, dword ptr [esp + 014h]
push 03C54FDF4h
mov ecx, eax
push ecx
push edx
mov dword ptr [esp + 024h], eax
call near ptr dummy_4EEA80
fld dword ptr [esp + 020h]
add esp, 0Ch
test al, al
jne short loc_68556d
fcomp dword ptr [esp + 018h]
fld dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jne short loc_685567
fsub dword ptr ds:[unk_85a5c4]
jmp short loc_68556d
loc_685567:
fadd dword ptr ds:[unk_85a5c4]
loc_68556d:
fstp dword ptr [ebx + 024h]
mov byte ptr [esp + 011h], 1
loc_685575:
mov eax, dword ptr ds:[unk_86fc78]
push 0
push eax
lea ecx, [esp + 03Ch]
push ecx
mov ecx, dword ptr [esp + 02Ch]
call near ptr sub_645700
loc_68558b:
mov al, byte ptr [esp + 013h]
test al, al
pop ebp
je short loc_6855e1
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[unk_858b90]
fnstsw ax
test ah, 5
jp short loc_6855e1
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
push 0
push 1
push edi
call dword ptr [edx + 018h]
test al, al
je short loc_6855e1
mov eax, dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 028h]
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [esi + 014h], eax
mov dword ptr [esi + 018h], ecx
push edi
push 0CBh
mov ecx, esi
mov dword ptr [esi + 01Ch], edx
call near ptr sub_685000
pop edi
pop esi
pop ebx
add esp, 03Ch
ret 4
loc_6855e1:
mov ebx, dword ptr [edi + 0478h]
movzx eax, byte ptr [esp + 04Ch]
shl eax, 010h
xor eax, ebx
and eax, 010000h
mov ecx, ebx
xor ecx, eax
mov dword ptr [edi + 0478h], ecx
mov eax, dword ptr [esi + 0Ch]
movzx ecx, byte ptr [esp + 0Dh]
mov ebx, dword ptr [eax + 0478h]
shl ecx, 010h
xor ecx, ebx
mov edx, ebx
and ecx, 010000h
xor edx, ecx
pop edi
mov dword ptr [eax + 0478h], edx
mov eax, dword ptr [esi + 8]
pop esi
pop ebx
add esp, 03Ch
ret 4
db 090h
.text ends
end
