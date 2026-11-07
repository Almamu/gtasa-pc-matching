.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z20RwV3dTransformPointsP5RwV3dPKS_iPK11RwMatrixTag:near
extern _ZN5CDraw12ms_fFarClipZE:byte
extern _cameraMinVisibleCoord:byte
public _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
public loc_420d2d
public loc_420d36
.text segment byte public use32 'CODE'
_ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix:
sub esp, 0Ch
mov eax, dword ptr [esp + 010h]
fld dword ptr [eax + 4]
mov edx, dword ptr [esp + 018h]
push esi
push edx
mov esi, ecx
mov ecx, dword ptr [eax]
fstp dword ptr [esp + 0Ch]
fld dword ptr [eax + 8]
push 1
lea eax, [esp + 0Ch]
mov dword ptr [esp + 0Ch], ecx
push eax
lea ecx, [esp + 010h]
fstp dword ptr [esp + 018h]
push ecx
call near ptr _Z20RwV3dTransformPointsP5RwV3dPKS_iPK11RwMatrixTag
fld dword ptr [esp + 018h]
fadd dword ptr [esp + 028h]
add esp, 010h
fcomp dword ptr ds:[_cameraMinVisibleCoord]
fnstsw ax
test ah, 5
jnp near ptr loc_420d2d
fld dword ptr [esp + 8]
fsub dword ptr [esp + 018h]
fcomp dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
fnstsw ax
test ah, 041h
je near ptr loc_420d2d
fld dword ptr [esp + 4]
fmul dword ptr [esi + 0B24h]
fld dword ptr [esp + 8]
fmul dword ptr [esi + 0B28h]
faddp st(1), st(0)
fcomp dword ptr [esp + 018h]
fnstsw ax
test ah, 041h
je short loc_420d2d
fld dword ptr [esp + 4]
fmul dword ptr [esi + 0B30h]
fld dword ptr [esp + 8]
fmul dword ptr [esi + 0B34h]
faddp st(1), st(0)
fcomp dword ptr [esp + 018h]
fnstsw ax
test ah, 041h
je short loc_420d2d
fld dword ptr [esp + 0Ch]
fmul dword ptr [esi + 0B44h]
fld dword ptr [esp + 8]
fmul dword ptr [esi + 0B40h]
faddp st(1), st(0)
fcomp dword ptr [esp + 018h]
fnstsw ax
test ah, 041h
je short loc_420d2d
fld dword ptr [esp + 0Ch]
fmul dword ptr [esi + 0B50h]
fld dword ptr [esp + 8]
fmul dword ptr [esi + 0B4Ch]
faddp st(1), st(0)
fcomp dword ptr [esp + 018h]
fnstsw ax
test ah, 041h
jne short loc_420d36
loc_420d2d:
xor al, al
pop esi
add esp, 0Ch
ret 0Ch
loc_420d36:
mov al, 1
pop esi
add esp, 0Ch
ret 0Ch
db 090h
.text ends
end
