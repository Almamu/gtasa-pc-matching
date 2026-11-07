.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix:near
extern TheCamera:byte
extern _ZN6CWorld35FindMissionEntitiesIntersectingCubeERK7CVectorS2_PssPP7CEntitybbb:near
extern _ZN7CMatrix14SetRotateZOnlyEf:near
extern _ZN8CCarCtrl20SetCoordsOfScriptCarEP8CVehiclefffhh:near
extern unk_858b90:byte
extern unk_8595ec:byte
extern unk_b6f998:byte
extern unk_b6fa74:byte
extern unk_b6fabc:byte
public _ZN14CStuckCarCheck20AttemptToWarpVehicleEP8CVehicleR7CVectorf
public loc_463aab
public loc_463b64
public loc_463b74
.text segment byte public use32 'CODE'
_ZN14CStuckCarCheck20AttemptToWarpVehicleEP8CVehicleR7CVectorf:
sub esp, 018h
push esi
mov esi, dword ptr [esp + 024h]
push offset unk_b6fa74
push 040800000h
push esi
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
jne near ptr loc_463b74
mov al, byte ptr ds:[unk_b6f998]
test al, al
je short loc_463aab
push offset unk_b6fabc
push 040800000h
push esi
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
jne near ptr loc_463b74
loc_463aab:
fld dword ptr [esi]
push 1
fadd dword ptr ds:[unk_858b90]
push 1
push 1
push 0
fstp dword ptr [esp + 014h]
fld dword ptr [esi + 4]
push 2
fadd dword ptr ds:[unk_858b90]
lea eax, [esp + 038h]
push eax
lea ecx, [esp + 01Ch]
fstp dword ptr [esp + 020h]
fld dword ptr [esi + 8]
push ecx
fadd dword ptr ds:[unk_858b90]
lea edx, [esp + 02Ch]
push edx
fstp dword ptr [esp + 02Ch]
fld dword ptr [esi]
fsub dword ptr ds:[unk_858b90]
fstp dword ptr [esp + 030h]
fld dword ptr [esi + 4]
fsub dword ptr ds:[unk_858b90]
fstp dword ptr [esp + 034h]
fld dword ptr [esi + 8]
fsub dword ptr ds:[unk_858b90]
fstp dword ptr [esp + 038h]
call near ptr _ZN6CWorld35FindMissionEntitiesIntersectingCubeERK7CVectorS2_PssPP7CEntitybbb
add esp, 020h
cmp word ptr [esp + 024h], 0
jne short loc_463b74
mov eax, dword ptr [esi + 8]
mov ecx, dword ptr [esi + 4]
mov edx, dword ptr [esi]
mov esi, dword ptr [esp + 020h]
push 1
push 1
push eax
push ecx
push edx
push esi
call near ptr _ZN8CCarCtrl20SetCoordsOfScriptCarEP8CVehiclefffhh
fld dword ptr [esp + 040h]
fmul dword ptr ds:[unk_8595ec]
mov ecx, dword ptr [esi + 014h]
add esp, 018h
test ecx, ecx
fstp dword ptr [esp + 020h]
je short loc_463b64
mov eax, dword ptr [esp + 020h]
push eax
call near ptr _ZN7CMatrix14SetRotateZOnlyEf
mov al, 1
pop esi
add esp, 018h
ret 0Ch
loc_463b64:
mov ecx, dword ptr [esp + 020h]
mov dword ptr [esi + 010h], ecx
mov al, 1
pop esi
add esp, 018h
ret 0Ch
loc_463b74:
xor al, al
pop esi
add esp, 018h
ret 0Ch
db 090h,090h,090h
.text ends
end
