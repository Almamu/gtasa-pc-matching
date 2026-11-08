.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN4CPed20DettachPedFromEntityEv:near
extern CTaskSimpleTired__ctor:near
extern CTask_8700A8__constructor:near
extern CVector__OperatorMinus:near
extern _Z13FindPlayerPedi:near
extern _Z6InvertRK7CMatrixRS_:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN4CPed17AttachPedToEntityEP7CEntity7CVectortf11eWeaponType:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CMatrixD2Ev:near
extern _ZN7CVector15FromMultiply3X3ERK7CMatrixRKS_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZN8CGeneral27GetRadianAngleBetweenPointsEffff:near
extern _ZNK19CPedGroupMembership8IsMemberEPK4CPed:near
extern _ZNK4CPed8IsPlayerEv:near
extern __ftol2:near
extern _eh_handler_665760:near
extern fOne:byte
extern fZero:byte
extern sub_46fe60:near
extern sub_5f7f40:near
extern sub_616920:near
extern sub_665270:near
extern sub_665dc0:near
extern sub_671750:near
extern unk_858c84:byte
extern unk_c09928:byte
public CTask_86FBB4__m28
public loc_6657e6
public loc_6657f3
public loc_665816
public loc_665821
public loc_665836
public loc_665858
public loc_665879
public loc_665882
public loc_665886
public loc_6658b9
public loc_6658c5
public loc_6658c8
public loc_665942
public loc_665945
public loc_6659a6
public loc_6659b3
public loc_665a98
public loc_665ab3
public loc_665ad9
public loc_665b48
public loc_665b5a
public loc_665b60
public loc_665b7f
public loc_665bb9
public loc_665bbc
public loc_665c3c
public loc_665c5c
public loc_665cf1
public loc_665cf8
public loc_665d0b
public loc_665d0e
public loc_665d12
public loc_665d71
public loc_665d9d
public loc_665da1
.text segment byte public use32 'CODE'
CTask_86FBB4__m28:
push -1
push offset _eh_handler_665760
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 094h
push ebx
push ebp
push esi
mov esi, ecx
mov ebp, dword ptr [esi + 0Ch]
test ebp, ebp
mov eax, dword ptr [esi + 8]
push edi
mov edi, dword ptr [esp + 0B4h]
mov dword ptr [esp + 010h], eax
je near ptr loc_665836
mov cl, byte ptr [ebp + 036h]
and cl, 7
cmp cl, 3
jne near ptr loc_665836
push ebp
push edi
xor ebx, ebx
call near ptr sub_5f7f40
add esp, 8
test al, al
je short loc_665836
mov eax, dword ptr [ebp + 040h]
test ah, 1
jne short loc_665821
mov eax, dword ptr [ebp + 0568h]
test eax, eax
je short loc_6657f3
mov dl, byte ptr [eax + 036h]
and dl, 7
cmp dl, 2
jne short loc_6657f3
cmp dword ptr [edi + 0568h], eax
je short loc_6657e6
cmp dword ptr [edi + 0584h], eax
jne short loc_6657f3
loc_6657e6:
cmp dword ptr [eax + 0590h], 5
jne short loc_665821
mov ebx, eax
jmp short loc_665821
loc_6657f3:
mov ebp, dword ptr [ebp + 0584h]
test ebp, ebp
je short loc_665821
mov al, byte ptr [ebp + 036h]
and al, 7
cmp al, 2
jne short loc_665821
cmp dword ptr [edi + 0568h], ebp
je short loc_665816
cmp dword ptr [edi + 0584h], ebp
jne short loc_665821
loc_665816:
cmp dword ptr [ebp + 0590h], 5
jne short loc_665821
mov ebx, ebp
loc_665821:
mov eax, dword ptr [edi + 0FCh]
test eax, eax
je short loc_665886
test ebx, ebx
jne short loc_665882
mov ecx, edi
call near ptr _ZN4CPed20DettachPedFromEntityEv
loc_665836:
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 038Ah
je short loc_665858
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 0387h
jne near ptr loc_665d12
loc_665858:
mov eax, dword ptr [esi + 0Ch]
xor ebx, ebx
cmp eax, ebx
jne near ptr loc_665ab3
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
push ebx
push 1
push edi
call dword ptr [edx + 018h]
test al, al
je near ptr loc_665d12
loc_665879:
mov dword ptr [esp + 010h], ebx
jmp near ptr loc_665d12
loc_665882:
test eax, eax
jne short loc_665836
loc_665886:
test ebx, ebx
je short loc_665836
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 0CBh
je short loc_665836
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push 0
push 1
push edi
call dword ptr [eax + 018h]
test al, al
je short loc_665836
mov eax, dword ptr [edi + 014h]
xor esi, esi
cmp eax, esi
lea ecx, [eax + 030h]
jne short loc_6658b9
lea ecx, [edi + 4]
loc_6658b9:
mov eax, dword ptr [ebx + 014h]
cmp eax, esi
je short loc_6658c5
add eax, 030h
jmp short loc_6658c8
loc_6658c5:
lea eax, [ebx + 4]
loc_6658c8:
push ecx
push eax
lea ecx, [esp + 01Ch]
call near ptr CVector__OperatorMinus
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [esp + 018h]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [esp + 020h], ecx
lea ecx, [esp + 020h]
mov dword ptr [esp + 024h], edx
mov dword ptr [esp + 028h], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858c84]
mov eax, dword ptr [ebx + 014h]
cmp eax, esi
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858c84]
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858c84]
fld dword ptr [esp + 014h]
fsub st(0), st(1)
fstp dword ptr [esp + 014h]
fstp st(0)
fld dword ptr [esp + 018h]
fsub st(0), st(1)
fstp dword ptr [esp + 018h]
fstp st(0)
fld dword ptr [esp + 01Ch]
fsub st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
je short loc_665942
add eax, 030h
jmp short loc_665945
loc_665942:
lea eax, [ebx + 4]
loc_665945:
fld dword ptr [eax]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
fld dword ptr [eax + 8]
mov dword ptr [esp + 02Ch], ecx
fsub dword ptr [esp + 01Ch]
lea ecx, [esp + 02Ch]
push ecx
mov dword ptr [esp + 034h], edx
fstp dword ptr [esp + 020h]
mov eax, dword ptr [esp + 020h]
mov dword ptr [esp + 038h], eax
call near ptr sub_616920
add esp, 4
test al, al
je short loc_6659a6
mov edx, dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 034h]
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 01Ch], ecx
loc_6659a6:
mov ecx, dword ptr [ebx + 014h]
cmp ecx, esi
lea eax, [ecx + 030h]
jne short loc_6659b3
lea eax, [ebx + 4]
loc_6659b3:
fld dword ptr [esp + 014h]
fsub dword ptr [eax]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fsub dword ptr [eax + 8]
mov dword ptr [esp + 09Ch], esi
mov dword ptr [esp + 0A0h], esi
fstp dword ptr [esp + 01Ch]
lea edx, [esp + 05Ch]
push edx
push ecx
mov dword ptr [esp + 0B4h], esi
call near ptr _Z6InvertRK7CMatrixRS_
add esp, 8
lea eax, [esp + 014h]
push eax
lea ecx, [esp + 060h]
push ecx
lea ecx, [esp + 04Ch]
call near ptr _ZN7CVector15FromMultiply3X3ERK7CMatrixRKS_
mov edx, dword ptr [esp + 024h]
mov eax, dword ptr [esp + 020h]
push esi
push esi
push edx
push eax
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 020h]
push ecx
call near ptr _ZN8CGeneral16LimitRadianAngleEf
movsx edx, byte ptr [edi + 0718h]
imul edx, edx, 01Ch
mov eax, dword ptr [edx + edi*1 + 05A0h]
add esp, 014h
push eax
push 03E4CCCCDh
call near ptr __ftol2
mov ecx, dword ptr [esp + 04Ch]
mov edx, dword ptr [esp + 050h]
push eax
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 064h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
push ebx
mov ecx, edi
call near ptr _ZN4CPed17AttachPedToEntityEP7CEntity7CVectortf11eWeaponType
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
cmp eax, esi
mov byte ptr [esp + 0ACh], 5
je short loc_665a98
push 041000000h
push esi
push esi
push 07D0h
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
mov esi, eax
loc_665a98:
lea ecx, [esp + 05Ch]
mov dword ptr [esp + 0ACh], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
mov eax, esi
jmp near ptr loc_665da1
loc_665ab3:
mov al, byte ptr [esi + 03Ch]
test al, al
je near ptr loc_665b5a
test al, al
je near ptr loc_665b5a
mov al, byte ptr [esi + 03Dh]
test al, al
je short loc_665ad9
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 034h], eax
mov byte ptr [esi + 03Dh], 0
loc_665ad9:
mov ecx, dword ptr [esi + 034h]
mov edx, dword ptr [esi + 038h]
add edx, ecx
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp ecx, edx
sbb al, al
inc al
test al, al
je short loc_665b60
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push ebx
push 1
push edi
call dword ptr [eax + 018h]
test al, al
je near ptr loc_665d12
test byte ptr [esi + 054h], 1
je near ptr loc_665879
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
cmp eax, ebx
mov dword ptr [esp + 0ACh], 01Dh
je short loc_665b48
push 03E8h
mov ecx, eax
call near ptr CTaskSimpleTired__ctor
mov dword ptr [esp + 0ACh], 0FFFFFFFFh
jmp near ptr loc_665d0e
loc_665b48:
xor eax, eax
mov dword ptr [esp + 0ACh], 0FFFFFFFFh
jmp near ptr loc_665d0e
loc_665b5a:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
loc_665b60:
mov al, byte ptr [esi + 030h]
test al, al
je near ptr loc_665d12
mov al, byte ptr [esi + 031h]
test al, al
je short loc_665b7f
mov dword ptr [esi + 028h], ecx
mov byte ptr [esi + 031h], 0
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
loc_665b7f:
mov edx, dword ptr [esi + 02Ch]
add edx, dword ptr [esi + 028h]
cmp ecx, edx
sbb al, al
inc al
test al, al
je near ptr loc_665d12
mov eax, dword ptr [esi + 014h]
mov dword ptr [esi + 02Ch], eax
push edi
lea eax, [esp + 03Ch]
mov dword ptr [esi + 028h], ecx
push eax
mov ecx, esi
mov byte ptr [esi + 030h], 1
call near ptr sub_665dc0
mov eax, dword ptr [edi + 014h]
cmp eax, ebx
je short loc_665bb9
add eax, 030h
jmp short loc_665bbc
loc_665bb9:
lea eax, [edi + 4]
loc_665bbc:
fld dword ptr [eax]
mov ecx, dword ptr [esi + 8]
fsub dword ptr [esp + 038h]
mov edx, dword ptr [ecx]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 03Ch]
fld st(1)
fmul st(0), st(2)
fld st(1)
fmul st(0), st(2)
faddp st(1), st(0)
fstp dword ptr [esp + 010h]
fstp st(0)
fstp st(0)
call dword ptr [edx + 010h]
cmp eax, 038Ah
jne short loc_665c5c
fld dword ptr [esi + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_665c3c
fld dword ptr [esi + 020h]
fsub dword ptr ds:[fOne]
fld st(0)
fmul st(0), st(1)
fld dword ptr [esp + 010h]
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_665c3c
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push ebx
push 1
push edi
call dword ptr [eax + 018h]
test al, al
je near ptr loc_665d0b
push edi
push 0387h
mov ecx, esi
call near ptr sub_665270
jmp near ptr loc_665da1
loc_665c3c:
mov ecx, dword ptr [esi + 024h]
mov edx, dword ptr [esi + 01Ch]
mov eax, dword ptr [esi + 018h]
push ebx
push ecx
push edx
push eax
lea ecx, [esp + 048h]
push ecx
mov ecx, dword ptr [esi + 8]
push edi
call near ptr sub_671750
jmp near ptr loc_665d0b
loc_665c5c:
mov ecx, dword ptr [esi + 8]
test byte ptr [ecx + 024h], 010h
jne near ptr loc_665d0b
fld dword ptr [esi + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_665cf8
fld dword ptr [esi + 020h]
fadd dword ptr ds:[fOne]
fld st(0)
fmul st(0), st(1)
fld dword ptr [esp + 010h]
fcompp
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_665cf8
mov edx, dword ptr [ecx]
push ebx
push 1
push edi
call dword ptr [edx + 018h]
test al, al
je short loc_665d0b
push 060h
call near ptr _ZN5CTasknwEj
mov ebx, eax
add esp, 4
mov dword ptr [esp + 010h], ebx
test ebx, ebx
mov dword ptr [esp + 0ACh], 02Ah
je short loc_665cf1
mov eax, dword ptr [esi + 024h]
mov ecx, dword ptr [esi + 01Ch]
mov edx, dword ptr [esi + 018h]
push 1
push -1
push 0
push eax
push ecx
push edx
push edi
lea eax, [esp + 06Ch]
push eax
mov ecx, esi
call near ptr sub_665dc0
mov ecx, dword ptr [esi + 050h]
push eax
push ecx
mov ecx, ebx
call near ptr CTask_8700A8__constructor
jmp near ptr loc_665da1
loc_665cf1:
xor eax, eax
jmp near ptr loc_665da1
loc_665cf8:
mov edx, dword ptr [esi + 01Ch]
mov eax, dword ptr [esi + 018h]
push ebx
push edx
push eax
lea edx, [esp + 044h]
push edx
call near ptr sub_46fe60
loc_665d0b:
mov eax, dword ptr [esi + 8]
loc_665d0e:
mov dword ptr [esp + 010h], eax
loc_665d12:
mov esi, dword ptr [esi + 0Ch]
test esi, esi
je near ptr loc_665d9d
mov cl, byte ptr [esi + 036h]
and cl, 7
cmp cl, 3
jne short loc_665d9d
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_665d9d
push -1
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 0480h]
mov ecx, dword ptr [eax + 038h]
imul ecx, ecx, 02D4h
add esp, 4
push edi
add ecx, offset unk_c09928
call near ptr _ZNK19CPedGroupMembership8IsMemberEPK4CPed
test al, al
je short loc_665d9d
mov eax, dword ptr [edi + 0534h]
cmp eax, 5
je short loc_665d71
cmp eax, 6
je short loc_665d71
cmp eax, 7
jne short loc_665d9d
loc_665d71:
mov ecx, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
xor edx, edx
mov dx, word ptr [edi + 020h]
add edx, ecx
test edx, 03FFFh
jne short loc_665d9d
push 0
push 0
push 0
push 03F800000h
push 0
push 05Bh
mov ecx, edi
call near ptr _ZN4CPed3SayEtjfhhh
loc_665d9d:
mov eax, dword ptr [esp + 010h]
loc_665da1:
mov ecx, dword ptr [esp + 0A4h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0A0h
ret 4
db 090h,090h,090h,090h
.text ends
end
