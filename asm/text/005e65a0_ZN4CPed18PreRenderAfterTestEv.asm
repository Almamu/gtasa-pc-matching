.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Magnitude:near
extern CVector__Scale:near
extern CVector__Sub:near
extern MAX_DISTANCE_PED_SHADOWS_SQR:byte
extern _Z13RwMatrixScaleP11RwMatrixTagPK5RwV3d15RwOpCombineType:near
extern _Z14RwMatrixRotateP11RwMatrixTagPK5RwV3df15RwOpCombineType:near
extern _Z15FindPlayerSpeedi:near
extern _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi:near
extern _Z29GetAnimHierarchyFromSkinClumpP7RpClump:near
extern _Z30RpAnimBlendClumpGetAssociationP7RpClumpj:near
extern _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy:near
extern _ZN10CCullZones12PlayerNoRainEv:near
extern _ZN10CCullZones9CamNoRainEv:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CTimeCycle20m_CurrentStoredValueE:byte
extern _ZN10FxSystem_c11AddParticleEP5RwV3dS1_fP11FxPrtMult_cfffh:near
extern _ZN11FxPrtMult_cC2Efffffff:near
extern _ZN15CClumpModelInfo16GetFrameFromNameEP7RpClumpPKc:near
extern _ZN18CTaskSimpleJetPack17ApplyRollAndPitchEP4CPed:near
extern _ZN22CRealTimeShadowManager17DoShadowThisFrameEP9CPhysical:near
extern _ZN4CPed15GetBonePositionER5RwV3djb:near
extern _ZN4CPed20ShoulderBoneRotationEP7RpClump:near
extern _ZN4Fx_c12GetFxQualityEv:near
extern _ZN4Fx_c8AddBloodER7CVectorS1_if:near
extern _ZN5CGame8currAreaE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN6CTimer21bSkipProcessThisFrameE:byte
extern _ZN7CEntity13UpdateRpHAnimEv:near
extern _ZN7CKeyGen15GetUppercaseKeyEPKc:near
extern _ZN8CShadows23StoreShadowForPedObjectEP7CEntityffffff:near
extern _ZN8CWeather4RainE:byte
extern _ZNK12CTaskManager20FindActiveTaskByTypeEi:near
extern _ZNK16CPedIntelligence11GetTaskSwimEv:near
extern _ZNK16CPedIntelligence14GetTaskJetPackEv:near
extern _ZNK4CPed7IsAliveEv:near
extern _radToDeg:byte
extern _rand:near
extern _ZN10CTimeCycle14m_fShadowSideYE:byte
extern _ZN10CTimeCycle22m_fShadowDisplacementXE:byte
extern _ZN10CTimeCycle22m_fShadowDisplacementYE:byte
extern aMinigun2:byte
extern aTorso:byte
extern aVest:byte
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern g_fx:byte
extern g_realTimeShadowMan:byte
extern nullsub_100:near
extern pSplashFx:byte
extern pWatersplashFx:byte
extern randomf:near
extern sub_4c7170:near
extern sub_5f02c0:near
extern sub_5fe0e0:near
extern sub_601150:near
extern sub_68a8e0:near
extern sub_72c950:near
extern unk_858978:byte
extern unk_858b40:byte
extern unk_858b48:byte
extern unk_858c24:byte
extern unk_858c58:byte
extern unk_858c7c:byte
extern unk_858c98:byte
extern unk_858cc4:byte
extern unk_858cc8:byte
extern unk_858f34:byte
extern unk_858fe8:byte
extern unk_86c340:byte
extern unk_8d1378:byte
extern unk_8d137c:byte
extern unk_8d1380:byte
extern unk_8d21f0:byte
extern unk_8d232c:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f180:byte
extern unk_b79f10:byte
extern unk_b79f50:byte
extern unk_b79f90:byte
extern unk_b7c4e8:byte
extern unk_c81340:byte
public _ZN4CPed18PreRenderAfterTestEv
public loc_5e65d2
public loc_5e65ee
public loc_5e65f4
public loc_5e661e
public loc_5e664d
public loc_5e6658
public loc_5e66d8
public loc_5e6726
public loc_5e6744
public loc_5e6759
public loc_5e6781
public loc_5e6785
public loc_5e6787
public loc_5e67b3
public loc_5e67be
public loc_5e682a
public loc_5e682c
public loc_5e6852
public loc_5e6854
public loc_5e687b
public loc_5e687e
public loc_5e6892
public loc_5e689e
public loc_5e68a0
public loc_5e68b7
public loc_5e68ca
public loc_5e6908
public loc_5e6926
public loc_5e6952
public loc_5e695e
public loc_5e6961
public loc_5e699a
public loc_5e69c8
public loc_5e69ca
public loc_5e6a0e
public loc_5e6a1e
public loc_5e6a4f
public loc_5e6a70
public loc_5e6a72
public loc_5e6ca4
public loc_5e6cc9
public loc_5e6deb
public loc_5e6eaf
public loc_5e6f6c
public loc_5e6f95
public loc_5e7181
public loc_5e722d
public loc_5e7283
public loc_5e7286
public loc_5e72b4
public loc_5e72c2
public loc_5e72c7
public loc_5e7341
public loc_5e7365
public loc_5e73b3
public loc_5e73b5
public loc_5e73d1
public loc_5e73ee
public loc_5e74e1
public loc_5e74f3
public loc_5e7554
public loc_5e7557
public loc_5e764e
public loc_5e766f
.text segment byte public use32 'CODE'
_ZN4CPed18PreRenderAfterTestEv:
sub esp, 070h
push ebx
push ebp
push esi
mov ebp, ecx
mov ecx, dword ptr [ebp + 047Ch]
push edi
call near ptr _ZNK16CPedIntelligence11GetTaskSwimEv
test eax, eax
mov ecx, dword ptr [ebp + 047Ch]
mov esi, 0FFFFFFF7h
je short loc_5e65d2
push ebp
call near ptr _ZNK16CPedIntelligence11GetTaskSwimEv
mov ecx, eax
call near ptr sub_68a8e0
jmp short loc_5e65ee
loc_5e65d2:
call near ptr _ZNK16CPedIntelligence14GetTaskJetPackEv
test eax, eax
je short loc_5e65f4
mov ecx, dword ptr [ebp + 047Ch]
push ebp
call near ptr _ZNK16CPedIntelligence14GetTaskJetPackEv
mov ecx, eax
call near ptr _ZN18CTaskSimpleJetPack17ApplyRollAndPitchEP4CPed
loc_5e65ee:
and dword ptr [ebp + 0528h], esi
loc_5e65f4:
mov ecx, dword ptr [ebp + 047Ch]
call near ptr sub_601150
test eax, eax
je short loc_5e661e
mov ecx, dword ptr [ebp + 047Ch]
push ebp
call near ptr sub_601150
mov ecx, eax
call near ptr nullsub_100
and dword ptr [ebp + 0528h], esi
jmp short loc_5e6658
loc_5e661e:
mov eax, dword ptr [ebp + 0528h]
shr eax, 3
test al, 1
jne short loc_5e664d
mov eax, dword ptr [ebp + 0598h]
test eax, eax
je short loc_5e6658
cmp eax, 1
je short loc_5e6658
fld dword ptr [ebp + 0518h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_5e6658
loc_5e664d:
lea ecx, [ebp + 050Ch]
call near ptr sub_5fe0e0
loc_5e6658:
or dword ptr [ebp + 0474h], 0400h
mov ecx, ebp
call near ptr _ZN7CEntity13UpdateRpHAnimEv
mov al, byte ptr ds:[_ZN6CTimer21bSkipProcessThisFrameE]
test al, al
jne short loc_5e66d8
mov eax, dword ptr [ebp + 04F4h]
test eax, eax
je short loc_5e66d8
mov ecx, dword ptr [ebp + 0480h]
test ecx, ecx
je short loc_5e66d8
movsx ecx, byte ptr [ebp + 0718h]
imul ecx, ecx, 01Ch
cmp dword ptr [ecx + ebp*1 + 05A0h], 026h
jne short loc_5e66d8
push offset aMinigun2
push eax
call near ptr _ZN15CClumpModelInfo16GetFrameFromNameEP7RpClumpPKc
add esp, 8
test eax, eax
je short loc_5e66d8
mov edx, dword ptr [ebp + 0480h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [edx + 064h]
push 1
push ecx
add eax, 010h
fmul dword ptr ds:[_radToDeg]
fstp dword ptr [esp]
push offset unk_8d232c
push eax
call near ptr _Z14RwMatrixRotateP11RwMatrixTagPK5RwV3df15RwOpCombineType
add esp, 010h
loc_5e66d8:
mov al, byte ptr [ebp + 01Ch]
test al, al
jns near ptr loc_5e6908
cmp word ptr ds:[unk_b7c4e8], 0
je near ptr loc_5e6908
mov eax, dword ptr [ebp + 046Ch]
xor edi, edi
test ah, 1
mov eax, dword ptr [ebp + 047Ch]
mov byte ptr [esp + 013h], 0
mov byte ptr [esp + 012h], 0
lea ecx, [eax + 4]
je short loc_5e6744
push 02C0h
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
je short loc_5e6726
mov byte ptr [esp + 012h], 1
jmp short loc_5e6759
loc_5e6726:
mov eax, dword ptr [ebp + 047Ch]
push 02BFh
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
test eax, eax
je short loc_5e6759
mov byte ptr [esp + 012h], 1
jmp short loc_5e6759
loc_5e6744:
push 02BDh
call near ptr _ZNK12CTaskManager20FindActiveTaskByTypeEi
mov edi, eax
test edi, edi
je short loc_5e6759
mov byte ptr [esp + 013h], 1
loc_5e6759:
mov ecx, offset g_fx
call near ptr _ZN4Fx_c12GetFxQualityEv
cmp eax, 3
je short loc_5e6785
mov ecx, offset g_fx
call near ptr _ZN4Fx_c12GetFxQualityEv
cmp eax, 2
jne short loc_5e6781
mov eax, dword ptr [ebp + 0598h]
test eax, eax
je short loc_5e6785
loc_5e6781:
xor al, al
jmp short loc_5e6787
loc_5e6785:
mov al, 1
loc_5e6787:
test al, al
je near ptr loc_5e68b7
push 0
push 0
lea eax, [esp + 054h]
push eax
mov ecx, ebp
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_5e67b3
add eax, 030h
mov esi, eax
mov edx, eax
mov ecx, eax
jmp short loc_5e67be
loc_5e67b3:
mov eax, offset unk_b6f02c
mov esi, eax
mov edx, eax
mov ecx, eax
loc_5e67be:
fld dword ptr [esp + 050h]
fsub dword ptr [ecx + 4]
fld dword ptr [esp + 050h]
fsub dword ptr [edx + 4]
fmulp st(1), st(0)
fld dword ptr [esp + 04Ch]
fsub dword ptr [eax]
fld dword ptr [esp + 04Ch]
fsub dword ptr [esi]
fmulp st(1), st(0)
faddp st(1), st(0)
fcomp dword ptr ds:[MAX_DISTANCE_PED_SHADOWS_SQR]
fnstsw ax
test ah, 041h
jp near ptr loc_5e6908
mov ecx, dword ptr [ebp + 040h]
mov eax, 0100h
db 085h,0C8h ; test eax, ecx
mov bl, 1
jne near ptr loc_5e6908
test dword ptr [ebp + 046Ch], eax
je short loc_5e682c
mov eax, dword ptr [ebp + 058Ch]
xor bl, bl
test eax, eax
je short loc_5e682c
mov eax, dword ptr [eax + 0594h]
cmp eax, 0Ah
je short loc_5e682a
cmp eax, 9
je short loc_5e682a
cmp eax, 2
jne short loc_5e682c
loc_5e682a:
mov bl, 1
loc_5e682c:
mov al, byte ptr [esp + 013h]
test al, al
je short loc_5e6854
mov eax, dword ptr [edi + 0Ch]
xor bl, bl
test eax, eax
je short loc_5e6854
mov eax, dword ptr [eax + 0594h]
cmp eax, 0Ah
je short loc_5e6852
cmp eax, 9
je short loc_5e6852
cmp eax, 2
jne short loc_5e6854
loc_5e6852:
mov bl, 1
loc_5e6854:
push 0
push 3
lea ecx, [esp + 060h]
push ecx
mov ecx, ebp
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
mov ecx, ebp
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je short loc_5e6892
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_5e687b
add eax, 030h
jmp short loc_5e687e
loc_5e687b:
lea eax, [ebp + 4]
loc_5e687e:
fld dword ptr [eax + 8]
fsub dword ptr ds:[unk_858cc4]
fcomp dword ptr [esp + 060h]
fnstsw ax
test ah, 041h
jne short loc_5e689e
loc_5e6892:
test dword ptr [ebp + 046Ch], 04000000h
jmp short loc_5e68a0
loc_5e689e:
test bl, bl
loc_5e68a0:
je short loc_5e6908
push ebp
mov ecx, offset g_realTimeShadowMan
call near ptr _ZN22CRealTimeShadowManager17DoShadowThisFrameEP9CPhysical
mov eax, dword ptr [ebp + 0134h]
test eax, eax
jne short loc_5e6908
loc_5e68b7:
mov eax, dword ptr [ebp + 046Ch]
test ah, 1
je short loc_5e68ca
mov al, byte ptr [esp + 012h]
test al, al
je short loc_5e6908
loc_5e68ca:
mov eax, dword ptr ds:[_ZN10CTimeCycle20m_CurrentStoredValueE]
mov edx, dword ptr [eax*4 + _ZN10CTimeCycle14m_fShadowSideYE]
mov ecx, dword ptr [eax*4 + unk_b79f10]
push edx
mov edx, dword ptr [eax*4 + unk_b79f50]
push ecx
mov ecx, dword ptr [eax*4 + unk_b79f90]
push edx
mov edx, dword ptr [eax*4 + _ZN10CTimeCycle22m_fShadowDisplacementYE]
mov eax, dword ptr [eax*4 + _ZN10CTimeCycle22m_fShadowDisplacementXE]
push ecx
push edx
push eax
push ebp
call near ptr _ZN8CShadows23StoreShadowForPedObjectEP7CEntityffffff
add esp, 01Ch
loc_5e6908:
cmp word ptr [ebp + 022h], 0
jne short loc_5e6926
mov ecx, dword ptr [ebp + 018h]
push ecx
call near ptr _ZN4CPed20ShoulderBoneRotationEP7RpClump
mov eax, dword ptr [ebp + 01Ch]
add esp, 4
or eax, 0800000h
mov dword ptr [ebp + 01Ch], eax
loc_5e6926:
mov edx, dword ptr [ebp + 018h]
push edx
call near ptr _Z29GetAnimHierarchyFromSkinClumpP7RpClump
mov esi, eax
mov eax, dword ptr [ebp + 0598h]
add esp, 4
xor bl, bl
test eax, eax
mov byte ptr [esp + 013h], 0
mov dword ptr [esp + 018h], 03F800000h
je short loc_5e6952
cmp eax, 1
jne short loc_5e699a
loc_5e6952:
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_5e695e
add eax, 030h
jmp short loc_5e6961
loc_5e695e:
lea eax, [ebp + 4]
loc_5e6961:
lea ecx, [esp + 018h]
push ecx
lea edx, [esp + 01Ch]
push edx
mov edx, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
call near ptr sub_72c950
add esp, 014h
test al, al
je short loc_5e699a
call near ptr _ZN10CCullZones12PlayerNoRainEv
test al, al
jne short loc_5e699a
mov byte ptr [esp + 013h], 1
loc_5e699a:
cmp dword ptr [ebp + 0530h], 032h
jne short loc_5e69ca
mov ecx, dword ptr [ebp + 058Ch]
test ecx, ecx
je short loc_5e69ca
mov eax, dword ptr [ecx + 0590h]
cmp eax, 9
je short loc_5e69c8
test eax, eax
jne short loc_5e69ca
mov edx, dword ptr [ecx]
call dword ptr [edx + 09Ch]
test al, al
je short loc_5e69ca
loc_5e69c8:
mov bl, 1
loc_5e69ca:
mov eax, dword ptr [ebp + 0480h]
test eax, eax
je short loc_5e6a0e
mov eax, dword ptr [eax + 4]
mov edi, dword ptr [eax]
push offset aVest
call near ptr _ZN7CKeyGen15GetUppercaseKeyEPKc
add esp, 4
cmp edi, eax
je near ptr loc_5e6deb
mov ecx, dword ptr [ebp + 0480h]
mov edx, dword ptr [ecx + 4]
mov edi, dword ptr [edx]
push offset aTorso
call near ptr _ZN7CKeyGen15GetUppercaseKeyEPKc
add esp, 4
cmp edi, eax
je near ptr loc_5e6deb
loc_5e6a0e:
mov dl, byte ptr [esp + 013h]
test dl, dl
jne short loc_5e6a1e
test bl, bl
je near ptr loc_5e6deb
loc_5e6a1e:
test bl, bl
mov dword ptr [esp + 014h], 0
je short loc_5e6a4f
mov ecx, dword ptr [ebp + 058Ch]
mov eax, dword ptr [ecx + 014h]
fld dword ptr [ecx + 04Ch]
fmul dword ptr [eax + 018h]
add eax, 010h
fld dword ptr [ecx + 048h]
fmul dword ptr [eax + 4]
faddp st(1), st(0)
fld dword ptr [ecx + 044h]
fmul dword ptr [eax]
faddp st(1), st(0)
fstp dword ptr [esp + 014h]
loc_5e6a4f:
test dl, dl
je short loc_5e6a72
fld dword ptr [esp + 018h]
fsub dword ptr ds:[fOne]
fabs
fcom dword ptr [esp + 014h]
fnstsw ax
test ah, 041h
jne short loc_5e6a70
fstp dword ptr [esp + 014h]
jmp short loc_5e6a72
loc_5e6a70:
fstp st(0)
loc_5e6a72:
fld dword ptr ds:[unk_8d1378]
fmul dword ptr [esp + 014h]
fld dword ptr ds:[fOne]
fadd st(0), st(1)
fstp dword ptr [esp + 024h]
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
call near ptr _rand
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 024h]
fsub dword ptr [esp + 01Ch]
fmulp st(1), st(0)
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 034h]
fld dword ptr ds:[unk_8d1378]
fmul dword ptr [esp + 014h]
fld dword ptr ds:[fOne]
fadd st(0), st(1)
fstp dword ptr [esp + 020h]
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
call near ptr _rand
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 01Ch]
fmulp st(1), st(0)
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 038h]
fld dword ptr ds:[unk_8d1378]
fmul dword ptr [esp + 014h]
fld dword ptr ds:[fOne]
fadd st(0), st(1)
fstp dword ptr [esp + 020h]
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
call near ptr _rand
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
push 4
push esi
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 028h]
fsub dword ptr [esp + 024h]
fmulp st(1), st(0)
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 044h]
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
shl edi, 6
push 1
lea ecx, [esp + 044h]
add eax, edi
push ecx
push eax
call near ptr _Z13RwMatrixScaleP11RwMatrixTagPK5RwV3d15RwOpCombineType
fld dword ptr ds:[unk_8d137c]
fmul dword ptr [esp + 02Ch]
fld dword ptr ds:[fOne]
fadd st(0), st(1)
fstp dword ptr [esp + 038h]
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fstp dword ptr [esp + 034h]
fstp st(0)
call near ptr _rand
mov dword ptr [esp + 03Ch], eax
fild dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 038h]
fsub dword ptr [esp + 034h]
fmulp st(1), st(0)
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 04Ch]
fld dword ptr ds:[unk_8d137c]
fmul dword ptr [esp + 02Ch]
fld dword ptr ds:[fOne]
fadd st(0), st(1)
fstp dword ptr [esp + 038h]
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fstp dword ptr [esp + 034h]
fstp st(0)
call near ptr _rand
mov dword ptr [esp + 03Ch], eax
fild dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 038h]
fsub dword ptr [esp + 034h]
fmulp st(1), st(0)
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 050h]
fld dword ptr ds:[unk_8d137c]
fmul dword ptr [esp + 02Ch]
fld dword ptr ds:[fOne]
fadd st(0), st(1)
fstp dword ptr [esp + 038h]
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fstp dword ptr [esp + 034h]
fstp st(0)
call near ptr _rand
mov dword ptr [esp + 03Ch], eax
fild dword ptr [esp + 03Ch]
push 01Fh
push esi
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 040h]
fsub dword ptr [esp + 03Ch]
fmulp st(1), st(0)
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 05Ch]
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 1
lea edx, [esp + 05Ch]
shl edi, 6
add eax, edi
push edx
push eax
call near ptr _Z13RwMatrixScaleP11RwMatrixTagPK5RwV3d15RwOpCombineType
push 015h
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
shl edi, 6
add eax, edi
push 1
lea ecx, [esp + 074h]
push ecx
push eax
call near ptr _Z13RwMatrixScaleP11RwMatrixTagPK5RwV3d15RwOpCombineType
add esp, 048h
test bl, bl
jne short loc_5e6ca4
mov ecx, dword ptr [ebp + 047Ch]
call near ptr _ZNK16CPedIntelligence14GetTaskJetPackEv
test eax, eax
jne short loc_5e6cc9
loc_5e6ca4:
push 3
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 1
lea edx, [esp + 044h]
shl edi, 6
add eax, edi
push edx
push eax
call near ptr _Z13RwMatrixScaleP11RwMatrixTagPK5RwV3d15RwOpCombineType
add esp, 018h
loc_5e6cc9:
fld dword ptr ds:[unk_8d1380]
fmul dword ptr [esp + 014h]
fld dword ptr ds:[fOne]
fadd st(0), st(1)
fstp dword ptr [esp + 020h]
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
call near ptr _rand
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 01Ch]
fmulp st(1), st(0)
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 034h]
fld dword ptr ds:[unk_8d1380]
fmul dword ptr [esp + 014h]
fld dword ptr ds:[fOne]
fadd st(0), st(1)
fstp dword ptr [esp + 020h]
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
call near ptr _rand
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 01Ch]
fmulp st(1), st(0)
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 038h]
fld dword ptr ds:[unk_8d1380]
fmul dword ptr [esp + 014h]
fld dword ptr ds:[fOne]
fadd st(0), st(1)
fstp dword ptr [esp + 020h]
fld dword ptr ds:[fOne]
fsub st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
call near ptr _rand
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
push 020h
push esi
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 028h]
fsub dword ptr [esp + 024h]
fmulp st(1), st(0)
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 044h]
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 1
lea ecx, [esp + 044h]
shl edi, 6
add eax, edi
push ecx
push eax
call near ptr _Z13RwMatrixScaleP11RwMatrixTagPK5RwV3d15RwOpCombineType
push 016h
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
mov edi, eax
push esi
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 1
lea edx, [esp + 05Ch]
shl edi, 6
add eax, edi
push edx
push eax
call near ptr _Z13RwMatrixScaleP11RwMatrixTagPK5RwV3d15RwOpCombineType
add esp, 030h
loc_5e6deb:
mov eax, dword ptr [ebp + 046Ch]
test ah, ah
jns near ptr loc_5e6eaf
cmp byte ptr [ebp + 0754h], 2
jne near ptr loc_5e6eaf
push 5
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 1
lea ecx, [esp + 050h]
shl edi, 6
add eax, edi
push ecx
push eax
mov dword ptr [esp + 058h], 0
mov dword ptr [esp + 05Ch], 0
mov dword ptr [esp + 060h], 0
call near ptr _Z13RwMatrixScaleP11RwMatrixTagPK5RwV3d15RwOpCombineType
push 8
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 1
lea edx, [esp + 068h]
shl edi, 6
add eax, edi
push edx
push eax
call near ptr _Z13RwMatrixScaleP11RwMatrixTagPK5RwV3d15RwOpCombineType
push 6
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 1
lea ecx, [esp + 080h]
shl edi, 6
add eax, edi
push ecx
push eax
call near ptr _Z13RwMatrixScaleP11RwMatrixTagPK5RwV3d15RwOpCombineType
add esp, 048h
push 7
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 1
lea edx, [esp + 050h]
shl edi, 6
add eax, edi
push edx
push eax
call near ptr _Z13RwMatrixScaleP11RwMatrixTagPK5RwV3d15RwOpCombineType
add esp, 018h
loc_5e6eaf:
fld dword ptr [ebp + 0758h]
mov dword ptr [esp + 028h], 0
fcomp dword ptr ds:[fZero]
mov dword ptr [esp + 02Ch], 0
mov dword ptr [esp + 030h], 03F800000h
fnstsw ax
test ah, 041h
jne near ptr loc_5e6f95
fld dword ptr [ebp + 0758h]
mov eax, dword ptr [ebp + 0598h]
test eax, eax
fsin
fmul dword ptr ds:[unk_8d21f0]
fchs
fstp dword ptr [esp + 024h]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov ebx, dword ptr [esp + 024h]
fmul dword ptr [ebp + 075Ch]
fsubr dword ptr [ebp + 0758h]
fstp dword ptr [ebp + 0758h]
je short loc_5e6f6c
cmp eax, 1
je short loc_5e6f6c
push 012Eh
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 1
push ebx
lea ecx, [esp + 03Ch]
shl edi, 6
add eax, edi
push ecx
push eax
call near ptr _Z14RwMatrixRotateP11RwMatrixTagPK5RwV3df15RwOpCombineType
push 012Dh
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 1
push ebx
lea edx, [esp + 058h]
shl edi, 6
add eax, edi
push edx
push eax
call near ptr _Z14RwMatrixRotateP11RwMatrixTagPK5RwV3df15RwOpCombineType
add esp, 038h
loc_5e6f6c:
push 0C9h
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 1
push ebx
lea ecx, [esp + 03Ch]
shl edi, 6
add eax, edi
push ecx
push eax
call near ptr _Z14RwMatrixRotateP11RwMatrixTagPK5RwV3df15RwOpCombineType
add esp, 01Ch
loc_5e6f95:
fld dword ptr ds:[unk_c81340]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_5e7181
fld dword ptr ds:[unk_c81340]
mov edx, dword ptr ds:[unk_c81340]
fchs
mov dword ptr [esp + 020h], edx
fstp dword ptr [esp + 01Ch]
call near ptr _rand
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
push 02Ah
push esi
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 028h]
fsub dword ptr [esp + 024h]
fmulp st(1), st(0)
fadd dword ptr [esp + 024h]
fmul dword ptr ds:[unk_86c340]
fstp dword ptr [esp + 02Ch]
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov edi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
shl edi, 6
add eax, edi
mov edi, dword ptr [esp + 030h]
push 2
push edi
lea ecx, [esp + 03Ch]
push ecx
push eax
call near ptr _Z14RwMatrixRotateP11RwMatrixTagPK5RwV3df15RwOpCombineType
push 034h
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov ebx, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 2
push edi
lea edx, [esp + 058h]
shl ebx, 6
add eax, ebx
push edx
push eax
call near ptr _Z14RwMatrixRotateP11RwMatrixTagPK5RwV3df15RwOpCombineType
push 021h
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
add esp, 040h
push esi
mov ebx, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 2
push edi
lea ecx, [esp + 034h]
shl ebx, 6
add eax, ebx
push ecx
push eax
call near ptr _Z14RwMatrixRotateP11RwMatrixTagPK5RwV3df15RwOpCombineType
push 017h
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov ebx, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 2
push edi
lea edx, [esp + 050h]
shl ebx, 6
add eax, ebx
push edx
push eax
call near ptr _Z14RwMatrixRotateP11RwMatrixTagPK5RwV3df15RwOpCombineType
push 020h
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
mov ebx, eax
push esi
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 2
push edi
lea ecx, [esp + 06Ch]
shl ebx, 6
add eax, ebx
push ecx
push eax
call near ptr _Z14RwMatrixRotateP11RwMatrixTagPK5RwV3df15RwOpCombineType
add esp, 04Ch
push 016h
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov ebx, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 2
push edi
lea edx, [esp + 03Ch]
shl ebx, 6
add eax, ebx
push edx
push eax
call near ptr _Z14RwMatrixRotateP11RwMatrixTagPK5RwV3df15RwOpCombineType
push 02Bh
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov ebx, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 2
push edi
lea ecx, [esp + 058h]
shl ebx, 6
add eax, ebx
push ecx
push eax
call near ptr _Z14RwMatrixRotateP11RwMatrixTagPK5RwV3df15RwOpCombineType
push 035h
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
add esp, 040h
push esi
mov ebx, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 2
push edi
lea edx, [esp + 034h]
shl ebx, 6
add eax, ebx
push edx
push eax
call near ptr _Z14RwMatrixRotateP11RwMatrixTagPK5RwV3df15RwOpCombineType
push 022h
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov ebx, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 2
push edi
lea ecx, [esp + 050h]
shl ebx, 6
add eax, ebx
push ecx
push eax
call near ptr _Z14RwMatrixRotateP11RwMatrixTagPK5RwV3df15RwOpCombineType
push 018h
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov ebx, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 2
push edi
shl ebx, 6
lea edx, [esp + 06Ch]
add eax, ebx
push edx
push eax
call near ptr _Z14RwMatrixRotateP11RwMatrixTagPK5RwV3df15RwOpCombineType
add esp, 04Ch
push 5
push esi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push esi
mov ebx, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
push 2
push edi
lea ecx, [esp + 03Ch]
shl ebx, 6
add eax, ebx
push ecx
push eax
call near ptr _Z14RwMatrixRotateP11RwMatrixTagPK5RwV3df15RwOpCombineType
add esp, 01Ch
loc_5e7181:
mov eax, dword ptr [ebp + 046Ch]
test ah, ah
jns near ptr loc_5e722d
cmp byte ptr [ebp + 0754h], 2
jne near ptr loc_5e722d
cmp dword ptr [ebp + 0530h], 037h
je near ptr loc_5e722d
test byte ptr [ebp + 0478h], 020h
jne short loc_5e722d
mov edx, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
and edx, 7
cmp dl, 3
jbe short loc_5e722d
mov eax, dword ptr [ebp + 018h]
push eax
call near ptr _Z29GetAnimHierarchyFromSkinClumpP7RpClump
mov edi, eax
push 5
push edi
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
push edi
mov esi, eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
shl esi, 6
add eax, esi
add eax, 030h
mov ecx, dword ptr [eax]
mov dword ptr [esp + 05Ch], ecx
mov edx, dword ptr [eax + 4]
mov ecx, dword ptr [ebp + 014h]
add ecx, 020h
push ecx
mov dword ptr [esp + 064h], edx
mov eax, dword ptr [eax + 8]
lea edx, [esp + 06Ch]
push 03F19999Ah
push edx
mov dword ptr [esp + 070h], eax
call near ptr CVector__Scale
mov eax, dword ptr [ebp + 012Ch]
add esp, 01Ch
push eax
push 010h
lea ecx, [esp + 060h]
push ecx
lea edx, [esp + 058h]
push edx
mov ecx, offset g_fx
call near ptr _ZN4Fx_c8AddBloodER7CVectorS1_if
loc_5e722d:
fld dword ptr ds:[_ZN8CWeather4RainE]
fcomp dword ptr ds:[unk_858c24]
fnstsw ax
test ah, 041h
jne near ptr loc_5e74f3
fld dword ptr ds:[unk_b6f180]
fcomp dword ptr ds:[unk_858b48]
fnstsw ax
test ah, 041h
jne near ptr loc_5e74f3
mov eax, dword ptr [ebp + 046Ch]
test ah, 1
jne near ptr loc_5e74f3
mov eax, dword ptr ds:[_ZN5CGame8currAreaE]
test eax, eax
jne near ptr loc_5e74f3
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_5e7283
add eax, 030h
jmp short loc_5e7286
loc_5e7283:
lea eax, [ebp + 4]
loc_5e7286:
fld dword ptr [eax + 8]
fcomp dword ptr ds:[unk_858978]
fnstsw ax
test ah, 5
jp near ptr loc_5e74f3
call near ptr _ZN10CCullZones9CamNoRainEv
test al, al
jne near ptr loc_5e74f3
mov eax, dword ptr [ebp + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_5e72b4
lea ecx, [ebp + 4]
loc_5e72b4:
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_5e72c2
add eax, 030h
jmp short loc_5e72c7
loc_5e72c2:
mov eax, offset unk_b6f02c
loc_5e72c7:
push ecx
push eax
lea eax, [esp + 060h]
push eax
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, eax
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858fe8]
fnstsw ax
test ah, 5
jp near ptr loc_5e74f3
movsx ecx, word ptr [ebp + 022h]
mov esi, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ebp + 018h]
push edx
mov ecx, esi
call near ptr sub_4c7170
mov esi, dword ptr [esi + 034h]
push -1
mov edi, 1
call near ptr _Z15FindPlayerSpeedi
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 038h], ecx
fld dword ptr [esp + 038h]
fcomp dword ptr ds:[fZero]
mov dword ptr [esp + 040h], eax
fld dword ptr [esp + 038h]
add esp, 4
mov dword ptr [esp + 038h], edx
fnstsw ax
test ah, 5
jp short loc_5e7341
fchs
loc_5e7341:
fcomp dword ptr ds:[g_blendDistInv_]
fnstsw ax
test ah, 041h
je short loc_5e73b3
fld dword ptr [esp + 038h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 038h]
fnstsw ax
test ah, 5
jp short loc_5e7365
fchs
loc_5e7365:
fcomp dword ptr ds:[g_blendDistInv_]
fnstsw ax
test ah, 041h
je short loc_5e73b3
mov eax, dword ptr [ebp + 0530h]
cmp eax, 02Ah
je short loc_5e73b3
cmp eax, 036h
je short loc_5e73b3
cmp eax, 037h
je short loc_5e73b3
cmp eax, 010h
je short loc_5e73b3
cmp eax, 011h
je short loc_5e73b3
push 03E99999Ah
mov ecx, ebp
call near ptr sub_5f02c0
test al, al
je short loc_5e73b3
mov ecx, dword ptr [ebp + 018h]
push 0Ah
push ecx
call near ptr _Z30RpAnimBlendClumpGetAssociationP7RpClumpj
add esp, 8
test eax, eax
je short loc_5e73b5
loc_5e73b3:
xor edi, edi
loc_5e73b5:
test edi, edi
mov ebx, dword ptr [esi + 02Ch]
movsx eax, word ptr [ebx]
je near ptr loc_5e74f3
test eax, eax
jle near ptr loc_5e74f3
xor edi, edi
mov dword ptr [esp + 01Ch], eax
loc_5e73d1:
mov esi, dword ptr [ebx + 8]
mov al, byte ptr [esi + edi*1 + 011h]
add esi, edi
cmp al, 5
jb near ptr loc_5e74e1
cmp al, 6
jbe short loc_5e73ee
cmp al, 9
jne near ptr loc_5e74e1
loc_5e73ee:
push 03CF5C28Fh
push 0
push 03C23D70Ah
push 03EB33333h
push 03F800000h
push 03F800000h
push 03F800000h
lea ecx, [esp + 080h]
call near ptr _ZN11FxPrtMult_cC2Efffffff
mov edx, esi
mov eax, dword ptr [edx]
mov dword ptr [esp + 040h], eax
mov ecx, dword ptr [edx + 4]
mov dword ptr [esp + 044h], ecx
mov edx, dword ptr [edx + 8]
push 03DA3D70Ah
push 0BDA3D70Ah
mov dword ptr [esp + 050h], edx
call near ptr randomf
fadd dword ptr [esp + 048h]
push 03DA3D70Ah
push 0BDA3D70Ah
fstp dword ptr [esp + 050h]
call near ptr randomf
fadd dword ptr [esp + 054h]
add esp, 010h
push 0
push 03F19999Ah
fstp dword ptr [esp + 04Ch]
push 03F99999Ah
fld dword ptr [esi + 0Ch]
push 0BF800000h
fmul dword ptr ds:[unk_858f34]
fadd dword ptr [esp + 058h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 044h]
fmul dword ptr ds:[unk_858b40]
fstp dword ptr [esp + 05Ch]
mov eax, dword ptr [esp + 05Ch]
fld dword ptr [esp + 048h]
mov dword ptr [esp + 068h], eax
fmul dword ptr ds:[unk_858b40]
lea eax, [esp + 074h]
push eax
push 0
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 068h]
fmul dword ptr ds:[unk_858b40]
mov dword ptr [esp + 074h], ecx
lea ecx, [esp + 070h]
push ecx
mov ecx, dword ptr ds:[pSplashFx]
fstp dword ptr [esp + 070h]
mov edx, dword ptr [esp + 070h]
mov dword ptr [esp + 07Ch], edx
lea edx, [esp + 05Ch]
push edx
call near ptr _ZN10FxSystem_c11AddParticleEP5RwV3dS1_fP11FxPrtMult_cfffh
loc_5e74e1:
mov eax, dword ptr [esp + 01Ch]
add edi, 014h
dec eax
mov dword ptr [esp + 01Ch], eax
jne near ptr loc_5e73d1
loc_5e74f3:
mov eax, dword ptr [ebp + 0480h]
test eax, eax
je near ptr loc_5e764e
mov cl, byte ptr [eax + 08Ch]
test cl, cl
jle near ptr loc_5e764e
cmp byte ptr [eax + 08Eh], 01Eh
jae near ptr loc_5e764e
push 03DCCCCCDh
push 0
push 03E19999Ah
push 03E4CCCCDh
push 03F800000h
push 03F800000h
push 03F800000h
lea ecx, [esp + 080h]
call near ptr _ZN11FxPrtMult_cC2Efffffff
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_5e7554
add eax, 030h
jmp short loc_5e7557
loc_5e7554:
lea eax, [ebp + 4]
loc_5e7557:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 040h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 044h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 048h], eax
call near ptr _rand
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858cc8]
fadd dword ptr [esp + 040h]
fsub dword ptr ds:[unk_858c24]
fstp dword ptr [esp + 040h]
call near ptr _rand
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858cc8]
fadd dword ptr [esp + 044h]
fsub dword ptr ds:[unk_858c24]
fstp dword ptr [esp + 044h]
call near ptr _rand
mov ecx, dword ptr [ebp + 0480h]
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
push 0
mov dword ptr [esp + 05Ch], 0
mov dword ptr [esp + 060h], 0
fmul dword ptr ds:[unk_858c7c]
mov dword ptr [esp + 064h], 0
push 03F19999Ah
push 03F99999Ah
fmul dword ptr ds:[fOne]
push 0BF800000h
lea eax, [esp + 074h]
push eax
fadd dword ptr [esp + 05Ch]
push 0
fsub dword ptr ds:[unk_858c98]
fstp dword ptr [esp + 060h]
movsx edx, byte ptr [ecx + 08Ch]
mov dword ptr [esp + 03Ch], edx
lea ecx, [esp + 070h]
push ecx
fild dword ptr [esp + 040h]
mov ecx, dword ptr ds:[pWatersplashFx]
lea edx, [esp + 05Ch]
push edx
fmul dword ptr [esp + 090h]
fmul dword ptr ds:[unk_858c58]
fstp dword ptr [esp + 090h]
call near ptr _ZN10FxSystem_c11AddParticleEP5RwV3dS1_fP11FxPrtMult_cfffh
loc_5e764e:
mov eax, dword ptr [ebp + 046Ch]
test ah, 1
je short loc_5e766f
mov eax, dword ptr [ebp + 058Ch]
test eax, eax
je short loc_5e766f
mov eax, dword ptr [eax + 012Ch]
mov dword ptr [ebp + 012Ch], eax
loc_5e766f:
pop edi
pop esi
pop ebp
pop ebx
add esp, 070h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
