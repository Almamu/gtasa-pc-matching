.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN23CAEPedSpeechAudioEntity10InitialiseEP7CEntity:near
extern _ZN4CPed13SetModelIndexEj:near
extern _ZN4CPedC2Ej:near
extern _ZTV12CCivilianPed:byte
extern _eh_handler_5ddb70:near
public _ZN12CCivilianPedC2E8ePedTypej
.text segment byte public use32 'CODE'
_ZN12CCivilianPedC2E8ePedTypej:
push -1
push offset _eh_handler_5ddb70
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
mov eax, dword ptr [esp + 014h]
push esi
mov esi, ecx
push eax
mov dword ptr [esp + 8], esi
call near ptr _ZN4CPedC2Ej
mov ecx, dword ptr [esp + 01Ch]
push ecx
mov ecx, esi
mov dword ptr [esp + 014h], 0
mov dword ptr [esi], offset _ZTV12CCivilianPed
call near ptr _ZN4CPed13SetModelIndexEj
push esi
lea ecx, [esi + 0294h]
call near ptr _ZN23CAEPedSpeechAudioEntity10InitialiseEP7CEntity
mov ecx, dword ptr [esp + 8]
mov eax, esi
pop esi
mov dword ptr fs:[0], ecx
add esp, 010h
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
