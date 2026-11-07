.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6List_cC2Ev:near
extern __vector_constructor:near
extern _eh_handler_591260:near
extern _ZN17FurnitureEntity_cD2Ev:near
extern _ZN16FurnitureGroup_cD2Ev:near
extern _ZN16FurnitureGroup_cC2Ev:near
extern _ZN17FurnitureEntity_cC2Ev:near
public _ZN18FurnitureManager_cC2Ev
.text segment byte public use32 'CODE'
_ZN18FurnitureManager_cC2Ev:
push -1
push offset _eh_handler_591260
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push esi
push offset _ZN16FurnitureGroup_cD2Ev
push offset _ZN16FurnitureGroup_cC2Ev
push 9
mov esi, ecx
push 0Ch
push esi
mov dword ptr [esp + 018h], esi
call near ptr __vector_constructor
push offset _ZN17FurnitureEntity_cD2Ev
push offset _ZN17FurnitureEntity_cC2Ev
push 0200h
push 010h
lea eax, [esi + 06Ch]
push eax
mov dword ptr [esp + 024h], 0
call near ptr __vector_constructor
lea ecx, [esi + 0206Ch]
mov byte ptr [esp + 010h], 1
call near ptr _ZN6List_cC2Ev
mov ecx, dword ptr [esp + 8]
mov eax, esi
pop esi
mov dword ptr fs:[0], ecx
add esp, 010h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
