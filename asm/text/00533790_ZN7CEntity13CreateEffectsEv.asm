.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_:near
extern _Z13RwFrameRotateP7RwFramePK5RwV3df15RwOpCombineType:near
extern _Z16RwFrameTranslateP7RwFramePK5RwV3d15RwOpCombineType:near
extern _Z18RwFrameSetIdentityP7RwFrame:near
extern _Z20RwFrameUpdateObjectsP7RwFrame:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN11CEscalators6AddOneERK7CVectorS2_S2_S2_bP7CEntity:near
extern _ZN11CTheScripts16ScriptsForBrainsE:byte
extern _ZN14CBaseModelInfo11Get2dEffectEi:near
extern _ZN17CEntryExitManager17mp_poolEntryExitsE:byte
extern _ZN17CEntryExitManager6AddOneEfffffffffffiiiiiiPKc:near
extern _ZN17CScriptsForBrains39RequestAttractorScriptBrainWithThisNameEPKc:near
extern _ZN18CCustomRoadsignMgr20CreateRoadsignAtomicEffiPcS0_S0_S0_ih:near
extern _ZN4Fx_c14CreateEntityFxEP7CEntityPcP5RwV3dP11RwMatrixTag:near
extern _ZN6CClock17ms_nGameClockDaysE:byte
extern _ZN6CClock18ms_nGameClockHoursE:byte
extern _radToDeg:byte
extern _srand:near
extern dummy_6FA640:near
extern g_fx:byte
extern sub_533560:near
extern sub_6fa670:near
extern sub_6fa6a0:near
public _ZN7CEntity13CreateEffectsEv
public loc_5337d0
public loc_5337ee
public loc_53380b
public loc_53381a
public loc_53381c
public loc_533832
public loc_53396d
public loc_5339ed
public loc_5339f8
public loc_533a0b
public loc_533a0e
public loc_533a1e
public loc_533a21
public loc_533ab1
public loc_533ab8
public loc_533ad6
public loc_533b95
public loc_533b9c
public loc_533bae
public loc_533bb8
.text segment byte public use32 'CODE'
_ZN7CEntity13CreateEffectsEv:
sub esp, 0C0h
push ebx
push ebp
mov ebp, ecx
mov edx, dword ptr [ebp + 01Ch]
movsx eax, word ptr [ebp + 022h]
and edx, 0FEFFFFFFh
mov dword ptr [ebp + 01Ch], edx
mov ebx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movzx eax, byte ptr [ebx + 0Dh]
push edi
xor edi, edi
test eax, eax
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 020h], eax
mov dword ptr [esp + 018h], edi
db 0Fh,08Eh,0E2h,03h,00h,00h ; jle 0x533bae
push esi
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5337d0:
push edi
mov ecx, ebx
call near ptr _ZN14CBaseModelInfo11Get2dEffectEi
mov esi, eax
movzx eax, byte ptr [esi + 0Ch]
cmp eax, 0Ah
db 0Fh,087h,0B5h,03h,00h,00h ; ja 0x533b9c
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x533bb8]
dd offset loc_533bb8
loc_5337ee:
cmp byte ptr [esi + 034h], 5
jne near ptr loc_533b9c
add esi, 038h
push esi
mov ecx, offset _ZN11CTheScripts16ScriptsForBrainsE
call near ptr _ZN17CScriptsForBrains39RequestAttractorScriptBrainWithThisNameEPKc
jmp near ptr loc_533b9c
loc_53380b:
mov eax, dword ptr [ebp + 018h]
test eax, eax
je short loc_53381a
mov eax, dword ptr [eax + 4]
add eax, 010h
jmp short loc_53381c
loc_53381a:
xor eax, eax
loc_53381c:
push eax
push esi
add esi, 010h
push esi
push ebp
mov ecx, offset g_fx
call near ptr _ZN4Fx_c14CreateEntityFxEP7CEntityPcP5RwV3dP11RwMatrixTag
jmp near ptr loc_533b9c
loc_533832:
or dword ptr [ebp + 01Ch], 01000000h
mov edi, dword ptr [esi + 028h]
xor ecx, ecx
mov cx, word ptr [esi + 024h]
push ecx
call near ptr sub_6fa6a0
xor edx, edx
mov dx, word ptr [esi + 024h]
add esp, 4
push eax
push edx
call near ptr sub_6fa670
add esp, 4
movzx eax, ax
push eax
lea ecx, [edi + 030h]
push ecx
xor ecx, ecx
mov cx, word ptr [esi + 024h]
lea edx, [edi + 020h]
push edx
lea eax, [edi + 010h]
push eax
push edi
push ecx
call near ptr dummy_6FA640
mov ecx, dword ptr [esi + 010h]
movzx edx, ax
mov eax, dword ptr [esi + 014h]
add esp, 4
push edx
push eax
push ecx
call near ptr _ZN18CCustomRoadsignMgr20CreateRoadsignAtomicEffiPcS0_S0_S0_ih
mov ebx, eax
mov edi, dword ptr [ebx + 4]
push edi
call near ptr _Z18RwFrameSetIdentityP7RwFrame
mov edx, dword ptr [esi + 020h]
push 0
push edx
lea eax, [esp + 0A0h]
push eax
push edi
mov dword ptr [esp + 078h], 03F800000h
mov dword ptr [esp + 07Ch], 0
mov dword ptr [esp + 080h], 0
mov dword ptr [esp + 0B4h], 0
mov dword ptr [esp + 0B8h], 03F800000h
mov dword ptr [esp + 0BCh], 0
mov dword ptr [esp + 0A8h], 0
mov dword ptr [esp + 0ACh], 0
mov dword ptr [esp + 0B0h], 03F800000h
call near ptr _Z13RwFrameRotateP7RwFramePK5RwV3df15RwOpCombineType
mov ecx, dword ptr [esi + 018h]
push 2
push ecx
lea edx, [esp + 080h]
push edx
push edi
call near ptr _Z13RwFrameRotateP7RwFramePK5RwV3df15RwOpCombineType
mov eax, dword ptr [esi + 01Ch]
add esp, 048h
push 2
push eax
lea ecx, [esp + 084h]
push ecx
push edi
call near ptr _Z13RwFrameRotateP7RwFramePK5RwV3df15RwOpCombineType
mov edx, dword ptr [esi]
mov eax, dword ptr [esi + 4]
mov ecx, dword ptr [esi + 8]
mov dword ptr [esp + 068h], edx
push 2
lea edx, [esp + 06Ch]
push edx
mov dword ptr [esp + 074h], eax
mov dword ptr [esp + 078h], ecx
push edi
call near ptr _Z16RwFrameTranslateP7RwFramePK5RwV3d15RwOpCombineType
push edi
call near ptr _Z20RwFrameUpdateObjectsP7RwFrame
mov edi, dword ptr [esp + 03Ch]
mov dword ptr [esi + 02Ch], ebx
mov ebx, dword ptr [esp + 040h]
add esp, 020h
jmp near ptr loc_533b9c
loc_53396d:
fld dword ptr [esi + 01Ch]
push esi
fld dword ptr [esi + 020h]
lea eax, [esp + 02Ch]
fld dword ptr [esi + 024h]
push eax
fstp dword ptr [esp + 098h]
fxch st(1)
mov ecx, ebp
fadd dword ptr [esi]
fstp dword ptr [esp + 018h]
fadd dword ptr [esi + 4]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 098h]
fadd dword ptr [esi + 8]
fstp dword ptr [esp + 020h]
call near ptr _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
lea ecx, [esp + 010h]
push ecx
lea edx, [esp + 0C8h]
push edx
mov ecx, ebp
call near ptr sub_533560
mov ecx, dword ptr [eax]
mov dword ptr [esp + 010h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 014h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 018h], eax
test byte ptr [esi + 03Ah], 4
je short loc_5339f8
mov cl, byte ptr [esi + 039h]
cmp byte ptr [esi + 038h], cl
movzx eax, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
jbe short loc_5339ed
cmp byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE], cl
jae short loc_5339ed
dec eax
loc_5339ed:
add eax, ebp
push eax
call near ptr _srand
add esp, 4
loc_5339f8:
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_533a0b
fld dword ptr [eax + 010h]
fchs
fld dword ptr [eax + 014h]
fpatan
jmp short loc_533a0e
loc_533a0b:
fld dword ptr [ebp + 010h]
loc_533a0e:
test eax, eax
je short loc_533a1e
fld dword ptr [eax + 010h]
fchs
fld dword ptr [eax + 014h]
fpatan
jmp short loc_533a21
loc_533a1e:
fld dword ptr [ebp + 010h]
loc_533a21:
movzx edx, byte ptr [esi + 039h]
fxch st(1)
movzx eax, byte ptr [esi + 038h]
fmul dword ptr ds:[_radToDeg]
lea ecx, [esi + 030h]
push ecx
movzx ecx, byte ptr [esi + 02Fh]
push 0
push edx
movzx edx, byte ptr [esi + 03Ah]
push eax
movzx eax, byte ptr [esi + 02Eh]
push ecx
movsx ecx, word ptr [esi + 02Ch]
shl edx, 8
add edx, eax
mov eax, dword ptr [esp + 028h]
push edx
mov edx, dword ptr [esp + 030h]
push ecx
push ecx
mov ecx, dword ptr [esp + 030h]
fadd dword ptr [esi + 028h]
fstp dword ptr [esp]
push edx
mov edx, dword ptr [esi + 018h]
fmul dword ptr ds:[_radToDeg]
push eax
mov eax, dword ptr [esi + 014h]
push ecx
push 0
push edx
mov edx, dword ptr [esp + 060h]
push eax
mov eax, dword ptr [esp + 060h]
push ecx
mov ecx, dword ptr [esp + 06Ch]
fadd dword ptr [esi + 010h]
fstp dword ptr [esp]
push ecx
push edx
push eax
call near ptr _ZN17CEntryExitManager6AddOneEfffffffffffiiiiiiPKc
add esp, 048h
cmp eax, -1
je near ptr loc_533b9c
mov ecx, dword ptr ds:[_ZN17CEntryExitManager17mp_poolEntryExitsE]
mov edx, dword ptr [ecx + 4]
test byte ptr [eax + edx*1], 080h
je short loc_533ab1
xor eax, eax
jmp short loc_533ab8
loc_533ab1:
mov edx, dword ptr [ecx]
imul eax, eax, 03Ch
add eax, edx
loc_533ab8:
mov ecx, dword ptr [eax + 038h]
test ecx, ecx
je near ptr loc_533b9c
test byte ptr [ecx + 031h], 040h
jne near ptr loc_533b9c
and byte ptr [eax + 031h], 0BFh
jmp near ptr loc_533b9c
loc_533ad6:
push esi
lea eax, [esp + 0B0h]
push eax
mov ecx, ebp
call near ptr _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
fld dword ptr [esi + 014h]
mov ecx, dword ptr [esi + 010h]
lea edx, [esp + 04Ch]
fstp dword ptr [esp + 050h]
fld dword ptr [esi + 018h]
push edx
lea eax, [esp + 098h]
mov dword ptr [esp + 050h], ecx
fstp dword ptr [esp + 058h]
push eax
mov ecx, ebp
call near ptr _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
fld dword ptr [esi + 020h]
mov ecx, dword ptr [esi + 01Ch]
lea edx, [esp + 064h]
fstp dword ptr [esp + 068h]
fld dword ptr [esi + 024h]
push edx
lea eax, [esp + 0BCh]
mov dword ptr [esp + 068h], ecx
fstp dword ptr [esp + 070h]
push eax
mov ecx, ebp
call near ptr _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
fld dword ptr [esi + 02Ch]
mov ecx, dword ptr [esi + 028h]
lea edx, [esp + 034h]
fstp dword ptr [esp + 038h]
fld dword ptr [esi + 030h]
push edx
lea eax, [esp + 0A4h]
mov dword ptr [esp + 038h], ecx
fstp dword ptr [esp + 040h]
push eax
mov ecx, ebp
call near ptr _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
mov al, byte ptr [esi + 034h]
test al, al
sete cl
push ebp
lea edx, [esp + 0A4h]
lea eax, [esp + 0BCh]
push ecx
push edx
push eax
lea ecx, [esp + 0A4h]
push ecx
lea edx, [esp + 0C0h]
push edx
call near ptr _ZN11CEscalators6AddOneERK7CVectorS2_S2_S2_bP7CEntity
add esp, 018h
jmp short loc_533b9c
loc_533b95:
or dword ptr [ebp + 01Ch], 0200000h
loc_533b9c:
mov eax, dword ptr [esp + 024h]
inc edi
cmp edi, eax
mov dword ptr [esp + 01Ch], edi
db 0Fh,08Ch,023h,0FCh,0FFh,0FFh ; jl 0x5337d0
pop esi
loc_533bae:
pop edi
pop ebp
pop ebx
add esp, 0C0h
ret
loc_533bb8:
dd offset loc_533b95
dd offset loc_53380b
dd offset loc_533b9c
dd offset loc_5337ee
dd offset loc_533b9c
dd offset loc_533b9c
dd offset loc_53396d
dd offset loc_533832
dd offset loc_533b9c
dd offset loc_533b9c
dd offset loc_533ad6
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
nop
.text ends
end
