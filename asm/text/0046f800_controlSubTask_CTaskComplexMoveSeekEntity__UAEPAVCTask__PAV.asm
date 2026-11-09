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
extern _eh_handler_46f800:near
extern fOne:byte
extern fZero:byte
extern sub_46f1e0:near
extern sub_46fe60:near
extern sub_46fee0:near
extern sub_5f7f40:near
extern sub_616920:near
extern sub_671750:near
extern unk_858c84:byte
extern unk_c09928:byte
public ?controlSubTask@CTaskComplexMoveSeekEntity@@UAEPAVCTask@@PAVCPed@@@Z
public loc_46f886
public loc_46f893
public loc_46f8b6
public loc_46f8c1
public loc_46f8d6
public loc_46f8f8
public loc_46f919
public loc_46f922
public loc_46f926
public loc_46f958
public loc_46f95b
public loc_46f967
public loc_46f96a
public loc_46f9f5
public loc_46f9f8
public loc_46fa59
public loc_46fa66
public loc_46fb4b
public loc_46fb66
public loc_46fb8c
public loc_46fbfb
public loc_46fc0d
public loc_46fc4b
public loc_46fc4e
public loc_46fcdc
public loc_46fcfc
public loc_46fd91
public loc_46fd98
public loc_46fdab
public loc_46fdae
public loc_46fdb2
public loc_46fe11
public loc_46fe3d
public loc_46fe41
.text segment byte public use32 'CODE'
?controlSubTask@CTaskComplexMoveSeekEntity@@UAEPAVCTask@@PAVCPed@@@Z:
push -1
push offset _eh_handler_46f800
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
je near ptr loc_46f8d6
mov cl, byte ptr [ebp + 036h]
and cl, 7
cmp cl, 3
jne near ptr loc_46f8d6
push ebp
push edi
xor ebx, ebx
call near ptr sub_5f7f40
add esp, 8
test al, al
je short loc_46f8d6
mov eax, dword ptr [ebp + 040h]
test ah, 1
jne short loc_46f8c1
mov eax, dword ptr [ebp + 0568h]
test eax, eax
je short loc_46f893
mov dl, byte ptr [eax + 036h]
and dl, 7
cmp dl, 2
jne short loc_46f893
cmp dword ptr [edi + 0568h], eax
je short loc_46f886
cmp dword ptr [edi + 0584h], eax
jne short loc_46f893
loc_46f886:
cmp dword ptr [eax + 0590h], 5
jne short loc_46f8c1
mov ebx, eax
jmp short loc_46f8c1
loc_46f893:
mov ebp, dword ptr [ebp + 0584h]
test ebp, ebp
je short loc_46f8c1
mov al, byte ptr [ebp + 036h]
and al, 7
cmp al, 2
jne short loc_46f8c1
cmp dword ptr [edi + 0568h], ebp
je short loc_46f8b6
cmp dword ptr [edi + 0584h], ebp
jne short loc_46f8c1
loc_46f8b6:
cmp dword ptr [ebp + 0590h], 5
jne short loc_46f8c1
mov ebx, ebp
loc_46f8c1:
mov eax, dword ptr [edi + 0FCh]
test eax, eax
je short loc_46f926
test ebx, ebx
jne short loc_46f922
mov ecx, edi
call near ptr _ZN4CPed20DettachPedFromEntityEv
loc_46f8d6:
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 038Ah
je short loc_46f8f8
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 0387h
jne near ptr loc_46fdb2
loc_46f8f8:
mov eax, dword ptr [esi + 0Ch]
xor ebx, ebx
cmp eax, ebx
jne near ptr loc_46fb66
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
push ebx
push 1
push edi
call dword ptr [edx + 018h]
test al, al
je near ptr loc_46fdb2
loc_46f919:
mov dword ptr [esp + 010h], ebx
jmp near ptr loc_46fdb2
loc_46f922:
test eax, eax
jne short loc_46f8d6
loc_46f926:
test ebx, ebx
je short loc_46f8d6
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 0CBh
je short loc_46f8d6
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push 0
push 1
push edi
call dword ptr [eax + 018h]
test al, al
je short loc_46f8d6
mov ecx, dword ptr [edi + 014h]
xor esi, esi
cmp ecx, esi
je short loc_46f958
add ecx, 030h
jmp short loc_46f95b
loc_46f958:
lea ecx, [edi + 4]
loc_46f95b:
mov eax, dword ptr [ebx + 014h]
cmp eax, esi
je short loc_46f967
add eax, 030h
jmp short loc_46f96a
loc_46f967:
lea eax, [ebx + 4]
loc_46f96a:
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
je short loc_46f9f5
add eax, 030h
jmp short loc_46f9f8
loc_46f9f5:
lea eax, [ebx + 4]
loc_46f9f8:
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
je short loc_46fa59
mov edx, dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 034h]
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 01Ch], ecx
loc_46fa59:
mov ecx, dword ptr [ebx + 014h]
cmp ecx, esi
lea eax, [ecx + 030h]
jne short loc_46fa66
lea eax, [ebx + 4]
loc_46fa66:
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
je short loc_46fb4b
push 041000000h
push esi
push esi
push 07D0h
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
mov esi, eax
loc_46fb4b:
lea ecx, [esp + 068h]
mov dword ptr [esp + 0B8h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
mov eax, esi
jmp near ptr loc_46fe41
loc_46fb66:
mov al, byte ptr [esi + 03Ch]
test al, al
je near ptr loc_46fc0d
test al, al
je near ptr loc_46fc0d
mov al, byte ptr [esi + 03Dh]
test al, al
je short loc_46fb8c
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 034h], eax
mov byte ptr [esi + 03Dh], 0
loc_46fb8c:
mov eax, dword ptr [esi + 034h]
mov ecx, dword ptr [esi + 038h]
mov ebp, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, eax
cmp ebp, ecx
sbb al, al
inc al
test al, al
je short loc_46fc0d
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
push ebx
push 1
push edi
call dword ptr [edx + 018h]
test al, al
je near ptr loc_46fdb2
test byte ptr [esi + 048h], 1
je near ptr loc_46f919
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 010h], eax
cmp eax, ebx
mov dword ptr [esp + 0B8h], 01Dh
je short loc_46fbfb
push 03E8h
mov ecx, eax
call near ptr CTaskSimpleTired__ctor
mov dword ptr [esp + 0B8h], 0FFFFFFFFh
jmp near ptr loc_46fdae
loc_46fbfb:
xor eax, eax
mov dword ptr [esp + 0B8h], 0FFFFFFFFh
jmp near ptr loc_46fdae
loc_46fc0d:
lea ebp, [esi + 028h]
mov ecx, ebp
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je near ptr loc_46fdb2
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov eax, dword ptr [esi + 014h]
push edi
lea edx, [esp + 048h]
mov dword ptr [ebp], ecx
push edx
mov ecx, esi
mov dword ptr [ebp + 4], eax
mov byte ptr [ebp + 8], 1
call near ptr sub_46fee0
mov eax, dword ptr [edi + 014h]
cmp eax, ebx
je short loc_46fc4b
add eax, 030h
jmp short loc_46fc4e
loc_46fc4b:
lea eax, [edi + 4]
loc_46fc4e:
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
jne short loc_46fcfc
fld dword ptr [esi + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_46fcdc
fld dword ptr [esi + 020h]
fsub dword ptr ds:[fOne]
fld st(0)
fmul st(0), st(1)
fld dword ptr [esp + 010h]
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_46fcdc
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
push ebx
push 1
push edi
call dword ptr [eax + 018h]
test al, al
je near ptr loc_46fdab
push edi
push 0387h
mov ecx, esi
call near ptr sub_46f1e0
jmp near ptr loc_46fe41
loc_46fcdc:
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
jmp near ptr loc_46fdab
loc_46fcfc:
mov ecx, dword ptr [esi + 8]
test byte ptr [ecx + 024h], 010h
jne near ptr loc_46fdab
fld dword ptr [esi + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_46fd98
fld dword ptr [esi + 020h]
fadd dword ptr ds:[fOne]
fld st(0)
fmul st(0), st(1)
fld dword ptr [esp + 010h]
fcompp
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_46fd98
mov edx, dword ptr [ecx]
push ebx
push 1
push edi
call dword ptr [edx + 018h]
test al, al
je short loc_46fdab
push 060h
call near ptr _ZN5CTasknwEj
mov ebx, eax
add esp, 4
mov dword ptr [esp + 010h], ebx
test ebx, ebx
mov dword ptr [esp + 0B8h], 02Ah
je short loc_46fd91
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
call near ptr sub_46fee0
mov ecx, dword ptr [esi + 044h]
push eax
push ecx
mov ecx, ebx
call near ptr CTask_8700A8__constructor
jmp near ptr loc_46fe41
loc_46fd91:
xor eax, eax
jmp near ptr loc_46fe41
loc_46fd98:
mov edx, dword ptr [esi + 01Ch]
mov eax, dword ptr [esi + 018h]
push ebx
push edx
push eax
lea edx, [esp + 050h]
push edx
call near ptr sub_46fe60
loc_46fdab:
mov eax, dword ptr [esi + 8]
loc_46fdae:
mov dword ptr [esp + 010h], eax
loc_46fdb2:
mov esi, dword ptr [esi + 0Ch]
test esi, esi
je near ptr loc_46fe3d
mov cl, byte ptr [esi + 036h]
and cl, 7
cmp cl, 3
jne short loc_46fe3d
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_46fe3d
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
je short loc_46fe3d
mov eax, dword ptr [edi + 0534h]
cmp eax, 5
je short loc_46fe11
cmp eax, 6
je short loc_46fe11
cmp eax, 7
jne short loc_46fe3d
loc_46fe11:
mov ecx, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
xor edx, edx
mov dx, word ptr [edi + 020h]
add edx, ecx
test edx, 03FFFh
jne short loc_46fe3d
push 0
push 0
push 0
push 03F800000h
push 0
push 05Bh
mov ecx, edi
call near ptr _ZN4CPed3SayEtjfhhh
loc_46fe3d:
mov eax, dword ptr [esp + 010h]
loc_46fe41:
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
