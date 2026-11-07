.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ClumpOffset:byte
public _sub_4D69F0
public loc_4d6a10
public loc_4d6a20
public loc_4d6a26
public loc_4d6a2a
.text segment byte public use32 'CODE'
_sub_4D69F0:
mov eax, dword ptr [esp + 4]
mov edx, dword ptr ds:[ClumpOffset]
mov eax, dword ptr [edx + eax*1]
mov eax, dword ptr [eax]
xor ecx, ecx
test eax, eax
push esi
je short loc_4d6a26
mov esi, dword ptr [esp + 0Ch]
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_4d6a10:
mov dl, byte ptr [eax + 02Ah]
shr dl, 4
test dl, 1
jne short loc_4d6a20
cmp ecx, esi
je short loc_4d6a2a
inc ecx
loc_4d6a20:
mov eax, dword ptr [eax]
test eax, eax
jne short loc_4d6a10
loc_4d6a26:
xor eax, eax
pop esi
ret
loc_4d6a2a:
add eax, -4
pop esi
ret
db 090h
.text ends
end
