.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z20RpClumpForAllAtomicsP7RpClumpPFP8RpAtomicS2_PvES3_:near
extern _Z31CalculateBoundingSphereRadiusCBP8RpAtomicPv:near
extern _ZN14CTempColModels17ms_colModelCutObjE:byte
extern g_blendDist_:byte
extern unk_968a3c:byte
extern unk_968a54:byte
public _Z31UpdateCutsceneObjectBoundingBoxP7RpClumpi
public loc_5b0230
public loc_5b0245
.text segment byte public use32 'CODE'
_Z31UpdateCutsceneObjectBoundingBoxP7RpClumpi:
sub esp, 010h
mov eax, dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 014h]
push esi
lea esi, [eax + eax*2 - 0384h]
lea eax, [esp + 4]
push eax
shl esi, 4
fld dword ptr [esi + unk_968a54]
push offset _Z31CalculateBoundingSphereRadiusCBP8RpAtomicPv
fst dword ptr [esp + 0Ch]
push ecx
fstp dword ptr [esp + 028h]
call near ptr _Z20RpClumpForAllAtomicsP7RpClumpPFP8RpAtomicS2_PvES3_
fld dword ptr [esp + 028h]
add esp, 0Ch
fcomp dword ptr ds:[g_blendDist_]
fnstsw ax
test ah, 5
jp short loc_5b0230
mov dword ptr [esp + 01Ch], 041A00000h
loc_5b0230:
fld dword ptr [esp + 4]
fcom dword ptr [esp + 01Ch]
fnstsw ax
test ah, 041h
jne short loc_5b0245
fstp st(0)
fld dword ptr [esp + 01Ch]
loc_5b0245:
fst dword ptr [esi + unk_968a54]
lea edx, [esi + _ZN14CTempColModels17ms_colModelCutObjE]
fld st(0)
fchs
fst dword ptr [esp + 8]
mov eax, dword ptr [esp + 8]
mov dword ptr [edx], eax
fst dword ptr [esp + 0Ch]
mov ecx, dword ptr [esp + 0Ch]
fstp dword ptr [esp + 010h]
mov eax, dword ptr [esp + 010h]
mov dword ptr [edx + 4], ecx
fst dword ptr [esp + 8]
mov dword ptr [edx + 8], eax
fst dword ptr [esp + 0Ch]
mov edx, dword ptr [esp + 8]
fstp dword ptr [esp + 010h]
mov eax, dword ptr [esp + 0Ch]
lea ecx, [esi + unk_968a3c]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 010h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
pop esi
add esp, 010h
ret
.text ends
end
