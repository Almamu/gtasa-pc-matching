.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _ZN8CVehicle11SetEngineOnEb
public loc_41bdf5
.text segment byte public use32 'CODE'
_ZN8CVehicle11SetEngineOnEb:
test byte ptr [ecx + 042Dh], 2
jne short loc_41bdf5
mov al, byte ptr [esp + 4]
mov dl, byte ptr [ecx + 0428h]
shl al, 4
xor al, dl
and al, 010h
xor dl, al
mov byte ptr [ecx + 0428h], dl
ret 4
loc_41bdf5:
and byte ptr [ecx + 0428h], 0EFh
ret 4
db 090h
.text ends
end
