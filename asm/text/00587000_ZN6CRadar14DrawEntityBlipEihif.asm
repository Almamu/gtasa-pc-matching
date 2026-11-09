.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ?atHandle@?$CPool@VCPed@@@@QAEPAVCVehicle@@I@Z:near
extern ?atHandle@?$CPool@VCVehicle@@@@QAEPAVCVehicle@@I@Z:near
extern CPickup__GetPickupCoords:near
extern _ZNK10CPlaceable10GetHeadingEv:near
extern _CPool_CObject__atHandle:near
extern _Pi:byte
extern _Z17FindPlayerVehicleib:near
extern _Z29FindPlayerCentreOfWorldForMapi:near
extern _ZN10CEntryExit33GetPositionRelativeToOutsideWorldER7CVector:near
extern _ZN11CTheScripts14RadarZoomValueE:byte
extern _ZN11CTheScripts24RadarShowBlipOnAllLevelsE:byte
extern _ZN11CTheScripts25GetActualScriptThingIndexEih:near
extern _ZN11CTheScripts7DbgFlagE:byte
extern _ZN5CRGBAC2Ehhhh:near
extern _ZN6CPools11ms_pPedPoolE:byte
extern _ZN6CPools14ms_pObjectPoolE:byte
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern _ZN6CRadar12m_radarRangeE:byte
extern _ZN6CRadar13ms_RadarTraceE:byte
extern _ZN6CRadar15DrawRadarSpriteEtffh:near
extern _ZN6CRadar15LimitRadarPointER9CVector2D:near
extern _ZN6CRadar15ShowRadarMarkerE7CVectorjf:near
extern _ZN6CRadar17airstrip_locationE:byte
extern _ZN6CRadar19AddBlipToLegendListEhi:near
extern _ZN6CRadar19GetRadarTraceColourEjh:near
extern _ZN6CRadar23DrawRotatingRadarSpriteEP9CSprite2dffff5CRGBA:near
extern _ZN6CRadar23HasThisBlipBeenRevealedEi:near
extern _ZN6CRadar24ShowRadarTraceWithHeightEffjhhhhh:near
extern _ZN6CRadar32TransformRadarPointToScreenSpaceER9CVector2DRKS0_:near
extern _ZN6CRadar35TransformRealWorldPointToRadarSpaceER9CVector2DRKS0_:near
extern _ZN6CTimer31m_snTimeInMillisecondsPauseModeE:byte
extern _ZN8CPickups20GetActualPickupIndexEi:near
extern _ZN8CPickups8aPickUpsE:byte
extern _ZN9CSprite2d20DrawCircleAtNearClipERK9CVector2DfRK5CRGBAi:near
extern __ftol2:near
extern airstrip_table:byte
extern fOne:byte
extern unk_858b1c:byte
extern unk_858b58:byte
extern unk_858b90:byte
extern unk_858c20:byte
extern unk_858ca0:byte
extern unk_858cc8:byte
extern unk_859000:byte
extern unk_859520:byte
extern unk_859524:byte
extern unk_8595ec:byte
extern unk_85991c:byte
extern unk_8599d0:byte
extern unk_866b78:byte
extern unk_8d06e4:byte
extern unk_8d06e8:byte
extern unk_8d06ec:byte
extern unk_a94d68:byte
extern unk_b6f081:byte
extern unk_b6f1a8:byte
extern unk_ba678f:byte
extern unk_ba67a1:byte
extern unk_ba8310:byte
extern unk_ba86f4:byte
extern unk_ba86f8:byte
extern unk_ba8708:byte
extern unk_ba870c:byte
extern unk_ba8710:byte
extern unk_ba8714:byte
extern unk_ba8715:byte
extern unk_ba8716:byte
extern unk_baa258:byte
extern unk_baa330:byte
extern unk_baa334:byte
extern unk_baa370:byte
extern unk_baa374:byte
extern unk_baa378:byte
extern unk_baa37c:byte
extern unk_baa380:byte
extern unk_c17044:byte
extern unk_c17048:byte
public _ZN6CRadar14DrawEntityBlipEihif
public loc_58703c
public loc_58704e
public loc_587050
public loc_58706f
public loc_58709c
public loc_5870b0
public loc_5870f6
public loc_58713d
public loc_58717a
public loc_5871d5
public loc_5871e9
public loc_5871fd
public loc_587264
public loc_5872da
public loc_5872f3
public loc_587309
public loc_58737b
public loc_58739b
public loc_5873a2
public loc_5873ba
public loc_5873d2
public loc_5873e9
public loc_5873ec
public loc_58746b
public loc_58746e
public loc_5874ae
public loc_5874b5
public loc_5874d6
public loc_587590
public loc_5875ca
public loc_5875da
public loc_5875f5
public loc_5875fd
public loc_5875ff
public loc_587617
public loc_587627
public loc_58767e
public loc_587713
public loc_587790
public loc_5877c1
public loc_5878ae
public loc_587959
public loc_5879dc
public loc_587a5f
public loc_587b02
public loc_587b35
public loc_587b54
public loc_587b84
public loc_587b8d
public loc_587bac
public loc_587be1
public loc_587bec
.text segment byte public use32 'CODE'
_ZN6CRadar14DrawEntityBlipEihif:
sub esp, 03Ch
push ebx
push ebp
push esi
push edi
mov edi, dword ptr [esp + 050h]
xor eax, eax
lea edi, [edi + edi*4]
shl edi, 3
mov al, byte ptr [edi + unk_ba8716]
xor esi, esi
xor bl, bl
mov dword ptr [esp + 014h], esi
mov dword ptr [esp + 01Ch], esi
shr eax, 2
and eax, 0Fh
dec eax
cmp eax, 7
db 0Fh,087h,0ACh,0Bh,00h,00h ; ja 0x587be1
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x587bec]
dd offset loc_587bec
loc_58703c:
mov eax, dword ptr [edi + unk_ba86f4]
mov ecx, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
push eax
call near ptr ?atHandle@?$CPool@VCVehicle@@@@QAEPAVCVehicle@@I@Z
loc_58704e:
mov ecx, eax
loc_587050:
cmp ecx, esi
mov dword ptr [esp + 014h], ecx
je near ptr loc_587be1
mov eax, dword ptr [ecx + 014h]
cmp eax, esi
je near ptr loc_58746b
add eax, 030h
jmp near ptr loc_58746e
loc_58706f:
mov ecx, dword ptr [edi + unk_ba86f4]
push ecx
mov ecx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
call near ptr ?atHandle@?$CPool@VCPed@@@@QAEPAVCVehicle@@I@Z
cmp eax, esi
je near ptr loc_587be1
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
je short loc_58704e
mov ecx, dword ptr [eax + 058Ch]
jmp short loc_587050
loc_58709c:
mov edx, dword ptr [edi + unk_ba86f4]
mov ecx, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
push edx
call near ptr _CPool_CObject__atHandle
jmp short loc_58704e
loc_5870b0:
mov eax, dword ptr [edi + unk_ba86f4]
push 2
push eax
call near ptr _ZN11CTheScripts25GetActualScriptThingIndexEih
add esp, 8
cmp eax, esi
jl near ptr loc_587be1
imul eax, eax, 07Ch
add eax, offset unk_a94d68
cmp eax, esi
mov dword ptr [esp + 01Ch], eax
je near ptr loc_587be1
add eax, 014h
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 040h], ecx
mov dword ptr [esp + 044h], edx
mov dword ptr [esp + 048h], eax
jmp short loc_58713d
loc_5870f6:
mov ecx, dword ptr [edi + unk_ba86f4]
push ecx
call near ptr _ZN8CPickups20GetActualPickupIndexEi
add esp, 4
cmp eax, esi
jl near ptr loc_587be1
shl eax, 5
add eax, offset _ZN8CPickups8aPickUpsE
cmp eax, esi
je near ptr loc_587be1
lea ecx, [esp + 034h]
push ecx
mov ecx, eax
call near ptr CPickup__GetPickupCoords
mov edx, dword ptr [eax]
mov dword ptr [esp + 040h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 044h], ecx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 048h], edx
loc_58713d:
mov edx, dword ptr [edi + _ZN6CRadar13ms_RadarTraceE]
xor eax, eax
mov al, byte ptr [edi + unk_ba8715]
xor ecx, ecx
mov cl, al
shr cl, 3
and eax, 0FFFFFF01h
and ecx, 0FFFFFF01h
push ecx
push eax
push edx
call near ptr _ZN6CRadar19GetRadarTraceColourEjh
mov esi, eax
mov al, byte ptr [edi + unk_ba8716]
and al, 3
add esp, 0Ch
cmp al, 3
je short loc_58717a
cmp al, 1
jne short loc_5871d5
loc_58717a:
mov al, byte ptr ds:[_ZN11CTheScripts7DbgFlagE]
test al, al
je short loc_5871d5
mov eax, dword ptr [edi + unk_ba8708]
mov edx, dword ptr [esp + 040h]
push eax
mov eax, dword ptr [esp + 048h]
push esi
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 05Ch]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
call near ptr _ZN6CRadar15ShowRadarMarkerE7CVectorjf
fld dword ptr [edi + unk_ba8708]
fsub dword ptr ds:[unk_858b1c]
add esp, 014h
fst dword ptr [edi + unk_ba8708]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp short loc_5871d5
mov dword ptr [edi + unk_ba8708], 040A00000h
loc_5871d5:
mov ecx, dword ptr [edi + unk_ba8710]
test ecx, ecx
je short loc_5871e9
lea eax, [esp + 040h]
push eax
call near ptr _ZN10CEntryExit33GetPositionRelativeToOutsideWorldER7CVector
loc_5871e9:
mov al, byte ptr [edi + unk_ba8716]
and al, 3
cmp al, 3
je short loc_5871fd
cmp al, 2
jne near ptr loc_587be1
loc_5871fd:
mov ecx, dword ptr [esp + 040h]
mov edx, dword ptr [esp + 044h]
lea eax, [esp + 034h]
mov dword ptr [esp + 034h], ecx
push eax
lea ecx, [esp + 02Ch]
push ecx
mov dword ptr [esp + 040h], edx
call near ptr _ZN6CRadar35TransformRealWorldPointToRadarSpaceER9CVector2DRKS0_
lea edx, [esp + 030h]
push edx
call near ptr _ZN6CRadar15LimitRadarPointER9CVector2D
fstp dword ptr [esp + 02Ch]
lea eax, [esp + 034h]
push eax
lea ecx, [esp + 044h]
push ecx
call near ptr _ZN6CRadar32TransformRadarPointToScreenSpaceER9CVector2DRKS0_
mov al, byte ptr [edi + unk_ba8715]
add esp, 014h
test al, 4
je short loc_587264
fld dword ptr [esp + 020h]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_587264
mov al, byte ptr ds:[unk_ba67a1]
test al, al
je near ptr loc_587be1
loc_587264:
mov al, byte ptr ds:[_ZN11CTheScripts14RadarZoomValueE]
test al, al
je near ptr loc_587790
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
jne near ptr loc_587790
mov al, byte ptr [edi + unk_ba8716]
shr al, 2
and al, 0Fh
cmp al, 3
je near ptr loc_587790
cmp al, 7
je near ptr loc_587790
mov al, byte ptr [esp + 054h]
test al, al
jne near ptr loc_587be1
test byte ptr [edi + unk_ba8715], 010h
jne short loc_5872da
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 02Ch]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fsqrt
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jp near ptr loc_587be1
loc_5872da:
mov ecx, dword ptr [esp + 014h]
test ecx, ecx
mov dword ptr [esp + 050h], 0
je short loc_5872f3
call near ptr _ZNK10CPlaceable10GetHeadingEv
fstp dword ptr [esp + 050h]
loc_5872f3:
mov al, byte ptr ds:[unk_ba67a1]
test al, al
je short loc_587309
mov al, byte ptr ds:[unk_ba678f]
test al, al
je near ptr loc_587be1
loc_587309:
mov edx, dword ptr [esp + 048h]
lea eax, [esp + 028h]
push 0
push eax
mov dword ptr [esp + 020h], edx
call near ptr _Z29FindPlayerCentreOfWorldForMapi
fld dword ptr [esp + 020h]
fsub dword ptr ds:[unk_858ca0]
add esp, 8
fcomp dword ptr [esp + 030h]
fnstsw ax
test ah, 041h
jne near ptr loc_587627
mov al, byte ptr ds:[_ZN11CTheScripts24RadarShowBlipOnAllLevelsE]
test al, al
je near ptr loc_587be1
movsx eax, word ptr [edi + unk_ba870c]
push 0
push esi
mov ecx, esi
shr ecx, 8
push ecx
mov ecx, dword ptr [esp + 044h]
mov edx, esi
shr edx, 010h
push edx
mov edx, dword ptr [esp + 044h]
shr esi, 018h
push esi
push eax
push ecx
push edx
call near ptr _ZN6CRadar24ShowRadarTraceWithHeightEffjhhhhh
add esp, 020h
pop edi
pop esi
pop ebp
pop ebx
add esp, 03Ch
ret
loc_58737b:
push esi
push -1
mov byte ptr [esp + 01Bh], 1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 014h]
add esp, 8
cmp ecx, esi
je short loc_58739b
add ecx, 030h
mov dword ptr [esp + 018h], ecx
jmp short loc_5873a2
loc_58739b:
add eax, 4
mov dword ptr [esp + 018h], eax
loc_5873a2:
push esi
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 014h]
add esp, 8
cmp ecx, esi
lea ebp, [ecx + 030h]
jne short loc_5873ba
lea ebp, [eax + 4]
loc_5873ba:
push esi
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 014h]
add esp, 8
cmp ecx, esi
lea ebx, [ecx + 030h]
jne short loc_5873d2
lea ebx, [eax + 4]
loc_5873d2:
push esi
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 014h]
add esp, 8
cmp ecx, esi
je short loc_5873e9
lea eax, [ecx + 030h]
jmp short loc_5873ec
loc_5873e9:
add eax, 4
loc_5873ec:
movzx esi, byte ptr ds:[_ZN6CRadar17airstrip_locationE]
mov edx, dword ptr [esp + 018h]
shl esi, 4
fld dword ptr [esi + unk_8d06e4]
fsub dword ptr [eax + 4]
fld dword ptr [esi + unk_8d06e4]
fsub dword ptr [ebx + 4]
fmulp st(1), st(0)
fld dword ptr [esi + airstrip_table]
fsub dword ptr [edx]
fld dword ptr [esi + airstrip_table]
fsub dword ptr [ebp]
fmulp st(1), st(0)
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[unk_858b58]
fnstsw ax
test ah, 5
jp near ptr loc_587617
mov ebx, dword ptr ds:[unk_baa380]
test bl, 1
jne short loc_5874ae
fld dword ptr [esi + unk_8d06ec]
or ebx, 1
fchs
mov dword ptr ds:[unk_baa380], ebx
call near ptr __ftol2
mov bp, ax
mov word ptr ds:[unk_baa37c], bp
jmp short loc_5874b5
loc_58746b:
lea eax, [ecx + 4]
loc_58746e:
mov edx, dword ptr [eax]
mov dword ptr [esp + 040h], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 044h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 048h], eax
mov dl, byte ptr [ecx + 036h]
and dl, 7
cmp dl, 3
jne near ptr loc_58713d
mov ecx, dword ptr [ecx + 078Ch]
cmp ecx, esi
je near ptr loc_58713d
lea eax, [esp + 040h]
push eax
call near ptr _ZN10CEntryExit33GetPositionRelativeToOutsideWorldER7CVector
jmp near ptr loc_58713d
loc_5874ae:
mov bp, word ptr ds:[unk_baa37c]
loc_5874b5:
test bl, 2
jne short loc_5874d6
fld dword ptr [esi + unk_8d06ec]
or ebx, 2
fchs
mov dword ptr ds:[unk_baa380], ebx
call near ptr __ftol2
mov word ptr ds:[unk_baa378], ax
loc_5874d6:
lea ecx, [edi + unk_ba86f8]
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 048h], ecx
mov dword ptr [esp + 034h], edx
lea ecx, [esp + 034h]
mov dword ptr [esp + 040h], edx
push ecx
lea edx, [esp + 02Ch]
push edx
mov dword ptr [esp + 04Ch], eax
mov dword ptr [esp + 040h], eax
call near ptr _ZN6CRadar35TransformRealWorldPointToRadarSpaceER9CVector2DRKS0_
fld dword ptr [esi + unk_8d06e8]
movsx eax, bp
mov dword ptr [esp + 028h], eax
fmul dword ptr ds:[unk_8595ec]
lea edx, [esp + 03Ch]
fild dword ptr [esp + 028h]
lea eax, [esp + 030h]
push edx
fld st(1)
push eax
fcos
fmul st(0), st(1)
fadd dword ptr [esp + 050h]
fstp dword ptr [esp + 050h]
mov ecx, dword ptr [esp + 050h]
fxch st(1)
mov dword ptr [esp + 044h], ecx
fsin
fmul st(0), st(1)
fsubr dword ptr [esp + 054h]
fst dword ptr [esp + 054h]
fstp st(1)
fstp dword ptr [esp + 048h]
call near ptr _ZN6CRadar35TransformRealWorldPointToRadarSpaceER9CVector2DRKS0_
fld dword ptr [esp + 03Ch]
mov ebx, dword ptr ds:[_ZN6CTimer31m_snTimeInMillisecondsPauseModeE]
fmul dword ptr [esp + 03Ch]
add esp, 010h
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fsqrt
fcom dword ptr ds:[unk_858c20]
fnstsw ax
test ah, 1
je short loc_587590
mov edx, dword ptr ds:[unk_baa374]
mov ecx, ebx
sub ecx, edx
cmp ecx, 3
jbe short loc_5875fd
loc_587590:
add bp, 064h
movsx edx, bp
mov dword ptr [esp + 020h], edx
mov word ptr ds:[unk_baa37c], bp
fild dword ptr [esp + 020h]
fcomp dword ptr [esi + unk_8d06ec]
fnstsw ax
test ah, 041h
jne short loc_5875ca
fld dword ptr [esi + unk_8d06ec]
fchs
call near ptr __ftol2
mov bp, ax
mov word ptr ds:[unk_baa37c], bp
loc_5875ca:
cmp word ptr ds:[unk_baa378], bp
jne short loc_5875da
mov byte ptr ds:[unk_baa370], 0
loc_5875da:
fcomp dword ptr ds:[unk_858c20]
fnstsw ax
test ah, 5
jp short loc_5875f5
mov word ptr ds:[unk_baa378], bp
mov byte ptr ds:[unk_baa370], 1
loc_5875f5:
mov dword ptr ds:[unk_baa374], ebx
jmp short loc_5875ff
loc_5875fd:
fstp st(0)
loc_5875ff:
lea eax, [esp + 028h]
push eax
call near ptr _ZN6CRadar15LimitRadarPointER9CVector2D
fstp st(0)
mov bl, byte ptr [esp + 017h]
add esp, 4
jmp near ptr loc_58713d
loc_587617:
mov bl, byte ptr [esp + 013h]
mov byte ptr ds:[unk_baa370], 0
jmp near ptr loc_58713d
loc_587627:
fld dword ptr [esp + 018h]
fadd dword ptr ds:[unk_858b90]
fcomp dword ptr [esp + 030h]
fnstsw ax
test ah, 5
jp short loc_58767e
mov al, byte ptr ds:[_ZN11CTheScripts24RadarShowBlipOnAllLevelsE]
test al, al
je near ptr loc_587be1
movsx edx, word ptr [edi + unk_ba870c]
push 1
push esi
mov eax, esi
shr eax, 8
push eax
mov eax, dword ptr [esp + 044h]
mov ecx, esi
shr ecx, 010h
push ecx
mov ecx, dword ptr [esp + 044h]
shr esi, 018h
push esi
push edx
push eax
push ecx
call near ptr _ZN6CRadar24ShowRadarTraceWithHeightEffjhhhhh
add esp, 020h
pop edi
pop esi
pop ebp
pop ebx
add esp, 03Ch
ret
loc_58767e:
movzx edx, byte ptr ds:[unk_b6f081]
imul edx, edx, 0238h
cmp word ptr [edx + unk_b6f1a8], 1
mov eax, esi
push 0FFh
jne short loc_587713
shr eax, 8
mov ecx, esi
push eax
shr ecx, 010h
push ecx
shr esi, 018h
push esi
lea ecx, [esp + 030h]
call near ptr _ZN5CRGBAC2Ehhhh
fild dword ptr ds:[unk_c17048]
mov edx, dword ptr [eax]
push edx
fmul dword ptr ds:[unk_859524]
fmul dword ptr ds:[unk_859000]
call near ptr __ftol2
fild dword ptr ds:[unk_c17044]
push eax
fmul dword ptr ds:[unk_859520]
fmul dword ptr ds:[unk_859000]
call near ptr __ftol2
fld dword ptr [esp + 058h]
fadd dword ptr ds:[_Pi]
push eax
mov eax, dword ptr [esp + 044h]
push ecx
mov ecx, dword ptr [esp + 044h]
fstp dword ptr [esp]
push eax
push ecx
push offset unk_baa258
call near ptr _ZN6CRadar23DrawRotatingRadarSpriteEP9CSprite2dffff5CRGBA
add esp, 01Ch
pop edi
pop esi
pop ebp
pop ebx
add esp, 03Ch
ret
loc_587713:
mov edx, esi
shr edx, 8
push edx
shr eax, 010h
push eax
shr esi, 018h
push esi
lea ecx, [esp + 030h]
call near ptr _ZN5CRGBAC2Ehhhh
fild dword ptr ds:[unk_c17048]
mov ecx, dword ptr [eax]
push ecx
fmul dword ptr ds:[unk_859524]
fmul dword ptr ds:[unk_859000]
call near ptr __ftol2
fild dword ptr ds:[unk_c17044]
push eax
fmul dword ptr ds:[unk_859520]
fmul dword ptr ds:[unk_859000]
call near ptr __ftol2
fld dword ptr ds:[unk_ba8310]
fadd dword ptr ds:[_Pi]
mov edx, dword ptr [esp + 040h]
push eax
mov eax, dword ptr [esp + 040h]
push ecx
fsubr dword ptr [esp + 060h]
fstp dword ptr [esp]
push edx
push eax
push offset unk_baa258
call near ptr _ZN6CRadar23DrawRotatingRadarSpriteEP9CSprite2dffff5CRGBA
add esp, 01Ch
pop edi
pop esi
pop ebp
pop ebx
add esp, 03Ch
ret
loc_587790:
mov al, byte ptr [esp + 054h]
test al, al
mov al, byte ptr [edi + unk_ba8714]
jne near ptr loc_587bac
test al, al
jne near ptr loc_587be1
mov cl, byte ptr ds:[unk_ba67a1]
test cl, cl
je short loc_5877c1
mov al, byte ptr ds:[unk_ba678f]
test al, al
je near ptr loc_587be1
loc_5877c1:
mov ebp, dword ptr [esp + 01Ch]
test ebp, ebp
je near ptr loc_5878ae
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 02Ch]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fsqrt
fcomp dword ptr ds:[unk_858c20]
fnstsw ax
test ah, 041h
jp near ptr loc_587b84
test cl, cl
jne near ptr loc_587b8d
fild dword ptr ds:[unk_c17044]
mov ecx, dword ptr [esp + 034h]
mov edx, dword ptr [esp + 038h]
push 0Fh
fmul dword ptr ds:[unk_859520]
push 096h
push 0
push 0
fmul dword ptr ds:[unk_866b78]
mov dword ptr [esp + 038h], ecx
push 0
fdiv dword ptr ds:[_ZN6CRadar12m_radarRangeE]
lea ecx, [esp + 034h]
mov dword ptr [esp + 040h], edx
fmul dword ptr [ebp + 020h]
fmul dword ptr ds:[unk_858cc8]
fstp dword ptr [esp + 030h]
call near ptr _ZN5CRGBAC2Ehhhh
push eax
mov eax, dword ptr [esp + 024h]
push eax
lea ecx, [esp + 034h]
push ecx
call near ptr _ZN9CSprite2d20DrawCircleAtNearClipERK9CVector2DfRK5CRGBAi
mov edx, dword ptr [esp + 044h]
mov eax, dword ptr [esp + 048h]
add esp, 010h
push 0Fh
push 0C8h
push 0DCh
push 0DCh
push 0DCh
lea ecx, [esp + 034h]
mov dword ptr [esp + 03Ch], edx
mov dword ptr [esp + 040h], eax
call near ptr _ZN5CRGBAC2Ehhhh
fild dword ptr ds:[unk_c17044]
push eax
push ecx
fmul dword ptr ds:[unk_859520]
lea ecx, [esp + 034h]
fsubr dword ptr [esp + 028h]
fstp dword ptr [esp]
push ecx
call near ptr _ZN9CSprite2d20DrawCircleAtNearClipERK9CVector2DfRK5CRGBAi
add esp, 010h
jmp near ptr loc_587b84
loc_5878ae:
test bl, bl
je near ptr loc_587b02
test cl, cl
jne near ptr loc_587959
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 02Ch]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 028h]
faddp st(1), st(0)
fsqrt
fcomp dword ptr ds:[unk_858c20]
fnstsw ax
test ah, 5
jp short loc_587959
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[unk_858b58]
fnstsw ax
test ah, 5
jp short loc_587959
push 0FFh
push 0FFh
push 0FFh
push 0FFh
lea ecx, [esp + 030h]
call near ptr _ZN5CRGBAC2Ehhhh
fild dword ptr ds:[unk_c17048]
mov edx, dword ptr [eax]
push edx
fmul dword ptr ds:[unk_859524]
fmul dword ptr ds:[unk_859000]
call near ptr __ftol2
fild dword ptr ds:[unk_c17044]
push eax
fmul dword ptr ds:[unk_859520]
fmul dword ptr ds:[unk_859000]
call near ptr __ftol2
mov ecx, dword ptr [esp + 03Ch]
push eax
mov eax, dword ptr [esp + 044h]
push 0
push eax
push ecx
push offset unk_baa330
call near ptr _ZN6CRadar23DrawRotatingRadarSpriteEP9CSprite2dffff5CRGBA
add esp, 01Ch
loc_587959:
lea edx, [edi + unk_ba86f8]
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 048h], edx
mov dword ptr [esp + 040h], eax
mov dword ptr [esp + 020h], eax
lea edx, [esp + 020h]
lea eax, [esp + 028h]
push edx
push eax
mov dword ptr [esp + 04Ch], ecx
mov dword ptr [esp + 02Ch], ecx
call near ptr _ZN6CRadar35TransformRealWorldPointToRadarSpaceER9CVector2DRKS0_
lea ecx, [esp + 030h]
push ecx
call near ptr _ZN6CRadar15LimitRadarPointER9CVector2D
fstp st(0)
lea edx, [esp + 034h]
lea eax, [esp + 040h]
push edx
push eax
call near ptr _ZN6CRadar32TransformRadarPointToScreenSpaceER9CVector2DRKS0_
mov al, byte ptr ds:[unk_ba67a1]
add esp, 014h
test al, al
je near ptr loc_587a5f
mov al, byte ptr ds:[_ZN6CRadar17airstrip_locationE]
movzx ecx, al
shl ecx, 4
cmp al, 1
fld dword ptr [ecx + unk_8d06e8]
fstp dword ptr [esp + 014h]
je short loc_5879dc
fld dword ptr [esp + 014h]
fsub dword ptr ds:[unk_85991c]
fstp dword ptr [esp + 014h]
loc_5879dc:
push 0FFh
push 0FFh
push 0FFh
push 0FFh
lea ecx, [esp + 030h]
call near ptr _ZN5CRGBAC2Ehhhh
fild dword ptr ds:[unk_c17048]
mov edx, dword ptr [eax]
push edx
fmul dword ptr ds:[unk_859524]
fmul dword ptr ds:[unk_8599d0]
call near ptr __ftol2
fild dword ptr ds:[unk_c17044]
push eax
fmul dword ptr ds:[unk_859520]
fmul dword ptr ds:[unk_8599d0]
call near ptr __ftol2
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_8595ec]
push eax
mov eax, dword ptr [esp + 044h]
push ecx
mov ecx, dword ptr [esp + 044h]
fstp dword ptr [esp]
push eax
push ecx
push offset unk_baa334
call near ptr _ZN6CRadar23DrawRotatingRadarSpriteEP9CSprite2dffff5CRGBA
push 039h
push 0
call near ptr _ZN6CRadar19AddBlipToLegendListEhi
add esp, 024h
jmp near ptr loc_587b84
loc_587a5f:
mov al, byte ptr ds:[unk_baa370]
test al, al
jne near ptr loc_587be1
push 0FFh
push 0FFh
push 0FFh
push 0FFh
lea ecx, [esp + 030h]
call near ptr _ZN5CRGBAC2Ehhhh
fild dword ptr ds:[unk_c17048]
mov edx, dword ptr [eax]
push edx
fmul dword ptr ds:[unk_859524]
fmul dword ptr ds:[unk_8599d0]
call near ptr __ftol2
fild dword ptr ds:[unk_c17044]
push eax
fmul dword ptr ds:[unk_859520]
fmul dword ptr ds:[unk_8599d0]
call near ptr __ftol2
fld dword ptr ds:[unk_ba8310]
mov edx, dword ptr [esp + 03Ch]
fchs
push eax
movzx eax, byte ptr ds:[_ZN6CRadar17airstrip_locationE]
shl eax, 4
push ecx
mov ecx, dword ptr [esp + 048h]
fld dword ptr [eax + unk_8d06e8]
fsub dword ptr ds:[unk_85991c]
fmul dword ptr ds:[unk_8595ec]
fsubp st(1), st(0)
fstp dword ptr [esp]
push ecx
push edx
push offset unk_baa334
call near ptr _ZN6CRadar23DrawRotatingRadarSpriteEP9CSprite2dffff5CRGBA
add esp, 01Ch
jmp near ptr loc_587b84
loc_587b02:
mov eax, dword ptr [esp + 048h]
lea ecx, [esp + 028h]
push 0
push ecx
mov dword ptr [esp + 024h], eax
call near ptr _Z29FindPlayerCentreOfWorldForMapi
fld dword ptr [esp + 024h]
fsub dword ptr ds:[unk_858ca0]
add esp, 8
fcomp dword ptr [esp + 030h]
fnstsw ax
test ah, 041h
jne short loc_587b35
mov byte ptr [esp + 014h], 0
jmp short loc_587b54
loc_587b35:
fld dword ptr [esp + 01Ch]
mov byte ptr [esp + 014h], 1
fadd dword ptr ds:[unk_858b90]
fcomp dword ptr [esp + 030h]
fnstsw ax
test ah, 5
jnp short loc_587b54
mov byte ptr [esp + 014h], 2
loc_587b54:
mov edx, dword ptr [esp + 014h]
push edx
movsx edx, word ptr [edi + unk_ba870c]
push esi
mov eax, esi
shr eax, 8
push eax
mov eax, dword ptr [esp + 044h]
mov ecx, esi
shr ecx, 010h
push ecx
mov ecx, dword ptr [esp + 044h]
shr esi, 018h
push esi
push edx
push eax
push ecx
call near ptr _ZN6CRadar24ShowRadarTraceWithHeightEffjhhhhh
add esp, 020h
loc_587b84:
mov al, byte ptr ds:[unk_ba67a1]
test al, al
je short loc_587be1
loc_587b8d:
test ebp, ebp
jne short loc_587be1
test bl, bl
jne short loc_587be1
mov edx, dword ptr [esp + 050h]
push edx
push 1
call near ptr _ZN6CRadar19AddBlipToLegendListEhi
add esp, 8
pop edi
pop esi
pop ebp
pop ebx
add esp, 03Ch
ret
loc_587bac:
test al, al
je short loc_587be1
mov eax, dword ptr [esp + 050h]
push eax
call near ptr _ZN6CRadar23HasThisBlipBeenRevealedEi
add esp, 4
test al, al
je short loc_587be1
movsx ax, byte ptr [edi + unk_ba8714]
mov ecx, dword ptr [esp + 038h]
mov edx, dword ptr [esp + 034h]
push 0FFh
push ecx
push edx
push eax
call near ptr _ZN6CRadar15DrawRadarSpriteEtffh
add esp, 010h
loc_587be1:
pop edi
pop esi
pop ebp
pop ebx
add esp, 03Ch
ret
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_587bec:
dd offset loc_58703c
dd offset loc_58706f
dd offset loc_58709c
dd offset loc_587be1
dd offset loc_587be1
dd offset loc_5870b0
dd offset loc_5870f6
dd offset loc_58737b
nop
nop
nop
nop
.text ends
end
