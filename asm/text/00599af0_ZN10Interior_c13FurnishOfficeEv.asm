.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10Interior_c14SetTilesStatusEiiiiih:near
extern _ZN10Interior_c19Office_FurnishEdgesEv:near
extern _ZN10Interior_c19Shop_FurnishCeilingE:near
extern _ZN10Interior_c20Office_FurnishCenterEv:near
extern _ZN18FurnitureManager_c11GetRandomIdEiih:near
extern g_furnitureMan:byte
public _ZN10Interior_c13FurnishOfficeEv
.text segment byte public use32 'CODE'
_ZN10Interior_c13FurnishOfficeEv:
push esi
push 0
push 2
push 2
push 2
push 0
push 0
mov esi, ecx
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
mov eax, dword ptr [esi + 014h]
movzx ecx, byte ptr [eax + 3]
push 0
push 2
push 2
push 2
sub ecx, 2
push ecx
push 0
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
mov edx, dword ptr [esi + 014h]
movzx eax, byte ptr [edx + 2]
push 0
push 2
push 2
push 2
push 0
sub eax, 2
push eax
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
mov eax, dword ptr [esi + 014h]
movzx ecx, byte ptr [eax + 3]
movzx edx, byte ptr [eax + 2]
push 0
push 2
push 2
push 2
sub ecx, 2
push ecx
sub edx, 2
push edx
mov ecx, esi
call near ptr _ZN10Interior_c14SetTilesStatusEiiiiih
mov eax, dword ptr [esi + 014h]
xor ecx, ecx
mov cl, byte ptr [eax + 01Fh]
push ecx
push 0
push 1
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c11GetRandomIdEiih
mov edx, dword ptr [esi + 014h]
mov byte ptr [esi + 0791h], al
xor eax, eax
mov al, byte ptr [edx + 01Fh]
mov ecx, offset g_furnitureMan
push eax
push 1
push 1
call near ptr _ZN18FurnitureManager_c11GetRandomIdEiih
mov ecx, esi
mov byte ptr [esi + 0792h], al
call near ptr _ZN10Interior_c19Office_FurnishEdgesEv
mov ecx, esi
call near ptr _ZN10Interior_c20Office_FurnishCenterEv
mov ecx, esi
pop esi
jmp near ptr _ZN10Interior_c19Shop_FurnishCeilingE
db 090h,090h
.text ends
end
