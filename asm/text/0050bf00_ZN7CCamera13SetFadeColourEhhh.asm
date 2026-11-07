.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN5CDraw7FadeRedE:byte
extern unk_c3efa9:byte
extern unk_c3efaa:byte
public _ZN7CCamera13SetFadeColourEhhh
public loc_50bf22
.text segment byte public use32 'CODE'
_ZN7CCamera13SetFadeColourEhhh:
mov al, byte ptr [esp + 4]
cmp al, 2
mov dl, byte ptr [esp + 0Ch]
push ebx
mov bl, byte ptr [esp + 0Ch]
mov byte ptr [ecx + 055h], 0
jne short loc_50bf22
cmp bl, 2
jne short loc_50bf22
db 03Ah,0D3h ; cmp dl, bl
jne short loc_50bf22
mov byte ptr [ecx + 055h], 1
loc_50bf22:
mov byte ptr ds:[unk_c3efa9], bl
mov byte ptr ds:[_ZN5CDraw7FadeRedE], al
mov byte ptr ds:[unk_c3efaa], dl
pop ebx
ret 0Ch
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
