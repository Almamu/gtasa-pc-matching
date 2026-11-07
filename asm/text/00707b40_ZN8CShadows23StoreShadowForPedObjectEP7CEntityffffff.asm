.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CCamera__IsSphereVisible:near
extern MAX_DISTANCE_PED_SHADOWS:byte
extern MAX_DISTANCE_PED_SHADOWS_SQR:byte
extern TheCamera:byte
extern _Z13FindPlayerPedi:near
extern _ZN4CPed15GetBonePositionER5RwV3djb:near
extern _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb:near
extern __ftol2:near
extern gpShadowPedTex:byte
extern fOne:byte
extern unk_858b8c:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b7c4e8:byte
public _ZN8CShadows23StoreShadowForPedObjectEP7CEntityffffff
public loc_707b6d
public loc_707b78
public loc_707bd0
public loc_707bd3
public loc_707beb
public loc_707c11
public loc_707c31
public loc_707c8c
.text segment byte public use32 'CODE'
_ZN8CShadows23StoreShadowForPedObjectEP7CEntityffffff:
sub esp, 014h
push esi
push edi
mov edi, dword ptr [esp + 020h]
push 0
push 0
lea eax, [esp + 018h]
push eax
mov ecx, edi
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_707b6d
add eax, 030h
mov esi, eax
mov edx, eax
mov ecx, eax
jmp short loc_707b78
loc_707b6d:
mov eax, offset unk_b6f02c
mov esi, eax
mov edx, eax
mov ecx, eax
loc_707b78:
fld dword ptr [esp + 014h]
fsub dword ptr [ecx + 4]
fld dword ptr [esp + 014h]
fsub dword ptr [edx + 4]
fmulp st(1), st(0)
fld dword ptr [esp + 010h]
fsub dword ptr [eax]
fld dword ptr [esp + 010h]
fsub dword ptr [esi]
fmulp st(1), st(0)
faddp st(1), st(0)
fst dword ptr [esp + 8]
fcomp dword ptr ds:[MAX_DISTANCE_PED_SHADOWS_SQR]
fnstsw ax
test ah, 5
jp near ptr loc_707c8c
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
cmp eax, edi
sete cl
cmp edi, eax
mov byte ptr [esp + 0Ch], cl
je short loc_707beb
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_707bd0
add eax, 030h
jmp short loc_707bd3
loc_707bd0:
lea eax, [edi + 4]
loc_707bd3:
push 040000000h
push eax
mov ecx, offset TheCamera
call near ptr CCamera__IsSphereVisible
test al, al
je near ptr loc_707c8c
loc_707beb:
fld dword ptr [esp + 8]
fsqrt
fld dword ptr ds:[MAX_DISTANCE_PED_SHADOWS]
fmul dword ptr ds:[unk_858b8c]
fld st(1)
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_707c11
mov eax, dword ptr ds:[unk_b7c4e8]
fstp st(0)
jmp short loc_707c31
loc_707c11:
fxch st(1)
movsx edx, word ptr ds:[unk_b7c4e8]
fsub st(0), st(1)
mov dword ptr [esp + 8], edx
fdiv st(0), st(1)
fsubr dword ptr ds:[fOne]
fimul dword ptr [esp + 8]
call near ptr __ftol2
loc_707c31:
mov ecx, dword ptr [esp + 0Ch]
fstp st(0)
push ecx
fld dword ptr [esp + 014h]
mov edx, dword ptr [esp + 03Ch]
fadd dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 034h]
push 0
push 03F800000h
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
push 0
fadd dword ptr [esp + 038h]
push 040800000h
push eax
push eax
push eax
fstp dword ptr [esp + 034h]
push eax
mov eax, dword ptr [esp + 058h]
push edx
mov edx, dword ptr [esp + 054h]
push eax
push ecx
mov ecx, dword ptr ds:[gpShadowPedTex]
push edx
lea eax, [esp + 044h]
push eax
push ecx
push 1
call near ptr _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb
add esp, 040h
loc_707c8c:
pop edi
pop esi
add esp, 014h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
