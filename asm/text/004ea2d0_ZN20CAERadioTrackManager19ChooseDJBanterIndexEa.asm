.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CGameLogic17LaRiotsActiveHereEv:near
extern _ZN15CAEAudioUtility18ResolveProbabilityEf:near
extern _ZN20CAERadioTrackManager23m_nDJBanterIndexHistoryE:byte
extern _ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE:byte
extern _ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE:byte
extern _ZN20CAERadioTrackManager27ChooseDJBanterIndexFromListEaPA2_i:near
extern _ZN5CGame8currAreaE:byte
extern _ZN6CClock18ms_nGameClockHoursE:byte
extern _ZN8CWeather15ForecastWeatherEii:near
extern gRadioDJBanterGN:byte
extern gRadioDJBanterTN:byte
extern unk_8c8bf0:byte
extern unk_8c8c50:byte
extern unk_8c8c54:byte
extern unk_8c8d70:byte
extern unk_8c8dd0:byte
extern unk_8c8e90:byte
extern unk_8c8ef0:byte
extern unk_8c8f50:byte
extern unk_8cb280:byte
public _ZN20CAERadioTrackManager19ChooseDJBanterIndexEa
public loc_4ea30a
public loc_4ea32f
public loc_4ea343
public loc_4ea34f
public loc_4ea357
public loc_4ea35c
public loc_4ea370
public loc_4ea37d
public loc_4ea386
public loc_4ea3ab
public loc_4ea3bd
public loc_4ea46d
public loc_4ea494
public loc_4ea4c1
public loc_4ea4dc
public loc_4ea4ec
public loc_4ea513
public loc_4ea53a
public loc_4ea544
public loc_4ea55f
public loc_4ea56b
public loc_4ea582
public loc_4ea584
.text segment byte public use32 'CODE'
_ZN20CAERadioTrackManager19ChooseDJBanterIndexEa:
movsx eax, byte ptr ds:[_ZN20CAERadioTrackManager25m_nSpecialDJBanterPendingE]
push ebx
push esi
or esi, 0FFFFFFFFh
sub eax, 0
push edi
mov edi, ecx
je short loc_4ea343
dec eax
je short loc_4ea30a
dec eax
jne near ptr loc_4ea37d
movsx eax, byte ptr [esp + 010h]
movsx edx, byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE]
mov ecx, eax
imul ecx, ecx, 016h
add ecx, edx
mov esi, dword ptr [ecx*4 + unk_8cb280]
jmp short loc_4ea34f
loc_4ea30a:
mov cl, byte ptr ds:[_ZN20CAERadioTrackManager23m_nSpecialDJBanterIndexE]
test cl, cl
je short loc_4ea32f
cmp cl, 1
jne short loc_4ea386
movsx eax, byte ptr [esp + 010h]
shl eax, 3
mov edx, dword ptr [eax + unk_8c8c50]
cmp edx, dword ptr [eax + unk_8c8c54]
je short loc_4ea386
loc_4ea32f:
movsx eax, byte ptr [esp + 010h]
movsx ecx, cl
lea edx, [ecx + eax*2]
mov esi, dword ptr [edx*4 + unk_8c8c50]
jmp short loc_4ea34f
loc_4ea343:
movsx eax, byte ptr [esp + 010h]
mov esi, dword ptr [eax*8 + unk_8c8bf0]
loc_4ea34f:
cmp esi, 0782h
jne short loc_4ea35c
loc_4ea357:
or esi, 0FFFFFFFFh
jmp short loc_4ea386
loc_4ea35c:
test esi, esi
jl short loc_4ea37d
imul eax, eax, 03Ch
xor ecx, ecx
add eax, offset _ZN20CAERadioTrackManager23m_nDJBanterIndexHistoryE
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_4ea370:
cmp esi, dword ptr [eax]
je short loc_4ea357
inc ecx
add eax, 4
cmp ecx, 0Fh
jl short loc_4ea370
loc_4ea37d:
cmp esi, -1
jne near ptr loc_4ea582
loc_4ea386:
mov al, byte ptr [esp + 010h]
test al, al
jne short loc_4ea3bd
call near ptr _ZN10CGameLogic17LaRiotsActiveHereEv
test al, al
mov ecx, edi
je short loc_4ea3ab
push offset gRadioDJBanterTN
push 0
call near ptr _ZN20CAERadioTrackManager27ChooseDJBanterIndexFromListEaPA2_i
pop edi
pop esi
pop ebx
ret 4
loc_4ea3ab:
push offset gRadioDJBanterGN
push 0
call near ptr _ZN20CAERadioTrackManager27ChooseDJBanterIndexFromListEaPA2_i
pop edi
pop esi
pop ebx
ret 4
loc_4ea3bd:
push 03F19999Ah
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
add esp, 4
test al, al
je near ptr loc_4ea582
mov eax, dword ptr ds:[_ZN5CGame8currAreaE]
test eax, eax
jne near ptr loc_4ea582
mov bl, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
push 3
push 010h
call near ptr _ZN8CWeather15ForecastWeatherEii
add esp, 8
test al, al
jne near ptr loc_4ea4c1
push 3
push 8
call near ptr _ZN8CWeather15ForecastWeatherEii
add esp, 8
test al, al
jne near ptr loc_4ea4c1
push 3
push 0
call near ptr _ZN8CWeather15ForecastWeatherEii
add esp, 8
test al, al
jne short loc_4ea46d
push 3
push 2
call near ptr _ZN8CWeather15ForecastWeatherEii
add esp, 8
test al, al
jne short loc_4ea46d
push 3
push 0Dh
call near ptr _ZN8CWeather15ForecastWeatherEii
add esp, 8
test al, al
jne short loc_4ea46d
push 3
push 6
call near ptr _ZN8CWeather15ForecastWeatherEii
add esp, 8
test al, al
jne short loc_4ea46d
push 3
push 0Bh
call near ptr _ZN8CWeather15ForecastWeatherEii
add esp, 8
test al, al
jne short loc_4ea46d
push 3
push 011h
call near ptr _ZN8CWeather15ForecastWeatherEii
add esp, 8
test al, al
je short loc_4ea494
loc_4ea46d:
cmp bl, 8
jb short loc_4ea494
cmp bl, 6
jae short loc_4ea494
push 03F000000h
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
add esp, 4
test al, al
je short loc_4ea4ec
mov eax, dword ptr [esp + 010h]
push offset unk_8c8ef0
push eax
jmp short loc_4ea4dc
loc_4ea494:
push 3
push 9
call near ptr _ZN8CWeather15ForecastWeatherEii
add esp, 8
test al, al
je short loc_4ea4ec
push 03F000000h
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
add esp, 4
test al, al
je short loc_4ea4ec
mov ecx, dword ptr [esp + 010h]
push offset unk_8c8f50
push ecx
jmp short loc_4ea4dc
loc_4ea4c1:
push 03F000000h
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
add esp, 4
test al, al
je short loc_4ea4ec
mov edx, dword ptr [esp + 010h]
push offset unk_8c8e90
push edx
loc_4ea4dc:
mov ecx, edi
call near ptr _ZN20CAERadioTrackManager27ChooseDJBanterIndexFromListEaPA2_i
cmp eax, -1
jne near ptr loc_4ea584
loc_4ea4ec:
cmp bl, 6
jb short loc_4ea513
cmp bl, 9
jae short loc_4ea513
push 03E99999Ah
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
add esp, 4
test al, al
je short loc_4ea56b
mov eax, dword ptr [esp + 010h]
push offset unk_8c8dd0
push eax
jmp short loc_4ea55f
loc_4ea513:
cmp bl, 012h
jb short loc_4ea53a
cmp bl, 015h
jae short loc_4ea53a
push 03E99999Ah
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
add esp, 4
test al, al
je short loc_4ea56b
mov ecx, dword ptr [esp + 010h]
push offset unk_8c8d70
push ecx
jmp short loc_4ea55f
loc_4ea53a:
cmp bl, 016h
jae short loc_4ea544
cmp bl, 3
jae short loc_4ea56b
loc_4ea544:
push 03E99999Ah
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
add esp, 4
test al, al
je short loc_4ea56b
mov edx, dword ptr [esp + 010h]
push offset gRadioDJBanterTN
push edx
loc_4ea55f:
mov ecx, edi
call near ptr _ZN20CAERadioTrackManager27ChooseDJBanterIndexFromListEaPA2_i
cmp eax, -1
jne short loc_4ea584
loc_4ea56b:
mov eax, dword ptr [esp + 010h]
push offset gRadioDJBanterGN
push eax
mov ecx, edi
call near ptr _ZN20CAERadioTrackManager27ChooseDJBanterIndexFromListEaPA2_i
pop edi
pop esi
pop ebx
ret 4
loc_4ea582:
mov eax, esi
loc_4ea584:
pop edi
pop esi
pop ebx
ret 4
db 090h,090h,090h,090h,090h,090h
.text ends
end
