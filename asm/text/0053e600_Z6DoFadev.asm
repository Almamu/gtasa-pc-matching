.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern StillToFadeOut:byte
extern JustLoadedDontFadeInYet:byte
extern TheCamera:byte
extern _ZN6CTimer11m_CodePauseE:byte
extern _ZN6CTimer11m_UserPauseE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CCamera11ProcessFadeEv:near
extern _ZN7CCamera13SetFadeColourEhhh:near
extern _ZN7CCamera16ProcessMusicFadeEv:near
extern _ZN7CCamera4FadeEfs:near
extern _ZN9CSprite2d8DrawRectERK5CRectRK5CRGBA:near
extern _fadeColor:byte
extern unk_8d2bd4:byte
extern unk_b6f07d:byte
extern unk_c16ee0:byte
extern unk_c17044:byte
extern unk_c17048:byte
extern unk_c3efa9:byte
extern unk_c3efaa:byte
extern unk_c3efab:byte
public _Z6DoFadev
public loc_53e63d
public loc_53e67f
public loc_53e6a2
public loc_53e6be
public loc_53e6d0
public loc_53e710
public loc_53e75c
.text segment byte public use32 'CODE'
_Z6DoFadev:
mov al, byte ptr ds:[_ZN6CTimer11m_UserPauseE]
sub esp, 018h
push ebx
xor ebx, ebx
db 03Ah,0C3h ; cmp al, bl
jne near ptr loc_53e75c
cmp byte ptr ds:[_ZN6CTimer11m_CodePauseE], bl
jne near ptr loc_53e75c
mov al, byte ptr ds:[JustLoadedDontFadeInYet]
mov ecx, 1
db 03Ah,0C1h ; cmp al, cl
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
jne short loc_53e63d
mov dword ptr ds:[unk_c16ee0], eax
mov byte ptr ds:[JustLoadedDontFadeInYet], bl
loc_53e63d:
cmp byte ptr ds:[StillToFadeOut], cl
jne short loc_53e6a2
sub eax, dword ptr ds:[unk_c16ee0]
cmp eax, dword ptr ds:[unk_8d2bd4]
jbe short loc_53e67f
push ecx
push 040400000h
mov ecx, offset TheCamera
mov byte ptr ds:[StillToFadeOut], bl
call near ptr _ZN7CCamera4FadeEfs
mov ecx, offset TheCamera
call near ptr _ZN7CCamera11ProcessFadeEv
mov ecx, offset TheCamera
call near ptr _ZN7CCamera16ProcessMusicFadeEv
jmp short loc_53e6a2
loc_53e67f:
push ebx
push ebx
push ebx
mov ecx, offset TheCamera
call near ptr _ZN7CCamera13SetFadeColourEhhh
push ebx
push ebx
mov ecx, offset TheCamera
call near ptr _ZN7CCamera4FadeEfs
mov ecx, offset TheCamera
call near ptr _ZN7CCamera11ProcessFadeEv
loc_53e6a2:
mov al, byte ptr ds:[unk_c3efab]
db 03Ah,0C3h ; cmp al, bl
je near ptr loc_53e75c
movzx ecx, al
cmp byte ptr ds:[unk_b6f07d], bl
jne short loc_53e6be
cmp ecx, ebx
jne short loc_53e6d0
loc_53e6be:
mov byte ptr [esp + 7], bl
mov byte ptr [esp + 6], bl
mov byte ptr [esp + 5], bl
mov byte ptr [esp + 4], bl
jmp short loc_53e710
loc_53e6d0:
movzx eax, byte ptr ds:[_fadeColor]
imul eax, ecx
cdq
idiv ecx
mov byte ptr [esp + 4], al
movzx eax, byte ptr ds:[unk_c3efa9]
imul eax, ecx
cdq
idiv ecx
mov byte ptr [esp + 5], al
movzx eax, byte ptr ds:[unk_c3efaa]
imul eax, ecx
cdq
idiv ecx
cmp ecx, ebx
mov byte ptr [esp + 6], al
setl al
dec al
and eax, ecx
mov byte ptr [esp + 7], al
loc_53e710:
mov ecx, dword ptr ds:[unk_c17044]
mov edx, dword ptr ds:[unk_c17048]
add ecx, 5
mov dword ptr [esp + 8], ecx
fild dword ptr [esp + 8]
add edx, 5
mov dword ptr [esp + 8], edx
lea eax, [esp + 4]
fstp dword ptr [esp + 014h]
push eax
fild dword ptr [esp + 0Ch]
lea ecx, [esp + 010h]
push ecx
mov dword ptr [esp + 014h], 0C0A00000h
fstp dword ptr [esp + 020h]
mov dword ptr [esp + 018h], 0C0A00000h
call near ptr _ZN9CSprite2d8DrawRectERK5CRectRK5CRGBA
add esp, 8
loc_53e75c:
pop ebx
add esp, 018h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
