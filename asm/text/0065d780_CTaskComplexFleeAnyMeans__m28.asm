.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CEventVehicleDamageWeapon__ctor:near
extern CEventVehicleDamage__dtor:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN13CCarEnterExit18IsVehicleStealableERK8CVehicleRK4CPed:near
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CEntity19CleanUpOldReferenceEPPS_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern __vt__CEventVehicleDamageWeapon:byte
extern _eh_handler_65d780:near
extern dummy_5FFEE0:near
extern fZero:byte
extern sub_65d2e0:near
public _ZN24CTaskComplexFleeAnyMeans14ControlSubTaskEP4CPed
public loc_65d7c9
public loc_65d80a
public loc_65d81a
public loc_65d827
public loc_65d87e
public loc_65d881
public loc_65d88d
public loc_65d890
public loc_65d904
public loc_65d98a
public loc_65d9a0
public loc_65da03
public loc_65da14
public loc_65da18
public loc_65da38
public loc_65da52
public loc_65da55
.text segment byte public use32 'CODE'
_ZN24CTaskComplexFleeAnyMeans14ControlSubTaskEP4CPed:
push -1
push offset _eh_handler_65d780
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 050h
push ebx
push ebp
mov ebp, ecx
mov eax, dword ptr [ebp + 0Ch]
test eax, eax
push esi
push edi
mov dword ptr [esp + 010h], ebp
jne short loc_65d7c9
mov ecx, dword ptr [ebp + 8]
mov edx, dword ptr [esp + 070h]
mov eax, dword ptr [ecx]
push 0
push 0
push edx
call dword ptr [eax + 018h]
test al, al
je near ptr loc_65da52
xor eax, eax
jmp near ptr loc_65da55
loc_65d7c9:
mov ebx, dword ptr [esp + 070h]
mov eax, dword ptr [ebx + 047Ch]
lea ecx, [eax + 0D4h]
call near ptr dummy_5FFEE0
mov edi, eax
test edi, edi
je near ptr loc_65da52
mov ecx, dword ptr [ebp + 8]
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp eax, 03A0h
je short loc_65d80a
mov ecx, dword ptr [ebp + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 0390h
jne near ptr loc_65da52
loc_65d80a:
mov eax, dword ptr [ebp + 0Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
lea edx, [ecx + 030h]
jne short loc_65d81a
lea edx, [eax + 4]
loc_65d81a:
mov ecx, dword ptr [ebx + 014h]
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_65d827
lea eax, [ebx + 4]
loc_65d827:
fld dword ptr [eax]
fsub dword ptr [edx]
fstp dword ptr [esp + 014h]
fld dword ptr [eax + 4]
fsub dword ptr [edx + 4]
fstp dword ptr [esp + 018h]
fld dword ptr [eax + 8]
fsub dword ptr [edx + 8]
fstp dword ptr [esp + 01Ch]
fld dword ptr [ebp + 04Ch]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 01Ch]
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 018h]
faddp st(1), st(0)
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
faddp st(1), st(0)
fld st(1)
fmul st(0), st(2)
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jp near ptr loc_65da52
test ecx, ecx
je short loc_65d87e
add ecx, 030h
jmp short loc_65d881
loc_65d87e:
lea ecx, [ebx + 4]
loc_65d881:
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_65d88d
add eax, 030h
jmp short loc_65d890
loc_65d88d:
lea eax, [edi + 4]
loc_65d890:
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 014h]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fstp dword ptr [esp + 018h]
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
lea ecx, [esp + 014h]
fstp dword ptr [esp + 01Ch]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [ebx + 014h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [eax + 018h]
fld dword ptr [esp + 018h]
fmul dword ptr [eax + 014h]
faddp st(1), st(0)
fld dword ptr [esp + 014h]
fmul dword ptr [eax + 010h]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_65da52
push ebx
push edi
call near ptr _ZN13CCarEnterExit18IsVehicleStealableERK8CVehicleRK4CPed
add esp, 8
test al, al
je near ptr loc_65da52
mov ecx, dword ptr [ebp + 050h]
test ecx, ecx
lea esi, [ebp + 050h]
je short loc_65d904
push esi
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_65d904:
push esi
mov ecx, edi
mov dword ptr [esi], edi
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
mov al, byte ptr [ebp + 040h]
test al, al
je near ptr loc_65da38
mov eax, dword ptr [esi]
mov ecx, dword ptr [eax + 0460h]
test ecx, ecx
mov dword ptr [esp + 070h], 0385h
je short loc_65d98a
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne short loc_65d98a
mov ecx, dword ptr [esi]
push 016h
push ebx
push ecx
lea ecx, [esp + 02Ch]
call near ptr CEventVehicleDamageWeapon__ctor
mov edx, dword ptr [esi]
mov word ptr [esp + 02Eh], 02C2h
mov eax, dword ptr [edx + 0460h]
mov eax, dword ptr [eax + 047Ch]
push 0
lea ecx, [esp + 024h]
push ecx
lea ecx, [eax + 068h]
mov dword ptr [esp + 070h], 5
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 020h]
mov dword ptr [esp + 068h], 0FFFFFFFFh
mov dword ptr [esp + 020h], offset __vt__CEventVehicleDamageWeapon
call near ptr CEventVehicleDamage__dtor
loc_65d98a:
mov edx, dword ptr [esi]
mov al, byte ptr [edx + 0488h]
xor ebp, ebp
test al, al
jbe short loc_65da14
mov edi, 0464h
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_65d9a0:
mov eax, dword ptr [esi]
mov ecx, dword ptr [edi + eax*1]
test ecx, ecx
je short loc_65da03
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne short loc_65da03
mov ecx, dword ptr [esi]
push 016h
push ebx
push ecx
lea ecx, [esp + 04Ch]
call near ptr CEventVehicleDamageWeapon__ctor
mov edx, dword ptr [esi]
mov word ptr [esp + 04Eh], 02C2h
mov eax, dword ptr [edi + edx*1]
mov eax, dword ptr [eax + 047Ch]
push 0
lea ecx, [esp + 044h]
push ecx
lea ecx, [eax + 068h]
mov dword ptr [esp + 070h], 6
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 040h]
mov dword ptr [esp + 068h], 0FFFFFFFFh
mov dword ptr [esp + 040h], offset __vt__CEventVehicleDamageWeapon
call near ptr CEventVehicleDamage__dtor
loc_65da03:
mov edx, dword ptr [esi]
movzx eax, byte ptr [edx + 0488h]
inc ebp
add edi, 4
cmp ebp, eax
jl short loc_65d9a0
loc_65da14:
mov ebp, dword ptr [esp + 010h]
loc_65da18:
mov ecx, dword ptr [ebp + 8]
mov eax, dword ptr [ecx]
push 0
push 0
push ebx
call dword ptr [eax + 018h]
test al, al
je short loc_65da52
mov ecx, dword ptr [esp + 070h]
push ebx
push ecx
mov ecx, ebp
call near ptr sub_65d2e0
jmp short loc_65da55
loc_65da38:
mov edx, dword ptr [edi]
push 0
mov ecx, edi
call dword ptr [edx + 0E4h]
test al, al
je short loc_65da52
mov dword ptr [esp + 070h], 02BEh
jmp short loc_65da18
loc_65da52:
mov eax, dword ptr [ebp + 8]
loc_65da55:
mov ecx, dword ptr [esp + 060h]
pop edi
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 05Ch
ret 4
db 090h,090h,090h,090h,090h,090h
.text ends
end
