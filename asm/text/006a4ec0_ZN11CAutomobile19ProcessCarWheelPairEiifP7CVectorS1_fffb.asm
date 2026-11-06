.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Add:near
extern CVector__Scale:near
extern CVector__Sub:near
extern _CHandlingData__isNotFrontDriveVehicle:near
extern _CHandlingData__isNotRearDriveVehicle:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN14SurfaceInfos_c16GetAdhesionGroupEj:near
extern _ZN14SurfaceInfos_c16GetAdhesiveLimitER9CColPoint:near
extern _ZN14SurfaceInfos_c16GetWetMultiplierEj:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CVehicle12ProcessWheelER7CVectorS1_S1_S1_ifffcPfP11tWheelStatet:near
extern _ZN9CPhysical14ApplyTurnForceE7CVectorS0_:near
extern _ZNK14CDamageManager14GetWheelStatusEi:near
extern _fcos:near
extern _fpow:near
extern _fsin:near
extern _max:near
extern dotProduct:near
extern dummy_404350:near
extern dummy_4043E0:near
extern dummy_404420:near
extern dummy_406D70:near
extern dummy_411BA0:near
extern dummy_411BF0:near
extern dummy_41BD00:near
extern dummy_41BD10:near
extern dummy_41BD80:near
extern dummy_47E050:near
extern dummy_4F4CA0:near
extern fMinusOne:byte
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern g_surfaceInfos:byte
extern mod_HandlingManager:byte
extern sub_41bd50:near
extern sub_541f70:near
extern unk_858b1c:byte
extern unk_858b3c:byte
extern unk_858b90:byte
extern unk_858ca0:byte
extern unk_858cdc:byte
extern unk_858ef0:byte
extern unk_859014:byte
extern unk_859994:byte
extern unk_859a94:byte
extern unk_863264:byte
extern unk_871024:byte
public _ZN11CAutomobile19ProcessCarWheelPairEiifP7CVectorS1_fffb
public loc_6a4f01
public loc_6a4f2d
public loc_6a4f5c
public loc_6a4f99
public loc_6a507a
public loc_6a50c2
public loc_6a5100
public loc_6a514e
public loc_6a518c
public loc_6a5196
public loc_6a51bb
public loc_6a51d9
public loc_6a51f6
public loc_6a5214
public loc_6a5222
public loc_6a5236
public loc_6a525a
public loc_6a5277
public loc_6a529b
public loc_6a52a4
public loc_6a52d5
public loc_6a52dc
public loc_6a5477
public loc_6a558e
public loc_6a55db
public loc_6a5682
public loc_6a56ee
public loc_6a572b
public loc_6a573e
public loc_6a576f
public loc_6a5776
public loc_6a5901
public loc_6a59cb
public loc_6a5a02
public loc_6a5a5c
public loc_6a5aa9
public loc_6a5b50
public loc_6a5bbc
public loc_6a5bf9
public loc_6a5c0c
public loc_6a5c68
public loc_6a5cb4
public loc_6a5cb6
public loc_6a5d15
public loc_6a5dc8
public loc_6a5dca
public loc_6a5e0d
public loc_6a5e44
public loc_6a5e9f
public loc_6a5f33
public loc_6a5f35
public loc_6a5f78
public loc_6a5faf
public loc_6a600a
.text segment byte public use32 'CODE'
_ZN11CAutomobile19ProcessCarWheelPairEiifP7CVectorS1_fffb:
push ebp
mov ebp, esp
sub esp, 014Ch
mov dword ptr [ebp - 012Ch], ecx
mov byte ptr [ebp - 5], 0
movzx eax, byte ptr [ebp + 028h]
test eax, eax
je short loc_6a4f01
mov ecx, dword ptr [ebp - 012Ch]
mov edx, dword ptr [ecx + 0384h]
mov al, byte ptr [edx]
push eax
mov ecx, offset mod_HandlingManager
call near ptr _CHandlingData__isNotRearDriveVehicle
movzx ecx, al
test ecx, ecx
je short loc_6a4f01
mov byte ptr [ebp - 5], 1
jmp short loc_6a4f2d
loc_6a4f01:
movzx edx, byte ptr [ebp + 028h]
test edx, edx
jne short loc_6a4f2d
mov eax, dword ptr [ebp - 012Ch]
mov ecx, dword ptr [eax + 0384h]
mov dl, byte ptr [ecx]
push edx
mov ecx, offset mod_HandlingManager
call near ptr _CHandlingData__isNotFrontDriveVehicle
movzx eax, al
test eax, eax
je short loc_6a4f2d
mov byte ptr [ebp - 5], 1
loc_6a4f2d:
mov ecx, dword ptr [ebp - 012Ch]
mov edx, dword ptr [ecx + 0384h]
fld dword ptr ds:[unk_858ca0]
fmul dword ptr [edx + 0C0h]
fstp dword ptr [ebp - 4]
movzx eax, byte ptr [ebp + 028h]
test eax, eax
jne short loc_6a4f5c
fld dword ptr ds:[unk_858ca0]
fsub dword ptr [ebp - 4]
fstp dword ptr [ebp - 4]
loc_6a4f5c:
movzx ecx, byte ptr [ebp + 028h]
test ecx, ecx
jne near ptr loc_6a50c2
mov ecx, dword ptr [ebp - 012Ch]
call near ptr dummy_4F4CA0
movzx edx, al
test edx, edx
je short loc_6a4f99
mov eax, dword ptr [ebp - 012Ch]
mov ecx, dword ptr [eax + 038Ch]
and ecx, 040h
test ecx, ecx
jne short loc_6a4f99
mov dword ptr [ebp + 024h], 0469C4000h
jmp near ptr loc_6a50c2
loc_6a4f99:
movzx edx, byte ptr [ebp - 5]
test edx, edx
je near ptr loc_6a507a
mov eax, dword ptr [ebp - 012Ch]
movzx ecx, word ptr [eax + 086Ah]
test ecx, ecx
je near ptr loc_6a507a
mov dword ptr [ebp + 024h], 0
mov dword ptr [ebp + 01Ch], 0
mov edx, dword ptr [ebp - 012Ch]
fld dword ptr ds:[unk_871024]
fmul dword ptr [edx + 090h]
fstp dword ptr [ebp - 0130h]
mov eax, dword ptr [ebp - 012Ch]
fld dword ptr ds:[unk_859a94]
fdiv dword ptr [eax + 090h]
push ecx
fstp dword ptr [esp]
push 03F800000h
call near ptr _max
add esp, 8
fmul dword ptr [ebp - 0130h]
fstp dword ptr [ebp - 0Ch]
mov ecx, dword ptr [ebp - 012Ch]
call near ptr dummy_41BD80
mov ecx, eax
call near ptr dummy_41BD00
push eax
mov ecx, dword ptr [ebp - 012Ch]
fld dword ptr [ebp - 0Ch]
fmul dword ptr [ecx + 0494h]
push ecx
fstp dword ptr [esp]
lea edx, [ebp - 068h]
push edx
call near ptr CVector__Scale
mov ecx, esp
mov edx, dword ptr [eax]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
mov ecx, dword ptr [ebp + 8]
imul ecx, ecx, 0Ch
mov edx, dword ptr [ebp + 018h]
add edx, ecx
sub esp, 0Ch
mov eax, esp
mov ecx, dword ptr [edx]
mov dword ptr [eax], ecx
mov ecx, dword ptr [edx + 4]
mov dword ptr [eax + 4], ecx
mov edx, dword ptr [edx + 8]
mov dword ptr [eax + 8], edx
mov ecx, dword ptr [ebp - 012Ch]
call near ptr _ZN9CPhysical14ApplyTurnForceE7CVectorS0_
jmp short loc_6a50c2
loc_6a507a:
mov eax, dword ptr [ebp - 012Ch]
mov ecx, dword ptr [eax + 038Ch]
and ecx, 080000h
test ecx, ecx
jne short loc_6a50c2
mov edx, dword ptr [ebp - 012Ch]
mov eax, dword ptr [edx + 0384h]
mov cl, byte ptr [eax]
push ecx
mov ecx, offset mod_HandlingManager
call near ptr _CHandlingData__isNotFrontDriveVehicle
movzx edx, al
test edx, edx
je short loc_6a50c2
mov eax, dword ptr [ebp - 012Ch]
fld dword ptr [ebp + 01Ch]
fmul dword ptr [eax + 08A4h]
fstp dword ptr [ebp + 01Ch]
loc_6a50c2:
mov ecx, dword ptr [ebp + 8]
mov edx, dword ptr [ebp - 012Ch]
fld dword ptr [edx + ecx*4 + 07F4h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_6a5100
mov eax, dword ptr [ebp + 0Ch]
mov ecx, dword ptr [ebp - 012Ch]
fld dword ptr [ecx + eax*4 + 07F4h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_6a5c0c
loc_6a5100:
lea ecx, [ebp - 020h]
call near ptr dummy_404350
lea ecx, [ebp - 04Ch]
call near ptr dummy_404350
lea ecx, [ebp - 040h]
call near ptr dummy_404350
mov byte ptr [ebp - 029h], 0
fld dword ptr [ebp + 010h]
fcomp dword ptr ds:[unk_859014]
fnstsw ax
test ah, 041h
jne short loc_6a514e
mov byte ptr [ebp - 029h], 1
mov edx, dword ptr [ebp + 010h]
push edx
call near ptr _fsin
add esp, 4
fstp dword ptr [ebp - 014h]
mov eax, dword ptr [ebp + 010h]
push eax
call near ptr _fcos
add esp, 4
fstp dword ptr [ebp - 028h]
loc_6a514e:
mov ecx, dword ptr [ebp - 012Ch]
call near ptr dummy_4043E0
test eax, eax
je short loc_6a518c
mov ecx, dword ptr [ebp - 012Ch]
call near ptr dummy_4043E0
cmp eax, 8
je short loc_6a518c
mov ecx, dword ptr [ebp - 012Ch]
mov edx, dword ptr [ecx + 038Ch]
and edx, 8
test edx, edx
je short loc_6a518c
mov dword ptr [ebp - 0134h], 1
jmp short loc_6a5196
loc_6a518c:
mov dword ptr [ebp - 0134h], 0
loc_6a5196:
mov al, byte ptr [ebp - 0134h]
mov byte ptr [ebp - 021h], al
movzx ecx, byte ptr [ebp + 028h]
test ecx, ecx
je short loc_6a5222
movzx edx, byte ptr [ebp - 021h]
test edx, edx
je short loc_6a51bb
mov dword ptr [ebp - 0138h], 03F800000h
jmp short loc_6a51d9
loc_6a51bb:
mov eax, dword ptr [ebp - 012Ch]
mov ecx, dword ptr [eax + 0384h]
fld dword ptr ds:[unk_858ca0]
fmul dword ptr [ecx + 098h]
fstp dword ptr [ebp - 0138h]
loc_6a51d9:
mov edx, dword ptr [ebp - 0138h]
mov dword ptr [ebp - 030h], edx
movzx eax, byte ptr [ebp - 021h]
test eax, eax
je short loc_6a51f6
mov dword ptr [ebp - 013Ch], 03F800000h
jmp short loc_6a5214
loc_6a51f6:
mov ecx, dword ptr [ebp - 012Ch]
mov edx, dword ptr [ecx + 0384h]
fld dword ptr ds:[unk_858ca0]
fmul dword ptr [edx + 0A8h]
fstp dword ptr [ebp - 013Ch]
loc_6a5214:
mov eax, dword ptr [ebp - 013Ch]
mov dword ptr [ebp - 054h], eax
jmp near ptr loc_6a52a4
loc_6a5222:
movzx ecx, byte ptr [ebp - 021h]
test ecx, ecx
je short loc_6a5236
mov dword ptr [ebp - 0140h], 03F800000h
jmp short loc_6a525a
loc_6a5236:
mov edx, dword ptr [ebp - 012Ch]
mov eax, dword ptr [edx + 0384h]
fld dword ptr ds:[unk_858ca0]
fmul dword ptr [eax + 098h]
fsubr dword ptr ds:[unk_858ca0]
fstp dword ptr [ebp - 0140h]
loc_6a525a:
mov ecx, dword ptr [ebp - 0140h]
mov dword ptr [ebp - 030h], ecx
movzx edx, byte ptr [ebp - 021h]
test edx, edx
je short loc_6a5277
mov dword ptr [ebp - 0144h], 03F800000h
jmp short loc_6a529b
loc_6a5277:
mov eax, dword ptr [ebp - 012Ch]
mov ecx, dword ptr [eax + 0384h]
fld dword ptr ds:[unk_858ca0]
fmul dword ptr [ecx + 0A8h]
fsubr dword ptr ds:[unk_858ca0]
fstp dword ptr [ebp - 0144h]
loc_6a529b:
mov edx, dword ptr [ebp - 0144h]
mov dword ptr [ebp - 054h], edx
loc_6a52a4:
mov eax, dword ptr [ebp + 8]
mov ecx, dword ptr [ebp - 012Ch]
fld dword ptr [ecx + eax*4 + 07F4h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_6a573e
movzx edx, byte ptr [ebp - 5]
test edx, edx
je short loc_6a52d5
mov eax, dword ptr [ebp + 020h]
mov dword ptr [ebp - 010h], eax
jmp short loc_6a52dc
loc_6a52d5:
mov dword ptr [ebp - 010h], 0
loc_6a52dc:
mov ecx, dword ptr [ebp - 012Ch]
call near ptr dummy_41BD80
mov ecx, eax
call near ptr dummy_41BD10
mov ecx, dword ptr [eax]
mov dword ptr [ebp - 020h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [ebp - 01Ch], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ebp - 018h], eax
mov ecx, dword ptr [ebp + 8]
imul ecx, ecx, 02Ch
mov edx, dword ptr [ebp - 012Ch]
lea ecx, [edx + ecx*1 + 0724h]
call near ptr dummy_411BA0
push eax
lea eax, [ebp - 020h]
push eax
call near ptr dotProduct
add esp, 8
fstp dword ptr [ebp - 058h]
mov ecx, dword ptr [ebp + 8]
imul ecx, ecx, 02Ch
mov edx, dword ptr [ebp - 012Ch]
lea ecx, [edx + ecx*1 + 0724h]
call near ptr dummy_411BA0
push eax
mov eax, dword ptr [ebp - 058h]
push eax
lea ecx, [ebp - 074h]
push ecx
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea ecx, [ebp - 020h]
call near ptr dummy_406D70
lea ecx, [ebp - 020h]
call near ptr _ZN7CVector9NormaliseEv
mov edx, dword ptr [ebp + 8]
imul edx, edx, 02Ch
mov eax, dword ptr [ebp - 012Ch]
lea ecx, [eax + edx*1 + 0724h]
call near ptr dummy_411BA0
push eax
lea ecx, [ebp - 020h]
push ecx
lea edx, [ebp - 080h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
mov ecx, dword ptr [eax]
mov dword ptr [ebp - 04Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [ebp - 048h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ebp - 044h], eax
lea ecx, [ebp - 04Ch]
call near ptr _ZN7CVector9NormaliseEv
movzx ecx, byte ptr [ebp - 029h]
test ecx, ecx
je near ptr loc_6a5477
mov ecx, dword ptr [ebp - 012Ch]
call near ptr dummy_404420
cmp eax, 0208h
je near ptr loc_6a5477
lea edx, [ebp - 04Ch]
push edx
mov eax, dword ptr [ebp - 014h]
push eax
lea ecx, [ebp - 08Ch]
push ecx
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea edx, [ebp - 020h]
push edx
mov eax, dword ptr [ebp - 028h]
push eax
lea ecx, [ebp - 098h]
push ecx
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea edx, [ebp - 0A4h]
push edx
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, dword ptr [eax]
mov dword ptr [ebp - 040h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [ebp - 03Ch], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ebp - 038h], eax
lea ecx, [ebp - 04Ch]
push ecx
mov edx, dword ptr [ebp - 028h]
push edx
lea eax, [ebp - 0B0h]
push eax
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea ecx, [ebp - 020h]
push ecx
mov edx, dword ptr [ebp - 014h]
push edx
lea eax, [ebp - 0BCh]
push eax
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea ecx, [ebp - 0C8h]
push ecx
call near ptr CVector__Add
add esp, 0Ch
mov edx, dword ptr [eax]
mov dword ptr [ebp - 04Ch], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [ebp - 048h], ecx
mov edx, dword ptr [eax + 8]
mov dword ptr [ebp - 044h], edx
mov eax, dword ptr [ebp - 040h]
mov dword ptr [ebp - 020h], eax
mov ecx, dword ptr [ebp - 03Ch]
mov dword ptr [ebp - 01Ch], ecx
mov edx, dword ptr [ebp - 038h]
mov dword ptr [ebp - 018h], edx
loc_6a5477:
push 03Ch
mov eax, dword ptr [ebp + 8]
imul eax, eax, 02Ch
mov ecx, dword ptr [ebp - 012Ch]
lea ecx, [ecx + eax*1 + 0724h]
call near ptr dummy_411BF0
mov edx, dword ptr [ebp + 8]
imul edx, edx, 02Ch
mov eax, dword ptr [ebp - 012Ch]
lea ecx, [eax + edx*1 + 0724h]
push ecx
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c16GetAdhesiveLimitER9CColPoint
fmul dword ptr [ebp + 01Ch]
fstp dword ptr [ebp - 050h]
mov ecx, dword ptr [ebp - 012Ch]
call near ptr sub_541f70
movzx edx, al
test edx, edx
je near ptr loc_6a55db
mov eax, dword ptr [ebp + 8]
imul eax, eax, 02Ch
mov ecx, dword ptr [ebp - 012Ch]
lea ecx, [ecx + eax*1 + 0724h]
call near ptr dummy_47E050
movzx edx, al
push edx
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c16GetWetMultiplierEj
fmul dword ptr [ebp - 050h]
fstp dword ptr [ebp - 050h]
mov eax, dword ptr [ebp + 8]
mov ecx, dword ptr [ebp - 012Ch]
fld dword ptr ds:[fOne]
fsub dword ptr [ecx + eax*4 + 07D4h]
fmul dword ptr ds:[unk_858b90]
mov edx, dword ptr [ebp - 012Ch]
mov eax, dword ptr [edx + 0384h]
fmul dword ptr [eax + 0ACh]
fmul dword ptr [ebp - 4]
push ecx
fstp dword ptr [esp]
push 040000000h
call near ptr _max
add esp, 8
fmul dword ptr [ebp - 050h]
fstp dword ptr [ebp - 050h]
mov ecx, dword ptr [ebp - 012Ch]
mov edx, dword ptr [ecx + 038Ch]
and edx, 0200000h
test edx, edx
je short loc_6a558e
mov eax, dword ptr [ebp + 8]
imul eax, eax, 02Ch
mov ecx, dword ptr [ebp - 012Ch]
lea ecx, [ecx + eax*1 + 0724h]
call near ptr dummy_47E050
movzx edx, al
push edx
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c16GetAdhesionGroupEj
cmp eax, 2
jle short loc_6a558e
fld dword ptr [ebp - 050h]
fmul dword ptr ds:[unk_859994]
fstp dword ptr [ebp - 050h]
jmp short loc_6a55db
loc_6a558e:
mov eax, dword ptr [ebp - 012Ch]
mov ecx, dword ptr [eax + 038Ch]
and ecx, 0100000h
test ecx, ecx
je short loc_6a55db
mov edx, dword ptr [ebp + 8]
imul edx, edx, 02Ch
mov eax, dword ptr [ebp - 012Ch]
lea ecx, [eax + edx*1 + 0724h]
call near ptr dummy_47E050
movzx ecx, al
push ecx
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c16GetAdhesionGroupEj
cmp eax, 2
jle short loc_6a55db
fld dword ptr [ebp - 050h]
fmul dword ptr ds:[unk_863264]
fstp dword ptr [ebp - 050h]
loc_6a55db:
mov edx, dword ptr [ebp + 8]
mov eax, dword ptr [ebp - 012Ch]
mov ecx, dword ptr [eax + edx*4 + 0968h]
mov dword ptr [ebp - 034h], ecx
mov edx, dword ptr [ebp + 8]
push edx
mov ecx, dword ptr [ebp - 012Ch]
add ecx, 05A0h
call near ptr _ZNK14CDamageManager14GetWheelStatusEi
cmp eax, 1
jne short loc_6a5682
push 1
lea eax, [ebp - 034h]
push eax
mov ecx, dword ptr [ebp + 8]
mov edx, dword ptr [ebp - 012Ch]
lea eax, [edx + ecx*4 + 0858h]
push eax
mov cl, byte ptr [ebp + 8]
push ecx
mov edx, dword ptr [ebp - 012Ch]
fld dword ptr [ebp - 050h]
fmul dword ptr [edx + 05A0h]
fmul dword ptr [ebp - 054h]
push ecx
fstp dword ptr [esp]
fld dword ptr [ebp + 024h]
fmul dword ptr [ebp - 030h]
push ecx
fstp dword ptr [esp]
mov eax, dword ptr [ebp - 010h]
push eax
mov ecx, dword ptr [ebp - 012Ch]
movzx edx, byte ptr [ecx + 0960h]
push edx
mov eax, dword ptr [ebp + 8]
imul eax, eax, 0Ch
mov ecx, dword ptr [ebp + 018h]
add ecx, eax
push ecx
mov edx, dword ptr [ebp + 8]
imul edx, edx, 0Ch
mov eax, dword ptr [ebp + 014h]
add eax, edx
push eax
lea ecx, [ebp - 04Ch]
push ecx
lea edx, [ebp - 020h]
push edx
mov ecx, dword ptr [ebp - 012Ch]
call near ptr _ZN8CVehicle12ProcessWheelER7CVectorS1_S1_S1_ifffcPfP11tWheelStatet
jmp short loc_6a56ee
loc_6a5682:
push 0
lea eax, [ebp - 034h]
push eax
mov ecx, dword ptr [ebp + 8]
mov edx, dword ptr [ebp - 012Ch]
lea eax, [edx + ecx*4 + 0858h]
push eax
mov cl, byte ptr [ebp + 8]
push ecx
fld dword ptr [ebp - 050h]
fmul dword ptr [ebp - 054h]
push ecx
fstp dword ptr [esp]
fld dword ptr [ebp + 024h]
fmul dword ptr [ebp - 030h]
push ecx
fstp dword ptr [esp]
mov edx, dword ptr [ebp - 010h]
push edx
mov eax, dword ptr [ebp - 012Ch]
movzx ecx, byte ptr [eax + 0960h]
push ecx
mov edx, dword ptr [ebp + 8]
imul edx, edx, 0Ch
mov eax, dword ptr [ebp + 018h]
add eax, edx
push eax
mov ecx, dword ptr [ebp + 8]
imul ecx, ecx, 0Ch
mov edx, dword ptr [ebp + 014h]
add edx, ecx
push edx
lea eax, [ebp - 04Ch]
push eax
lea ecx, [ebp - 020h]
push ecx
mov ecx, dword ptr [ebp - 012Ch]
call near ptr _ZN8CVehicle12ProcessWheelER7CVectorS1_S1_S1_ifffcPfP11tWheelStatet
loc_6a56ee:
movzx edx, byte ptr [ebp - 5]
test edx, edx
je short loc_6a572b
mov eax, dword ptr [ebp - 012Ch]
fld dword ptr [eax + 049Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_6a572b
cmp dword ptr [ebp - 034h], 1
jne short loc_6a572b
mov ecx, dword ptr [ebp + 8]
mov edx, dword ptr [ebp - 012Ch]
mov dword ptr [edx + ecx*4 + 0968h], 0
jmp short loc_6a573e
loc_6a572b:
mov eax, dword ptr [ebp + 8]
mov ecx, dword ptr [ebp - 012Ch]
mov edx, dword ptr [ebp - 034h]
mov dword ptr [ecx + eax*4 + 0968h], edx
loc_6a573e:
mov eax, dword ptr [ebp + 0Ch]
mov ecx, dword ptr [ebp - 012Ch]
fld dword ptr [ecx + eax*4 + 07F4h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_6a5c0c
movzx edx, byte ptr [ebp - 5]
test edx, edx
je short loc_6a576f
mov eax, dword ptr [ebp + 020h]
mov dword ptr [ebp - 010h], eax
jmp short loc_6a5776
loc_6a576f:
mov dword ptr [ebp - 010h], 0
loc_6a5776:
mov ecx, dword ptr [ebp - 012Ch]
call near ptr dummy_41BD80
mov ecx, eax
call near ptr dummy_41BD10
mov ecx, dword ptr [eax]
mov dword ptr [ebp - 020h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [ebp - 01Ch], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ebp - 018h], eax
mov ecx, dword ptr [ebp + 0Ch]
imul ecx, ecx, 02Ch
mov edx, dword ptr [ebp - 012Ch]
lea ecx, [edx + ecx*1 + 0724h]
call near ptr dummy_411BA0
push eax
lea eax, [ebp - 020h]
push eax
call near ptr dotProduct
add esp, 8
fstp dword ptr [ebp - 05Ch]
mov ecx, dword ptr [ebp + 0Ch]
imul ecx, ecx, 02Ch
mov edx, dword ptr [ebp - 012Ch]
lea ecx, [edx + ecx*1 + 0724h]
call near ptr dummy_411BA0
push eax
mov eax, dword ptr [ebp - 05Ch]
push eax
lea ecx, [ebp - 0D4h]
push ecx
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea ecx, [ebp - 020h]
call near ptr dummy_406D70
lea ecx, [ebp - 020h]
call near ptr _ZN7CVector9NormaliseEv
mov edx, dword ptr [ebp + 0Ch]
imul edx, edx, 02Ch
mov eax, dword ptr [ebp - 012Ch]
lea ecx, [eax + edx*1 + 0724h]
call near ptr dummy_411BA0
push eax
lea ecx, [ebp - 020h]
push ecx
lea edx, [ebp - 0E0h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
mov ecx, dword ptr [eax]
mov dword ptr [ebp - 04Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [ebp - 048h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ebp - 044h], eax
lea ecx, [ebp - 04Ch]
call near ptr _ZN7CVector9NormaliseEv
movzx ecx, byte ptr [ebp - 029h]
test ecx, ecx
je near ptr loc_6a5901
lea edx, [ebp - 04Ch]
push edx
mov eax, dword ptr [ebp - 014h]
push eax
lea ecx, [ebp - 0ECh]
push ecx
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea edx, [ebp - 020h]
push edx
mov eax, dword ptr [ebp - 028h]
push eax
lea ecx, [ebp - 0F8h]
push ecx
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea edx, [ebp - 0104h]
push edx
call near ptr CVector__Sub
add esp, 0Ch
mov ecx, dword ptr [eax]
mov dword ptr [ebp - 040h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [ebp - 03Ch], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ebp - 038h], eax
lea ecx, [ebp - 04Ch]
push ecx
mov edx, dword ptr [ebp - 028h]
push edx
lea eax, [ebp - 0110h]
push eax
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea ecx, [ebp - 020h]
push ecx
mov edx, dword ptr [ebp - 014h]
push edx
lea eax, [ebp - 011Ch]
push eax
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea ecx, [ebp - 0128h]
push ecx
call near ptr CVector__Add
add esp, 0Ch
mov edx, dword ptr [eax]
mov dword ptr [ebp - 04Ch], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [ebp - 048h], ecx
mov edx, dword ptr [eax + 8]
mov dword ptr [ebp - 044h], edx
mov eax, dword ptr [ebp - 040h]
mov dword ptr [ebp - 020h], eax
mov ecx, dword ptr [ebp - 03Ch]
mov dword ptr [ebp - 01Ch], ecx
mov edx, dword ptr [ebp - 038h]
mov dword ptr [ebp - 018h], edx
loc_6a5901:
push 03Ch
mov eax, dword ptr [ebp + 0Ch]
imul eax, eax, 02Ch
mov ecx, dword ptr [ebp - 012Ch]
lea ecx, [ecx + eax*1 + 0724h]
call near ptr dummy_411BF0
mov edx, dword ptr [ebp + 0Ch]
imul edx, edx, 02Ch
mov eax, dword ptr [ebp - 012Ch]
lea ecx, [eax + edx*1 + 0724h]
push ecx
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c16GetAdhesiveLimitER9CColPoint
fmul dword ptr [ebp + 01Ch]
fstp dword ptr [ebp - 050h]
mov ecx, dword ptr [ebp - 012Ch]
call near ptr sub_541f70
movzx edx, al
test edx, edx
je near ptr loc_6a5aa9
mov eax, dword ptr [ebp + 0Ch]
imul eax, eax, 02Ch
mov ecx, dword ptr [ebp - 012Ch]
lea ecx, [ecx + eax*1 + 0724h]
call near ptr dummy_47E050
movzx edx, al
push edx
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c16GetWetMultiplierEj
fmul dword ptr [ebp - 050h]
fstp dword ptr [ebp - 050h]
mov eax, dword ptr [ebp + 0Ch]
mov ecx, dword ptr [ebp - 012Ch]
fld dword ptr ds:[fOne]
fsub dword ptr [ecx + eax*4 + 07D4h]
fmul dword ptr ds:[unk_858b90]
mov edx, dword ptr [ebp - 012Ch]
mov eax, dword ptr [edx + 0384h]
fmul dword ptr [eax + 0ACh]
fmul dword ptr [ebp - 4]
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 041h
jne short loc_6a59cb
mov dword ptr [ebp - 0148h], 040000000h
jmp short loc_6a5a02
loc_6a59cb:
mov ecx, dword ptr [ebp + 0Ch]
mov edx, dword ptr [ebp - 012Ch]
fld dword ptr ds:[fOne]
fsub dword ptr [edx + ecx*4 + 07D4h]
fmul dword ptr ds:[unk_858b90]
mov eax, dword ptr [ebp - 012Ch]
mov ecx, dword ptr [eax + 0384h]
fmul dword ptr [ecx + 0ACh]
fmul dword ptr [ebp - 4]
fstp dword ptr [ebp - 0148h]
loc_6a5a02:
fld dword ptr [ebp - 050h]
fmul dword ptr [ebp - 0148h]
fstp dword ptr [ebp - 050h]
mov edx, dword ptr [ebp - 012Ch]
mov eax, dword ptr [edx + 038Ch]
and eax, 0200000h
test eax, eax
je short loc_6a5a5c
mov ecx, dword ptr [ebp + 0Ch]
imul ecx, ecx, 02Ch
mov edx, dword ptr [ebp - 012Ch]
lea ecx, [edx + ecx*1 + 0724h]
call near ptr dummy_47E050
movzx eax, al
push eax
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c16GetAdhesionGroupEj
cmp eax, 2
jle short loc_6a5a5c
fld dword ptr [ebp - 050h]
fmul dword ptr ds:[unk_859994]
fstp dword ptr [ebp - 050h]
jmp short loc_6a5aa9
loc_6a5a5c:
mov ecx, dword ptr [ebp - 012Ch]
mov edx, dword ptr [ecx + 038Ch]
and edx, 0100000h
test edx, edx
je short loc_6a5aa9
mov eax, dword ptr [ebp + 0Ch]
imul eax, eax, 02Ch
mov ecx, dword ptr [ebp - 012Ch]
lea ecx, [ecx + eax*1 + 0724h]
call near ptr dummy_47E050
movzx edx, al
push edx
mov ecx, offset g_surfaceInfos
call near ptr _ZN14SurfaceInfos_c16GetAdhesionGroupEj
cmp eax, 2
jle short loc_6a5aa9
fld dword ptr [ebp - 050h]
fmul dword ptr ds:[unk_863264]
fstp dword ptr [ebp - 050h]
loc_6a5aa9:
mov eax, dword ptr [ebp + 0Ch]
mov ecx, dword ptr [ebp - 012Ch]
mov edx, dword ptr [ecx + eax*4 + 0968h]
mov dword ptr [ebp - 034h], edx
mov eax, dword ptr [ebp + 0Ch]
push eax
mov ecx, dword ptr [ebp - 012Ch]
add ecx, 05A0h
call near ptr _ZNK14CDamageManager14GetWheelStatusEi
cmp eax, 1
jne short loc_6a5b50
push 1
lea ecx, [ebp - 034h]
push ecx
mov edx, dword ptr [ebp + 0Ch]
mov eax, dword ptr [ebp - 012Ch]
lea ecx, [eax + edx*4 + 0858h]
push ecx
mov dl, byte ptr [ebp + 0Ch]
push edx
mov eax, dword ptr [ebp - 012Ch]
fld dword ptr [ebp - 050h]
fmul dword ptr [eax + 05A0h]
fmul dword ptr [ebp - 054h]
push ecx
fstp dword ptr [esp]
fld dword ptr [ebp + 024h]
fmul dword ptr [ebp - 030h]
push ecx
fstp dword ptr [esp]
mov ecx, dword ptr [ebp - 010h]
push ecx
mov edx, dword ptr [ebp - 012Ch]
movzx eax, byte ptr [edx + 0960h]
push eax
mov ecx, dword ptr [ebp + 0Ch]
imul ecx, ecx, 0Ch
mov edx, dword ptr [ebp + 018h]
add edx, ecx
push edx
mov eax, dword ptr [ebp + 0Ch]
imul eax, eax, 0Ch
mov ecx, dword ptr [ebp + 014h]
add ecx, eax
push ecx
lea edx, [ebp - 04Ch]
push edx
lea eax, [ebp - 020h]
push eax
mov ecx, dword ptr [ebp - 012Ch]
call near ptr _ZN8CVehicle12ProcessWheelER7CVectorS1_S1_S1_ifffcPfP11tWheelStatet
jmp short loc_6a5bbc
loc_6a5b50:
push 0
lea ecx, [ebp - 034h]
push ecx
mov edx, dword ptr [ebp + 0Ch]
mov eax, dword ptr [ebp - 012Ch]
lea ecx, [eax + edx*4 + 0858h]
push ecx
mov dl, byte ptr [ebp + 0Ch]
push edx
fld dword ptr [ebp - 050h]
fmul dword ptr [ebp - 054h]
push ecx
fstp dword ptr [esp]
fld dword ptr [ebp + 024h]
fmul dword ptr [ebp - 030h]
push ecx
fstp dword ptr [esp]
mov eax, dword ptr [ebp - 010h]
push eax
mov ecx, dword ptr [ebp - 012Ch]
movzx edx, byte ptr [ecx + 0960h]
push edx
mov eax, dword ptr [ebp + 0Ch]
imul eax, eax, 0Ch
mov ecx, dword ptr [ebp + 018h]
add ecx, eax
push ecx
mov edx, dword ptr [ebp + 0Ch]
imul edx, edx, 0Ch
mov eax, dword ptr [ebp + 014h]
add eax, edx
push eax
lea ecx, [ebp - 04Ch]
push ecx
lea edx, [ebp - 020h]
push edx
mov ecx, dword ptr [ebp - 012Ch]
call near ptr _ZN8CVehicle12ProcessWheelER7CVectorS1_S1_S1_ifffcPfP11tWheelStatet
loc_6a5bbc:
movzx eax, byte ptr [ebp - 5]
test eax, eax
je short loc_6a5bf9
mov ecx, dword ptr [ebp - 012Ch]
fld dword ptr [ecx + 049Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_6a5bf9
cmp dword ptr [ebp - 034h], 1
jne short loc_6a5bf9
mov edx, dword ptr [ebp + 0Ch]
mov eax, dword ptr [ebp - 012Ch]
mov dword ptr [eax + edx*4 + 0968h], 0
jmp short loc_6a5c0c
loc_6a5bf9:
mov ecx, dword ptr [ebp + 0Ch]
mov edx, dword ptr [ebp - 012Ch]
mov eax, dword ptr [ebp - 034h]
mov dword ptr [edx + ecx*4 + 0968h], eax
loc_6a5c0c:
movzx ecx, byte ptr [ebp + 028h]
test ecx, ecx
jne near ptr loc_6a5d15
mov edx, dword ptr [ebp - 012Ch]
mov eax, dword ptr [edx + 038Ch]
and eax, 080000h
test eax, eax
jne near ptr loc_6a5d15
mov ecx, dword ptr [ebp - 012Ch]
movzx edx, word ptr [ecx + 086Ah]
test edx, edx
je short loc_6a5cb6
movzx eax, byte ptr [ebp - 5]
test eax, eax
je short loc_6a5cb6
mov ecx, dword ptr [ebp - 012Ch]
cmp dword ptr [ecx + 096Ch], 1
je short loc_6a5c68
mov edx, dword ptr [ebp - 012Ch]
cmp dword ptr [edx + 0974h], 1
jne short loc_6a5cb6
loc_6a5c68:
call near ptr sub_41bd50
fmul dword ptr ds:[unk_858cdc]
mov eax, dword ptr [ebp - 012Ch]
fadd dword ptr [eax + 08A4h]
mov ecx, dword ptr [ebp - 012Ch]
fstp dword ptr [ecx + 08A4h]
mov edx, dword ptr [ebp - 012Ch]
fld dword ptr [edx + 08A4h]
fcomp dword ptr ds:[unk_858b3c]
fnstsw ax
test ah, 041h
jne short loc_6a5cb4
mov eax, dword ptr [ebp - 012Ch]
mov dword ptr [eax + 08A4h], 040400000h
loc_6a5cb4:
jmp short loc_6a5d15
loc_6a5cb6:
mov ecx, dword ptr [ebp - 012Ch]
fld dword ptr [ecx + 08A4h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_6a5d15
mov edx, dword ptr [ebp - 012Ch]
fld dword ptr [edx + 08A4h]
fsub dword ptr ds:[fOne]
fstp dword ptr [ebp - 014Ch]
call near ptr sub_41bd50
push ecx
fstp dword ptr [esp]
push 03F7EB852h
call near ptr _fpow
add esp, 8
fmul dword ptr [ebp - 014Ch]
fadd dword ptr ds:[fOne]
mov eax, dword ptr [ebp - 012Ch]
fstp dword ptr [eax + 08A4h]
loc_6a5d15:
mov ecx, dword ptr [ebp - 012Ch]
mov edx, dword ptr [ecx + 0384h]
mov eax, dword ptr [edx + 0CCh]
and eax, 02000000h
test eax, eax
jne near ptr loc_6a600a
mov ecx, dword ptr [ebp + 8]
mov edx, dword ptr [ebp - 012Ch]
fld dword ptr [edx + ecx*4 + 07F4h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp near ptr loc_6a5e9f
movzx eax, byte ptr [ebp - 5]
test eax, eax
je near ptr loc_6a5e44
fld dword ptr [ebp + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_6a5e44
fld dword ptr [ebp + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6a5dca
mov ecx, dword ptr [ebp + 8]
mov edx, dword ptr [ebp - 012Ch]
fld dword ptr [edx + ecx*4 + 0848h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_6a5dc8
mov eax, dword ptr [ebp + 8]
mov ecx, dword ptr [ebp - 012Ch]
fld dword ptr [ecx + eax*4 + 0848h]
fsub dword ptr ds:[unk_858b1c]
mov edx, dword ptr [ebp + 8]
mov eax, dword ptr [ebp - 012Ch]
fstp dword ptr [eax + edx*4 + 0848h]
loc_6a5dc8:
jmp short loc_6a5e0d
loc_6a5dca:
mov ecx, dword ptr [ebp + 8]
mov edx, dword ptr [ebp - 012Ch]
fld dword ptr [edx + ecx*4 + 0848h]
fcomp dword ptr ds:[fMinusOne]
fnstsw ax
test ah, 041h
jne short loc_6a5e0d
mov eax, dword ptr [ebp + 8]
mov ecx, dword ptr [ebp - 012Ch]
fld dword ptr [ecx + eax*4 + 0848h]
fadd dword ptr ds:[g_blendDistInv_]
mov edx, dword ptr [ebp + 8]
mov eax, dword ptr [ebp - 012Ch]
fstp dword ptr [eax + edx*4 + 0848h]
loc_6a5e0d:
call near ptr sub_41bd50
mov ecx, dword ptr [ebp + 8]
mov edx, dword ptr [ebp - 012Ch]
fmul dword ptr [edx + ecx*4 + 0848h]
mov eax, dword ptr [ebp + 8]
mov ecx, dword ptr [ebp - 012Ch]
fadd dword ptr [ecx + eax*4 + 0828h]
mov edx, dword ptr [ebp + 8]
mov eax, dword ptr [ebp - 012Ch]
fstp dword ptr [eax + edx*4 + 0828h]
jmp short loc_6a5e9f
loc_6a5e44:
mov ecx, dword ptr [ebp + 8]
mov edx, dword ptr [ebp - 012Ch]
fld dword ptr [edx + ecx*4 + 0848h]
fmul dword ptr ds:[unk_858ef0]
mov eax, dword ptr [ebp + 8]
mov ecx, dword ptr [ebp - 012Ch]
fstp dword ptr [ecx + eax*4 + 0848h]
call near ptr sub_41bd50
mov edx, dword ptr [ebp + 8]
mov eax, dword ptr [ebp - 012Ch]
fmul dword ptr [eax + edx*4 + 0848h]
mov ecx, dword ptr [ebp + 8]
mov edx, dword ptr [ebp - 012Ch]
fadd dword ptr [edx + ecx*4 + 0828h]
mov eax, dword ptr [ebp + 8]
mov ecx, dword ptr [ebp - 012Ch]
fstp dword ptr [ecx + eax*4 + 0828h]
loc_6a5e9f:
mov edx, dword ptr [ebp + 0Ch]
mov eax, dword ptr [ebp - 012Ch]
fld dword ptr [eax + edx*4 + 07F4h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp near ptr loc_6a600a
movzx ecx, byte ptr [ebp - 5]
test ecx, ecx
je near ptr loc_6a5faf
fld dword ptr [ebp + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_6a5faf
fld dword ptr [ebp + 020h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6a5f35
mov edx, dword ptr [ebp + 0Ch]
mov eax, dword ptr [ebp - 012Ch]
fld dword ptr [eax + edx*4 + 0848h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_6a5f33
mov ecx, dword ptr [ebp + 0Ch]
mov edx, dword ptr [ebp - 012Ch]
fld dword ptr [edx + ecx*4 + 0848h]
fsub dword ptr ds:[unk_858b1c]
mov eax, dword ptr [ebp + 0Ch]
mov ecx, dword ptr [ebp - 012Ch]
fstp dword ptr [ecx + eax*4 + 0848h]
loc_6a5f33:
jmp short loc_6a5f78
loc_6a5f35:
mov edx, dword ptr [ebp + 0Ch]
mov eax, dword ptr [ebp - 012Ch]
fld dword ptr [eax + edx*4 + 0848h]
fcomp dword ptr ds:[fMinusOne]
fnstsw ax
test ah, 041h
jne short loc_6a5f78
mov ecx, dword ptr [ebp + 0Ch]
mov edx, dword ptr [ebp - 012Ch]
fld dword ptr [edx + ecx*4 + 0848h]
fadd dword ptr ds:[g_blendDistInv_]
mov eax, dword ptr [ebp + 0Ch]
mov ecx, dword ptr [ebp - 012Ch]
fstp dword ptr [ecx + eax*4 + 0848h]
loc_6a5f78:
call near ptr sub_41bd50
mov edx, dword ptr [ebp + 0Ch]
mov eax, dword ptr [ebp - 012Ch]
fmul dword ptr [eax + edx*4 + 0848h]
mov ecx, dword ptr [ebp + 0Ch]
mov edx, dword ptr [ebp - 012Ch]
fadd dword ptr [edx + ecx*4 + 0828h]
mov eax, dword ptr [ebp + 0Ch]
mov ecx, dword ptr [ebp - 012Ch]
fstp dword ptr [ecx + eax*4 + 0828h]
jmp short loc_6a600a
loc_6a5faf:
mov edx, dword ptr [ebp + 0Ch]
mov eax, dword ptr [ebp - 012Ch]
fld dword ptr [eax + edx*4 + 0848h]
fmul dword ptr ds:[unk_858ef0]
mov ecx, dword ptr [ebp + 0Ch]
mov edx, dword ptr [ebp - 012Ch]
fstp dword ptr [edx + ecx*4 + 0848h]
call near ptr sub_41bd50
mov eax, dword ptr [ebp + 0Ch]
mov ecx, dword ptr [ebp - 012Ch]
fmul dword ptr [ecx + eax*4 + 0848h]
mov edx, dword ptr [ebp + 0Ch]
mov eax, dword ptr [ebp - 012Ch]
fadd dword ptr [eax + edx*4 + 0828h]
mov ecx, dword ptr [ebp + 0Ch]
mov edx, dword ptr [ebp - 012Ch]
fstp dword ptr [edx + ecx*4 + 0828h]
loc_6a600a:
mov esp, ebp
pop ebp
ret 024h
.text ends
end
