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
extern _ZN10CTimeCycle13m_VectorToSunE:byte
extern _ZN10CTimeCycle20m_CurrentStoredValueE:byte
extern _ZN15CRealTimeShadow18GetShadowRwTextureEv:near
extern _ZN15CRealTimeShadow18SetLightPropertiesEffb:near
extern _ZN15CRealTimeShadow23DrawBorderAroundTextureERK6RwRGBA:near
extern _ZN4CPed15GetBonePositionER5RwV3djb:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CShadows19CalcPedShadowValuesE7CVectorPfS1_S1_S1_S1_S1_:near
extern _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb:near
extern __ftol2:near
extern _radToDeg:byte
extern fOne:byte
extern unk_858b8c:byte
extern unk_858c58:byte
extern unk_858ce8:byte
extern unk_858fa0:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b7c4e8:byte
public _ZN8CShadows19StoreRealTimeShadowEP9CPhysicalffffff
public loc_707cc4
public loc_707cc7
public loc_707cf6
public loc_707d0a
public loc_707d15
public loc_707d74
public loc_707d9a
public loc_707dba
public loc_707f34
.text segment byte public use32 'CODE'
_ZN8CShadows19StoreRealTimeShadowEP9CPhysicalffffff:
sub esp, 018h
push ebp
mov ebp, dword ptr [esp + 020h]
push esi
push edi
mov edi, dword ptr [ebp + 0134h]
test edi, edi
je near ptr loc_707f34
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_707cc4
add eax, 030h
jmp short loc_707cc7
loc_707cc4:
lea eax, [ebp + 4]
loc_707cc7:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 0Ch], ecx
mov edx, dword ptr [eax + 4]
mov cl, byte ptr [ebp + 036h]
mov dword ptr [esp + 010h], edx
mov eax, dword ptr [eax + 8]
and cl, 7
cmp cl, 3
mov dword ptr [esp + 014h], eax
jne short loc_707cf6
push 0
push 0
lea edx, [esp + 014h]
push edx
mov ecx, ebp
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
loc_707cf6:
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_707d0a
add eax, 030h
mov esi, eax
mov edx, eax
mov ecx, eax
jmp short loc_707d15
loc_707d0a:
mov eax, offset unk_b6f02c
mov esi, eax
mov edx, eax
mov ecx, eax
loc_707d15:
fld dword ptr [esp + 010h]
fsub dword ptr [ecx + 4]
fld dword ptr [esp + 010h]
fsub dword ptr [edx + 4]
fmulp st(1), st(0)
fld dword ptr [esp + 0Ch]
fsub dword ptr [esi]
fld dword ptr [esp + 0Ch]
fsub dword ptr [eax]
fmulp st(1), st(0)
faddp st(1), st(0)
fst dword ptr [esp + 028h]
fcomp dword ptr ds:[MAX_DISTANCE_PED_SHADOWS_SQR]
fnstsw ax
test ah, 5
jp near ptr loc_707f34
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
cmp ebp, eax
je short loc_707d74
push 040000000h
lea eax, [esp + 010h]
push eax
mov ecx, offset TheCamera
call near ptr CCamera__IsSphereVisible
test al, al
je near ptr loc_707f34
loc_707d74:
fld dword ptr [esp + 028h]
fsqrt
fld dword ptr ds:[MAX_DISTANCE_PED_SHADOWS]
fmul dword ptr ds:[unk_858b8c]
fld st(1)
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_707d9a
mov eax, dword ptr ds:[unk_b7c4e8]
fstp st(0)
jmp short loc_707dba
loc_707d9a:
fxch st(1)
movsx ecx, word ptr ds:[unk_b7c4e8]
fsub st(0), st(1)
mov dword ptr [esp + 028h], ecx
fdiv st(0), st(1)
fsubr dword ptr ds:[fOne]
fimul dword ptr [esp + 028h]
call near ptr __ftol2
loc_707dba:
movsx edx, byte ptr [edi + 5]
fstp st(0)
mov dword ptr [esp + 028h], edx
movsx eax, ax
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], eax
fmul dword ptr ds:[unk_858c58]
fimul dword ptr [esp + 028h]
call near ptr __ftol2
mov ecx, edi
mov esi, eax
call near ptr _ZN15CRealTimeShadow18GetShadowRwTextureEv
lea ecx, [esp + 028h]
push ecx
mov ecx, edi
mov ebp, eax
mov byte ptr [esp + 02Ch], 0
mov byte ptr [esp + 02Dh], 0
mov byte ptr [esp + 02Eh], 0
mov byte ptr [esp + 02Fh], 0FFh
call near ptr _ZN15CRealTimeShadow23DrawBorderAroundTextureERK6RwRGBA
mov eax, dword ptr ds:[_ZN10CTimeCycle20m_CurrentStoredValueE]
lea eax, [eax + eax*2]
fld dword ptr [eax*4 + _ZN10CTimeCycle13m_VectorToSunE]
lea eax, [eax*4 + _ZN10CTimeCycle13m_VectorToSunE]
fchs
push 1
fld dword ptr [eax + 4]
sub esp, 8
fchs
mov ecx, edi
fld dword ptr [eax + 8]
fchs
fld st(1)
fxch st(1)
fpatan
fmul dword ptr ds:[_radToDeg]
fchs
fstp dword ptr [esp + 4]
fpatan
fmul dword ptr ds:[_radToDeg]
fstp dword ptr [esp]
call near ptr _ZN15CRealTimeShadow18SetLightPropertiesEffb
add eax, 030h
mov edx, dword ptr [eax]
mov dword ptr [esp + 018h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], ecx
mov edx, dword ptr [eax + 8]
lea ecx, [esp + 018h]
mov dword ptr [esp + 020h], edx
call near ptr _ZN7CVector9NormaliseEv
lea eax, [esp + 030h]
push eax
lea ecx, [esp + 030h]
push ecx
lea edx, [esp + 048h]
push edx
lea eax, [esp + 048h]
push eax
lea ecx, [esp + 048h]
push ecx
mov ecx, dword ptr [esp + 02Ch]
lea edx, [esp + 048h]
push edx
mov edx, dword ptr [esp + 034h]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov dword ptr [eax + 4], edx
mov ecx, dword ptr [esp + 044h]
mov dword ptr [eax + 8], ecx
call near ptr _ZN8CShadows19CalcPedShadowValuesE7CVectorPfS1_S1_S1_S1_S1_
fld dword ptr [esp + 050h]
fmul dword ptr ds:[unk_858fa0]
add esp, 024h
push 0
push edi
push 03F800000h
fsubr dword ptr [esp + 018h]
push 0
push 040800000h
fstp dword ptr [esp + 020h]
push esi
fld dword ptr [esp + 048h]
push esi
fmul dword ptr ds:[unk_858fa0]
push esi
push esi
sub esp, 010h
fsubr dword ptr [esp + 044h]
lea edx, [esp + 040h]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 074h]
fmul dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 0Ch]
fld dword ptr [esp + 070h]
fmul dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_858ce8]
fstp dword ptr [esp + 4]
fld dword ptr [esp + 068h]
fmul dword ptr ds:[unk_858ce8]
fstp dword ptr [esp]
push edx
push ebp
push 3
call near ptr _ZN8CShadows23StoreShadowToBeRenderedEhP9RwTextureP7CVectorffffshhhfbfP15CRealTimeShadowb
add esp, 040h
loc_707f34:
pop edi
pop esi
pop ebp
add esp, 018h
ret
db 090h,090h,090h,090h,090h
.text ends
end
