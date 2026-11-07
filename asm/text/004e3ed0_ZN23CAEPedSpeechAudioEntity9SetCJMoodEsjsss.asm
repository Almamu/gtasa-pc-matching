.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN23CAEPedSpeechAudioEntity21s_nCJMoodOverrideTimeE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN23CAEPedSpeechAudioEntity7s_nCJFatE:byte
extern _ZN23CAEPedSpeechAudioEntity15s_nCJGangBangingE:byte
extern _ZN23CAEPedSpeechAudioEntity13s_nCJBasicMoodE:byte
extern _ZN23CAEPedSpeechAudioEntity15s_nCJWellDressedE:byte
public _ZN23CAEPedSpeechAudioEntity9SetCJMoodEsjsss
public loc_4e3efe
public loc_4e3f07
public loc_4e3f10
public loc_4e3f34
public loc_4e3f3c
.text segment byte public use32 'CODE'
_ZN23CAEPedSpeechAudioEntity9SetCJMoodEsjsss:
mov eax, dword ptr [esp + 8]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, eax
mov dword ptr ds:[_ZN23CAEPedSpeechAudioEntity21s_nCJMoodOverrideTimeE], ecx
mov cx, word ptr [esp + 4]
movsx eax, cx
dec eax
cmp eax, 8
db 077h,017h ; ja 0x4e3f07
db 0Fh,0B6h,090h ; movzx edx, byte ptr [eax + 0x4e3f3c]
dd offset loc_4e3f3c
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x4e3f34]
dd offset loc_4e3f34
loc_4e3efe:
mov word ptr ds:[_ZN23CAEPedSpeechAudioEntity13s_nCJBasicMoodE], cx
jmp short loc_4e3f10
loc_4e3f07:
mov word ptr ds:[_ZN23CAEPedSpeechAudioEntity13s_nCJBasicMoodE], 0FFFFh
loc_4e3f10:
mov ax, word ptr [esp + 0Ch]
mov cx, word ptr [esp + 010h]
mov dx, word ptr [esp + 014h]
mov word ptr ds:[_ZN23CAEPedSpeechAudioEntity15s_nCJGangBangingE], ax
mov word ptr ds:[_ZN23CAEPedSpeechAudioEntity7s_nCJFatE], cx
mov word ptr ds:[_ZN23CAEPedSpeechAudioEntity15s_nCJWellDressedE], dx
ret
loc_4e3f34:
dd offset loc_4e3efe
dd offset loc_4e3f07
loc_4e3f3c:
db 00h,01h,01h,01h,00h,01h,00h,01h,00h,090h,090h,090h,090h,090h,090h,090h
db 090h,090h,090h,090h
.text ends
end
