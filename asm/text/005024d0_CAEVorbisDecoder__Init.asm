.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Znwj:near
extern ov_info:near
extern ov_open_callbacks:near
public CAEVorbisDecoder__Init
public _ZN16CAEVorbisDecoder10InitialiseEv
public loc_502548
public loc_50254e
.text segment byte public use32 'CODE'
CAEVorbisDecoder__Init:
_ZN16CAEVorbisDecoder10InitialiseEv:
push ebx
push esi
push edi
push 02D0h
mov esi, ecx
xor ebx, ebx
call near ptr _Znwj
sub esp, 0Ch
mov edx, esp
lea ecx, [esi + 8]
mov edi, dword ptr [ecx]
mov dword ptr [edx], edi
mov edi, dword ptr [ecx + 4]
mov dword ptr [edx + 4], edi
mov edi, dword ptr [ecx + 8]
mov ecx, dword ptr [ecx + 0Ch]
push ebx
mov dword ptr [edx + 8], edi
push ebx
mov dword ptr [edx + 0Ch], ecx
mov edx, dword ptr [esi + 020h]
push eax
push edx
mov dword ptr [esi + 018h], eax
call near ptr ov_open_callbacks
add esp, 020h
test eax, eax
jne short loc_50254e
mov eax, dword ptr [esi + 018h]
push -1
push eax
call near ptr ov_info
mov dword ptr [esi + 024h], eax
mov al, byte ptr [esi + 01Dh]
add esp, 8
db 03Ah,0C3h ; cmp al, bl
mov byte ptr [esi + 01Ch], 1
je short loc_502548
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 8]
cmp eax, 01B58h
jge short loc_502548
xor al, al
mov byte ptr [esi + 01Ch], bl
pop edi
pop esi
pop ebx
ret
loc_502548:
mov al, 1
pop edi
pop esi
pop ebx
ret
loc_50254e:
pop edi
pop esi
mov al, bl
pop ebx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
