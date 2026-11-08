.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AEAudioHardware:byte
extern AudioEngine:byte
extern CPad__UserTrackSkipButtonJustPressed:near
extern _ZN12CAudioEngine21IsAmbienceTrackActiveEv:near
extern _ZN12CAudioEngine24ReportFrontendAudioEventEiff:near
extern _ZN16CAEAudioHardware14SetBassSettingEaf:near
extern _ZN16CAEAudioHardware16GetActiveTrackIDEv:near
extern _ZN16CAEAudioHardware16GetTrackPlayTimeEv:near
extern _ZN16CAEAudioHardware7ServiceEv:near
extern _ZN20CAERadioTrackManager10StartRadioEaafh:near
extern _ZN20CAERadioTrackManager13CheckForPauseEv:near
extern _ZN20CAERadioTrackManager17ChooseAdvertIndexEa:near
extern _ZN20CAERadioTrackManager18StartTrackPlaybackEv:near
extern _ZN20CAERadioTrackManager18UpdateRadioVolumesEv:near
extern _ZN20CAERadioTrackManager20IsVehicleRadioActiveEv:near
extern _ZN20CAERadioTrackManager21CheckForStationRetuneEv:near
extern _ZN20CAERadioTrackManager26CheckForTrackConcatenationEv:near
extern _ZN20CAERadioTrackManager27AddMusicTrackIndexToHistoryEaa:near
extern _ZN20CAERadioTrackManager27CheckForMissionStatsChangesEv:near
extern _ZN20CAERadioTrackManager9StopRadioEP21tVehicleAudioSettingsh:near
extern _ZN21CAEVehicleAudioEntity43StaticGetPlayerVehicleAudioSettingsForRadioEv:near
extern _ZN4CPad6GetPadEi:near
extern _ZN6CTimer11m_CodePauseE:byte
extern _ZN6CTimer11m_UserPauseE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CTimer31m_snTimeInMillisecondsPauseModeE:byte
extern _sub_4F3330:near
extern dummy_4D8F50:near
extern dummy_4D8F70:near
extern dummy_4D8F90:near
extern sub_4d8f10:near
extern sub_4e9720:near
extern sub_4e9760:near
extern sub_4e97b0:near
extern sub_4eb890:near
extern sub_4f3250:near
extern unk_8cba68:byte
extern userTracksStuff:byte
public _ZN20CAERadioTrackManager7ServiceEi
public loc_4eb9fb
public loc_4eba02
public loc_4eba45
public loc_4eba78
public loc_4eba7c
public loc_4eba80
public loc_4eba81
public loc_4eba98
public loc_4ebaac
public loc_4ebac5
public loc_4ebace
public loc_4ebb22
public loc_4ebb73
public loc_4ebba1
public loc_4ebbe6
public loc_4ebc60
public loc_4ebca6
public loc_4ebcad
public loc_4ebcee
public loc_4ebd05
public loc_4ebd1c
public loc_4ebd35
public loc_4ebd52
public loc_4ebd8d
public loc_4ebda4
public loc_4ebdbb
public loc_4ebdd4
public loc_4ebdec
public loc_4ebe14
public loc_4ebe34
public loc_4ebe4e
public loc_4ebe6c
public loc_4ebe8e
public loc_4ebebb
public loc_4ebec7
public loc_4ebed9
public loc_4ebef3
public loc_4ebf02
public loc_4ebf09
public loc_4ebf10
.text segment byte public use32 'CODE'
_ZN20CAERadioTrackManager7ServiceEi:
push ebp
mov ebp, ecx
mov eax, dword ptr [ebp + 0E0h]
mov ecx, dword ptr [esp + 8]
mov dword ptr [ebp + 0E0h], ecx
push esi
mov ecx, offset AEAudioHardware
mov dword ptr ds:[unk_8cba68], eax
call near ptr dummy_4D8F70
mov ecx, offset AEAudioHardware
mov dword ptr [ebp + 0E4h], eax
call near ptr dummy_4D8F90
mov dword ptr [ebp + 0D8h], eax
mov al, byte ptr ds:[_ZN6CTimer11m_UserPauseE]
test al, al
jne short loc_4eb9fb
mov al, byte ptr ds:[_ZN6CTimer11m_CodePauseE]
test al, al
jne short loc_4eb9fb
mov ecx, ebp
call near ptr _ZN20CAERadioTrackManager27CheckForMissionStatsChangesEv
mov ecx, ebp
call near ptr _ZN20CAERadioTrackManager21CheckForStationRetuneEv
jmp short loc_4eba02
loc_4eb9fb:
mov ecx, ebp
call near ptr sub_4eb890
loc_4eba02:
cmp byte ptr [ebp], 0
je short loc_4eba81
cmp dword ptr [ebp + 068h], 7
jne short loc_4eba81
cmp byte ptr [ebp + 0ADh], 0Dh
push edi
jne short loc_4eba45
lea esi, [ebp + 088h]
lea edi, [ebp + 0C4h]
mov ecx, 0Fh
rep movsd
call near ptr _ZN21CAEVehicleAudioEntity43StaticGetPlayerVehicleAudioSettingsForRadioEv
test eax, eax
je short loc_4eba7c
mov al, byte ptr [eax + 01Bh]
test al, al
je short loc_4eba78
cmp al, 3
je short loc_4eba78
cmp al, 2
jne short loc_4eba7c
jmp short loc_4eba78
loc_4eba45:
mov ecx, offset AudioEngine
call near ptr _ZN12CAudioEngine21IsAmbienceTrackActiveEv
test al, al
jne short loc_4eba80
lea esi, [ebp + 088h]
lea edi, [ebp + 0C4h]
mov ecx, 0Fh
rep movsd
mov ecx, ebp
mov dword ptr [ebp + 068h], 0
call near ptr _ZN20CAERadioTrackManager20IsVehicleRadioActiveEv
test al, al
je short loc_4eba7c
loc_4eba78:
mov byte ptr [ebp + 1], 1
loc_4eba7c:
mov byte ptr [ebp], 0
loc_4eba80:
pop edi
loc_4eba81:
mov eax, dword ptr [ebp + 068h]
mov esi, 6
cmp eax, esi
db 0Fh,087h,078h,04h,00h,00h ; ja 0x4ebf09
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x4ebf10]
dd offset loc_4ebf10
loc_4eba98:
mov eax, dword ptr [ebp + 0E0h]
test eax, eax
jge short loc_4ebaac
mov dword ptr [ebp + 0E0h], 0
loc_4ebaac:
mov al, byte ptr [ebp + 4]
test al, al
je short loc_4ebac5
mov edx, dword ptr [ebp + 0ECh]
xor eax, eax
mov al, byte ptr [ebp + 0EAh]
push edx
push eax
jmp short loc_4ebace
loc_4ebac5:
mov ecx, dword ptr [ebp + 0ECh]
push ecx
push 0
loc_4ebace:
mov ecx, offset AEAudioHardware
call near ptr _ZN16CAEAudioHardware14SetBassSettingEaf
cmp byte ptr [ebp + 0F1h], 7
sete dl
push edx
cmp byte ptr [ebp + 0F0h], 7
mov edx, dword ptr [ebp + 0E0h]
sete al
xor ecx, ecx
mov cl, byte ptr [ebp + 0E8h]
push eax
mov eax, dword ptr [ebp + 0C8h]
push ecx
mov ecx, dword ptr [ebp + 0C4h]
push edx
push eax
push ecx
mov ecx, offset AEAudioHardware
call near ptr sub_4d8f10
pop esi
mov dword ptr [ebp + 068h], 1
pop ebp
ret 4
loc_4ebb22:
mov eax, dword ptr [ebp + 0E0h]
cmp eax, -2
jne short loc_4ebb73
push 03F800000h
push 0
push 023h
mov ecx, offset AudioEngine
call near ptr _ZN12CAudioEngine24ReportFrontendAudioEventEiff
mov ecx, ebp
call near ptr _ZN20CAERadioTrackManager18StartTrackPlaybackEv
movsx eax, byte ptr [ebp + 0E9h]
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
imul eax, eax, 02Ch
mov dword ptr [ebp + 060h], edx
mov ecx, dword ptr ds:[_ZN6CTimer31m_snTimeInMillisecondsPauseModeE]
mov dword ptr [eax + ebp*1 + 010Ch], ecx
pop esi
mov dword ptr [ebp + 068h], 2
pop ebp
ret 4
loc_4ebb73:
cmp eax, -8
jne near ptr loc_4ebf09
mov eax, dword ptr [ebp + 0D8h]
mov ecx, dword ptr [ebp + 0C8h]
cmp eax, ecx
je short loc_4ebba1
cmp eax, dword ptr [ebp + 0C4h]
jne near ptr loc_4ebf09
cmp ecx, -1
jne near ptr loc_4ebf09
loc_4ebba1:
push 0Ch
mov ecx, ebp
call near ptr _ZN20CAERadioTrackManager17ChooseAdvertIndexEa
mov dword ptr [ebp + 0C4h], eax
mov ecx, offset userTracksStuff
mov byte ptr [ebp + 0F0h], 1
call near ptr sub_4f3250
mov dword ptr [ebp + 0C8h], eax
mov byte ptr [ebp + 0F1h], 7
mov dl, byte ptr [ebp + 0C8h]
mov byte ptr [ebp + 0F8h], dl
pop esi
mov dword ptr [ebp + 068h], 0
pop ebp
ret 4
loc_4ebbe6:
cmp byte ptr [ebp + 0E9h], 0Ch
jne near ptr loc_4ebcad
cmp dword ptr [ebp + 0E0h], -6
jne near ptr loc_4ebcad
mov ecx, offset AEAudioHardware
call near ptr _ZN16CAEAudioHardware16GetActiveTrackIDEv
cmp eax, dword ptr [ebp + 0C4h]
jne short loc_4ebc60
mov eax, dword ptr [ebp + 0C8h]
cmp eax, -1
je short loc_4ebc60
mov cl, byte ptr [ebp + 0F8h]
mov dword ptr [ebp + 0C4h], eax
mov al, byte ptr [ebp + 0F1h]
mov byte ptr [ebp + 0F7h], cl
mov ecx, offset userTracksStuff
mov byte ptr [ebp + 0F0h], al
call near ptr sub_4f3250
mov dword ptr [ebp + 0C8h], eax
mov byte ptr [ebp + 0F1h], 7
mov dl, byte ptr [ebp + 0C8h]
mov byte ptr [ebp + 0F8h], dl
jmp short loc_4ebca6
loc_4ebc60:
mov ecx, offset userTracksStuff
call near ptr sub_4f3250
mov dword ptr [ebp + 0C4h], eax
mov byte ptr [ebp + 0F0h], 7
mov al, byte ptr [ebp + 0C4h]
mov ecx, offset userTracksStuff
mov byte ptr [ebp + 0F7h], al
call near ptr sub_4f3250
mov dword ptr [ebp + 0C8h], eax
mov byte ptr [ebp + 0F1h], 7
mov cl, byte ptr [ebp + 0C8h]
mov byte ptr [ebp + 0F8h], cl
loc_4ebca6:
mov dword ptr [ebp + 068h], 0
loc_4ebcad:
mov ecx, dword ptr [ebp + 0C4h]
mov eax, dword ptr [ebp + 0D8h]
cmp ecx, eax
jne near ptr loc_4ebd52
mov al, byte ptr [ebp + 0F0h]
cmp al, 3
je short loc_4ebd1c
cmp al, 4
je short loc_4ebd1c
cmp al, 5
je short loc_4ebd1c
cmp al, 7
je short loc_4ebd1c
test al, al
jne short loc_4ebcee
xor edx, edx
mov dl, byte ptr [ebp + 0E9h]
push ecx
mov ecx, ebp
push edx
call near ptr sub_4e9720
jmp short loc_4ebd35
loc_4ebcee:
cmp al, 1
jne short loc_4ebd05
xor eax, eax
mov al, byte ptr [ebp + 0E9h]
push ecx
mov ecx, ebp
push eax
call near ptr sub_4e9760
jmp short loc_4ebd35
loc_4ebd05:
cmp al, 2
jne short loc_4ebd35
push ecx
xor ecx, ecx
mov cl, byte ptr [ebp + 0E9h]
push ecx
mov ecx, ebp
call near ptr sub_4e97b0
jmp short loc_4ebd35
loc_4ebd1c:
xor edx, edx
mov dl, byte ptr [ebp + 0F7h]
xor eax, eax
mov al, byte ptr [ebp + 0E9h]
mov ecx, ebp
push edx
push eax
call near ptr _ZN20CAERadioTrackManager27AddMusicTrackIndexToHistoryEaa
loc_4ebd35:
mov cl, byte ptr [ebp + 0F0h]
mov dl, byte ptr [ebp + 0F7h]
mov byte ptr [ebp + 0F5h], cl
mov byte ptr [ebp + 0FCh], dl
jmp near ptr loc_4ebdec
loc_4ebd52:
mov ecx, dword ptr [ebp + 0DCh]
cmp ecx, eax
jne near ptr loc_4ebdec
mov al, byte ptr [ebp + 0F6h]
cmp al, 3
je short loc_4ebdbb
cmp al, 4
je short loc_4ebdbb
cmp al, 5
je short loc_4ebdbb
cmp al, 7
je short loc_4ebdbb
test al, al
jne short loc_4ebd8d
xor eax, eax
mov al, byte ptr [ebp + 0E9h]
push ecx
mov ecx, ebp
push eax
call near ptr sub_4e9720
jmp short loc_4ebdd4
loc_4ebd8d:
cmp al, 1
jne short loc_4ebda4
push ecx
xor ecx, ecx
mov cl, byte ptr [ebp + 0E9h]
push ecx
mov ecx, ebp
call near ptr sub_4e9760
jmp short loc_4ebdd4
loc_4ebda4:
cmp al, 2
jne short loc_4ebdd4
xor edx, edx
mov dl, byte ptr [ebp + 0E9h]
push ecx
mov ecx, ebp
push edx
call near ptr sub_4e97b0
jmp short loc_4ebdd4
loc_4ebdbb:
xor eax, eax
mov al, byte ptr [ebp + 0FDh]
xor ecx, ecx
mov cl, byte ptr [ebp + 0E9h]
push eax
push ecx
mov ecx, ebp
call near ptr _ZN20CAERadioTrackManager27AddMusicTrackIndexToHistoryEaa
loc_4ebdd4:
mov dl, byte ptr [ebp + 0F6h]
mov al, byte ptr [ebp + 0FDh]
mov byte ptr [ebp + 0F5h], dl
mov byte ptr [ebp + 0FCh], al
loc_4ebdec:
cmp byte ptr [ebp + 0E9h], 0Ch
jne near ptr loc_4ebe8e
cmp byte ptr [ebp + 0F0h], 7
je short loc_4ebe14
mov ecx, offset userTracksStuff
call near ptr _sub_4F3330
test al, al
jne near ptr loc_4ebe8e
loc_4ebe14:
push 0
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr CPad__UserTrackSkipButtonJustPressed
test al, al
je short loc_4ebe8e
push 1
push 0
mov ecx, ebp
call near ptr _ZN20CAERadioTrackManager9StopRadioEP21tVehicleAudioSettingsh
loc_4ebe34:
cmp dword ptr [ebp + 068h], 7
jne short loc_4ebe4e
cmp byte ptr [ebp], 0
jne short loc_4ebe4e
mov eax, dword ptr [ebp + 06Ch]
test eax, eax
jne short loc_4ebe4e
mov eax, dword ptr [ebp + 070h]
test eax, eax
je short loc_4ebe6c
loc_4ebe4e:
mov ecx, offset AEAudioHardware
call near ptr _ZN16CAEAudioHardware16GetTrackPlayTimeEv
push eax
mov ecx, ebp
db 0E8h,040h,0FBh,0FFh,0FFh ; call 0x4eb9a0
mov ecx, offset AEAudioHardware
call near ptr _ZN16CAEAudioHardware7ServiceEv
jmp short loc_4ebe34
loc_4ebe6c:
mov ecx, dword ptr [ebp + 0ECh]
xor edx, edx
mov dl, byte ptr [ebp + 0EAh]
xor eax, eax
mov al, byte ptr [ebp + 0E9h]
push 1
push ecx
mov ecx, ebp
push edx
push eax
call near ptr _ZN20CAERadioTrackManager10StartRadioEaafh
loc_4ebe8e:
mov ecx, ebp
call near ptr _ZN20CAERadioTrackManager13CheckForPauseEv
mov ecx, ebp
call near ptr _ZN20CAERadioTrackManager18UpdateRadioVolumesEv
mov ecx, ebp
call near ptr _ZN20CAERadioTrackManager26CheckForTrackConcatenationEv
push 03F800000h
push 0
push 023h
mov ecx, offset AudioEngine
call near ptr _ZN12CAudioEngine24ReportFrontendAudioEventEiff
pop esi
pop ebp
ret 4
loc_4ebebb:
pop esi
mov dword ptr [ebp + 068h], 5
pop ebp
ret 4
loc_4ebec7:
mov ecx, offset AEAudioHardware
call near ptr dummy_4D8F50
mov dword ptr [ebp + 068h], esi
pop esi
pop ebp
ret 4
loc_4ebed9:
mov eax, dword ptr [ebp + 0E0h]
cmp eax, -6
je short loc_4ebf02
cmp eax, -8
je short loc_4ebf02
cmp eax, -7
je short loc_4ebef3
cmp eax, -2
jne short loc_4ebf09
loc_4ebef3:
mov ecx, offset AEAudioHardware
call near ptr dummy_4D8F50
pop esi
pop ebp
ret 4
loc_4ebf02:
mov dword ptr [ebp + 068h], 7
loc_4ebf09:
pop esi
pop ebp
ret 4
mov edi, edi
loc_4ebf10:
dd offset loc_4eba98
dd offset loc_4ebb22
dd offset loc_4ebbe6
dd offset loc_4ebec7
dd offset loc_4ebebb
dd offset loc_4ebec7
dd offset loc_4ebed9
nop
nop
nop
nop
.text ends
end
