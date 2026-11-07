.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN15InteriorGroup_c4ExitEv:near
extern _ZN18FurnitureManager_c4ExitEv:near
extern _ZN6List_c9RemoveAllEv:near
extern g_furnitureMan:byte
public _ZN17InteriorManager_c4ExitEv
public loc_598025
public loc_598033
.text segment byte public use32 'CODE'
_ZN17InteriorManager_c4ExitEv:
push ebx
push esi
push edi
mov edi, ecx
mov esi, dword ptr [edi + 0428Ch]
test esi, esi
lea ebx, [edi + 0428Ch]
je short loc_598033
loc_598025:
mov ecx, esi
call near ptr _ZN15InteriorGroup_c4ExitEv
mov esi, dword ptr [esi + 4]
test esi, esi
jne short loc_598025
loc_598033:
mov ecx, ebx
call near ptr _ZN6List_c9RemoveAllEv
lea ecx, [edi + 03CA0h]
call near ptr _ZN6List_c9RemoveAllEv
lea ecx, [edi + 04298h]
call near ptr _ZN6List_c9RemoveAllEv
pop edi
pop esi
mov ecx, offset g_furnitureMan
pop ebx
jmp near ptr _ZN18FurnitureManager_c4ExitEv
db 090h,090h,090h
.text ends
end
