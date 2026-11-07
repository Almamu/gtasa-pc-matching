.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14SetOrientationEfff:near
extern CPlaceable__SetPositionVector:near
extern _Z13FindPlayerPedi:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN10CStreaming19SetModelIsDeletableEi:near
extern _ZN10CStreaming22LoadAllRequestedModelsEb:near
extern _ZN10CStreaming22SetModelTxdIsDeletableEi:near
extern _ZN11CAutomobile19PlaceOnRoadProperlyEv:near
extern _ZN11CAutomobileC2Eihh:near
extern _ZN11CTheScripts26ClearSpaceForMissionEntityERK7CVectorP7CEntity:near
extern _ZN13CMonsterTruckC2Eih:near
extern _ZN4CBmxC2Eih:near
extern _ZN5CBike19PlaceOnRoadProperlyEv:near
extern _ZN5CBikeC2Eih:near
extern _ZN5CBoatC2Eih:near
extern _ZN5CHeliC2Eih:near
extern _ZN6CPlaneC2Eih:near
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN8CTrailerC2Eih:near
extern _ZN8CVehiclenwEj:near
extern _ZN9CQuadBikeC2Eih:near
extern _eh_handler_43a0b0:near
extern unk_858ca0:byte
extern unk_858fe4:byte
extern unk_8e4cc6:byte
extern unk_8e4cd0:byte
public _ZN6CCheat12VehicleCheatEi
public loc_43a0f6
public loc_43a0fd
public loc_43a11b
public loc_43a162
public loc_43a182
public loc_43a1b2
public loc_43a1e2
public loc_43a212
public loc_43a242
public loc_43a274
public loc_43a2a6
public loc_43a2b0
public loc_43a2d9
public def_43A17B
public loc_43a32d
public loc_43a32f
public loc_43a36c
public loc_43a36f
public loc_43a44f
public loc_43a45b
public loc_43a45f
public jpt_43A17B
.text segment byte public use32 'CODE'
_ZN6CCheat12VehicleCheatEi:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_43a0b0
push eax
mov dword ptr fs:[0], esp
sub esp, 01Ch
push esi
push -1
xor esi, esi
call near ptr _Z13FindPlayerPedi
mov cl, byte ptr [eax + 02Fh]
add esp, 4
xor eax, eax
test cl, cl
db 0Fh,085h,07Dh,03h,00h,00h ; jne 0x43a45f
mov edx, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
mov ecx, dword ptr [edx + 8]
push ebx
push edi
xor edi, edi
test ecx, ecx
jle short loc_43a11b
mov edx, dword ptr [edx + 4]
loc_43a0f6:
cmp byte ptr [edx + eax*1], 0
js short loc_43a0fd
inc edi
loc_43a0fd:
inc eax
cmp eax, ecx
jl short loc_43a0f6
cmp edi, 032h
jle short loc_43a11b
pop edi
pop ebx
xor eax, eax
pop esi
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr fs:[0], ecx
add esp, 028h
ret
loc_43a11b:
mov edi, dword ptr [esp + 038h]
push ebp
lea ebp, [edi + edi*4]
push 2
shl ebp, 2
movzx ebx, byte ptr [ebp + unk_8e4cc6]
push edi
call near ptr _ZN10CStreaming12RequestModelEii
push 0
call near ptr _ZN10CStreaming22LoadAllRequestedModelsEb
mov al, byte ptr [ebp + unk_8e4cd0]
add esp, 0Ch
cmp al, 1
pop ebp
db 0Fh,085h,0Dh,03h,00h,00h ; jne 0x43a45b
test bl, 2
jne short loc_43a162
push edi
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
push edi
call near ptr _ZN10CStreaming22SetModelTxdIsDeletableEi
add esp, 8
loc_43a162:
mov eax, dword ptr [edi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [eax + 03Ch]
dec eax
cmp eax, 0Ah
mov ebx, 010h
db 0Fh,087h,087h,01h,00h,00h ; ja 0x43a302
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x43a470]
dd offset jpt_43A17B
loc_43a182:
push 099Ch
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 0Ch], eax
test eax, eax
mov dword ptr [esp + 030h], 0
je near ptr loc_43a32d
push 1
push edi
mov ecx, eax
call near ptr _ZN13CMonsterTruckC2Eih
jmp near ptr loc_43a32f
loc_43a1b2:
push 09BCh
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 0Ch], eax
test eax, eax
mov dword ptr [esp + 030h], 1
je near ptr loc_43a32d
push 1
push edi
mov ecx, eax
call near ptr _ZN9CQuadBikeC2Eih
jmp near ptr loc_43a32f
loc_43a1e2:
push 0A18h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 0Ch], eax
test eax, eax
mov dword ptr [esp + 030h], 2
je near ptr loc_43a32d
push 1
push edi
mov ecx, eax
call near ptr _ZN5CHeliC2Eih
jmp near ptr loc_43a32f
loc_43a212:
push 0A04h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 0Ch], eax
test eax, eax
mov dword ptr [esp + 030h], 3
je near ptr loc_43a32d
push 1
push edi
mov ecx, eax
call near ptr _ZN6CPlaneC2Eih
jmp near ptr loc_43a32f
loc_43a242:
push 0814h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 0Ch], eax
test eax, eax
mov dword ptr [esp + 030h], 4
je short loc_43a2a6
push 1
push edi
mov ecx, eax
call near ptr _ZN5CBikeC2Eih
or byte ptr [eax + 0614h], bl
jmp near ptr loc_43a32f
loc_43a274:
push 0838h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 0Ch], eax
test eax, eax
mov dword ptr [esp + 030h], 5
je short loc_43a2a6
push 1
push edi
mov ecx, eax
call near ptr _ZN4CBmxC2Eih
or byte ptr [eax + 0614h], bl
jmp near ptr loc_43a32f
loc_43a2a6:
xor eax, eax
or byte ptr [eax + 0614h], bl
jmp short loc_43a32f
loc_43a2b0:
push 09F4h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 0Ch], eax
test eax, eax
mov dword ptr [esp + 030h], 6
je short loc_43a32d
push 1
push edi
mov ecx, eax
call near ptr _ZN8CTrailerC2Eih
jmp short loc_43a32f
loc_43a2d9:
push 07E8h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 0Ch], eax
test eax, eax
mov dword ptr [esp + 030h], 7
je short loc_43a32d
push 1
push edi
mov ecx, eax
call near ptr _ZN5CBoatC2Eih
jmp short loc_43a32f
def_43A17B:
push 0988h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 0Ch], eax
test eax, eax
mov dword ptr [esp + 030h], 8
je short loc_43a32d
push 1
push 1
push edi
mov ecx, eax
call near ptr _ZN11CAutomobileC2Eihh
jmp short loc_43a32f
loc_43a32d:
xor eax, eax
loc_43a32f:
mov esi, eax
test esi, esi
mov dword ptr [esp + 030h], 0FFFFFFFFh
je near ptr loc_43a45b
movsx eax, word ptr [esi + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx + 014h]
mov eax, dword ptr [edx + 024h]
push -1
mov dword ptr [esp + 010h], eax
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
test ecx, ecx
je short loc_43a36c
lea eax, [ecx + 030h]
jmp short loc_43a36f
loc_43a36c:
add eax, 4
loc_43a36f:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 010h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 014h], edx
mov eax, dword ptr [eax + 8]
push -1
mov dword ptr [esp + 01Ch], eax
call near ptr _Z13FindPlayerPedi
fld dword ptr [esp + 010h]
fadd dword ptr ds:[unk_858ca0]
mov eax, dword ptr [eax + 014h]
add eax, ebx
add esp, 4
fld st(0)
fmul dword ptr [eax]
lea ecx, [esp + 010h]
fld st(1)
push ecx
fmul dword ptr [eax + 4]
mov ecx, esi
fstp dword ptr [esp + 024h]
fxch st(1)
fmul dword ptr [eax + 8]
fstp dword ptr [esp + 028h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 01Ch]
call near ptr CPlaceable__SetPositionVector
push -1
call near ptr _Z13FindPlayerPedi
fld dword ptr [eax + 0558h]
fadd dword ptr ds:[unk_858fe4]
mov ecx, esi
fstp dword ptr [esp]
push 0
push 0
call near ptr _ZN10CPlaceable14SetOrientationEfff
mov dl, byte ptr [esi + 036h]
and dl, 7
or dl, 020h
push esi
mov byte ptr [esi + 036h], dl
mov dword ptr [esi + 04F8h], 1
call near ptr _ZN6CWorld3AddEP7CEntity
lea eax, [esp + 014h]
push esi
push eax
call near ptr _ZN11CTheScripts26ClearSpaceForMissionEntityERK7CVectorP7CEntity
mov eax, dword ptr [esi + 0590h]
add esp, 0Ch
cmp eax, 9
jne short loc_43a44f
mov ecx, esi
call near ptr _ZN5CBike19PlaceOnRoadProperlyEv
pop edi
pop ebx
mov eax, esi
pop esi
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr fs:[0], ecx
add esp, 028h
ret
loc_43a44f:
cmp eax, 5
je short loc_43a45b
mov ecx, esi
call near ptr _ZN11CAutomobile19PlaceOnRoadProperlyEv
loc_43a45b:
pop edi
mov eax, esi
pop ebx
loc_43a45f:
mov ecx, dword ptr [esp + 020h]
pop esi
mov dword ptr fs:[0], ecx
add esp, 028h
ret
nop
jpt_43A17B:
dd offset loc_43a182
dd offset loc_43a1b2
dd offset loc_43a1e2
dd offset loc_43a212
dd offset loc_43a2d9
dd offset def_43A17B
dd offset def_43A17B
dd offset def_43A17B
dd offset loc_43a242
dd offset loc_43a274
dd offset loc_43a2b0
nop
nop
nop
nop
.text ends
end
