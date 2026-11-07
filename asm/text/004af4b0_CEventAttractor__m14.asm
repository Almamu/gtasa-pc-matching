.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPlaceable__GetMatrix:near
extern CWeather__IsRaining:near
extern _Z16FindPlayerWantedi:near
extern _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih:near
extern _ZN16IKChainManager_c9IsLookingEP4CPed:near
extern _ZNK12CTaskManager13GetActiveTaskEv:near
extern _ZNK16CPedIntelligence14FindTaskByTypeEi:near
extern _ZNK4CPed7IsAliveEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern aCeventattracto:byte
extern canPedModelRunScript:near
extern g_ikChainMan:byte
extern random:near
extern sub_4af460:near
public CEventAttractor__m14
public _ZNK15CEventAttractor10AffectsPedEv
public loc_4af4e1
public loc_4af505
public loc_4af56d
public loc_4af598
public loc_4af5ae
public loc_4af654
public loc_4af65e
.text segment byte public use32 'CODE'
CEventAttractor__m14:
_ZNK15CEventAttractor10AffectsPedEv:
sub esp, 0Ch
push ebx
mov ebx, dword ptr [esp + 014h]
push esi
mov esi, ecx
mov ecx, ebx
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je near ptr loc_4af654
mov eax, dword ptr [esi]
mov ecx, esi
call dword ptr [eax + 4]
cmp eax, 01Bh
jne short loc_4af4e1
mov eax, dword ptr [esi + 018h]
test eax, eax
je near ptr loc_4af654
loc_4af4e1:
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 4]
cmp eax, 01Bh
jne short loc_4af505
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [esi + 018h]
push eax
push ecx
call near ptr sub_4af460
add esp, 8
test al, al
je near ptr loc_4af654
loc_4af505:
mov ecx, dword ptr [ebx + 047Ch]
push 04BFh
call near ptr _ZNK16CPedIntelligence14FindTaskByTypeEi
test eax, eax
jne near ptr loc_4af654
cmp dword ptr [ebx + 0598h], 6
jne short loc_4af56d
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 4]
cmp eax, 01Bh
jne short loc_4af56d
push -1
call near ptr _Z16FindPlayerWantedi
mov ecx, dword ptr [eax + 02Ch]
add esp, 4
test ecx, ecx
jne near ptr loc_4af654
mov eax, dword ptr [esi + 014h]
cmp byte ptr [eax + 034h], 5
jne near ptr loc_4af654
add eax, 038h
push eax
movsx eax, word ptr [ebx + 022h]
push eax
call near ptr canPedModelRunScript
add esp, 8
test al, al
je near ptr loc_4af654
loc_4af56d:
mov eax, dword ptr [ebx + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
test eax, eax
je short loc_4af598
mov cl, byte ptr [esi + 01Ch]
test cl, cl
jne short loc_4af598
mov edx, dword ptr [eax]
mov ecx, eax
call dword ptr [edx + 010h]
cmp eax, 0E9h
je near ptr loc_4af654
loc_4af598:
mov eax, dword ptr [esi + 014h]
cmp byte ptr [eax + 034h], 4
jne short loc_4af5ae
call near ptr CWeather__IsRaining
test al, al
je near ptr loc_4af654
loc_4af5ae:
mov al, byte ptr [esi + 01Ch]
test al, al
jne near ptr loc_4af65e
push 064h
push 0
call near ptr random
mov ecx, dword ptr [esi + 014h]
movzx edx, byte ptr [ecx + 035h]
add esp, 8
cmp eax, edx
jge near ptr loc_4af654
push 064h
push 0
call near ptr random
mov ecx, dword ptr [esi + 014h]
movzx edx, byte ptr [ecx + 036h]
add esp, 8
cmp eax, edx
jge short loc_4af65e
push ebx
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
jne short loc_4af654
push edi
push 0FA0h
push 07D0h
call near ptr random
mov ecx, dword ptr [esi + 018h]
mov edi, eax
mov eax, dword ptr [esi + 014h]
add esp, 8
push eax
call near ptr CPlaceable__GetMatrix
push eax
lea ecx, [esp + 014h]
push ecx
call near ptr _ZmlRK7CMatrixRK7CVector
add esp, 0Ch
push 0
push 3
push 01F4h
push 03E800000h
push 0
lea edx, [esp + 020h]
push edx
push -1
push edi
push 0
push ebx
push offset aCeventattracto
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
pop edi
loc_4af654:
pop esi
xor al, al
pop ebx
add esp, 0Ch
ret 4
loc_4af65e:
pop esi
mov al, 1
pop ebx
add esp, 0Ch
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
