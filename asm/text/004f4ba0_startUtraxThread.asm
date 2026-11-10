.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern __imp__CreateThread@24:byte
extern _writeUtraxThread:near
public _ZN16CUserTracksStuff16startUtraxThreadEv
public loc_4f4bb4
public loc_4f4bd4
public loc_4f4bd8
public loc_4f4bda
public loc_4f4bdc
.text segment byte public use32 'CODE'
_ZN16CUserTracksStuff16startUtraxThreadEv:
push esi
mov esi, ecx
mov ecx, dword ptr [esi + 018h]
xor al, al
cmp ecx, 3
db 077h,02Dh ; ja 0x4f4bda
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x4f4bdc]
dd offset loc_4f4bdc
loc_4f4bb4:
lea eax, [esi + 010h]
push eax
push 0
push esi
push offset _writeUtraxThread
push 0
push 0
mov dword ptr [esi + 018h], 1
call dword ptr ds:[__imp__CreateThread@24]
mov dword ptr [esi + 014h], eax
loc_4f4bd4:
xor al, al
pop esi
ret
loc_4f4bd8:
mov al, 1
loc_4f4bda:
pop esi
ret
loc_4f4bdc:
dd offset loc_4f4bb4
dd offset loc_4f4bd4
dd offset loc_4f4bd8
dd offset loc_4f4bd8
nop
nop
nop
nop
.text ends
end
