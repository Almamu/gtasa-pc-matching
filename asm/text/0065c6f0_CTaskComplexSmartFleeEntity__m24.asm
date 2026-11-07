.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih:near
extern _ZN16IKChainManager_c9IsLookingEP4CPed:near
extern _ZN18CInterestingEvents3AddENS_5ETypeEP7CEntity:near
extern aTasksmartfleeen:byte
extern g_InterestingEvents:byte
extern g_ikChainMan:byte
extern sub_65c530:near
public _ZN27CTaskComplexSmartFleeEntity18CreateFirstSubTaskEP4CPed
public loc_65c700
public loc_65c755
public loc_65c757
public loc_65c768
.text segment byte public use32 'CODE'
_ZN27CTaskComplexSmartFleeEntity18CreateFirstSubTaskEP4CPed:
push edi
mov edi, ecx
mov eax, dword ptr [edi + 0Ch]
test eax, eax
jne short loc_65c700
xor eax, eax
pop edi
ret 4
loc_65c700:
push esi
mov esi, dword ptr [esp + 0Ch]
push esi
push 0Dh
mov ecx, offset g_InterestingEvents
call near ptr _ZN18CInterestingEvents3AddENS_5ETypeEP7CEntity
mov eax, dword ptr [esi + 046Ch]
test ah, 1
jne short loc_65c768
push esi
mov ecx, offset g_ikChainMan
call near ptr _ZN16IKChainManager_c9IsLookingEP4CPed
test al, al
jne short loc_65c768
mov eax, dword ptr [edi + 0Ch]
mov cl, byte ptr [eax + 036h]
push 0
push 3
push 01F4h
push 03E800000h
and cl, 7
push 1
cmp cl, 3
push 0
mov ecx, offset g_ikChainMan
jne short loc_65c755
push 5
jmp short loc_65c757
loc_65c755:
push -1
loc_65c757:
push 0BB8h
push eax
push esi
push offset aTasksmartfleeen
call near ptr _ZN16IKChainManager_c6LookAtEPcP4CPedP7CEntityiiP5RwV3dhfiih
loc_65c768:
mov ecx, edi
push 038Eh
call near ptr sub_65c530
pop esi
pop edi
ret 4
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
