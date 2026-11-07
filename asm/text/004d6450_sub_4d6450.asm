.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi:near
extern _Z29GetAnimHierarchyFromSkinClumpP7RpClump:near
extern ClumpOffset:byte
extern sub_4d58a0:near
public sub_4d6450
public loc_4d6471
.text segment byte public use32 'CODE'
sub_4d6450:
mov ecx, dword ptr ds:[ClumpOffset]
push ebx
push ebp
mov ebp, dword ptr [esp + 0Ch]
push esi
push edi
mov edi, dword ptr [ecx + eax*1]
push eax
call near ptr _Z29GetAnimHierarchyFromSkinClumpP7RpClump
add esp, 4
mov ebx, eax
mov esi, 1
loc_4d6471:
push esi
call near ptr sub_4d58a0
push eax
push ebx
call near ptr _Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi
lea edx, [eax + eax*2]
mov eax, dword ptr [edi + 010h]
lea ecx, [eax + edx*8]
add esp, 0Ch
mov dword ptr [ebp + esi*4], ecx
inc esi
cmp esi, 013h
jl short loc_4d6471
pop edi
pop esi
pop ebp
pop ebx
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
