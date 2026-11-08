.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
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
extern _eh_handler_496760:near
extern fOne:byte
extern fZero:byte
extern sub_46fe60:near
extern sub_496270:near
extern sub_496dc0:near
extern sub_5f7f40:near
extern sub_616920:near
extern sub_671750:near
extern unk_858c84:byte
extern unk_c09928:byte
public CTask_85A388__m28
public loc_4967e6
public loc_4967f3
public loc_496816
public loc_496821
public loc_496836
public loc_496858
public loc_496879
public loc_496882
public loc_496886
public loc_4968b8
public loc_4968bb
public loc_4968c7
public loc_4968ca
public loc_496955
public loc_496958
public loc_4969b9
public loc_4969c6
public loc_496aab
public loc_496ac6
public loc_496aec
public loc_496b5b
public loc_496b6d
public loc_496bab
public loc_496bae
public loc_496c3c
public loc_496c5c
public loc_496cf1
public loc_496cf8
public loc_496d0b
public loc_496d0e
public loc_496d12
public loc_496d71
public loc_496d9d
public loc_496da1
.text segment byte public use32 'CODE'
CTask_85A388__m28:
push -1
push offset _eh_handler_496760
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 0A0h
push ebx
push ebp
push esi
mov esi, ecx
mov ebp, dword ptr [esi + 0Ch]
test ebp, ebp
mov eax, dword ptr [esi + 8]
push edi
mov edi, dword ptr [esp + 0C0h]
mov dword ptr [esp + 010h], eax
je near ptr loc_496836
mov cl, byte ptr [ebp + 036h]
and cl, 7
cmp cl, 3
jne near ptr loc_496836
push ebp
push edi
xor ebx, ebx
call near ptr sub_5f7f40
add esp, 8
test al, al
je short loc_496836
mov eax, dword ptr [ebp + 040h]
test ah, 1
jne short loc_496821
mov eax, dword ptr [ebp + 0568h]
test eax, eax
je short loc_4967f3
mov dl, byte ptr [eax + 036h]
and dl, 7
cmp dl, 2
jne short loc_4967f3
cmp dword ptr [edi + 0568h], eax
je short loc_4967e6
cmp dword ptr [edi + 0584h], eax
jne short loc_4967f3
loc_4967e6:
cmp dword ptr [eax + 0590h], 5
jne short loc_496821
mov ebx, eax
jmp short loc_496821
loc_4967f3:
mov ebp, dword ptr [ebp + 0584h]
test ebp, ebp
je short loc_496821
mov al, byte ptr [ebp + 036h]
and al, 7
cmp al, 2
jne short loc_496821
cmp dword ptr [edi + 0568h], ebp
je short loc_496816
cmp dword ptr [edi + 0584h], ebp
jne short loc_496821
loc_496816:
cmp dword ptr [ebp + 0590h], 5
jne short loc_496821
mov ebx, ebp
loc_496821:
mov eax, dword ptr [edi + 0FCh]
test eax, eax
je short loc_496886
test ebx, ebx
jne short loc_496882
mov ecx, edi
call near ptr _ZN4CPed20DettachPedFromEntityEv
loc_496836:
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 038Ah
je short loc_496858
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 0387h
jne near ptr loc_496d12
loc_496858:
mov eax, dword ptr [esi + 0Ch]
xor ebx, ebx
cmp eax, ebx
jne near ptr loc_496ac6
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
push ebx
push 1
push edi
call dword ptr [edx + 018h]
test al, al
je near ptr loc_496d12
loc_496879:
mov dword ptr [esp + 010h], ebx
jmp near ptr loc_496d12
loc_496882:
test eax, eax
jne short loc_496836
loc_496886:
test ebx, ebx
je short loc_496836
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 0CBh
je short loc_496836
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push 0
push 1
push edi
call dword ptr [eax + 018h]
test al, al
je short loc_496836
mov ecx, dword ptr [edi + 014h]
xor esi, esi
cmp ecx, esi
je short loc_4968b8
add ecx, 030h
jmp short loc_4968bb
loc_4968b8:
lea ecx, [edi + 4]
loc_4968bb:
mov eax, dword ptr [ebx + 014h]
cmp eax, esi
je short loc_4968c7
add eax, 030h
jmp short loc_4968ca
loc_4968c7:
lea eax, [ebx + 4]
loc_4968ca:
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 014h]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
mov ecx, dword ptr [esp + 014h]
mov dword ptr [esp + 020h], ecx
lea ecx, [esp + 020h]
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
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
je short loc_496955
add eax, 030h
jmp short loc_496958
loc_496955:
lea eax, [ebx + 4]
loc_496958:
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
je short loc_4969b9
mov edx, dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 034h]
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 01Ch], ecx
loc_4969b9:
mov ecx, dword ptr [ebx + 014h]
cmp ecx, esi
lea eax, [ecx + 030h]
jne short loc_4969c6
lea eax, [ebx + 4]
loc_4969c6:
fld dword ptr [esp + 014h]
fsub dword ptr [eax]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fsub dword ptr [eax + 8]
mov dword ptr [esp + 0A8h], esi
mov dword ptr [esp + 0ACh], esi
fstp dword ptr [esp + 01Ch]
lea edx, [esp + 068h]
push edx
push ecx
mov dword ptr [esp + 0C0h], esi
call near ptr _Z6InvertRK7CMatrixRS_
add esp, 8
lea eax, [esp + 014h]
push eax
lea ecx, [esp + 06Ch]
push ecx
lea ecx, [esp + 058h]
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
mov ecx, dword ptr [esp + 058h]
mov edx, dword ptr [esp + 05Ch]
push eax
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 070h]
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
mov byte ptr [esp + 0B8h], 5
je short loc_496aab
push 041000000h
push esi
push esi
push 07D0h
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
mov esi, eax
loc_496aab:
lea ecx, [esp + 068h]
mov dword ptr [esp + 0B8h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
mov eax, esi
jmp near ptr loc_496da1
loc_496ac6:
mov al, byte ptr [esi + 03Ch]
test al, al
je near ptr loc_496b6d
test al, al
je near ptr loc_496b6d
mov al, byte ptr [esi + 03Dh]
test al, al
je short loc_496aec
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 034h], eax
mov byte ptr [esi + 03Dh], 0
loc_496aec:
mov eax, dword ptr [esi + 034h]
mov ecx, dword ptr [esi + 038h]
mov ebp, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, eax
cmp ebp, ecx
sbb al, al
inc al
test al, al
je short loc_496b6d
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
push ebx
push 1
push edi
call dword ptr [edx + 018h]
test al, al
je near ptr loc_496d12
test byte ptr [esi + 050h], 1
je near ptr loc_496879
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
cmp eax, ebx
mov dword ptr [esp + 0B8h], 01Dh
je short loc_496b5b
push 03E8h
mov ecx, eax
call near ptr CTaskSimpleTired__ctor
mov dword ptr [esp + 0B8h], 0FFFFFFFFh
jmp near ptr loc_496d0e
loc_496b5b:
xor eax, eax
mov dword ptr [esp + 0B8h], 0FFFFFFFFh
jmp near ptr loc_496d0e
loc_496b6d:
lea ebp, [esi + 028h]
mov ecx, ebp
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je near ptr loc_496d12
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov eax, dword ptr [esi + 014h]
push edi
lea edx, [esp + 048h]
mov dword ptr [ebp], ecx
push edx
mov ecx, esi
mov dword ptr [ebp + 4], eax
mov byte ptr [ebp + 8], 1
call near ptr sub_496dc0
mov eax, dword ptr [edi + 014h]
cmp eax, ebx
je short loc_496bab
add eax, 030h
jmp short loc_496bae
loc_496bab:
lea eax, [edi + 4]
loc_496bae:
lea ecx, [esp + 044h]
push ecx
push eax
lea ecx, [esp + 040h]
call near ptr CVector__OperatorMinus
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 038h]
mov ecx, dword ptr [esi + 8]
fld dword ptr [esp + 03Ch]
mov dword ptr [esp + 040h], 0
fmul dword ptr [esp + 03Ch]
mov edx, dword ptr [ecx]
faddp st(1), st(0)
fstp dword ptr [esp + 010h]
call dword ptr [edx + 010h]
cmp eax, 038Ah
jne short loc_496c5c
fld dword ptr [esi + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_496c3c
fld dword ptr [esi + 020h]
fsub dword ptr ds:[fOne]
fld st(0)
fmul st(0), st(1)
fld dword ptr [esp + 010h]
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_496c3c
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push ebx
push 1
push edi
call dword ptr [eax + 018h]
test al, al
je near ptr loc_496d0b
push edi
push 0387h
mov ecx, esi
call near ptr sub_496270
jmp near ptr loc_496da1
loc_496c3c:
mov ecx, dword ptr [esi + 024h]
mov edx, dword ptr [esi + 01Ch]
mov eax, dword ptr [esi + 018h]
push ebx
push ecx
push edx
push eax
lea ecx, [esp + 054h]
push ecx
mov ecx, dword ptr [esi + 8]
push edi
call near ptr sub_671750
jmp near ptr loc_496d0b
loc_496c5c:
mov ecx, dword ptr [esi + 8]
test byte ptr [ecx + 024h], 010h
jne near ptr loc_496d0b
fld dword ptr [esi + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_496cf8
fld dword ptr [esi + 020h]
fadd dword ptr ds:[fOne]
fld st(0)
fmul st(0), st(1)
fld dword ptr [esp + 010h]
fcompp
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_496cf8
mov edx, dword ptr [ecx]
push ebx
push 1
push edi
call dword ptr [edx + 018h]
test al, al
je short loc_496d0b
push 060h
call near ptr _ZN5CTasknwEj
mov ebx, eax
add esp, 4
mov dword ptr [esp + 010h], ebx
test ebx, ebx
mov dword ptr [esp + 0B8h], 02Ah
je short loc_496cf1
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
lea eax, [esp + 078h]
push eax
mov ecx, esi
call near ptr sub_496dc0
mov ecx, dword ptr [esi + 04Ch]
push eax
push ecx
mov ecx, ebx
call near ptr CTask_8700A8__constructor
jmp near ptr loc_496da1
loc_496cf1:
xor eax, eax
jmp near ptr loc_496da1
loc_496cf8:
mov edx, dword ptr [esi + 01Ch]
mov eax, dword ptr [esi + 018h]
push ebx
push edx
push eax
lea edx, [esp + 050h]
push edx
call near ptr sub_46fe60
loc_496d0b:
mov eax, dword ptr [esi + 8]
loc_496d0e:
mov dword ptr [esp + 010h], eax
loc_496d12:
mov esi, dword ptr [esi + 0Ch]
test esi, esi
je near ptr loc_496d9d
mov cl, byte ptr [esi + 036h]
and cl, 7
cmp cl, 3
jne short loc_496d9d
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_496d9d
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
je short loc_496d9d
mov eax, dword ptr [edi + 0534h]
cmp eax, 5
je short loc_496d71
cmp eax, 6
je short loc_496d71
cmp eax, 7
jne short loc_496d9d
loc_496d71:
mov ecx, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
xor edx, edx
mov dx, word ptr [edi + 020h]
add edx, ecx
test edx, 03FFFh
jne short loc_496d9d
push 0
push 0
push 0
push 03F800000h
push 0
push 05Bh
mov ecx, edi
call near ptr _ZN4CPed3SayEtjfhhh
loc_496d9d:
mov eax, dword ptr [esp + 010h]
loc_496da1:
mov ecx, dword ptr [esp + 0B0h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0ACh
ret 4
db 090h,090h,090h,090h
.text ends
end
