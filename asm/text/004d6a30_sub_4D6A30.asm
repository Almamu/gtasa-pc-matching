.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ClumpOffset:byte
public _sub_4D6A30
public loc_4d6a50
public loc_4d6a60
public loc_4d6a66
public loc_4d6a6a
.text segment byte public use32 'CODE'
_sub_4D6A30:
mov eax, dword ptr [esp + 4]
mov edx, dword ptr ds:[ClumpOffset]
mov eax, dword ptr [edx + eax*1]
mov eax, dword ptr [eax]
xor ecx, ecx
test eax, eax
push esi
je short loc_4d6a66
mov esi, dword ptr [esp + 0Ch]
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_4d6a50:
mov dl, byte ptr [eax + 02Ah]
shr dl, 4
test dl, 1
je short loc_4d6a60
cmp ecx, esi
je short loc_4d6a6a
inc ecx
loc_4d6a60:
mov eax, dword ptr [eax]
test eax, eax
jne short loc_4d6a50
loc_4d6a66:
xor eax, eax
pop esi
ret
loc_4d6a6a:
add eax, -4
pop esi
ret
db 090h
.text ends
end
