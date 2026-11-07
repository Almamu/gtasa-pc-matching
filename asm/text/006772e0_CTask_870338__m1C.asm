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
extern fOne:byte
extern g_interiorMan:byte
extern sub_675fc0:near
extern unk_858b38:byte
extern unk_c18c54:byte
extern unk_c18c60:byte
public _ZN21CTaskInteriorLieInBed10ProcessPedEP4CPed
public loc_6772f9
public loc_677322
public loc_67733a
public loc_67735c
public loc_67736f
public loc_67738f
public loc_67739b
public loc_6773c3
public loc_6773d4
public loc_677428
public loc_67743d
public loc_677470
public loc_677490
public loc_677499
public loc_6774af
public loc_6774e9
public loc_67750f
public loc_677533
public loc_677536
public loc_677594
public loc_67759b
public loc_6775f6
public loc_67762e
public loc_67767f
public loc_677685
public loc_67774f
.text segment byte public use32 'CODE'
_ZN21CTaskInteriorLieInBed10ProcessPedEP4CPed:
sub esp, 018h
push ebx
push ebp
push esi
mov esi, ecx
mov eax, dword ptr [esi + 014h]
xor ebx, ebx
or ebp, 0FFFFFFFFh
cmp eax, ebx
push edi
je short loc_6772f9
movsx ebp, word ptr [eax + 02Ch]
loc_6772f9:
mov edi, dword ptr [esp + 02Ch]
push 1
mov ecx, edi
call near ptr _ZN4CPed12SetMoveStateE10eMoveState
cmp byte ptr [esi + 029h], bl
je short loc_677322
mov eax, dword ptr [esi + 02Ch]
mov ecx, dword ptr [edi + 018h]
add eax, 2
push eax
push ecx
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
add esp, 8
test eax, eax
je short loc_67733a
loc_677322:
cmp byte ptr [esi + 02Ah], bl
je near ptr loc_6773d4
push ebx
mov ecx, offset g_interiorMan
call near ptr _ZN17InteriorManager_c14AreAnimsLoadedEi
test al, al
jne short loc_67735c
loc_67733a:
mov edi, dword ptr [edi + 047Ch]
add edi, 0238h
mov byte ptr [edi + 0Ch], 1
mov byte ptr [edi + 0Dh], bl
mov byte ptr [edi + 0Eh], bl
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 018h
ret 4
loc_67735c:
mov eax, dword ptr [esi + 02Ch]
cmp ebp, eax
jne short loc_67736f
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 01Ch], 0C1000000h
jmp short loc_6773d4
loc_67736f:
lea ecx, [eax + 1]
cmp ebp, ecx
jne short loc_6773c3
cmp byte ptr [esi + 028h], bl
jne short loc_6773d4
mov ecx, dword ptr [esi + 014h]
push ebx
push offset _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv
call near ptr _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_
mov edx, dword ptr [esi + 02Ch]
add edx, 2
loc_67738f:
mov eax, dword ptr [edi + 018h]
push 0447A0000h
push edx
push 054h
push eax
loc_67739b:
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
push esi
push offset sub_675fc0
mov ecx, eax
mov dword ptr [esi + 014h], eax
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
pop edi
mov byte ptr [esi + 028h], 1
pop esi
pop ebp
xor al, al
pop ebx
add esp, 018h
ret 4
loc_6773c3:
add eax, 2
cmp ebp, eax
jne short loc_6773d4
mov ecx, dword ptr [esi + 014h]
mov dword ptr [ecx + 024h], 040400000h
loc_6773d4:
cmp dword ptr [esi + 014h], ebx
jne near ptr loc_677499
push ebx
mov ecx, offset g_interiorMan
call near ptr _ZN17InteriorManager_c14AreAnimsLoadedEi
test al, al
je near ptr loc_67774f
mov eax, dword ptr [esi + 018h]
cmp eax, -1
jne short loc_677470
mov eax, dword ptr [edi + 047Ch]
add eax, 0238h
mov byte ptr [eax + 0Ch], bl
mov byte ptr [eax + 0Dh], bl
mov byte ptr [eax + 0Eh], bl
cmp byte ptr [esi + 011h], bl
je short loc_67743d
mov eax, dword ptr [esi + 8]
cmp eax, ebx
jl short loc_677428
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 01Ch], edx
mov dword ptr [esi + 020h], eax
mov byte ptr [esi + 024h], 1
loc_677428:
mov eax, dword ptr [esi + 02Ch]
mov ecx, dword ptr [edi + 018h]
push 0447A0000h
inc eax
push eax
push 054h
push ecx
jmp near ptr loc_67739b
loc_67743d:
mov edx, dword ptr [esi + 02Ch]
mov eax, dword ptr [edi + 018h]
push 040800000h
push edx
push 054h
push eax
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
push esi
push offset sub_675fc0
mov ecx, eax
mov dword ptr [esi + 014h], eax
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 018h
ret 4
loc_677470:
cmp eax, dword ptr [esi + 02Ch]
jne near ptr loc_67774f
mov eax, dword ptr [esi + 8]
cmp eax, ebx
jl short loc_677490
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 01Ch], ecx
mov dword ptr [esi + 020h], eax
mov byte ptr [esi + 024h], 1
loc_677490:
mov edx, dword ptr [esi + 02Ch]
inc edx
jmp near ptr loc_67738f
loc_677499:
cmp byte ptr [esi + 028h], bl
je near ptr loc_67759b
mov ecx, dword ptr [edi + 014h]
cmp ecx, ebx
lea eax, [ecx + 030h]
jne short loc_6774af
lea eax, [edi + 4]
loc_6774af:
cmp ebp, 0152h
mov edx, dword ptr [eax]
mov dword ptr [esp + 010h], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 014h], edx
mov edx, eax
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 02Ch], edx
je short loc_67750f
cmp ebp, 0153h
je short loc_67750f
cmp ebp, 0155h
je short loc_6774e9
cmp ebp, 0156h
jne short loc_677536
loc_6774e9:
push offset unk_c18c60
push ecx
lea eax, [esp + 024h]
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 01Ch], ecx
mov dword ptr [esp + 020h], edx
mov dword ptr [esp + 024h], eax
jmp short loc_677533
loc_67750f:
push offset unk_c18c54
push ecx
lea ecx, [esp + 024h]
push ecx
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 020h], ecx
mov dword ptr [esp + 024h], edx
loc_677533:
add esp, 0Ch
loc_677536:
mov eax, dword ptr [esp + 02Ch]
lea ecx, [esp + 010h]
push ecx
mov ecx, edi
mov dword ptr [esp + 01Ch], eax
call near ptr CPlaceable__SetPositionVector
mov edx, dword ptr [esi + 02Ch]
inc edx
cmp ebp, edx
mov byte ptr [esi + 028h], bl
jne short loc_67759b
fld dword ptr [edi + 0558h]
push ecx
fadd dword ptr ds:[_Pi]
fstp dword ptr [esp]
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [esp + 030h]
add esp, 4
mov eax, dword ptr [esp + 02Ch]
mov ecx, eax
mov dword ptr [edi + 0558h], ecx
mov ecx, dword ptr [edi + 014h]
cmp ecx, ebx
mov dword ptr [edi + 055Ch], eax
je short loc_677594
mov edx, eax
push edx
call near ptr _ZN7CMatrix14SetRotateZOnlyEf
jmp short loc_67759b
loc_677594:
mov eax, dword ptr [esp + 02Ch]
mov dword ptr [edi + 010h], eax
loc_67759b:
cmp byte ptr [esi + 024h], bl
je short loc_6775f6
lea ecx, [esi + 01Ch]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je short loc_6775f6
mov ecx, dword ptr [esi + 014h]
movsx edx, word ptr [ecx + 02Ch]
mov eax, dword ptr [esi + 02Ch]
add eax, 2
cmp edx, eax
je short loc_6775f6
push ebx
push offset _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv
call near ptr _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_
mov ecx, dword ptr [esi + 02Ch]
mov edx, dword ptr [edi + 018h]
push 0447A0000h
add ecx, 2
push ecx
push 054h
push edx
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
push esi
push offset sub_675fc0
mov ecx, eax
mov dword ptr [esi + 014h], eax
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
mov byte ptr [esi + 028h], 1
loc_6775f6:
mov eax, dword ptr [esi + 014h]
movsx ecx, word ptr [eax + 02Ch]
cmp ecx, dword ptr [esi + 02Ch]
jne near ptr loc_67774f
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 8]
mov edx, dword ptr [eax + 4]
add eax, 4
mov dword ptr [esp + 020h], ecx
mov ecx, dword ptr [edi + 014h]
cmp ecx, ebx
mov dword ptr [esp + 01Ch], edx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 024h], edx
lea eax, [ecx + 030h]
jne short loc_67762e
lea eax, [edi + 4]
loc_67762e:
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
fst dword ptr [esp + 02Ch]
fcomp dword ptr ds:[unk_858b38]
fnstsw ax
test ah, 5
jp short loc_67767f
fld dword ptr [esp + 02Ch]
jmp short loc_677685
loc_67767f:
fld dword ptr ds:[unk_858b38]
loc_677685:
fld dword ptr ds:[fOne]
mov eax, ecx
fdiv dword ptr [esp + 02Ch]
mov edx, dword ptr [eax]
mov dword ptr [esp + 01Ch], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
add ecx, 010h
push ebx
push ebx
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
fstp dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 03Ch]
push ecx
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [edi + 055Ch]
add esp, 014h
loc_67774f:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 018h
ret 4
db 090h,090h,090h,090h,090h
.text ends
end
