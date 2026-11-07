.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern RpSkinGeometryGetSkin:near
extern _Z13RwFrameGetLTMP7RwFrame:near
extern _Z14GetFirstAtomicP7RpClump:near
extern _Z25GetAnimHierarchyFromClumpP7RpClump:near
extern _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy:near
extern _ZN10CTimeCycle20m_CurrentStoredValueE:byte
extern _ZN22CRealTimeShadowManager17DoShadowThisFrameEP9CPhysical:near
extern _ZN25CCustomBuildingDNPipeline17m_fDNBalanceParamE:byte
extern _ZN4CPed20ShoulderBoneRotationEP7RpClump:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly:near
extern _ZN7CEntity13UpdateRpHAnimEv:near
extern _ZN7CMatrixC2EP11RwMatrixTagb:near
extern _ZN7CMatrixD2Ev:near
extern _ZN7CMatrixaSERKS_:near
extern _ZN8CShadows23StoreShadowForPedObjectEP7CEntityffffff:near
extern _eh_handler_5b1e00:near
extern a7:byte
extern a8:byte
extern a9:byte
extern ClumpOffset:byte
extern fOne:byte
extern g_realTimeShadowMan:byte
extern unk_858b1c:byte
extern unk_858b8c:byte
extern unk_858c80:byte
extern unk_858f10:byte
extern unk_b79f10:byte
extern unk_b79f50:byte
extern unk_b79f90:byte
public _ZN15CCutsceneObject9PreRenderEv
public loc_5b1e7d
public loc_5b1eb7
public loc_5b1f26
public loc_5b1f27
public loc_5b1f36
public loc_5b1f89
public loc_5b1fa7
public loc_5b1fb3
public loc_5b1fb6
public loc_5b2079
.text segment byte public use32 'CODE'
_ZN15CCutsceneObject9PreRenderEv:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_5b1e00
push eax
mov dword ptr fs:[0], esp
sub esp, 0CCh
push esi
mov esi, ecx
mov eax, dword ptr [esi + 017Ch]
test eax, eax
je near ptr loc_5b1f27
mov ecx, dword ptr [esi + 0180h]
test ecx, ecx
je short loc_5b1e7d
mov eax, dword ptr [ecx + 018h]
push eax
call near ptr _Z25GetAnimHierarchyFromClumpP7RpClump
push eax
call near ptr _Z30RpHAnimHierarchyGetMatrixArrayP16RpHAnimHierarchy
mov ecx, dword ptr [esi + 017Ch]
add esp, 8
shl ecx, 6
add eax, ecx
push 0
push eax
lea ecx, [esp + 048h]
call near ptr _ZN7CMatrixC2EP11RwMatrixTagb
mov ecx, dword ptr [esi + 014h]
lea edx, [esp + 040h]
push edx
mov dword ptr [esp + 0DCh], 0
call near ptr _ZN7CMatrixaSERKS_
lea ecx, [esp + 040h]
jmp short loc_5b1eb7
loc_5b1e7d:
push 0
push eax
call near ptr _Z13RwFrameGetLTMP7RwFrame
add esp, 4
push eax
lea ecx, [esp + 090h]
call near ptr _ZN7CMatrixC2EP11RwMatrixTagb
mov ecx, dword ptr [esi + 014h]
lea eax, [esp + 088h]
push eax
mov dword ptr [esp + 0DCh], 1
call near ptr _ZN7CMatrixaSERKS_
lea ecx, [esp + 088h]
loc_5b1eb7:
mov dword ptr [esp + 0D8h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
push edi
mov edi, dword ptr [esi + 018h]
cmp byte ptr [edi], 2
jne short loc_5b1f26
push edi
call near ptr _Z14GetFirstAtomicP7RpClump
add esp, 4
test eax, eax
je short loc_5b1f26
mov ecx, dword ptr [eax + 018h]
push ecx
call near ptr RpSkinGeometryGetSkin
add esp, 4
test eax, eax
setne al
test al, al
je short loc_5b1f26
push edi
call near ptr _Z14GetFirstAtomicP7RpClump
mov edx, dword ptr ds:[ClumpOffset]
mov ecx, dword ptr [edx + edi*1]
mov edx, dword ptr [ecx + 010h]
mov ecx, dword ptr [edx + 010h]
mov edx, dword ptr [eax + 018h]
mov eax, dword ptr [edx + 05Ch]
add ecx, 010h
mov edx, dword ptr [ecx]
add esp, 4
add eax, 4
mov dword ptr [eax], edx
mov edx, dword ptr [ecx + 4]
mov dword ptr [eax + 4], edx
mov ecx, dword ptr [ecx + 8]
mov dword ptr [eax + 8], ecx
loc_5b1f26:
pop edi
loc_5b1f27:
mov edx, dword ptr [esi + 018h]
cmp byte ptr [edx], 2
jne short loc_5b1f36
mov ecx, esi
call near ptr _ZN7CEntity13UpdateRpHAnimEv
loc_5b1f36:
push esi
mov ecx, offset g_realTimeShadowMan
call near ptr _ZN22CRealTimeShadowManager17DoShadowThisFrameEP9CPhysical
mov eax, dword ptr [esi + 0134h]
test eax, eax
jne short loc_5b1f89
mov eax, dword ptr ds:[_ZN10CTimeCycle20m_CurrentStoredValueE]
mov ecx, dword ptr [eax*4 + a7]
mov edx, dword ptr [eax*4 + unk_b79f10]
push ecx
mov ecx, dword ptr [eax*4 + unk_b79f50]
push edx
mov edx, dword ptr [eax*4 + unk_b79f90]
push ecx
mov ecx, dword ptr [eax*4 + a9]
push edx
mov edx, dword ptr [eax*4 + a8]
push ecx
push edx
push esi
call near ptr _ZN8CShadows23StoreShadowForPedObjectEP7CEntityffffff
add esp, 01Ch
loc_5b1f89:
cmp word ptr [esi + 022h], 1
jne short loc_5b1fa7
mov eax, dword ptr [esi + 018h]
push eax
call near ptr _ZN4CPed20ShoulderBoneRotationEP7RpClump
mov eax, dword ptr [esi + 01Ch]
add esp, 4
or eax, 0800000h
mov dword ptr [esi + 01Ch], eax
loc_5b1fa7:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_5b1fb3
add eax, 030h
jmp short loc_5b1fb6
loc_5b1fb3:
lea eax, [esi + 4]
loc_5b1fb6:
mov ecx, dword ptr [eax]
push 0
push 0
mov dword ptr [esp + 010h], ecx
mov edx, dword ptr [eax + 4]
push 0
push 0
mov dword ptr [esp + 01Ch], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 020h], eax
fld dword ptr [esp + 020h]
fadd dword ptr ds:[unk_858b8c]
push 0
push 0
push 1
fstp dword ptr [esp + 02Ch]
lea ecx, [esp + 020h]
fld dword ptr [esp + 02Ch]
push ecx
fsub dword ptr ds:[unk_858c80]
lea edx, [esp + 034h]
push edx
push ecx
lea eax, [esp + 030h]
fstp dword ptr [esp]
push eax
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
je short loc_5b2079
mov al, byte ptr [esp + 039h]
fld dword ptr ds:[_ZN25CCustomBuildingDNPipeline17m_fDNBalanceParamE]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov cl, al
fmul dword ptr ds:[unk_858b1c]
and cl, 0Fh
movzx edx, cl
mov dword ptr [esp + 4], edx
shr al, 4
fild dword ptr [esp + 4]
movzx eax, al
fmul dword ptr ds:[unk_858f10]
mov dword ptr [esp + 4], eax
fld dword ptr ds:[fOne]
fsub st(0), st(3)
fmulp st(1), st(0)
fild dword ptr [esp + 4]
fmul dword ptr ds:[unk_858f10]
fmul st(0), st(3)
faddp st(1), st(0)
fmul st(0), st(1)
fld dword ptr ds:[fOne]
fsub st(0), st(2)
fmul dword ptr [esi + 012Ch]
faddp st(1), st(0)
fstp dword ptr [esi + 012Ch]
fstp st(0)
fstp st(0)
loc_5b2079:
mov ecx, dword ptr [esp + 0D0h]
pop esi
mov dword ptr fs:[0], ecx
add esp, 0D8h
ret
db 090h
.text ends
end
