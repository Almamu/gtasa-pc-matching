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
extern _ZN16IKChainManager_c11AbortLookAtEP4CPedi:near
extern _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih:near
extern _ZN16IKChainManager_c9IsLookingEP4CPed:near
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
extern aTasksitinchair:byte
extern fOne:byte
extern g_ikChainMan:byte
extern g_interiorMan:byte
extern random:near
extern sub_594a50:near
extern sub_598240:near
extern sub_675dd0:near
extern unk_858b38:byte
extern unk_c18c78:byte
public CTask_870314__m1C
public loc_676d47
public loc_676d74
public loc_676d8f
public loc_676d9b
public loc_676daf
public loc_676e04
public loc_676e16
public loc_676e5a
public loc_676e8a
public loc_676eb7
public loc_676ed8
public loc_676f08
public loc_676f20
public loc_676fa7
public loc_676fb0
public loc_676fdf
public loc_676ff7
public loc_67704c
public loc_677083
public loc_6770d4
public loc_6770da
public loc_6771a6
public loc_677212
public loc_677215
public loc_677294
public loc_6772b3
.text segment byte public use32 'CODE'
CTask_870314__m1C:
sub esp, 020h
push ebx
push ebp
push esi
mov esi, ecx
mov eax, dword ptr [esi + 014h]
or ebp, 0FFFFFFFFh
test eax, eax
push edi
je short loc_676d47
movsx ebp, word ptr [eax + 02Ch]
loc_676d47:
mov edi, dword ptr [esp + 034h]
mov ebx, 1
push ebx
mov ecx, edi
call near ptr _ZN4CPed12SetMoveStateE10eMoveState
mov al, byte ptr [esi + 029h]
test al, al
je short loc_676d74
mov eax, dword ptr [edi + 018h]
push 0158h
push eax
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
add esp, 8
test eax, eax
je short loc_676d8f
loc_676d74:
mov al, byte ptr [esi + 02Ah]
test al, al
je near ptr loc_676e16
push 0
mov ecx, offset g_interiorMan
call near ptr _ZN17InteriorManager_c14AreAnimsLoadedEi
test al, al
jne short loc_676d9b
loc_676d8f:
mov al, bl
pop edi
pop esi
pop ebp
pop ebx
add esp, 020h
ret 4
loc_676d9b:
cmp ebp, 0157h
jne short loc_676daf
mov ecx, dword ptr [esi + 014h]
mov dword ptr [ecx + 01Ch], 0C1000000h
jmp short loc_676e16
loc_676daf:
cmp ebp, 0159h
jne short loc_676e04
mov al, byte ptr [esi + 028h]
test al, al
jne short loc_676e16
mov ecx, dword ptr [esi + 014h]
push 0
push offset _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv
call near ptr _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_
mov edx, dword ptr [edi + 018h]
push 0447A0000h
push 0158h
push 054h
push edx
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
push esi
push offset sub_675dd0
mov ecx, eax
mov dword ptr [esi + 014h], eax
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
mov byte ptr [esi + 028h], bl
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 020h
ret 4
loc_676e04:
cmp ebp, 0158h
jne short loc_676e16
mov eax, dword ptr [esi + 014h]
mov dword ptr [eax + 024h], 040400000h
loc_676e16:
mov eax, dword ptr [esi + 014h]
test eax, eax
jne near ptr loc_676f08
push 0
mov ecx, offset g_interiorMan
call near ptr _ZN17InteriorManager_c14AreAnimsLoadedEi
test al, al
je near ptr loc_6771a6
mov eax, dword ptr [esi + 018h]
cmp eax, -1
jne short loc_676eb7
mov al, byte ptr [esi + 010h]
test al, al
je short loc_676e8a
mov eax, dword ptr [esi + 8]
test eax, eax
jl short loc_676e5a
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 01Ch], ecx
mov dword ptr [esi + 020h], eax
mov byte ptr [esi + 024h], bl
loc_676e5a:
mov edx, dword ptr [edi + 018h]
push 0447A0000h
push 0159h
push 054h
push edx
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
push esi
push offset sub_675dd0
mov ecx, eax
mov dword ptr [esi + 014h], eax
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
mov byte ptr [esi + 028h], bl
jmp near ptr loc_6771a6
loc_676e8a:
mov eax, dword ptr [edi + 018h]
push 040800000h
push 0157h
push 054h
push eax
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
push esi
push offset sub_675dd0
mov ecx, eax
mov dword ptr [esi + 014h], eax
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
jmp near ptr loc_6771a6
loc_676eb7:
cmp eax, 0157h
jne near ptr loc_6771a6
mov eax, dword ptr [esi + 8]
test eax, eax
jl short loc_676ed8
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 01Ch], ecx
mov dword ptr [esi + 020h], eax
mov byte ptr [esi + 024h], bl
loc_676ed8:
mov edx, dword ptr [edi + 018h]
push 0447A0000h
push 0159h
push 054h
push edx
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
push esi
push offset sub_675dd0
mov ecx, eax
mov dword ptr [esi + 014h], eax
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
mov byte ptr [esi + 028h], bl
jmp near ptr loc_6771a6
loc_676f08:
mov al, byte ptr [esi + 028h]
test al, al
je near ptr loc_676ff7
mov ecx, dword ptr [edi + 014h]
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_676f20
lea eax, [edi + 4]
loc_676f20:
cmp ebp, 0159h
mov edx, dword ptr [eax]
mov dword ptr [esp + 018h], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 01Ch], edx
mov edx, eax
mov dword ptr [esp + 020h], eax
mov dword ptr [esp + 010h], edx
jne short loc_676fb0
push offset unk_c18c78
push ecx
lea eax, [esp + 02Ch]
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
fld dword ptr [edi + 0558h]
mov ecx, dword ptr [eax]
fadd dword ptr ds:[_Pi]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
add esp, 8
fstp dword ptr [esp]
mov dword ptr [esp + 01Ch], ecx
mov dword ptr [esp + 020h], edx
mov dword ptr [esp + 024h], eax
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 038h]
mov edx, ecx
mov dword ptr [edi + 055Ch], ecx
mov ecx, dword ptr [edi + 014h]
add esp, 4
test ecx, ecx
mov dword ptr [edi + 0558h], edx
je short loc_676fa7
mov eax, edx
push eax
call near ptr _ZN7CMatrix14SetRotateZOnlyEf
jmp short loc_676fdf
loc_676fa7:
mov ecx, dword ptr [esp + 034h]
mov dword ptr [edi + 010h], ecx
jmp short loc_676fdf
loc_676fb0:
cmp ebp, 0158h
jne short loc_676fdf
push offset unk_c18c78
push ecx
lea edx, [esp + 02Ch]
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 01Ch], edx
mov dword ptr [esp + 020h], eax
loc_676fdf:
mov ecx, dword ptr [esp + 010h]
lea edx, [esp + 018h]
mov dword ptr [esp + 020h], ecx
push edx
mov ecx, edi
call near ptr CPlaceable__SetPositionVector
mov byte ptr [esi + 028h], 0
loc_676ff7:
mov al, byte ptr [esi + 024h]
test al, al
je short loc_67704c
lea ecx, [esi + 01Ch]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
je short loc_67704c
mov ecx, dword ptr [esi + 014h]
cmp word ptr [ecx + 02Ch], 0158h
je short loc_67704c
push 0
push offset _ZN20CDefaultAnimCallback13DefaultAnimCBEP21CAnimBlendAssociationPv
call near ptr _ZN21CAnimBlendAssociation17SetDeleteCallbackEPFvPS_PvES1_
mov eax, dword ptr [edi + 018h]
push 0447A0000h
push 0158h
push 054h
push eax
call near ptr _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
add esp, 010h
push esi
push offset sub_675dd0
mov ecx, eax
mov dword ptr [esi + 014h], eax
call near ptr _ZN21CAnimBlendAssociation17SetFinishCallbackEPFvPS_PvES1_
mov byte ptr [esi + 028h], bl
loc_67704c:
mov ecx, dword ptr [esi + 014h]
cmp word ptr [ecx + 02Ch], 0157h
jne near ptr loc_6771a6
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax + 8]
mov edx, dword ptr [eax + 4]
add eax, 4
mov dword ptr [esp + 028h], ecx
mov ecx, dword ptr [edi + 014h]
test ecx, ecx
mov dword ptr [esp + 024h], edx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 02Ch], edx
lea eax, [ecx + 030h]
jne short loc_677083
lea eax, [edi + 4]
loc_677083:
fld dword ptr [esp + 024h]
fsub dword ptr [eax]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 028h]
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 02Ch]
fsub dword ptr [eax + 8]
fst dword ptr [esp + 020h]
fmul dword ptr [esp + 020h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 018h]
faddp st(1), st(0)
fsqrt
fst dword ptr [esp + 034h]
fcomp dword ptr ds:[unk_858b38]
fnstsw ax
test ah, 5
jp short loc_6770d4
fld dword ptr [esp + 034h]
jmp short loc_6770da
loc_6770d4:
fld dword ptr ds:[unk_858b38]
loc_6770da:
fld dword ptr ds:[fOne]
mov eax, ecx
fdiv dword ptr [esp + 034h]
mov edx, dword ptr [eax]
mov dword ptr [esp + 024h], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
add ecx, 010h
push 0
push 0
fld dword ptr [esp + 020h]
fmul st(0), st(1)
fld dword ptr [esp + 024h]
fmul st(0), st(2)
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 028h]
fmul st(0), st(2)
fstp dword ptr [esp + 034h]
fmul st(0), st(2)
fstp st(1)
fld dword ptr [esp + 030h]
mov dword ptr [esp + 030h], edx
fmul st(0), st(2)
mov edx, dword ptr [ecx]
fld dword ptr [esp + 034h]
mov dword ptr [esp + 034h], eax
fmul st(0), st(3)
mov eax, dword ptr [ecx + 4]
fld dword ptr [esp + 034h]
mov ecx, dword ptr [ecx + 8]
fmul st(0), st(1)
mov dword ptr [esp + 028h], ecx
fld dword ptr [esp + 030h]
mov dword ptr [esp + 024h], eax
fmul st(0), st(3)
mov dword ptr [esp + 020h], edx
faddp st(1), st(0)
fld st(3)
fmul dword ptr [esp + 02Ch]
faddp st(1), st(0)
fstp dword ptr [edi + 04D8h]
fld dword ptr [esp + 028h]
fmul st(0), st(1)
fld dword ptr [esp + 024h]
fmul st(0), st(3)
faddp st(1), st(0)
fxch st(3)
fmul dword ptr [esp + 020h]
faddp st(3), st(0)
fxch st(2)
fstp dword ptr [edi + 04DCh]
mov eax, dword ptr [esi + 0Ch]
mov edx, dword ptr [eax + 014h]
fstp st(1)
mov eax, dword ptr [eax + 010h]
fstp st(0)
push edx
fstp st(0)
push eax
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 044h]
mov ecx, dword ptr [esp + 044h]
push ecx
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [edi + 055Ch]
add esp, 014h
loc_6771a6:
mov esi, dword ptr [esi + 014h]
test esi, esi
je near ptr loc_677294
cmp word ptr [esi + 02Ch], 0159h
jne near ptr loc_677294
push edi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
jne near ptr loc_6772b3
push 03E8h
xor esi, esi
push esi
call near ptr random
add esp, 8
cmp eax, 03D4h
jle near ptr loc_6772b3
push edi
mov ecx, offset g_interiorMan
call near ptr sub_598240
cmp eax, esi
je near ptr loc_6772b3
mov edx, dword ptr [edi + 014h]
cmp edx, esi
mov dword ptr [esp + 034h], esi
mov dword ptr [esp + 010h], esi
je short loc_677212
add edx, 030h
jmp short loc_677215
loc_677212:
lea edx, [edi + 4]
loc_677215:
mov ebx, dword ptr [edx]
lea ecx, [esp + 014h]
push ecx
lea ecx, [esp + 014h]
push ecx
lea ecx, [esp + 03Ch]
push ecx
push 041200000h
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], ebx
mov ebx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [ecx + 4], ebx
mov dword ptr [ecx + 8], edx
push esi
mov ecx, eax
call near ptr sub_594a50
cmp dword ptr [esp + 034h], esi
je short loc_6772b3
push 04E20h
push 02710h
call near ptr random
mov ecx, dword ptr [esp + 03Ch]
add esp, 8
push esi
push 3
push 01F4h
push 03E800000h
push esi
add ecx, 4
push ecx
push -1
push eax
push esi
push edi
push offset aTasksitinchair
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
xor al, al
pop edi
pop esi
pop ebp
pop ebx
add esp, 020h
ret 4
loc_677294:
push edi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
je short loc_6772b3
push 0FAh
push edi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c11AbortLookAtEP4CPedi
loc_6772b3:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 020h
ret 4
db 090h
.text ends
end
