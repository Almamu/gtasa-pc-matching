.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z13FindPlayerPedi:near
extern _ZN11CTheScripts21LastMissionPassedTimeE:byte
extern _ZN23CAEPedSpeechAudioEntity21s_nCJMoodOverrideTimeE:byte
extern _ZN23CAEPedSpeechAudioEntity26IsCJDressedInForGangSpeechEv:near
extern _ZN6CStats12GetStatValueEt:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZNK19CPedGroupMembership27CountMembersExcludingLeaderEv:near
extern _ZNK19CPedGroupMembership9GetMemberEi:near
extern unk_8c80f8:byte
extern unk_8c80fc:byte
extern unk_8c8100:byte
extern unk_8c8104:byte
extern unk_c09928:byte
extern _ZN23CAEPedSpeechAudioEntity7s_nCJFatE:byte
extern _ZN23CAEPedSpeechAudioEntity15s_nCJGangBangingE:byte
extern _ZN23CAEPedSpeechAudioEntity13s_nCJBasicMoodE:byte
extern _ZN23CAEPedSpeechAudioEntity15s_nCJWellDressedE:byte
public _ZN23CAEPedSpeechAudioEntity16GetCurrentCJMoodEv
public loc_4e53dd
public loc_4e5410
public loc_4e5415
public loc_4e5449
public loc_4e5476
public loc_4e54a6
public loc_4e54b5
public loc_4e54c4
public loc_4e54c6
public loc_4e54d3
public loc_4e54de
public loc_4e551f
public loc_4e5521
public loc_4e552f
public loc_4e5531
public loc_4e553e
public loc_4e5546
public loc_4e5548
public loc_4e5573
public loc_4e5579
public loc_4e557e
public loc_4e5594
public loc_4e55a3
public loc_4e55b2
public loc_4e55bf
public loc_4e55c3
public loc_4e55d3
public loc_4e55e3
public loc_4e55f3
public loc_4e5606
public loc_4e5616
public loc_4e5624
public loc_4e5634
public loc_4e5640
.text segment byte public use32 'CODE'
_ZN23CAEPedSpeechAudioEntity16GetCurrentCJMoodEv:
sub esp, 0Ch
push esi
push edi
mov edi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
push -1
mov dword ptr [esp + 014h], edi
call near ptr _Z13FindPlayerPedi
mov esi, eax
add esp, 4
test esi, esi
mov dword ptr [esp + 0Ch], esi
jne short loc_4e53dd
pop edi
mov ax, 5
pop esi
add esp, 0Ch
ret
loc_4e53dd:
push 042h
call near ptr _ZN6CStats12GetStatValueEt
fcomp dword ptr ds:[unk_8c80f8]
add esp, 4
fnstsw ax
test ah, 1
jne short loc_4e5410
push 0Eh
call near ptr _ZN6CStats12GetStatValueEt
fcomp dword ptr ds:[unk_8c80fc]
add esp, 4
mov byte ptr [esp + 0Bh], 1
fnstsw ax
test ah, 1
je short loc_4e5415
loc_4e5410:
mov byte ptr [esp + 0Bh], 0
loc_4e5415:
push ebx
push -1
xor bl, bl
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 0480h]
mov ecx, dword ptr [eax + 038h]
imul ecx, ecx, 02D4h
add esp, 4
add ecx, offset unk_c09928
call near ptr _ZNK19CPedGroupMembership27CountMembersExcludingLeaderEv
db 066h,03Dh,01h,00h ; cmp ax, 1
jle short loc_4e5449
mov bl, 1
jmp near ptr loc_4e54d3
loc_4e5449:
jne near ptr loc_4e54d3
push ebp
push -1
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 0480h]
mov esi, dword ptr [eax + 038h]
imul esi, esi, 02D4h
add esp, 4
add esi, offset unk_c09928
xor edi, edi
mov ebp, 8
loc_4e5476:
push edi
mov ecx, esi
call near ptr _ZNK19CPedGroupMembership9GetMemberEi
test eax, eax
je short loc_4e54c6
cmp dword ptr [eax + 0598h], 8
je short loc_4e54c4
mov cx, word ptr [eax + 0328h]
cmp cx, 01Ah
mov edx, 3
jne short loc_4e54a6
cmp word ptr [eax + 0326h], dx
je short loc_4e54c4
loc_4e54a6:
cmp cx, 025h
jne short loc_4e54b5
cmp word ptr [eax + 0326h], dx
je short loc_4e54c4
loc_4e54b5:
cmp cx, 020h
jne short loc_4e54c6
cmp word ptr [eax + 0326h], dx
jne short loc_4e54c6
loc_4e54c4:
mov bl, 1
loc_4e54c6:
inc edi
dec ebp
jne short loc_4e5476
mov esi, dword ptr [esp + 014h]
mov edi, dword ptr [esp + 018h]
pop ebp
loc_4e54d3:
call near ptr _ZN23CAEPedSpeechAudioEntity26IsCJDressedInForGangSpeechEv
test al, al
je short loc_4e54de
mov bl, 1
loc_4e54de:
push 015h
call near ptr _ZN6CStats12GetStatValueEt
fcomp dword ptr ds:[unk_8c8100]
add esp, 4
fnstsw ax
test ah, 1
jne short loc_4e551f
push 017h
call near ptr _ZN6CStats12GetStatValueEt
fstp dword ptr [esp + 018h]
push 015h
call near ptr _ZN6CStats12GetStatValueEt
fsub dword ptr ds:[unk_8c8104]
fcomp dword ptr [esp + 01Ch]
add esp, 8
fnstsw ax
test ah, 041h
jne short loc_4e551f
mov dl, 1
jmp short loc_4e5521
loc_4e551f:
xor dl, dl
loc_4e5521:
mov ecx, dword ptr [esi + 0480h]
test ecx, ecx
je short loc_4e552f
mov eax, dword ptr [ecx]
jmp short loc_4e5531
loc_4e552f:
xor eax, eax
loc_4e5531:
cmp dword ptr [eax + 02Ch], 3
jle short loc_4e553e
mov eax, 7
jmp short loc_4e557e
loc_4e553e:
test ecx, ecx
je short loc_4e5546
mov ecx, dword ptr [ecx]
jmp short loc_4e5548
loc_4e5546:
xor ecx, ecx
loc_4e5548:
mov esi, dword ptr [ecx + 02Ch]
mov eax, 1
cmp esi, eax
jg short loc_4e557e
mov eax, dword ptr ds:[_ZN11CTheScripts21LastMissionPassedTimeE]
cmp eax, -1
je short loc_4e5579
cmp edi, eax
jb short loc_4e5573
add eax, 02BF20h
cmp edi, eax
sbb eax, eax
and eax, 4
add eax, 5
jmp short loc_4e557e
loc_4e5573:
mov dword ptr ds:[_ZN11CTheScripts21LastMissionPassedTimeE], edi
loc_4e5579:
mov eax, 5
loc_4e557e:
cmp dword ptr ds:[_ZN23CAEPedSpeechAudioEntity21s_nCJMoodOverrideTimeE], edi
jbe short loc_4e55bf
mov ecx, dword ptr ds:[_ZN23CAEPedSpeechAudioEntity13s_nCJBasicMoodE]
cmp cx, -1
je short loc_4e5594
mov eax, ecx
loc_4e5594:
mov cx, word ptr ds:[_ZN23CAEPedSpeechAudioEntity15s_nCJGangBangingE]
cmp cx, -1
je short loc_4e55a3
mov bl, cl
loc_4e55a3:
mov cx, word ptr ds:[_ZN23CAEPedSpeechAudioEntity7s_nCJFatE]
cmp cx, -1
je short loc_4e55b2
mov dl, cl
loc_4e55b2:
mov cx, word ptr ds:[_ZN23CAEPedSpeechAudioEntity15s_nCJWellDressedE]
cmp cx, -1
jne short loc_4e55c3
loc_4e55bf:
mov cl, byte ptr [esp + 0Fh]
loc_4e55c3:
movsx eax, ax
dec eax
cmp eax, 8
db 077h,068h ; ja 0x4e5634
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x4e5640]
dd offset loc_4e5640
loc_4e55d3:
test bl, bl
je short loc_4e55e3
pop ebx
pop edi
mov eax, 4
pop esi
add esp, 0Ch
ret
loc_4e55e3:
test dl, dl
je short loc_4e55f3
pop ebx
pop edi
mov eax, 3
pop esi
add esp, 0Ch
ret
loc_4e55f3:
neg cl
pop ebx
pop edi
pop esi
sbb ecx, ecx
and ecx, 0FFFFFFFDh
add ecx, 5
mov eax, ecx
add esp, 0Ch
ret
loc_4e5606:
neg bl
sbb ebx, ebx
add ebx, 7
mov eax, ebx
pop ebx
pop edi
pop esi
add esp, 0Ch
ret
loc_4e5616:
xor eax, eax
test bl, bl
pop ebx
pop edi
sete al
pop esi
add esp, 0Ch
ret
loc_4e5624:
neg bl
sbb ebx, ebx
add ebx, 9
mov eax, ebx
pop ebx
pop edi
pop esi
add esp, 0Ch
ret
loc_4e5634:
pop ebx
pop edi
mov eax, 5
pop esi
add esp, 0Ch
ret
loc_4e5640:
dd offset loc_4e5616
dd offset loc_4e5634
dd offset loc_4e5634
dd offset loc_4e5634
dd offset loc_4e55d3
dd offset loc_4e5634
dd offset loc_4e5606
dd offset loc_4e5634
dd offset loc_4e5624
nop
nop
nop
nop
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
