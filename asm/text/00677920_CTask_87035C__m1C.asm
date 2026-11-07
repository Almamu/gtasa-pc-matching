.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
extern CPlaceable__SetPositionVector:near
extern _Pi:byte
extern _Z30RpAnimBlendClumpGetAssociationP7RpClumpj:near
extern _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf:near
extern _ZN17InteriorManager_c14AreAnimsLoadedEi:near
extern _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv:near
extern _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_:near
extern _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_:near
extern _ZN4CPed12SetMoveStateE10eMoveState:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CMatrix14SetRotateZOnlyEf:near
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZN8CGeneral27GetRadianAngleBetweenPointsEffff:near
extern _ZmlRK7CMatrixRK7CVector:near
extern _rand:near
extern fOne:byte
extern g_interiorMan:byte
extern sub_676190:near
extern sub_677780:near
extern sub_677880:near
extern unk_858b38:byte
extern unk_c18c6c:byte
extern unk_c18c70:byte
extern unk_c18c74:byte
public CTask_87035C__m1C
public loc_677937
public loc_6779ad
public loc_6779b4
public loc_6779c0
public loc_6779ef
public loc_677a4c
public loc_677a5e
public loc_677a9e
public loc_677ad2
public loc_677ae9
public loc_677aef
public loc_677b0b
public loc_677b3a
public loc_677b52
public loc_677b87
public loc_677bbc
public loc_677bda
public loc_677bf2
public loc_677c49
public loc_677c76
public loc_677c81
public loc_677cb8
public loc_677d09
public loc_677d0f
public loc_677ddb
.text segment byte public use32 'CODE'
CTask_87035C__m1C:
sub esp, 024h
push ebx
push ebp
push esi
mov esi, ecx
mov eax, dword ptr [esi + 014h]
or ebp, 0FFFFFFFFh
test eax, eax
push edi
je short loc_677937
movsx ebp, word ptr [eax + 02Ch]
loc_677937:
mov edi, dword ptr [esp + 038h]
mov ebx, 1
push ebx
mov ecx, edi
call near ptr _ZN4CPed12SetMoveStateE10eMoveState
mov al, byte ptr [esi + 035h]
test al, al
je short loc_6779c0
mov eax, dword ptr [edi + 018h]
push 0149h
push eax
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
add esp, 8
test eax, eax
jne short loc_6779c0
fld dword ptr [edi + 0558h]
push ecx
fadd dword ptr ds:[_Pi]
fstp dword ptr [esp]
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [esp + 03Ch]
add esp, 4
mov ecx, dword ptr [esp + 038h]
mov edx, ecx
mov dword ptr [edi + 055Ch], ecx
mov ecx, dword ptr [edi + 014h]
test ecx, ecx
mov dword ptr [edi + 0558h], edx
je short loc_6779ad
mov eax, edx
push eax
call near ptr _ZN7CMatrix14SetRotateZOnlyEf
pop edi
pop esi
pop ebp
mov al, bl
pop ebx
add esp, 024h
ret 4
loc_6779ad:
mov ecx, dword ptr [esp + 038h]
mov dword ptr [edi + 010h], ecx
loc_6779b4:
pop edi
pop esi
pop ebp
mov al, bl
pop ebx
add esp, 024h
ret 4
loc_6779c0:
mov al, byte ptr [esi + 036h]
test al, al
je near ptr loc_677a5e
push 2
mov ecx, offset g_interiorMan
call near ptr _ZN17InteriorManager_c14AreAnimsLoadedEi
test al, al
je short loc_6779b4
cmp ebp, 0148h
jne short loc_6779ef
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 01Ch], 0C1000000h
jmp short loc_677a5e
loc_6779ef:
cmp ebp, 014Ah
jl short loc_677a4c
cmp ebp, 0150h
jg short loc_677a4c
mov al, byte ptr [esi + 034h]
test al, al
jne short loc_677a5e
mov ecx, dword ptr [esi + 014h]
push 0
push offset _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv
call near ptr _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_
mov eax, dword ptr [edi + 018h]
push 0447A0000h
push 0149h
push 055h
push eax
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
push esi
push offset sub_676190
mov ecx, eax
mov dword ptr [esi + 014h], eax
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
pop edi
mov byte ptr [esi + 034h], bl
pop esi
pop ebp
xor al, al
pop ebx
add esp, 024h
ret 4
loc_677a4c:
cmp ebp, 0149h
jne short loc_677a5e
mov ecx, dword ptr [esi + 014h]
mov dword ptr [ecx + 024h], 040000000h
loc_677a5e:
mov eax, dword ptr [esi + 014h]
test eax, eax
jne near ptr loc_677b3a
push 2
mov ecx, offset g_interiorMan
call near ptr _ZN17InteriorManager_c14AreAnimsLoadedEi
test al, al
je near ptr loc_677ddb
mov eax, dword ptr [esi + 018h]
cmp eax, -1
jne short loc_677ad2
mov al, byte ptr [esi + 010h]
test al, al
je short loc_677a9e
mov eax, dword ptr [esi + 8]
test eax, eax
jl short loc_677aef
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 01Ch], edx
jmp short loc_677ae9
loc_677a9e:
mov eax, dword ptr [edi + 018h]
push 040800000h
push 0148h
push 055h
push eax
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
push esi
push offset sub_676190
mov ecx, eax
mov dword ptr [esi + 014h], eax
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 024h
ret 4
loc_677ad2:
cmp eax, 0148h
jne short loc_677b0b
mov eax, dword ptr [esi + 8]
test eax, eax
jl short loc_677aef
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 01Ch], ecx
loc_677ae9:
mov dword ptr [esi + 020h], eax
mov byte ptr [esi + 024h], bl
loc_677aef:
push 0447A0000h
push edi
mov ecx, esi
call near ptr sub_677780
pop edi
mov byte ptr [esi + 034h], bl
pop esi
pop ebp
xor al, al
pop ebx
add esp, 024h
ret 4
loc_677b0b:
cmp eax, 014Dh
jl near ptr loc_677ddb
cmp eax, 0150h
jg near ptr loc_677ddb
push 040800000h
push edi
mov ecx, esi
call near ptr sub_677780
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 024h
ret 4
loc_677b3a:
mov al, byte ptr [esi + 034h]
test al, al
je near ptr loc_677bf2
mov ecx, dword ptr [edi + 014h]
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_677b52
lea eax, [edi + 4]
loc_677b52:
cmp ebp, 014Ah
mov edx, dword ptr [eax]
mov dword ptr [esp + 010h], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 014h], edx
mov edx, eax
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 038h], edx
jl short loc_677b87
cmp ebp, 014Ch
jg short loc_677b87
push offset unk_c18c6c
lea eax, [esp + 020h]
jmp short loc_677bbc
loc_677b87:
cmp ebp, 0149h
jne short loc_677bda
fld dword ptr ds:[unk_c18c6c]
lea edx, [esp + 01Ch]
fchs
push edx
fstp dword ptr [esp + 020h]
lea eax, [esp + 02Ch]
fld dword ptr ds:[unk_c18c70]
fchs
fstp dword ptr [esp + 024h]
fld dword ptr ds:[unk_c18c74]
fchs
fstp dword ptr [esp + 028h]
loc_677bbc:
push ecx
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [eax + 4]
mov ecx, dword ptr [eax]
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [esp + 010h], ecx
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 018h], eax
loc_677bda:
mov ecx, dword ptr [esp + 038h]
lea edx, [esp + 010h]
mov dword ptr [esp + 018h], ecx
push edx
mov ecx, edi
call near ptr CPlaceable__SetPositionVector
mov byte ptr [esi + 034h], 0
loc_677bf2:
mov al, byte ptr [esi + 024h]
test al, al
je short loc_677c49
lea ecx, [esi + 01Ch]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je short loc_677c49
mov ecx, dword ptr [esi + 014h]
cmp word ptr [ecx + 02Ch], 0149h
je short loc_677c81
push 0
push offset _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv
call near ptr _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_
mov eax, dword ptr [edi + 018h]
push 0447A0000h
push 0149h
push 055h
push eax
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
push esi
push offset sub_676190
mov ecx, eax
mov dword ptr [esi + 014h], eax
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
mov byte ptr [esi + 034h], bl
jmp short loc_677c81
loc_677c49:
mov al, byte ptr [esi + 030h]
test al, al
je short loc_677c81
lea ecx, [esi + 028h]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je short loc_677c81
mov byte ptr [esi + 030h], 0
call near ptr _rand
cmp eax, 03FFFh
mov ecx, esi
jge short loc_677c76
push edi
call near ptr sub_677880
jmp short loc_677c81
loc_677c76:
push 040800000h
push edi
call near ptr sub_677780
loc_677c81:
mov ecx, dword ptr [esi + 014h]
cmp word ptr [ecx + 02Ch], 0148h
jne near ptr loc_677ddb
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 8]
mov edx, dword ptr [eax + 4]
add eax, 4
mov dword ptr [esp + 020h], ecx
mov ecx, dword ptr [edi + 014h]
test ecx, ecx
mov dword ptr [esp + 01Ch], edx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 024h], edx
lea eax, [ecx + 030h]
jne short loc_677cb8
lea eax, [edi + 4]
loc_677cb8:
fld dword ptr [esp + 01Ch]
fsub dword ptr [eax]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 020h]
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 024h]
fsub dword ptr [eax + 8]
fst dword ptr [esp + 018h]
fmul dword ptr [esp + 018h]
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fsqrt
fst dword ptr [esp + 038h]
fcomp dword ptr ds:[unk_858b38]
fnstsw ax
test ah, 5
jp short loc_677d09
fld dword ptr [esp + 038h]
jmp short loc_677d0f
loc_677d09:
fld dword ptr ds:[unk_858b38]
loc_677d0f:
fld dword ptr ds:[fOne]
mov eax, ecx
fdiv dword ptr [esp + 038h]
mov edx, dword ptr [eax]
mov dword ptr [esp + 01Ch], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
add ecx, 010h
push 0
push 0
fld dword ptr [esp + 018h]
fmul st(0), st(1)
fld dword ptr [esp + 01Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 020h]
fmul st(0), st(2)
fstp dword ptr [esp + 02Ch]
fmul st(0), st(2)
fstp st(1)
fld dword ptr [esp + 028h]
mov dword ptr [esp + 028h], edx
fmul st(0), st(2)
mov edx, dword ptr [ecx]
fld dword ptr [esp + 02Ch]
mov dword ptr [esp + 02Ch], eax
fmul st(0), st(3)
mov eax, dword ptr [ecx + 4]
fld dword ptr [esp + 02Ch]
mov ecx, dword ptr [ecx + 8]
fmul st(0), st(1)
mov dword ptr [esp + 020h], ecx
fld dword ptr [esp + 028h]
mov dword ptr [esp + 01Ch], eax
fmul st(0), st(3)
mov dword ptr [esp + 018h], edx
faddp st(1), st(0)
fld st(3)
fmul dword ptr [esp + 024h]
faddp st(1), st(0)
fstp dword ptr [edi + 04D8h]
fld dword ptr [esp + 020h]
fmul st(0), st(1)
fld dword ptr [esp + 01Ch]
fmul st(0), st(3)
faddp st(1), st(0)
fxch st(3)
fmul dword ptr [esp + 018h]
faddp st(3), st(0)
fxch st(2)
fstp dword ptr [edi + 04DCh]
mov esi, dword ptr [esi + 0Ch]
mov edx, dword ptr [esi + 014h]
fstp st(1)
mov eax, dword ptr [esi + 010h]
fstp st(0)
push edx
fstp st(0)
push eax
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 048h]
mov ecx, dword ptr [esp + 048h]
push ecx
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [edi + 055Ch]
add esp, 014h
loc_677ddb:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 024h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
