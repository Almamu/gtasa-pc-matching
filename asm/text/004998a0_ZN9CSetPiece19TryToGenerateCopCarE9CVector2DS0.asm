.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CStreaming21GetDefaultCopCarModelEj:near
extern _ZN11CAutomobileC2Eihh:near
extern _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly:near
extern _ZN6CWorld25FindObjectsKindaCollidingERK7CVectorfbPssPP7CEntitybbbbb:near
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CVehicle22ChangeLawEnforcerStateEh:near
extern _ZN8CVehiclenwEj:near
extern _eh_handler_4998a0:near
public _ZN9CSetPiece19TryToGenerateCopCarE9CVector2DS0_
public loc_4998f9
public loc_4998fb
public loc_499959
public loc_499a66
public loc_499a6a
.text segment byte public use32 'CODE'
_ZN9CSetPiece19TryToGenerateCopCarE9CVector2DS0_:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_4998a0
push eax
mov dword ptr fs:[0], esp
sub esp, 05Ch
push esi
push edi
push 1
call near ptr _ZN10CStreaming21GetDefaultCopCarModelEj
mov esi, eax
xor edi, edi
add esp, 4
cmp esi, edi
jl near ptr loc_499a6a
push 0988h
call near ptr _ZN8CVehiclenwEj
add esp, 4
mov dword ptr [esp + 0Ch], eax
cmp eax, edi
mov dword ptr [esp + 06Ch], edi
je short loc_4998f9
push 1
push 1
push esi
mov ecx, eax
call near ptr _ZN11CAutomobileC2Eihh
mov esi, eax
jmp short loc_4998fb
loc_4998f9:
xor esi, esi
loc_4998fb:
mov eax, dword ptr [esp + 074h]
mov ecx, dword ptr [esp + 078h]
push edi
push edi
push 1
push edi
push edi
push edi
push 1
lea edx, [esp + 02Ch]
push edx
mov dword ptr [esp + 034h], eax
lea eax, [esp + 058h]
push eax
mov dword ptr [esp + 03Ch], ecx
lea ecx, [esp + 038h]
push 0C47A0000h
push ecx
mov dword ptr [esp + 098h], 0FFFFFFFFh
mov dword ptr [esp + 048h], 0447A0000h
call near ptr _ZN6CWorld19ProcessVerticalLineERK7CVectorfR9CColPointRP7CEntitybbbbbbP15CStoredCollPoly
add esp, 02Ch
test al, al
je short loc_499959
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 0D4h]
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 01Ch]
loc_499959:
fld dword ptr [esp + 07Ch]
mov dword ptr [esp + 034h], 0
fsub dword ptr [esp + 074h]
mov edx, dword ptr [esp + 034h]
mov dword ptr [esp + 028h], edx
fstp dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 02Ch]
fld dword ptr [esp + 080h]
mov dword ptr [esp + 020h], eax
fsub dword ptr [esp + 078h]
fstp dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 030h]
mov dword ptr [esp + 024h], ecx
lea ecx, [esp + 020h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [esp + 020h]
mov dword ptr [eax + 010h], ecx
mov edx, dword ptr [esi + 014h]
mov eax, dword ptr [esp + 024h]
mov dword ptr [edx + 014h], eax
mov ecx, dword ptr [esi + 014h]
mov dword ptr [ecx + 018h], edi
mov edx, dword ptr [esi + 014h]
mov eax, dword ptr [esp + 024h]
mov dword ptr [edx], eax
fld dword ptr [esp + 020h]
mov ecx, dword ptr [esi + 014h]
fchs
fstp dword ptr [ecx + 4]
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 8], edi
mov eax, dword ptr [esi + 014h]
mov dword ptr [eax + 020h], edi
mov ecx, dword ptr [esi + 014h]
mov dword ptr [ecx + 024h], edi
mov edx, dword ptr [esi + 014h]
mov dword ptr [edx + 028h], 03F800000h
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [esp + 014h]
mov dword ptr [eax + 030h], ecx
mov edx, dword ptr [esi + 014h]
mov eax, dword ptr [esp + 018h]
push edi
push edi
mov dword ptr [edx + 034h], eax
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr [esp + 024h]
push 1
push 1
mov dword ptr [ecx + 038h], edx
movsx ecx, word ptr [esi + 022h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
push edi
push edi
push 010h
lea eax, [esp + 024h]
push eax
mov eax, dword ptr [edx + 014h]
push edi
push ecx
fld dword ptr [eax + 024h]
lea ecx, [esp + 03Ch]
fstp dword ptr [esp]
push ecx
call near ptr _ZN6CWorld25FindObjectsKindaCollidingERK7CVectorfbPssPP7CEntitybbbbb
add esp, 02Ch
cmp word ptr [esp + 8], di
mov ecx, esi
push 1
jne short loc_499a66
call near ptr _ZN8CVehicle22ChangeLawEnforcerStateEh
push esi
call near ptr _ZN6CWorld3AddEP7CEntity
add esp, 4
pop edi
mov eax, esi
pop esi
mov ecx, dword ptr [esp + 05Ch]
mov dword ptr fs:[0], ecx
add esp, 068h
ret 010h
loc_499a66:
mov edx, dword ptr [esi]
call dword ptr [edx]
loc_499a6a:
mov ecx, dword ptr [esp + 064h]
pop edi
xor eax, eax
pop esi
mov dword ptr fs:[0], ecx
add esp, 068h
ret 010h
db 090h
.text ends
end
