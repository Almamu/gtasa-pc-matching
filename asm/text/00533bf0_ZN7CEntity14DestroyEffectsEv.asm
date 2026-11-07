.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_:near
extern _Z14RwFrameDestroyP7RwFrame:near
extern _Z15RpAtomicDestroyP8RpAtomic:near
extern _Z16RpAtomicSetFrameP8RpAtomicP7RwFrame:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN11CTheScripts16ScriptsForBrainsE:byte
extern _ZN14CBaseModelInfo11Get2dEffectEi:near
extern _ZN17CEntryExitManager17mp_poolEntryExitsE:byte
extern _ZN17CEntryExitManager20FindNearestEntryExitERK9CVector2Dfi:near
extern _ZN17CEntryExitManager9DeleteOneEi:near
extern _ZN17CScriptsForBrains52MarkAttractorScriptBrainWithThisNameAsNoLongerNeededEPKc:near
extern _ZN4Fx_c15DestroyEntityFxEP7CEntity:near
extern g_fx:byte
public _ZN7CEntity14DestroyEffectsEv
public loc_533c20
public loc_533c24
public loc_533c50
public loc_533c64
public loc_533c8b
public loc_533c9e
public loc_533ceb
public loc_533cf4
public loc_533d0b
public loc_533d11
public loc_533d14
public loc_533d27
.text segment byte public use32 'CODE'
_ZN7CEntity14DestroyEffectsEv:
sub esp, 020h
push ebx
mov ebx, ecx
movsx eax, word ptr [ebx + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movzx eax, byte ptr [ecx + 0Dh]
push ebp
xor ebp, ebp
test eax, eax
mov dword ptr [esp + 0Ch], ecx
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 8], ebp
jle near ptr loc_533d27
push esi
push edi
jmp short loc_533c24
loc_533c20:
mov ecx, dword ptr [esp + 014h]
loc_533c24:
push ebp
call near ptr _ZN14CBaseModelInfo11Get2dEffectEi
mov esi, eax
mov al, byte ptr [esi + 0Ch]
cmp al, 3
jne short loc_533c50
cmp byte ptr [esi + 034h], 5
jne near ptr loc_533d14
add esi, 038h
push esi
mov ecx, offset _ZN11CTheScripts16ScriptsForBrainsE
call near ptr _ZN17CScriptsForBrains52MarkAttractorScriptBrainWithThisNameAsNoLongerNeededEPKc
jmp near ptr loc_533d14
loc_533c50:
cmp al, 1
jne short loc_533c64
push ebx
mov ecx, offset g_fx
call near ptr _ZN4Fx_c15DestroyEntityFxEP7CEntity
jmp near ptr loc_533d14
loc_533c64:
cmp al, 7
jne short loc_533c9e
mov edi, dword ptr [esi + 02Ch]
test edi, edi
je near ptr loc_533d14
mov ebp, dword ptr [edi + 4]
test ebp, ebp
je short loc_533c8b
push 0
push edi
call near ptr _Z16RpAtomicSetFrameP8RpAtomicP7RwFrame
push ebp
call near ptr _Z14RwFrameDestroyP7RwFrame
add esp, 0Ch
loc_533c8b:
push edi
call near ptr _Z15RpAtomicDestroyP8RpAtomic
mov ebp, dword ptr [esp + 014h]
mov dword ptr [esi + 02Ch], 0
jmp short loc_533d11
loc_533c9e:
cmp al, 6
jne short loc_533d14
push esi
lea ecx, [esp + 028h]
push ecx
mov ecx, ebx
call near ptr _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
mov edx, dword ptr [esp + 024h]
mov eax, dword ptr [esp + 028h]
push -1
lea ecx, [esp + 020h]
push 03FC00000h
push ecx
mov dword ptr [esp + 028h], edx
mov dword ptr [esp + 02Ch], eax
call near ptr _ZN17CEntryExitManager20FindNearestEntryExitERK9CVector2Dfi
add esp, 0Ch
cmp eax, -1
je short loc_533d14
mov edx, dword ptr ds:[_ZN17CEntryExitManager17mp_poolEntryExitsE]
mov ecx, dword ptr [edx + 4]
test byte ptr [eax + ecx*1], 080h
je short loc_533ceb
xor ecx, ecx
jmp short loc_533cf4
loc_533ceb:
mov esi, dword ptr [edx]
mov ecx, eax
imul ecx, ecx, 03Ch
add ecx, esi
loc_533cf4:
xor edx, edx
mov dx, word ptr [ecx + 030h]
test dh, 020h
je short loc_533d0b
or edx, 08000h
mov word ptr [ecx + 030h], dx
jmp short loc_533d14
loc_533d0b:
push eax
call near ptr _ZN17CEntryExitManager9DeleteOneEi
loc_533d11:
add esp, 4
loc_533d14:
mov eax, dword ptr [esp + 018h]
inc ebp
cmp ebp, eax
mov dword ptr [esp + 010h], ebp
jl near ptr loc_533c20
pop edi
pop esi
loc_533d27:
pop ebp
pop ebx
add esp, 020h
ret
db 090h,090h,090h
.text ends
end
