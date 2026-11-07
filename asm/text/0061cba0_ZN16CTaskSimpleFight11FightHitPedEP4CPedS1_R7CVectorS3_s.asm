.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z19GetEventGlobalGroupv:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN16CEventSoundQuietC2EP7CEntityfiR7CVector:near
extern _ZN16CEventSoundQuietD2Ev:near
extern _ZN17CAEPedAudioEntity13AddAudioEventEiffP9CPhysicalhij:near
extern _ZN23CAEPedWeaponAudioEntity13AddAudioEventEi:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN4Fx_c8AddBloodER7CVectorS1_if:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN7CWeapon19GenerateDamageEventEP4CPedP7CEntity11eWeaponTypei14ePedPieceTypesi:near
extern _ZNK12CTaskManager13GetActiveTaskEv:near
extern _ZNK16CPedIntelligence15GetTaskFightingEv:near
extern _ZNK4CPed7IsAliveEv:near
extern _ZNK4CPed8IsPlayerEv:near
extern __ftol2:near
extern _eh_handler_61cba0:near
extern _rand:near
extern g_fx:byte
extern _ZN16CTaskSimpleFight12m_aComboDataE:byte
extern sub_5f13f0:near
extern sub_61c650:near
extern sub_61c740:near
extern unk_858628:byte
extern unk_858b14:byte
extern unk_858c54:byte
extern unk_858ce8:byte
extern unk_86d6a8:byte
extern unk_8d2e3c:byte
extern unk_8d2e40:byte
public _ZN16CTaskSimpleFight11FightHitPedEP4CPedS1_R7CVectorS3_s
public loc_61cbfc
public loc_61ccbf
public loc_61cd0f
public loc_61cd12
public loc_61cd78
public loc_61cdc5
public loc_61ce0e
public loc_61ce31
public loc_61ce4a
public loc_61ce84
public loc_61ce99
public loc_61cea4
public loc_61cec5
public loc_61cf34
public loc_61cf4d
public loc_61cf52
public loc_61cfa1
public loc_61cfa4
public loc_61cfb0
public loc_61cfb3
public loc_61cffb
public loc_61d017
public loc_61d051
public loc_61d06d
public loc_61d08d
public loc_61d092
public loc_61d094
.text segment byte public use32 'CODE'
_ZN16CTaskSimpleFight11FightHitPedEP4CPedS1_R7CVectorS3_s:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_61cba0
push eax
mov dword ptr fs:[0], esp
sub esp, 050h
push ebx
mov ebx, dword ptr [esp + 068h]
push ebp
mov ebp, ecx
mov ecx, ebx
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_61cbfc
mov eax, dword ptr [ebx + 047Ch]
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager13GetActiveTaskEv
mov edx, dword ptr [eax]
mov ecx, eax
call dword ptr [edx + 010h]
cmp eax, 0CDh
jne short loc_61cbfc
pop ebp
xor eax, eax
pop ebx
mov ecx, dword ptr [esp + 050h]
mov dword ptr fs:[0], ecx
add esp, 05Ch
ret 014h
loc_61cbfc:
mov ecx, dword ptr [ebx + 047Ch]
push esi
push edi
call near ptr _ZNK16CPedIntelligence15GetTaskFightingEv
test eax, eax
mov esi, dword ptr [esp + 070h]
je near ptr loc_61ccbf
mov ecx, dword ptr [ebx + 047Ch]
xor eax, eax
mov al, byte ptr [ebp + 025h]
xor edx, edx
mov dl, byte ptr [ebp + 024h]
push eax
push edx
push esi
push ebx
call near ptr _ZNK16CPedIntelligence15GetTaskFightingEv
mov ecx, eax
call near ptr sub_61c650
test al, al
je near ptr loc_61ccbf
movsx edi, byte ptr [ebp + 024h]
movsx eax, byte ptr [ebp + 025h]
sub edi, 4
push 0
imul edi, edi, 088h
push 0
push 0
push ebx
push 03F800000h
add edi, offset _ZN16CTaskSimpleFight12m_aComboDataE
mov ecx, dword ptr [edi + eax*4 + 070h]
push 0C1100000h
add esi, 0138h
push ecx
mov ecx, esi
call near ptr _ZN17CAEPedAudioEntity13AddAudioEventEiffP9CPhysicalhij
cmp byte ptr [ebp + 024h], 5
jne near ptr loc_61d092
mov al, byte ptr [ebp + 025h]
test al, al
jl near ptr loc_61d092
cmp al, 2
jg near ptr loc_61d092
movsx eax, al
mov edx, dword ptr [eax*4 + unk_8d2e3c]
mov eax, dword ptr [edi + eax*4 + 070h]
push edx
push 0
push 0
push ebx
push 03F800000h
push 0C1100000h
push eax
mov ecx, esi
call near ptr _ZN17CAEPedAudioEntity13AddAudioEventEiffP9CPhysicalhij
jmp near ptr loc_61d092
loc_61ccbf:
movsx ecx, byte ptr [esi + 0718h]
imul ecx, ecx, 01Ch
mov eax, dword ptr [ecx + esi*1 + 05A0h]
push 1
push eax
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
movsx edi, byte ptr [ebp + 024h]
sub edi, 4
imul edi, edi, 088h
add esp, 8
push esi
mov ecx, ebp
add edi, offset _ZN16CTaskSimpleFight12m_aComboDataE
call near ptr sub_61c740
call near ptr __ftol2
mov dword ptr [esp + 074h], eax
mov byte ptr [ebp + 014h], 0FFh
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_61cd0f
add eax, 030h
jmp short loc_61cd12
loc_61cd0f:
lea eax, [esi + 4]
loc_61cd12:
push eax
push ebx
call near ptr sub_5f13f0
movsx edx, byte ptr [esi + 0718h]
imul edx, edx, 01Ch
mov ecx, dword ptr [edx + esi*1 + 05A0h]
mov edx, dword ptr [esp + 07Ch]
push eax
mov dword ptr [esp + 07Ch], eax
movsx eax, word ptr [esp + 08Ch]
push eax
push edx
push ecx
push esi
push ebx
call near ptr _ZN7CWeapon19GenerateDamageEventEP4CPedP7CEntity11eWeaponTypei14ePedPieceTypesi
add esp, 020h
test al, al
movsx eax, byte ptr [esi + 0718h]
setne byte ptr [esp + 080h]
imul eax, eax, 01Ch
mov eax, dword ptr [eax + esi*1 + 05A0h]
cmp eax, 9
jne short loc_61cd78
push 09Bh
lea ecx, [esi + 0394h]
call near ptr _ZN23CAEPedWeaponAudioEntity13AddAudioEventEi
loc_61cd78:
mov eax, dword ptr [esp + 070h]
test eax, eax
jne near ptr loc_61ce4a
mov cl, byte ptr [ebp + 024h]
cmp cl, 5
jne short loc_61cdc5
mov al, byte ptr [ebp + 025h]
test al, al
jl short loc_61cdc5
cmp al, 2
jg short loc_61cdc5
push 0
push 0
push 0
push ebx
movsx edx, al
mov eax, dword ptr [edi + edx*4 + 05Ch]
push 03F800000h
push 0
lea ecx, [esi + 0138h]
push eax
call near ptr _ZN17CAEPedAudioEntity13AddAudioEventEiffP9CPhysicalhij
movsx eax, byte ptr [ebp + 025h]
mov edx, dword ptr [edi + eax*4 + 05Ch]
jmp near ptr loc_61ce84
loc_61cdc5:
cmp cl, 7
jne short loc_61ce31
cmp byte ptr [ebp + 025h], 1
jne short loc_61ce31
mov eax, dword ptr ds:[unk_8d2e40]
mov edx, dword ptr [edi + 060h]
push eax
push 0
push 0
push ebx
push 03F800000h
push 0
lea ecx, [esi + 0138h]
push edx
call near ptr _ZN17CAEPedAudioEntity13AddAudioEventEiffP9CPhysicalhij
movsx eax, byte ptr [ebp + 025h]
mov eax, dword ptr [eax*4 + unk_8d2e3c]
test eax, eax
mov dword ptr [esp + 074h], eax
fild dword ptr [esp + 074h]
jge short loc_61ce0e
fadd dword ptr ds:[unk_858c54]
loc_61ce0e:
fmul dword ptr ds:[unk_86d6a8]
call near ptr __ftol2
push eax
movsx eax, byte ptr [ebp + 025h]
mov ecx, dword ptr [edi + eax*4 + 05Ch]
push 0
push 0
push ebx
push 03F800000h
push 0
push ecx
jmp short loc_61ce99
loc_61ce31:
movsx edx, byte ptr [ebp + 025h]
mov eax, dword ptr [edi + edx*4 + 05Ch]
push 0
push 0
push 0
push ebx
push 03F800000h
push 0
push eax
jmp short loc_61ce99
loc_61ce4a:
movsx edx, byte ptr [ebp + 025h]
mov eax, dword ptr [edi + edx*4 + 070h]
push 0
push 0
push 0
push ebx
push 03F800000h
push 0
lea ecx, [esi + 0138h]
push eax
call near ptr _ZN17CAEPedAudioEntity13AddAudioEventEiffP9CPhysicalhij
cmp byte ptr [ebp + 024h], 5
jne short loc_61cea4
mov al, byte ptr [ebp + 025h]
test al, al
jl short loc_61cea4
cmp al, 2
jg short loc_61cea4
movsx eax, al
mov edx, dword ptr [edi + eax*4 + 070h]
loc_61ce84:
mov ecx, dword ptr [eax*4 + unk_8d2e3c]
push ecx
push 0
push 0
push ebx
push 03F800000h
push 0
push edx
loc_61ce99:
lea ecx, [esi + 0138h]
call near ptr _ZN17CAEPedAudioEntity13AddAudioEventEiffP9CPhysicalhij
loc_61cea4:
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_61cec5
push 0
push 0
push 0
push 03F800000h
push 0
push 059h
mov ecx, esi
call near ptr _ZN4CPed3SayEtjfhhh
loc_61cec5:
lea eax, [esp + 01Ch]
push eax
push -1
push 0425C0000h
push esi
lea ecx, [esp + 044h]
mov dword ptr [esp + 02Ch], 0
mov dword ptr [esp + 030h], 0
mov dword ptr [esp + 034h], 0
call near ptr _ZN16CEventSoundQuietC2EP7CEntityfiR7CVector
lea ecx, [esp + 034h]
push 0
push ecx
mov dword ptr [esp + 070h], 0
call near ptr _Z19GetEventGlobalGroupv
mov ecx, eax
call near ptr _ZN11CEventGroup3AddER6CEventb
mov al, byte ptr [ebp + 024h]
cmp al, 8
je short loc_61cf4d
cmp al, 9
je short loc_61cf4d
cmp al, 0Ah
je short loc_61cf4d
cmp al, 0Bh
je short loc_61cf4d
cmp al, 0Ch
je short loc_61cf4d
cmp al, 4
jne short loc_61cf34
cmp byte ptr [ebp + 025h], 4
jne short loc_61cf34
or edi, 0FFFFFFFFh
jmp short loc_61cf52
loc_61cf34:
fld dword ptr [ebx + 0540h]
fld dword ptr ds:[unk_858628]
fsub st(0), st(1)
call near ptr __ftol2
fstp st(0)
mov edi, eax
jmp short loc_61cf52
loc_61cf4d:
mov edi, 064h
loc_61cf52:
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 074h], eax
fild dword ptr [esp + 074h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_858628]
call near ptr __ftol2
cmp eax, edi
jge near ptr loc_61d06d
mov edx, dword ptr [esp + 078h]
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 028h], eax
mov eax, dword ptr [ebx + 014h]
test eax, eax
mov dword ptr [esp + 02Ch], ecx
mov dword ptr [esp + 030h], edx
je short loc_61cfa1
add eax, 030h
jmp short loc_61cfa4
loc_61cfa1:
lea eax, [ebx + 4]
loc_61cfa4:
mov ecx, dword ptr [esi + 014h]
test ecx, ecx
je short loc_61cfb0
lea esi, [ecx + 030h]
jmp short loc_61cfb3
loc_61cfb0:
add esi, 4
loc_61cfb3:
fld dword ptr [esi + 8]
lea ecx, [esp + 010h]
fsub dword ptr [eax + 8]
fld dword ptr [esi + 4]
fsub dword ptr [eax + 4]
fld dword ptr [esi]
fsub dword ptr [eax]
fstp dword ptr [esp + 010h]
fstp dword ptr [esp + 014h]
fstp dword ptr [esp + 018h]
call near ptr _ZN7CVector9NormaliseEv
mov ecx, ebx
call near ptr _ZNK4CPed7IsAliveEv
test al, al
jne short loc_61cffb
mov dword ptr [esp + 010h], 0
mov dword ptr [esp + 014h], 0
mov dword ptr [esp + 018h], 040000000h
loc_61cffb:
mov al, byte ptr [ebp + 024h]
cmp al, 8
mov esi, 8
je short loc_61d017
cmp al, 9
je short loc_61d017
cmp al, 0Ah
je short loc_61d017
cmp al, 0Bh
je short loc_61d017
cmp al, 0Ch
jne short loc_61d051
loc_61d017:
mov ecx, ebx
mov esi, 010h
call near ptr _ZNK4CPed7IsAliveEv
test al, al
je short loc_61d051
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 018h]
loc_61d051:
mov eax, dword ptr [ebx + 012Ch]
push eax
push esi
lea ecx, [esp + 018h]
push ecx
lea edx, [esp + 034h]
push edx
mov ecx, offset g_fx
call near ptr _ZN4Fx_c8AddBloodER7CVectorS1_if
loc_61d06d:
mov al, byte ptr [esp + 080h]
test al, al
lea ecx, [esp + 034h]
mov dword ptr [esp + 068h], 0FFFFFFFFh
je short loc_61d08d
call near ptr _ZN16CEventSoundQuietD2Ev
mov eax, ebx
jmp short loc_61d094
loc_61d08d:
call near ptr _ZN16CEventSoundQuietD2Ev
loc_61d092:
xor eax, eax
loc_61d094:
mov ecx, dword ptr [esp + 060h]
pop edi
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 05Ch
ret 014h
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
