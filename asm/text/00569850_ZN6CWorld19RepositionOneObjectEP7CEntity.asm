.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CEntity__updateRwMatrix:near
extern CPlaceable__GetMatrix:near
extern MI_BUOY:byte
extern MI_PARKBENCH:byte
extern MI_PARKINGMETER:byte
extern MI_PHONEBOOTH1:byte
extern MI_ROADBLOCKFUCKEDCAR1:byte
extern MI_ROADBLOCKFUCKEDCAR2:byte
extern MI_ROADWORKBARRIER1:byte
extern MI_TRAFFICLIGHTS_MIAMI:byte
extern MI_TRAFFICLIGHTS_VEGAS:byte
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly:near
extern _ZN7CEntity13UpdateRwFrameEv:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag:near
extern _ZmlRK7CMatrixRK7CVector:near
extern _miBin1:byte
extern _miBollardlight:byte
extern _miBussign1:byte
extern MI_TRAFFICLIGHTS_3:byte
extern MI_TRAFFICLIGHTS_4:byte
extern MI_TRAFFICLIGHTS_5:byte
extern _miDump1:byte
extern _miFireHydrant:byte
extern _miLamppost1:byte
extern _miLamppost2:byte
extern _miLamppost3:byte
extern _miMlamppost:byte
extern MI_TRAFFICLIGHTS_TWOVERTICAL:byte
extern _miNewsstand1:byte
extern _miNoparkingsign:byte
extern _miParkingmeterG:byte
extern _miParktable1:byte
extern _miPhonesign:byte
extern _miPostbox1:byte
extern _miRoadworkbarrier:byte
extern _miStreetlamp1:byte
extern _miStreetlamp2:byte
extern _miTelgrphpole02:byte
extern _miTrafficcone:byte
extern _miWastebin:byte
extern dummy_4212C0:near
extern fZero:byte
extern unk_858b44:byte
extern unk_858b8c:byte
extern unk_858c4c:byte
extern unk_858ca0:byte
extern unk_858cc4:byte
public _ZN6CWorld19RepositionOneObjectEP7CEntity
public loc_569a37
public loc_569a5d
public loc_569a69
public loc_569a6c
public loc_569ac6
public loc_569ae1
public loc_569b09
public loc_569b25
public loc_569b53
public loc_569bab
public loc_569baf
public loc_569bde
public loc_569c0b
public loc_569c25
public loc_569c41
public loc_569c5b
public loc_569caf
public loc_569cb7
public loc_569cdf
public loc_569d08
public loc_569d10
public loc_569d17
public loc_569d44
public loc_569d60
public loc_569d7a
public loc_569dea
public loc_569e0e
.text segment byte public use32 'CODE'
_ZN6CWorld19RepositionOneObjectEP7CEntity:
movzx eax, word ptr ds:[MI_PARKINGMETER]
sub esp, 044h
push ebx
push esi
mov esi, dword ptr [esp + 050h]
push edi
movsx edi, word ptr [esi + 022h]
cmp edi, eax
je near ptr loc_569bde
movzx ecx, word ptr ds:[MI_PHONEBOOTH1]
cmp edi, ecx
je near ptr loc_569bde
movzx edx, word ptr ds:[_miWastebin]
cmp edi, edx
je near ptr loc_569bde
movzx eax, word ptr ds:[_miBin1]
cmp edi, eax
je near ptr loc_569bde
movzx ecx, word ptr ds:[_miPostbox1]
cmp edi, ecx
je near ptr loc_569bde
movzx edx, word ptr ds:[_miNewsstand1]
cmp edi, edx
je near ptr loc_569bde
movzx eax, word ptr ds:[_miTrafficcone]
cmp edi, eax
je near ptr loc_569bde
movzx ecx, word ptr ds:[_miDump1]
cmp edi, ecx
je near ptr loc_569bde
movzx edx, word ptr ds:[MI_ROADWORKBARRIER1]
cmp edi, edx
je near ptr loc_569bde
movzx eax, word ptr ds:[MI_ROADBLOCKFUCKEDCAR1]
cmp edi, eax
je near ptr loc_569bde
movzx ecx, word ptr ds:[MI_ROADBLOCKFUCKEDCAR2]
cmp edi, ecx
je near ptr loc_569bde
movzx edx, word ptr ds:[_miBussign1]
cmp edi, edx
je near ptr loc_569bde
movzx eax, word ptr ds:[_miNoparkingsign]
cmp edi, eax
je near ptr loc_569bde
movzx ecx, word ptr ds:[_miPhonesign]
cmp edi, ecx
je near ptr loc_569bde
movzx edx, word ptr ds:[_miFireHydrant]
cmp edi, edx
je near ptr loc_569bde
movzx eax, word ptr ds:[_miBollardlight]
cmp edi, eax
je near ptr loc_569bde
movzx ecx, word ptr ds:[_miParktable1]
cmp edi, ecx
je near ptr loc_569bde
movzx edx, word ptr ds:[_miParkingmeterG]
cmp edi, edx
je near ptr loc_569bde
movzx eax, word ptr ds:[_miTelgrphpole02]
cmp edi, eax
je near ptr loc_569bde
movzx ecx, word ptr ds:[MI_PARKBENCH]
cmp edi, ecx
je near ptr loc_569bde
movzx edx, word ptr ds:[_miRoadworkbarrier]
cmp edi, edx
je near ptr loc_569bde
mov ebx, dword ptr [edi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ecx, ebx
call near ptr dummy_4212C0
test eax, eax
jne near ptr loc_569bde
movzx eax, word ptr ds:[_miLamppost1]
cmp edi, eax
je short loc_569a37
movzx ecx, word ptr ds:[_miLamppost2]
cmp edi, ecx
je short loc_569a37
movzx edx, word ptr ds:[_miLamppost3]
cmp edi, edx
je short loc_569a37
movzx eax, word ptr ds:[MI_TRAFFICLIGHTS_MIAMI]
cmp edi, eax
je short loc_569a37
movzx ecx, word ptr ds:[MI_TRAFFICLIGHTS_VEGAS]
cmp edi, ecx
je short loc_569a37
movzx edx, word ptr ds:[MI_TRAFFICLIGHTS_TWOVERTICAL]
cmp edi, edx
je short loc_569a37
movzx eax, word ptr ds:[MI_TRAFFICLIGHTS_3]
cmp edi, eax
je short loc_569a37
movzx ecx, word ptr ds:[MI_TRAFFICLIGHTS_4]
cmp edi, ecx
je short loc_569a37
movzx edx, word ptr ds:[MI_TRAFFICLIGHTS_5]
cmp edi, edx
je short loc_569a37
movzx eax, word ptr ds:[_miMlamppost]
cmp edi, eax
je short loc_569a37
movzx ecx, word ptr ds:[_miStreetlamp1]
cmp edi, ecx
je short loc_569a37
movzx edx, word ptr ds:[_miStreetlamp2]
cmp edi, edx
jne near ptr loc_569d17
loc_569a37:
mov eax, dword ptr [ebx + 014h]
fld dword ptr [eax + 014h]
fsub dword ptr [eax + 8]
fstp dword ptr [esp + 054h]
fld dword ptr ds:[unk_858ca0]
fcomp dword ptr [esp + 054h]
fnstsw ax
test ah, 041h
jne short loc_569a5d
mov dword ptr [esp + 054h], 040000000h
loc_569a5d:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_569a69
add eax, 030h
jmp short loc_569a6c
loc_569a69:
lea eax, [esi + 4]
loc_569a6c:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 0Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 010h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 014h], eax
mov ecx, dword ptr [ebx + 014h]
mov ecx, dword ptr [ecx + 02Ch]
test ecx, ecx
je near ptr loc_569d17
cmp word ptr [ecx + 2], 1
jne short loc_569ac6
mov eax, dword ptr [ecx + 0Ch]
fld dword ptr [eax + 0Ch]
fadd dword ptr [eax]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 0Ch]
mov eax, dword ptr [ecx + 0Ch]
fld dword ptr [eax + 010h]
fadd dword ptr [eax + 4]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 010h]
mov edx, dword ptr [ecx + 0Ch]
mov eax, dword ptr [edx + 8]
mov dword ptr [esp + 014h], eax
jmp short loc_569b25
loc_569ac6:
cmp word ptr [ecx], 0
jle near ptr loc_569b53
xor ebx, ebx
mov dword ptr [esp + 014h], 0447A0000h
cmp word ptr [ecx], bx
jle short loc_569b53
xor edi, edi
loc_569ae1:
mov edx, dword ptr [ecx + 8]
fld dword ptr [edx + edi*1 + 8]
add edx, edi
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp short loc_569b09
mov eax, dword ptr [edx]
mov dword ptr [esp + 0Ch], eax
mov eax, dword ptr [edx + 4]
mov dword ptr [esp + 010h], eax
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 014h], edx
loc_569b09:
movsx eax, word ptr [ecx]
inc ebx
add edi, 014h
cmp ebx, eax
jl short loc_569ae1
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858c4c]
fnstsw ax
test ah, 5
jp short loc_569b53
loc_569b25:
lea ecx, [esp + 0Ch]
push ecx
mov ecx, esi
call near ptr CPlaceable__GetMatrix
lea edx, [esp + 01Ch]
push eax
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 018h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [esp + 014h], eax
loc_569b53:
mov ecx, esi
call near ptr CPlaceable__GetMatrix
fld dword ptr [esp + 054h]
fadd dword ptr [eax + 038h]
mov ecx, dword ptr [esp + 0Ch]
mov edx, dword ptr [esp + 010h]
push 0
push 0
fstp dword ptr [esp + 028h]
push 0
push 0
push 0
push 0
push 1
lea eax, [esp + 070h]
push eax
mov dword ptr [esp + 038h], ecx
lea ecx, [esp + 044h]
push ecx
mov dword ptr [esp + 040h], edx
lea edx, [esp + 03Ch]
push 0C47A0000h
push edx
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
jne short loc_569bab
fld dword ptr ds:[fZero]
jmp short loc_569baf
loc_569bab:
fld dword ptr [esp + 02Ch]
loc_569baf:
movsx eax, word ptr [esi + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [ecx + 014h]
mov ecx, esi
fsub dword ptr [eax + 8]
fstp dword ptr [esp + 054h]
call near ptr CPlaceable__GetMatrix
mov edx, dword ptr [esp + 054h]
mov ecx, esi
mov dword ptr [eax + 038h], edx
call near ptr CEntity__updateRwMatrix
jmp near ptr loc_569d10
loc_569bde:
mov eax, dword ptr [edi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [eax + 014h]
fld dword ptr [eax + 014h]
fsub dword ptr [eax + 8]
fstp dword ptr [esp + 054h]
fld dword ptr ds:[unk_858ca0]
fcomp dword ptr [esp + 054h]
fnstsw ax
test ah, 041h
jne short loc_569c0b
mov dword ptr [esp + 054h], 040000000h
loc_569c0b:
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_569c25
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_569c25:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov ebx, eax
jne short loc_569c41
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_569c41:
mov edi, dword ptr [esi + 014h]
test edi, edi
jne short loc_569c5b
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_569c5b:
mov ecx, dword ptr [esi + 014h]
fld dword ptr [ecx + 030h]
push 0
push 0
push 0
push 0
push 0
push 0
fstp dword ptr [esp + 030h]
fld dword ptr [edi + 034h]
push 1
lea edx, [esp + 070h]
push edx
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 074h]
lea eax, [esp + 044h]
fadd dword ptr [ebx + 038h]
push eax
lea ecx, [esp + 03Ch]
push 0C47A0000h
fstp dword ptr [esp + 048h]
push ecx
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
jne short loc_569caf
mov dword ptr [esp + 054h], 0
jmp short loc_569cb7
loc_569caf:
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [esp + 054h], edx
loc_569cb7:
movsx eax, word ptr [esi + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [esi + 014h]
test eax, eax
mov edi, dword ptr [ecx + 014h]
jne short loc_569cdf
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_569cdf:
fld dword ptr [esp + 054h]
mov eax, dword ptr [esi + 014h]
fsub dword ptr [edi + 8]
fstp dword ptr [eax + 038h]
mov eax, dword ptr [esi + 018h]
test eax, eax
je short loc_569d10
mov eax, dword ptr [eax + 4]
mov ecx, dword ptr [esi + 014h]
add eax, 010h
test ecx, ecx
push eax
je short loc_569d08
call near ptr _ZNK7CMatrix14UpdateRwMatrixEP11RwMatrixTag
jmp short loc_569d10
loc_569d08:
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform14UpdateRwMatrixEP11RwMatrixTag
loc_569d10:
mov ecx, esi
call near ptr _ZN7CEntity13UpdateRwFrameEv
loc_569d17:
movzx ecx, word ptr ds:[MI_BUOY]
movsx edx, word ptr [esi + 022h]
cmp edx, ecx
jne near ptr loc_569e0e
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_569d44
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_569d44:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov ebx, eax
jne short loc_569d60
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_569d60:
mov edi, dword ptr [esi + 014h]
test edi, edi
jne short loc_569d7a
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_569d7a:
mov eax, dword ptr [esi + 014h]
fld dword ptr [eax + 030h]
push 0
push 0
push 0
push 0
push 0
push 0
fstp dword ptr [esp + 030h]
fld dword ptr [edi + 034h]
push 1
lea ecx, [esp + 070h]
push ecx
fstp dword ptr [esp + 03Ch]
fld dword ptr [ebx + 038h]
lea edx, [esp + 044h]
fadd dword ptr ds:[unk_858ca0]
push edx
lea eax, [esp + 03Ch]
push 0C47A0000h
fstp dword ptr [esp + 048h]
push eax
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
movsx ecx, word ptr [esi + 022h]
mov eax, dword ptr [esi + 014h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edi, dword ptr [edx + 014h]
add esp, 02Ch
test eax, eax
jne short loc_569dea
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_569dea:
fld dword ptr [edi + 014h]
mov ecx, dword ptr [esi + 014h]
fsub dword ptr [edi + 8]
fld dword ptr ds:[unk_858b8c]
fmul st(0), st(1)
fsubr dword ptr ds:[unk_858b44]
fxch st(1)
fmul dword ptr ds:[unk_858cc4]
faddp st(1), st(0)
fstp dword ptr [ecx + 038h]
loc_569e0e:
pop edi
pop esi
pop ebx
add esp, 044h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
