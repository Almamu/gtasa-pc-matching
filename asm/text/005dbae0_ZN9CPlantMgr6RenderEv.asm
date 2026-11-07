.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix:near
extern TheCamera:byte
extern _RwEngineInstance:byte
extern _ZN14CGrassRenderer19FlushTriPlantBufferEv:near
extern _ZN25CCustomBuildingDNPipeline17m_fDNBalanceParamE:byte
extern _ZN4Fx_c12GetFxQualityEv:near
extern _ZN9CPlantMgr22PC_PlantSlotTextureTabE:byte
extern __ftol2:near
extern _ZN17CPlantSurfPropMgr17GetSurfPropertiesEt:near
extern fOne:byte
extern g_fx:byte
extern pushTriPlant_:near
extern sniperZoomValue:byte
extern unk_858f10:byte
extern unk_b6f998:byte
extern unk_b6fa74:byte
extern unk_b6fabc:byte
extern unk_c03988:byte
public _ZN9CPlantMgr6RenderEv
public loc_5dbb70
public loc_5dbb96
public loc_5dbba0
public loc_5dbbaa
public loc_5dbbb4
public loc_5dbbbc
public loc_5dbbc4
public loc_5dbbf4
public loc_5dbc3c
public loc_5dbdaa
public loc_5dbdce
public loc_5dbdd9
public loc_5dbe25
public loc_5dbe2c
.text segment byte public use32 'CODE'
_ZN9CPlantMgr6RenderEv:
sub esp, 078h
mov ecx, offset g_fx
call near ptr _ZN4Fx_c12GetFxQualityEv
test eax, eax
db 0Fh,084h,030h,03h,00h,00h ; je 0x5dbe25
mov eax, dword ptr ds:[_RwEngineInstance]
push ebx
push ebp
push esi
push edi
push 0
push 8
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 1
push 6
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 1
push 0Ch
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 5
push 0Ah
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 6
push 0Bh
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 1
push 0Eh
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 0
push 01Eh
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 8
push 01Dh
call dword ptr [ecx + 020h]
add esp, 040h
xor esi, esi
mov dword ptr [esp + 020h], esi
jmp short loc_5dbb70
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_5dbb70:
cmp esi, 3
mov edx, dword ptr [esi*4 + _ZN9CPlantMgr22PC_PlantSlotTextureTabE]
mov edi, dword ptr [esi*4 + unk_c03988]
mov dword ptr [esp + 024h], edx
mov dword ptr [esp + 010h], 0
db 077h,02Dh ; ja 0x5dbbbc
db 0FFh,024h,0B5h ; jmp dword ptr [esi*4 + 0x5dbe2c]
dd offset loc_5dbe2c
loc_5dbb96:
mov dword ptr [esp + 010h], 0
jmp short loc_5dbbbc
loc_5dbba0:
mov dword ptr [esp + 010h], 1
jmp short loc_5dbbbc
loc_5dbbaa:
mov dword ptr [esp + 010h], 2
jmp short loc_5dbbbc
loc_5dbbb4:
mov dword ptr [esp + 010h], 3
loc_5dbbbc:
test edi, edi
je near ptr loc_5dbdd9
loc_5dbbc4:
test byte ptr [edi + 048h], 1
je near ptr loc_5dbdce
movzx ax, byte ptr [edi + 046h]
push eax
call near ptr _ZN17CPlantSurfPropMgr17GetSurfPropertiesEt
lea ecx, [edi + 034h]
add esp, 4
lea ebp, [edi + 024h]
mov dword ptr [esp + 014h], ecx
lea ebx, [edi + 040h]
lea esi, [eax + 014h]
mov dword ptr [esp + 01Ch], 3
loc_5dbbf4:
mov edx, dword ptr [edi + 030h]
push offset unk_b6fa74
mov eax, edx
push eax
push ebp
mov ecx, offset TheCamera
mov dword ptr [esp + 024h], edx
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
jne short loc_5dbc3c
mov al, byte ptr ds:[unk_b6f998]
test al, al
je near ptr loc_5dbdaa
mov ecx, dword ptr [esp + 018h]
push offset unk_b6fabc
push ecx
push ebp
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
je near ptr loc_5dbdaa
loc_5dbc3c:
mov ax, word ptr [esi - 010h]
db 066h,03Dh,0FFh,0FFh ; cmp ax, 0xffff
je near ptr loc_5dbdaa
mov edx, edi
fld dword ptr ds:[_ZN25CCustomBuildingDNPipeline17m_fDNBalanceParamE]
mov ecx, dword ptr [edx]
mov dword ptr [esp + 02Ch], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 030h], ecx
mov dword ptr [esp + 034h], edx
lea ecx, [edi + 0Ch]
mov edx, dword ptr [ecx]
mov dword ptr [esp + 038h], edx
mov edx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 03Ch], edx
mov dword ptr [esp + 040h], ecx
lea edx, [edi + 018h]
mov ecx, dword ptr [edx]
mov dword ptr [esp + 044h], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 048h], ecx
mov dword ptr [esp + 04Ch], edx
mov ecx, ebp
mov edx, dword ptr [ecx]
mov dword ptr [esp + 050h], edx
mov edx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 054h], edx
xor edx, edx
mov dx, word ptr [ebx]
add dx, 8
mov word ptr [esp + 05Ch], ax
mov eax, dword ptr [esi - 4]
mov dword ptr [esp + 058h], ecx
mov ecx, dword ptr [esi]
mov dword ptr [esp + 060h], eax
mov eax, dword ptr [esp + 024h]
and edx, 0FFF8h
mov word ptr [esp + 05Eh], dx
movzx edx, word ptr [esi - 0Eh]
mov dword ptr [esp + 064h], ecx
mov ecx, dword ptr [eax + edx*4]
mov al, byte ptr [edi + 047h]
mov edx, dword ptr [esi - 0Ch]
mov dword ptr [esp + 068h], ecx
mov cl, al
and cl, 0Fh
mov dword ptr [esp + 06Ch], edx
movzx edx, cl
mov dword ptr [esp + 028h], edx
shr al, 4
movzx eax, al
fild dword ptr [esp + 028h]
mov dword ptr [esp + 028h], eax
fmul dword ptr ds:[unk_858f10]
fld dword ptr ds:[fOne]
fsub st(0), st(2)
fmulp st(1), st(0)
fild dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858f10]
fmul st(0), st(2)
faddp st(1), st(0)
fmul dword ptr ds:[sniperZoomValue]
call near ptr __ftol2
fstp st(0)
movzx ecx, byte ptr [esp + 06Ch]
movzx edx, byte ptr [esp + 06Dh]
movzx eax, al
imul ecx, eax
imul edx, eax
shr ecx, 8
mov byte ptr [esp + 06Ch], cl
movzx ecx, byte ptr [esp + 06Eh]
imul ecx, eax
shr edx, 8
shr ecx, 8
mov byte ptr [esp + 06Dh], dl
mov byte ptr [esp + 06Eh], cl
mov dl, byte ptr [esi - 8]
mov ecx, dword ptr [esp + 014h]
mov al, byte ptr [esi - 7]
mov byte ptr [esp + 070h], dl
mov edx, dword ptr [ecx]
mov ecx, dword ptr [esi + 8]
mov dword ptr [esp + 074h], edx
mov edx, dword ptr [esi + 010h]
mov byte ptr [esp + 071h], al
mov eax, dword ptr [esi + 4]
mov dword ptr [esp + 07Ch], ecx
mov ecx, dword ptr [esp + 010h]
mov dword ptr [esp + 080h], edx
mov dword ptr [esp + 078h], eax
mov eax, dword ptr [esi + 014h]
push ecx
lea edx, [esp + 030h]
push edx
mov dword ptr [esp + 08Ch], eax
call near ptr pushTriPlant_
add esp, 8
loc_5dbdaa:
mov edx, dword ptr [esp + 014h]
mov eax, dword ptr [esp + 01Ch]
add edx, 4
add ebx, 2
add esi, 028h
dec eax
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 01Ch], eax
jne near ptr loc_5dbbf4
mov esi, dword ptr [esp + 020h]
loc_5dbdce:
mov edi, dword ptr [edi + 04Ch]
test edi, edi
jne near ptr loc_5dbbc4
loc_5dbdd9:
call near ptr _ZN14CGrassRenderer19FlushTriPlantBufferEv
inc esi
cmp esi, 4
mov dword ptr [esp + 020h], esi
db 0Fh,08Ch,084h,0FDh,0FFh,0FFh ; jl 0x5dbb70
mov eax, dword ptr ds:[_RwEngineInstance]
push 1
push 8
call dword ptr [eax + 020h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 1
push 6
call dword ptr [ecx + 020h]
mov edx, dword ptr ds:[_RwEngineInstance]
push 7
push 01Dh
call dword ptr [edx + 020h]
mov eax, dword ptr ds:[_RwEngineInstance]
push 0
push 01Eh
call dword ptr [eax + 020h]
add esp, 020h
pop edi
pop esi
pop ebp
pop ebx
loc_5dbe25:
add esp, 078h
ret
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5dbe2c:
dd offset loc_5dbb96
dd offset loc_5dbba0
dd offset loc_5dbbaa
dd offset loc_5dbbb4
nop
nop
nop
nop
.text ends
end
