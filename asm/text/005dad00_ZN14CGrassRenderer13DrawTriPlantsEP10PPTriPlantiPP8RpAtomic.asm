.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z14RwMatrixUpdateP11RwMatrixTag:near
extern _Z16RwFrameTranslateP7RwFramePK5RwV3d15RwOpCombineType:near
extern _Z25RpGeometryForAllMaterialsP10RpGeometryPFP10RpMaterialS2_PvES3_:near
extern _ZN14CGrassRenderer11m_closeDistE:byte
extern _ZN14CGrassRenderer13m_windBendingE:byte
extern _ZN14CGrassRenderer14m_vecCameraPosE:byte
extern _ZN14CGrassRenderer9m_farDistE:byte
extern _ZN4Fx_c12GetFxQualityEv:near
extern __ftol2:near
extern _floor:near
extern _rand:near
extern _srand:near
extern _ZN14CGrassRenderer18GenPointInTriangleEP7CVectorPKS0_S3_S3_ff:near
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern g_blendDist_:byte
extern g_fx:byte
extern _Z24setMatColourAndTextureCBP10RpMaterialPv:near
extern sniperZoomValue:byte
extern tmptexture_:byte
extern unk_858b8c:byte
extern unk_858c7c:byte
extern unk_858ca0:byte
extern unk_c02de0:byte
extern unk_c02de4:byte
public _ZN14CGrassRenderer13DrawTriPlantsEP10PPTriPlantiPP8RpAtomicP11RwMatrixTag
public loc_5dad30
public loc_5dad82
public loc_5dad92
public loc_5daded
public loc_5dae36
public loc_5dae58
public loc_5dae61
public loc_5dae82
public loc_5daef0
public loc_5daf9f
public loc_5db042
public loc_5db04c
public loc_5db082
.text segment byte public use32 'CODE'
_ZN14CGrassRenderer13DrawTriPlantsEP10PPTriPlantiPP8RpAtomicP11RwMatrixTag:
sub esp, 038h
mov eax, dword ptr [esp + 040h]
test eax, eax
mov dword ptr [esp + 0Ch], 0
jle near ptr loc_5db082
push ebx
push ebp
push esi
mov esi, dword ptr [esp + 048h]
lea eax, [esi + 018h]
lea ecx, [esi + 0Ch]
push edi
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 014h], ecx
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5dad30:
fld dword ptr [esi + 024h]
mov ecx, offset g_fx
fsub dword ptr ds:[_ZN14CGrassRenderer14m_vecCameraPosE]
fld dword ptr [esi + 028h]
fsub dword ptr ds:[unk_c02de0]
fld dword ptr [esi + 02Ch]
fsub dword ptr ds:[unk_c02de4]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fstp dword ptr [esp + 024h]
call near ptr _ZN4Fx_c12GetFxQualityEv
cmp eax, 2
jl short loc_5dad82
mov edx, dword ptr ds:[_ZN14CGrassRenderer9m_farDistE]
mov dword ptr [esp + 020h], edx
jmp short loc_5dad92
loc_5dad82:
fld dword ptr ds:[_ZN14CGrassRenderer9m_farDistE]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 020h]
loc_5dad92:
fld dword ptr [esp + 020h]
fadd dword ptr ds:[g_blendDist_]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 024h]
fcomp dword ptr [esp + 028h]
fnstsw ax
test ah, 041h
je near ptr loc_5db04c
movzx eax, word ptr [esi + 030h]
fld dword ptr [esi + 048h]
mov ecx, dword ptr [esp + 054h]
mov ebx, dword ptr [ecx + eax*4]
mov ebp, dword ptr [ebx + 4]
lea edi, [ebp + 010h]
call near ptr __ftol2
push eax
call near ptr _srand
fld dword ptr [esp + 028h]
mov cl, byte ptr [esi + 043h]
fcomp dword ptr [esp + 024h]
add esp, 4
fnstsw ax
test ah, 5
jp short loc_5daded
mov byte ptr [esp + 013h], cl
jmp short loc_5dae61
loc_5daded:
fld dword ptr [esp + 028h]
movzx edx, cl
fsub dword ptr [esp + 024h]
mov dword ptr [esp + 028h], edx
sub esp, 8
fimul dword ptr [esp + 030h]
fmul dword ptr ds:[g_blendDistInv_]
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
fcom dword ptr ds:[sniperZoomValue]
fnstsw ax
test ah, 5
jnp short loc_5dae36
fstp st(0)
fld dword ptr ds:[sniperZoomValue]
loc_5dae36:
call near ptr __ftol2
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_5dae58
fstp st(0)
fld dword ptr ds:[fZero]
loc_5dae58:
call near ptr __ftol2
mov byte ptr [esp + 013h], al
loc_5dae61:
movzx eax, byte ptr [esi + 044h]
mov dword ptr [esp + 028h], eax
fild dword ptr [esp + 028h]
fcom dword ptr ds:[sniperZoomValue]
fnstsw ax
test ah, 5
jnp short loc_5dae82
fstp st(0)
fld dword ptr ds:[sniperZoomValue]
loc_5dae82:
call near ptr __ftol2
movzx ecx, byte ptr [esi + 040h]
movzx edx, byte ptr [esi + 041h]
movzx eax, ax
imul ecx, eax
imul edx, eax
sar ecx, 8
mov byte ptr [esp + 010h], cl
movzx ecx, byte ptr [esi + 042h]
imul ecx, eax
mov eax, dword ptr [esi + 03Ch]
sar edx, 8
sar ecx, 8
mov byte ptr [esp + 012h], cl
mov byte ptr [esp + 011h], dl
mov edx, dword ptr [esp + 010h]
lea ecx, [esp + 028h]
push ecx
mov dword ptr [esp + 02Ch], edx
mov edx, dword ptr [ebx + 018h]
push offset _Z24setMatColourAndTextureCBP10RpMaterialPv
push edx
mov dword ptr ds:[tmptexture_], eax
call near ptr _Z25RpGeometryForAllMaterialsP10RpGeometryPFP10RpMaterialS2_PvES3_
movzx eax, word ptr [esi + 032h]
add esp, 0Ch
test eax, eax
jle near ptr loc_5db04c
mov dword ptr [esp + 028h], eax
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_5daef0:
call near ptr _rand
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858c7c]
fstp dword ptr [esp + 02Ch]
call near ptr _rand
mov ecx, dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 018h]
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858c7c]
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
push eax
mov eax, dword ptr [esp + 018h]
push ecx
push edx
push eax
lea ecx, [esp + 04Ch]
push esi
push ecx
call near ptr _ZN14CGrassRenderer18GenPointInTriangleEP7CVectorPKS0_S3_S3_ff
fld dword ptr [esp + 054h]
fsub dword ptr ds:[_ZN14CGrassRenderer14m_vecCameraPosE]
add esp, 018h
fld dword ptr [esp + 040h]
fsub dword ptr ds:[unk_c02de0]
fld dword ptr [esp + 044h]
fsub dword ptr ds:[unk_c02de4]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fld dword ptr ds:[_ZN14CGrassRenderer11m_closeDistE]
fsub dword ptr ds:[unk_858ca0]
fcompp
fnstsw ax
test ah, 041h
jne short loc_5daf9f
call near ptr _rand
call near ptr _rand
call near ptr _rand
jmp near ptr loc_5db042
loc_5daf9f:
push 0
lea edx, [esp + 040h]
push edx
push ebp
call near ptr _Z16RwFrameTranslateP7RwFramePK5RwV3d15RwOpCombineType
mov eax, dword ptr [esi + 04Ch]
mov dword ptr [esp + 03Ch], eax
call near ptr _rand
mov dword ptr [esp + 038h], eax
fild dword ptr [esp + 038h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr [esp + 03Ch]
fadd dword ptr [esi + 034h]
fld st(0)
fmul dword ptr [edi]
fstp dword ptr [edi]
fmul dword ptr [edi + 014h]
fstp dword ptr [edi + 014h]
mov ecx, dword ptr [esi + 050h]
mov dword ptr [esp + 040h], ecx
call near ptr _rand
mov dword ptr [esp + 038h], eax
fild dword ptr [esp + 038h]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr [esp + 040h]
fadd dword ptr [esi + 038h]
fmul dword ptr [edi + 028h]
fstp dword ptr [edi + 028h]
mov edx, dword ptr [esi + 058h]
mov dword ptr [esp + 044h], edx
call near ptr _rand
mov dword ptr [esp + 038h], eax
fild dword ptr [esp + 038h]
push edi
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr [esp + 048h]
fadd dword ptr ds:[fOne]
fld dword ptr ds:[_ZN14CGrassRenderer13m_windBendingE]
fmul dword ptr [esi + 054h]
fmulp st(1), st(0)
fst dword ptr [edi + 020h]
fstp dword ptr [edi + 024h]
call near ptr _Z14RwMatrixUpdateP11RwMatrixTag
push ebx
call dword ptr [ebx + 048h]
add esp, 014h
loc_5db042:
dec dword ptr [esp + 028h]
jne near ptr loc_5daef0
loc_5db04c:
mov edx, dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 018h]
mov ebx, dword ptr [esp + 01Ch]
mov eax, 05Ch
add edx, eax
add ecx, eax
add esi, eax
inc ebx
mov dword ptr [esp + 018h], ecx
mov ecx, dword ptr [esp + 050h]
mov eax, ebx
cmp eax, ecx
mov dword ptr [esp + 01Ch], ebx
mov dword ptr [esp + 014h], edx
jl near ptr loc_5dad30
pop edi
pop esi
pop ebp
pop ebx
loc_5db082:
mov eax, 1
add esp, 038h
ret
db 090h,090h,090h,090h,090h
.text ends
end
