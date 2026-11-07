.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN8CGarages17IsModelIndexADoorEi:near
extern unk_8ccb80:byte
public _ZN6CWorld24CameraToIgnoreThisObjectEP7CEntity
public loc_563f76
public loc_563f81
public loc_563f85
public loc_563f87
public loc_563f8c
.text segment byte public use32 'CODE'
_ZN6CWorld24CameraToIgnoreThisObjectEP7CEntity:
push esi
mov esi, dword ptr [esp + 8]
movsx eax, word ptr [esi + 022h]
push eax
call near ptr _ZN8CGarages17IsModelIndexADoorEi
add esp, 4
test al, al
db 075h,02Bh ; jne 0x563f81
mov al, byte ptr ds:[unk_8ccb80]
mov ecx, dword ptr [esi + 0160h]
movzx ecx, byte ptr [ecx + 01Eh]
cmp al, 0Ah
setb al
cmp ecx, 3
db 077h,016h ; ja 0x563f85
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x563f8c]
dd offset loc_563f8c
loc_563f76:
xor edx, edx
test al, al
sete dl
mov al, dl
pop esi
ret
loc_563f81:
xor al, al
pop esi
ret
loc_563f85:
mov al, 1
loc_563f87:
pop esi
ret
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_563f8c:
dd offset loc_563f85
dd offset loc_563f76
dd offset loc_563f81
dd offset loc_563f87
nop
nop
nop
nop
.text ends
end
