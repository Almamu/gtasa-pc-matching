.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwEngineInstance:byte
extern __rwFrameInit:near
extern unk_c9796c:byte
public _Z13RwFrameCreatev
public loc_7f0436
.text segment byte public use32 'CODE'
_Z13RwFrameCreatev:
mov eax, dword ptr ds:[_RwEngineInstance]
mov ecx, dword ptr ds:[unk_c9796c]
push esi
push 03000Eh
mov edx, dword ptr [ecx + eax*1]
push edx
call dword ptr [eax + 0144h]
mov esi, eax
add esp, 8
test esi, esi
jne short loc_7f0436
pop esi
ret
loc_7f0436:
push esi
call near ptr __rwFrameInit
add esp, 4
mov eax, esi
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
