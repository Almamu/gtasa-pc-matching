.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CStreaming18GetDefaultCopModelEv:near
extern _ZN23CAEPedSpeechAudioEntity10InitialiseEP7CEntity:near
extern _ZN4CPed10GiveWeaponE11eWeaponTypejb:near
extern _ZN4CPed13SetModelIndexEj:near
extern _ZN4CPed16SetCurrentWeaponE11eWeaponType:near
extern _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej:near
extern _ZN4CPedC2Ej:near
extern _ZN7CEntity19CleanUpOldReferenceEPPS_:near
extern _ZTV7CCopPed:byte
extern _eh_handler_5ddc60:near
public _ZN7CCopPedC2E8eCopType
public loc_5ddca8
public def_5DDCA1
public loc_5ddcae
public loc_5ddced
public loc_5ddd1b
public loc_5ddd85
public loc_5ddd8f
public loc_5dddcf
public loc_5dde0f
public loc_5dde4f
public jpt_5DDCA1
.text segment byte public use32 'CODE'
_ZN7CCopPedC2E8eCopType:
push -1
push offset _eh_handler_5ddc60
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push ebx
push esi
push edi
mov esi, ecx
push 6
mov dword ptr [esp + 010h], esi
call near ptr _ZN4CPedC2Ej
mov eax, dword ptr [esp + 020h]
xor ebx, ebx
cmp eax, 7
mov dword ptr [esp + 018h], ebx
mov dword ptr [esi], offset _ZTV7CCopPed
mov dword ptr [esi + 07A0h], eax
db 077h,0Ch ; ja 0x5ddcad
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x5dde5c]
dd offset jpt_5DDCA1
loc_5ddca8:
call near ptr _ZN10CStreaming18GetDefaultCopModelEv
def_5DDCA1:
push eax
loc_5ddcae:
mov ecx, esi
call near ptr _ZN4CPed13SetModelIndexEj
push 1
push 03E8h
mov ecx, esi
push 3
call near ptr _ZN4CPed10GiveWeaponE11eWeaponTypejb
push 03E8h
mov ecx, esi
push 016h
call near ptr _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej
mov byte ptr [esi + 0718h], bl
mov dword ptr [esi + 0548h], ebx
mov byte ptr [esi + 0719h], 01Eh
mov byte ptr [esi + 071Ah], 03Ch
loc_5ddced:
mov ecx, dword ptr [esi + 071Ch]
cmp ecx, ebx
lea edi, [esi + 071Ch]
mov byte ptr [esi + 079Ch], bl
mov dword ptr [esi + 074Ch], ebx
mov byte ptr [esi + 079Dh], bl
mov dword ptr [esi + 07A4h], ebx
je short loc_5ddd1b
push edi
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_5ddd1b:
push esi
lea ecx, [esi + 0294h]
mov dword ptr [edi], ebx
call near ptr _ZN23CAEPedSpeechAudioEntity10InitialiseEP7CEntity
mov eax, dword ptr [esi + 047Ch]
mov ecx, dword ptr [esp + 010h]
mov dword ptr [eax + 0C8h], 042700000h
mov dword ptr [eax + 0C4h], 8
mov dword ptr [esi + 07A8h], ebx
xor eax, eax
mov dword ptr [esi + 07ACh], eax
mov dword ptr [esi + 07B0h], eax
mov dword ptr [esi + 07B4h], eax
mov dword ptr [esi + 07B8h], eax
mov dword ptr [esi + 07BCh], eax
mov byte ptr [esi + 07C0h], bl
pop edi
mov eax, esi
pop esi
pop ebx
mov dword ptr fs:[0], ecx
add esp, 010h
ret 4
loc_5ddd85:
push 011Ch
jmp near ptr loc_5ddcae
loc_5ddd8f:
push 011Dh
mov ecx, esi
call near ptr _ZN4CPed13SetModelIndexEj
push 03E8h
push 01Ch
mov ecx, esi
call near ptr _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej
push 01Ch
mov ecx, esi
call near ptr _ZN4CPed16SetCurrentWeaponE11eWeaponType
mov dword ptr [esi + 0548h], 042480000h
mov byte ptr [esi + 0719h], 046h
mov byte ptr [esi + 071Ah], 044h
jmp near ptr loc_5ddced
loc_5dddcf:
push 011Eh
mov ecx, esi
call near ptr _ZN4CPed13SetModelIndexEj
push 03E8h
push 01Dh
mov ecx, esi
call near ptr _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej
push 01Dh
mov ecx, esi
call near ptr _ZN4CPed16SetCurrentWeaponE11eWeaponType
mov dword ptr [esi + 0548h], 042C80000h
mov byte ptr [esi + 0719h], 03Ch
mov byte ptr [esi + 071Ah], 04Ch
jmp near ptr loc_5ddced
loc_5dde0f:
push 011Fh
mov ecx, esi
call near ptr _ZN4CPed13SetModelIndexEj
push 03E8h
push 01Fh
mov ecx, esi
call near ptr _ZN4CPed17GiveDelayedWeaponE11eWeaponTypej
push 01Fh
mov ecx, esi
call near ptr _ZN4CPed16SetCurrentWeaponE11eWeaponType
mov dword ptr [esi + 0548h], 042C80000h
mov byte ptr [esi + 0719h], 050h
mov byte ptr [esi + 071Ah], 054h
jmp near ptr loc_5ddced
loc_5dde4f:
push 011Bh
jmp near ptr loc_5ddcae
db 08Dh,049h,00h ; lea ecx, [ecx]
jpt_5DDCA1:
dd offset loc_5ddca8
dd offset loc_5ddd85
dd offset loc_5ddd8f
dd offset loc_5ddd8f
dd offset loc_5dddcf
dd offset loc_5dde0f
dd offset def_5DDCA1
dd offset loc_5dde4f
nop
nop
nop
nop
.text ends
end
