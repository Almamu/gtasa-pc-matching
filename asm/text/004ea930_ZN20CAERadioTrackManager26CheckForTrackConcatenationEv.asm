.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AEAudioHardware:byte
extern _ZN15CAEAudioUtility18ResolveProbabilityEf:near
extern _ZN16CAEAudioHardware16GetActiveTrackIDEv:near
extern _ZN20CAERadioTrackManager17ChooseAdvertIndexEa:near
extern _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings:near
extern _sub_4F3330:near
extern dummy_4F3340:near
extern sub_4d8f10:near
extern sub_4f3250:near
extern unk_ba67f8:byte
extern userTracksStuff:byte
public _ZN20CAERadioTrackManager26CheckForTrackConcatenationEv
public loc_4ea97c
public loc_4ea9f8
public loc_4eaa08
public loc_4eaa60
public loc_4eaad5
public loc_4eab14
public loc_4eab37
public loc_4eab4a
public loc_4eab8e
public loc_4eab93
public loc_4eabbc
public loc_4eabdb
public loc_4eabe9
public loc_4eabf0
public loc_4eac26
.text segment byte public use32 'CODE'
_ZN20CAERadioTrackManager26CheckForTrackConcatenationEv:
push ecx
push ebx
push esi
mov esi, ecx
cmp byte ptr [esi + 0E9h], 0Ch
mov bl, 1
push edi
mov byte ptr [esp + 0Eh], bl
jne near ptr loc_4eaa08
mov al, byte ptr [esi + 036Ch]
mov ecx, offset userTracksStuff
mov byte ptr [esp + 0Fh], al
call near ptr _sub_4F3330
mov cl, byte ptr [esp + 0Fh]
db 03Ah,0C8h ; cmp cl, al
je near ptr loc_4eaa08
cmp cl, 2
je short loc_4ea97c
mov ecx, offset userTracksStuff
call near ptr _sub_4F3330
cmp al, 2
jne short loc_4ea9f8
loc_4ea97c:
cmp dword ptr [esi + 0E0h], -4
je short loc_4ea9f8
mov ecx, dword ptr [esi + 0C4h]
push ecx
mov ecx, offset userTracksStuff
call near ptr dummy_4F3340
mov ecx, offset userTracksStuff
call near ptr sub_4f3250
mov dword ptr [esi + 0C8h], eax
mov byte ptr [esi + 0F1h], 7
mov dl, byte ptr [esi + 0C8h]
mov byte ptr [esi + 0F8h], dl
cmp byte ptr [esi + 0F1h], 7
sete al
mov bl, 2
mov byte ptr [esp + 0Eh], bl
push eax
cmp byte ptr [esi + 0F0h], 7
mov eax, dword ptr [esi + 0C8h]
sete cl
xor edx, edx
mov dl, byte ptr [esi + 0E8h]
push ecx
mov ecx, dword ptr [esi + 0C4h]
push edx
push 0
push eax
push ecx
mov ecx, offset AEAudioHardware
call near ptr sub_4d8f10
loc_4ea9f8:
mov ecx, offset userTracksStuff
call near ptr _sub_4F3330
mov byte ptr [esi + 036Ch], al
loc_4eaa08:
mov edi, dword ptr [esi + 0C8h]
mov ecx, offset AEAudioHardware
call near ptr _ZN16CAEAudioHardware16GetActiveTrackIDEv
cmp eax, edi
jne near ptr loc_4eac26
test edi, edi
jl near ptr loc_4eac26
mov edx, dword ptr [esi + 0C4h]
mov cl, byte ptr [esi + 0F0h]
lea edi, [esi + 0C4h]
lea eax, [esi + 0F0h]
mov dword ptr [esi + 0DCh], edx
mov dl, byte ptr [esi + 0F7h]
push ebp
mov byte ptr [esi + 0F6h], cl
mov byte ptr [esi + 0FDh], dl
mov ecx, edi
mov ebp, 4
loc_4eaa60:
mov edx, dword ptr [ecx + 4]
mov dword ptr [ecx], edx
mov dl, byte ptr [eax + 1]
mov byte ptr [eax], dl
mov dl, byte ptr [eax + 8]
add ecx, 4
mov byte ptr [eax + 7], dl
inc eax
dec ebp
jne short loc_4eaa60
mov ecx, dword ptr [esi + 0C8h]
or eax, 0FFFFFFFFh
cmp ecx, eax
mov dword ptr [esi + 0D4h], eax
mov byte ptr [esi + 0F4h], 6
mov byte ptr [esi + 0FBh], al
jne near ptr loc_4eabf0
mov al, byte ptr [esi + 0E9h]
cmp al, 0Ch
jne short loc_4eab14
mov al, byte ptr ds:[unk_ba67f8]
test al, al
jne short loc_4eaad5
push 03E2E147Bh
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
add esp, 4
test al, al
je short loc_4eaad5
push 0Ch
mov ecx, esi
movsx ebp, bl
call near ptr _ZN20CAERadioTrackManager17ChooseAdvertIndexEa
mov dword ptr [edi + ebp*4], eax
mov byte ptr [edi + ebp*1 + 02Ch], 1
inc bl
loc_4eaad5:
mov ecx, offset userTracksStuff
movsx ebp, bl
call near ptr sub_4f3250
mov dword ptr [edi + ebp*4], eax
mov byte ptr [edi + ebp*1 + 02Ch], 7
mov al, byte ptr [edi + ebp*4]
inc bl
mov byte ptr [edi + ebp*1 + 033h], al
mov ecx, offset userTracksStuff
movsx ebp, bl
call near ptr sub_4f3250
mov dword ptr [edi + ebp*4], eax
mov byte ptr [edi + ebp*1 + 02Ch], 7
mov cl, byte ptr [edi + ebp*4]
mov byte ptr [edi + ebp*1 + 033h], cl
jmp near ptr loc_4eabf0
loc_4eab14:
mov cl, byte ptr [esi + 0F0h]
cmp cl, 3
je short loc_4eab37
cmp cl, 4
je short loc_4eab37
cmp cl, 5
je short loc_4eab37
push edi
push 3
lea edx, [esp + 01Ah]
push edx
push eax
jmp near ptr loc_4eabe9
loc_4eab37:
test al, al
jne short loc_4eab4a
push edi
push 2
lea eax, [esp + 01Ah]
push eax
push 0
jmp near ptr loc_4eabe9
loc_4eab4a:
movsx ecx, al
cmp byte ptr [ecx + esi*1 + 8], 2
jge short loc_4eab93
push 03F000000h
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
add esp, 4
test al, al
je short loc_4eab93
push 03F000000h
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
add esp, 4
test al, al
je short loc_4eab8e
xor eax, eax
mov al, byte ptr [esi + 0E9h]
push edi
push 0
lea edx, [esp + 01Ah]
push edx
mov ecx, esi
push eax
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
loc_4eab8e:
push edi
push 3
jmp short loc_4eabdb
loc_4eab93:
push 03F000000h
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
add esp, 4
test al, al
je short loc_4eabbc
xor ecx, ecx
mov cl, byte ptr [esi + 0E9h]
push edi
push 0
lea eax, [esp + 01Ah]
push eax
push ecx
mov ecx, esi
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
loc_4eabbc:
xor eax, eax
mov al, byte ptr [esi + 0E9h]
push edi
push 2
lea edx, [esp + 01Ah]
push edx
mov ecx, esi
push eax
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
test al, al
jne short loc_4eabf0
push edi
push 1
loc_4eabdb:
xor edx, edx
mov dl, byte ptr [esi + 0E9h]
lea ecx, [esp + 01Ah]
push ecx
push edx
loc_4eabe9:
mov ecx, esi
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
loc_4eabf0:
cmp byte ptr [esi + 0F1h], 7
sete al
push eax
cmp byte ptr [esi + 0F0h], 7
mov eax, dword ptr [esi + 0C8h]
sete cl
xor edx, edx
mov dl, byte ptr [esi + 0E8h]
push ecx
mov ecx, dword ptr [edi]
push edx
push 0
push eax
push ecx
mov ecx, offset AEAudioHardware
call near ptr sub_4d8f10
pop ebp
loc_4eac26:
pop edi
pop esi
pop ebx
pop ecx
ret
db 090h,090h,090h,090h,090h
.text ends
end
