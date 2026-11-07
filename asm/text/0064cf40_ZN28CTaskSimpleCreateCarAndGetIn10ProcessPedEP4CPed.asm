.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??1CTaskSimpleStandStill@@UAE@XZ:near
extern _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed:near
extern CCamera__IsSphereVisible:near
extern TheCamera:byte
extern ThePaths:byte
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN11CTheScripts14MissionCleanUpE:byte
extern _ZN11CTheScripts18CleanUpThisVehicleEP8CVehicle:near
extern _ZN15CMissionCleanup20RemoveEntityFromListEih:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN30CTaskSimpleCarSetPedInAsDriver10ProcessPedEP4CPed:near
extern _ZN30CTaskSimpleCarSetPedInAsDriverC2EP8CVehicleP28CTaskUtilityLineUpPedWithCar:near
extern _ZN30CTaskSimpleCarSetPedInAsDriverD2Ev:near
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN8CCarCtrl18CreateCarForScriptEi7CVectorh:near
extern _ZN9CPathFind22FindNodeClosestToCoorsE7CVectorhfbbbbb:near
extern _ZN9CPathFind22FindNodeCoorsForScriptE12CNodeAddressPb:near
extern _eh_handler_64cf40:near
extern sub_616860:near
extern unk_8e4cd0:byte
public _ZN28CTaskSimpleCreateCarAndGetIn10ProcessPedEP4CPed
public loc_64cfd5
public loc_64cfe5
public loc_64d001
public loc_64d008
public loc_64d06a
public loc_64d06d
public loc_64d091
public loc_64d094
public loc_64d0b3
public loc_64d0ed
public loc_64d0fe
public loc_64d100
public loc_64d115
public loc_64d16a
public loc_64d1d9
.text segment byte public use32 'CODE'
_ZN28CTaskSimpleCreateCarAndGetIn10ProcessPedEP4CPed:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_64cf40
push eax
mov dword ptr fs:[0], esp
sub esp, 050h
push ebx
push ebp
push esi
push edi
xor ebx, ebx
push ebx
push ebx
push ebx
push 1
push 1
mov esi, ecx
push 0497423FEh
push ebx
sub esp, 0Ch
lea eax, [esi + 8]
mov edx, dword ptr [eax]
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
lea ecx, [esp + 03Ch]
push ecx
mov ecx, offset ThePaths
call near ptr _ZN9CPathFind22FindNodeClosestToCoorsE7CVectorhfbbbbb
mov eax, dword ptr [esp + 014h]
lea edx, [esp + 013h]
push edx
push eax
lea ecx, [esp + 020h]
push ecx
mov ecx, offset ThePaths
call near ptr _ZN9CPathFind22FindNodeCoorsForScriptE12CNodeAddressPb
cmp byte ptr [esp + 013h], bl
jne short loc_64d008
cmp byte ptr [esi + 030h], bl
jne short loc_64cfd5
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 028h], edx
mov dword ptr [esi + 02Ch], 07D0h
mov byte ptr [esi + 030h], 1
cmp byte ptr [esi + 030h], bl
je near ptr loc_64d0fe
loc_64cfd5:
cmp byte ptr [esi + 031h], bl
je short loc_64cfe5
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 028h], eax
mov byte ptr [esi + 031h], bl
loc_64cfe5:
mov ecx, dword ptr [esi + 02Ch]
mov edi, dword ptr [esi + 028h]
mov esi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, edi
cmp esi, ecx
sbb al, al
inc al
db 03Ah,0C3h ; cmp al, bl
je near ptr loc_64d0fe
loc_64d001:
mov al, 1
jmp near ptr loc_64d100
loc_64d008:
mov eax, dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 01Ch]
mov edi, dword ptr [esp + 070h]
lea ebp, [esi + 01Ch]
mov edx, ebp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 020h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
cmp dword ptr [esi + 018h], ebx
mov byte ptr [esi + 030h], bl
jne near ptr loc_64d0b3
push 040400000h
push ebp
mov ecx, offset TheCamera
call near ptr CCamera__IsSphereVisible
test al, al
jne near ptr loc_64d1d9
movsx ecx, word ptr [edi + 022h]
mov eax, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [eax + 014h]
mov edx, dword ptr [eax + 024h]
mov eax, dword ptr [edi + 014h]
cmp eax, ebx
mov dword ptr [esp + 070h], edx
je short loc_64d06a
add eax, 030h
jmp short loc_64d06d
loc_64d06a:
lea eax, [edi + 4]
loc_64d06d:
mov ecx, dword ptr [esp + 070h]
push ecx
push eax
mov ecx, offset TheCamera
call near ptr CCamera__IsSphereVisible
test al, al
jne near ptr loc_64d1d9
mov eax, dword ptr [edi + 014h]
cmp eax, ebx
je short loc_64d091
add eax, 030h
jmp short loc_64d094
loc_64d091:
lea eax, [edi + 4]
loc_64d094:
push 1
push 1
push 1
push ebx
push -1
push 040400000h
push eax
call near ptr sub_616860
add esp, 01Ch
test al, al
je near ptr loc_64d001
loc_64d0b3:
push 041000000h
push ebx
push ebx
push ebx
lea ecx, [esp + 050h]
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
push edi
lea ecx, [esp + 044h]
mov dword ptr [esp + 06Ch], ebx
call near ptr _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed
mov eax, dword ptr [esi + 014h]
lea edx, [eax + eax*4]
cmp byte ptr [edx*4 + unk_8e4cd0], 1
je short loc_64d115
push 0Ch
push eax
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 8
loc_64d0ed:
lea ecx, [esp + 040h]
mov dword ptr [esp + 068h], 0FFFFFFFFh
call near ptr ??1CTaskSimpleStandStill@@UAE@XZ
loc_64d0fe:
xor al, al
loc_64d100:
mov ecx, dword ptr [esp + 060h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 05Ch
ret 4
loc_64d115:
cmp dword ptr [esi + 018h], ebx
jne short loc_64d16a
mov edx, dword ptr [ebp]
push 1
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [ebp + 4]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [ebp + 8]
push eax
mov dword ptr [ecx + 8], edx
call near ptr _ZN8CCarCtrl18CreateCarForScriptEi7CVectorh
add esp, 014h
push ebx
push eax
lea ecx, [esp + 02Ch]
mov dword ptr [esi + 018h], eax
call near ptr _ZN30CTaskSimpleCarSetPedInAsDriverC2EP8CVehicleP28CTaskUtilityLineUpPedWithCar
push edi
lea ecx, [esp + 028h]
mov byte ptr [esp + 06Ch], 1
mov byte ptr [esp + 040h], 1
call near ptr _ZN30CTaskSimpleCarSetPedInAsDriver10ProcessPedEP4CPed
lea ecx, [esp + 024h]
mov byte ptr [esp + 068h], bl
call near ptr _ZN30CTaskSimpleCarSetPedInAsDriverD2Ev
loc_64d16a:
mov eax, dword ptr [esi + 018h]
mov ecx, dword ptr [eax + 01Ch]
test cl, 4
jne near ptr loc_64d0ed
test ecx, 040000h
jne near ptr loc_64d0ed
push eax
call near ptr _ZN11CTheScripts18CleanUpThisVehicleEP8CVehicle
mov edi, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
mov edx, dword ptr [edi]
mov ecx, dword ptr [esi + 018h]
sub ecx, edx
mov eax, 06572EC3h
imul ecx
mov ecx, dword ptr [edi + 4]
sar edx, 6
mov eax, edx
shr eax, 01Fh
add edx, eax
movzx eax, byte ptr [ecx + edx*1]
add esp, 4
shl edx, 8
add eax, edx
push 1
push eax
mov ecx, offset _ZN11CTheScripts14MissionCleanUpE
call near ptr _ZN15CMissionCleanup20RemoveEntityFromListEih
lea ecx, [esp + 040h]
mov dword ptr [esi + 018h], ebx
mov dword ptr [esp + 068h], 0FFFFFFFFh
call near ptr ??1CTaskSimpleStandStill@@UAE@XZ
loc_64d1d9:
mov al, 1
jmp near ptr loc_64d100
.text ends
end
