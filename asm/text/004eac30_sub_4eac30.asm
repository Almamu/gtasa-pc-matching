.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN15CAEAudioUtility18ResolveProbabilityEf:near
extern _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings:near
extern _ZN20CAERadioTrackManager27AddMusicTrackIndexToHistoryEaa:near
extern _ZN6CClock17ms_nGameClockDaysE:byte
extern _ZN6CClock18ms_nGameClockHoursE:byte
extern _ZN6CClock19ms_nGameClockMonthsE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CClock11daysInMonthE:byte
extern sub_4f3250:near
extern unk_ba67f8:byte
extern userTracksStuff:byte
public sub_4eac30
public loc_4eac87
public loc_4eac93
public loc_4eacb0
public loc_4eacca
public loc_4eace6
public loc_4ead00
public loc_4ead31
public loc_4ead96
public loc_4eadaf
public loc_4eadc9
public loc_4eadee
public loc_4eae2b
public loc_4eae44
public loc_4eae80
public loc_4eaea1
public loc_4eaed5
public loc_4eaef1
public loc_4eaf17
public loc_4eaf35
public loc_4eaf80
public loc_4eafa0
public loc_4eafc6
public loc_4eafce
public loc_4eaffa
public loc_4eb030
public loc_4eb084
public loc_4eb0b8
public loc_4eb0ea
public loc_4eb0ef
public loc_4eb10b
public loc_4eb122
public loc_4eb128
public loc_4eb12f
public loc_4eb139
public loc_4eb13f
public loc_4eb14b
public loc_4eb158
.text segment byte public use32 'CODE'
sub_4eac30:
sub esp, 010h
push ebx
mov ebx, dword ptr [esp + 018h]
push ebp
movsx eax, bl
mov ebp, eax
imul ebp, ebp, 02Ch
push esi
mov esi, ecx
mov cl, byte ptr [esi + ebp*1 + 0128h]
test cl, cl
push edi
mov byte ptr [esp + 013h], 0
mov dword ptr [esp + 014h], 0
mov dword ptr [esp + 01Ch], ebp
jl short loc_4eacb0
mov dl, byte ptr [esi + ebp*1 + 0127h]
test dl, dl
jl short loc_4eacb0
movzx edi, byte ptr ds:[_ZN6CClock17ms_nGameClockDaysE]
movsx edx, dl
sub edi, edx
jns short loc_4eac93
mov dl, byte ptr ds:[_ZN6CClock19ms_nGameClockMonthsE]
dec dl
jns short loc_4eac87
add dl, 0Ch
loc_4eac87:
movsx edx, dl
movzx edx, byte ptr [edx + _ZN6CClock11daysInMonthE]
add edi, edx
loc_4eac93:
movsx ecx, cl
lea edx, [edi + edi*2]
shl edx, 3
sub edx, ecx
movzx ecx, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
add edx, ecx
cmp edx, 5
db 0Fh,08Fh,09Bh,04h,00h,00h ; jg 0x4eb14b
loc_4eacb0:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub ecx, dword ptr [esi + ebp*1 + 0110h]
cmp ecx, 01B58h
jg short loc_4eacca
mov ecx, 01B58h
loc_4eacca:
mov dl, byte ptr [esp + 028h]
test dl, dl
mov dword ptr [esp + 024h], ecx
je short loc_4eace6
mov edx, dword ptr [esi + ebp*1 + 0100h]
inc edx
cmp ecx, edx
jg short loc_4eace6
mov dword ptr [esp + 024h], edx
loc_4eace6:
lea edi, [esi + 088h]
lea ecx, [esi + 0BBh]
mov dword ptr [esp + 028h], edi
mov dword ptr [esp + 018h], 5
mov edi, edi
loc_4ead00:
mov edx, dword ptr [esp + 028h]
mov dword ptr [edx], 0FFFFFFFFh
add edx, 4
mov dword ptr [esp + 028h], edx
mov edx, dword ptr [esp + 018h]
mov byte ptr [ecx - 7], 6
mov byte ptr [ecx], 0FFh
inc ecx
dec edx
mov dword ptr [esp + 018h], edx
jne short loc_4ead00
lea edx, [esi + ebp*1 + 0100h]
xor ecx, ecx
mov dword ptr [esp + 028h], edx
loc_4ead31:
mov edx, dword ptr [esp + 014h]
mov ebp, dword ptr [esp + 028h]
add edx, dword ptr [ebp]
mov ebp, dword ptr [esp + 024h]
cmp ebp, edx
mov dword ptr [esp + 014h], edx
jle short loc_4ead96
mov edx, dword ptr [esp + 028h]
inc ecx
add edx, 4
cmp ecx, 3
mov dword ptr [esp + 028h], edx
jl short loc_4ead31
mov eax, dword ptr [esp + 014h]
lea edx, [eax + 01B58h]
cmp ebp, edx
db 0Fh,08Fh,08Fh,02h,00h,00h ; jg 0x4eaffa
cmp bl, 0Ch
mov ecx, esi
push edi
db 0Fh,085h,04Fh,02h,00h,00h ; jne 0x4eafc6
push 4
lea eax, [esp + 01Bh]
push eax
push 0Ch
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
push edi
push 4
lea ecx, [esp + 01Bh]
push ecx
push 0Ch
mov ecx, esi
db 0E9h,038h,02h,00h,00h ; jmp 0x4eafce
loc_4ead96:
test ecx, ecx
jne short loc_4eadaf
mov edx, dword ptr [esp + 01Ch]
mov edx, dword ptr [edx + esi*1 + 0114h]
add edx, ebp
mov dword ptr [esi + 0A4h], edx
jmp short loc_4eadc9
loc_4eadaf:
mov ebp, eax
imul ebp, ebp, 0Bh
add ebp, ecx
mov ebp, dword ptr [esi + ebp*4 + 0100h]
sub ebp, edx
add ebp, dword ptr [esp + 024h]
mov dword ptr [esi + 0A4h], ebp
loc_4eadc9:
mov edx, dword ptr [esp + 01Ch]
add edx, ecx
movsx ebp, byte ptr [edx + esi*1 + 0124h]
cmp ebp, 7
lea edx, [edx + esi*1 + 0124h]
db 0Fh,087h,064h,03h,00h,00h ; ja 0x4eb14b
db 0FFh,024h,0ADh ; jmp dword ptr [ebp*4 + 0x4eb158]
dd offset loc_4eb158
loc_4eadee:
imul eax, eax, 0Bh
add eax, ecx
cmp bl, 0Ch
mov eax, dword ptr [esi + eax*4 + 0118h]
mov dword ptr [edi], eax
mov cl, byte ptr [edx]
mov byte ptr [esi + 0B4h], cl
mov byte ptr [esp + 013h], 1
mov ecx, esi
push edi
jne short loc_4eae2b
push 4
lea edx, [esp + 01Bh]
push edx
push 0Ch
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 010h
ret 8
loc_4eae2b:
push 3
lea eax, [esp + 01Bh]
push eax
push ebx
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 010h
ret 8
loc_4eae44:
imul eax, eax, 0Bh
add eax, ecx
test bl, bl
mov ecx, dword ptr [esi + eax*4 + 0118h]
mov dword ptr [edi], ecx
mov dl, byte ptr [edx]
mov byte ptr [esi + 0B4h], dl
mov byte ptr [esp + 013h], 1
jne short loc_4eae80
push edi
push 2
lea eax, [esp + 01Bh]
push eax
push 0
mov ecx, esi
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 010h
ret 8
loc_4eae80:
push 03F000000h
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
add esp, 4
test al, al
je short loc_4eaea1
push edi
push 0
lea ecx, [esp + 01Bh]
push ecx
push ebx
mov ecx, esi
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
loc_4eaea1:
push edi
push 2
lea edx, [esp + 01Bh]
push edx
push ebx
mov ecx, esi
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
test al, al
jne near ptr loc_4eb13f
push edi
push 1
lea eax, [esp + 01Bh]
push eax
push ebx
mov ecx, esi
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 010h
ret 8
loc_4eaed5:
mov ebx, eax
imul eax, eax, 02Ch
imul ebx, ebx, 0Bh
add ebx, ecx
xor edx, edx
add eax, ecx
lea ebx, [esi + ebx*4 + 0118h]
lea ebp, [eax + esi*1 + 0124h]
loc_4eaef1:
mov ecx, dword ptr [ebx]
mov dword ptr [edi], ecx
mov al, byte ptr [edx + ebp*1]
mov byte ptr [esi + edx*1 + 0B4h], al
inc edx
add ebx, 4
add edi, 4
cmp edx, 3
jl short loc_4eaef1
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 010h
ret 8
loc_4eaf17:
mov ebx, eax
imul eax, eax, 02Ch
imul ebx, ebx, 0Bh
add ebx, ecx
xor edx, edx
add eax, ecx
mov ebp, edi
lea ebx, [esi + ebx*4 + 0118h]
lea eax, [eax + esi*1 + 0124h]
loc_4eaf35:
mov ecx, dword ptr [ebx]
mov dword ptr [ebp], ecx
mov cl, byte ptr [eax + edx*1]
mov byte ptr [esi + edx*1 + 0B4h], cl
inc edx
add ebx, 4
add ebp, 4
cmp edx, 2
jl short loc_4eaf35
cmp dword ptr [esi + 08Ch], -1
jne near ptr loc_4eb13f
mov ecx, offset userTracksStuff
call near ptr sub_4f3250
mov dword ptr [edi + 4], eax
mov byte ptr [edi + 02Dh], 7
mov dl, byte ptr [edi + 4]
mov byte ptr [edi + 034h], dl
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 010h
ret 8
loc_4eaf80:
mov ebx, eax
imul eax, eax, 02Ch
imul ebx, ebx, 0Bh
add ebx, ecx
xor edx, edx
add eax, ecx
lea ebx, [esi + ebx*4 + 0118h]
lea ebp, [eax + esi*1 + 0124h]
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_4eafa0:
mov eax, dword ptr [ebx]
mov dword ptr [edi], eax
mov cl, byte ptr [edx + ebp*1]
mov byte ptr [esi + edx*1 + 0B4h], cl
inc edx
add ebx, 4
add edi, 4
cmp edx, 2
jl short loc_4eafa0
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 010h
ret 8
loc_4eafc6:
push 3
lea edx, [esp + 01Bh]
push edx
push ebx
loc_4eafce:
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
sub ebp, dword ptr [esp + 014h]
cmp ebp, 01388h
jl near ptr loc_4eb139
mov ebp, 01388h
pop edi
mov dword ptr [esi + 0A4h], ebp
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 010h
ret 8
loc_4eaffa:
lea ecx, [eax + 025D78h]
cmp ebp, ecx
jg short loc_4eb030
push edi
push 4
lea edx, [esp + 01Bh]
push edx
push ebx
mov ecx, esi
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
sub ebp, dword ptr [esp + 014h]
sub ebp, 01388h
pop edi
mov dword ptr [esi + 0A4h], ebp
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 010h
ret 8
loc_4eb030:
add eax, 027100h
cmp ebp, eax
jg near ptr loc_4eb14b
cmp bl, 0Ch
mov ecx, esi
push edi
jne short loc_4eb084
push 4
lea eax, [esp + 01Bh]
push eax
push 0Ch
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
mov al, byte ptr ds:[unk_ba67f8]
test al, al
jne near ptr loc_4eb12f
push 03E2E147Bh
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
add esp, 4
test al, al
je near ptr loc_4eb12f
push edi
push 1
lea ecx, [esp + 01Bh]
push ecx
push 0Ch
jmp near ptr loc_4eb128
loc_4eb084:
push 5
lea edx, [esp + 01Bh]
push edx
push ebx
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
movsx eax, byte ptr [esp + 013h]
xor ecx, ecx
mov cl, byte ptr [eax + esi*1 + 0BAh]
push ecx
push ebx
mov ecx, esi
call near ptr _ZN20CAERadioTrackManager27AddMusicTrackIndexToHistoryEaa
test bl, bl
jne short loc_4eb0b8
push edi
push 2
lea edx, [esp + 01Bh]
push edx
push 0
jmp short loc_4eb128
loc_4eb0b8:
push 03F000000h
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
add esp, 4
test al, al
push 03F000000h
je short loc_4eb0ef
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
add esp, 4
test al, al
je short loc_4eb0ea
push edi
push 0
lea eax, [esp + 01Bh]
push eax
push ebx
mov ecx, esi
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
loc_4eb0ea:
push edi
push 3
jmp short loc_4eb122
loc_4eb0ef:
call near ptr _ZN15CAEAudioUtility18ResolveProbabilityEf
add esp, 4
test al, al
je short loc_4eb10b
push edi
push 0
lea edx, [esp + 01Bh]
push edx
push ebx
mov ecx, esi
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
loc_4eb10b:
push edi
push 2
lea eax, [esp + 01Bh]
push eax
push ebx
mov ecx, esi
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
test al, al
jne short loc_4eb12f
push edi
push 1
loc_4eb122:
lea ecx, [esp + 01Bh]
push ecx
push ebx
loc_4eb128:
mov ecx, esi
call near ptr _ZN20CAERadioTrackManager23QueueUpTracksForStationEaPaaP14tRadioSettings
loc_4eb12f:
sub ebp, dword ptr [esp + 014h]
sub ebp, 025D78h
loc_4eb139:
mov dword ptr [esi + 0A4h], ebp
loc_4eb13f:
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 010h
ret 8
loc_4eb14b:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 010h
ret 8
nop
loc_4eb158:
dd offset loc_4eadee
dd offset loc_4eadee
dd offset loc_4eadee
dd offset loc_4eaed5
dd offset loc_4eaf80
dd offset loc_4eae44
dd offset loc_4eb14b
dd offset loc_4eaf17
nop
nop
nop
nop
nop
nop
nop
nop
.text ends
end
