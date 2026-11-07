.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Add:near
extern CVector__Scale_0:near
extern CVector__Sub:near
extern Camera:byte
extern TheCamera:byte
extern _Pi:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z13FindPlayerPedi:near
extern _Z17FindPlayerVehicleib:near
extern _Z23RwCameraSetFarClipPlaneP8RwCameraf:near
extern _Z24RwCameraSetNearClipPlaneP8RwCameraf:near
extern _ZN10CCullZones18CamStairsForPlayerEv:near
extern _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector:near
extern _ZN12CCutsceneMgr10ms_runningE:byte
extern _ZN4CCam7ProcessEv:near
extern _ZN5CDraw12ms_fFarClipZE:byte
extern _ZN5CDraw6SetFOVEf:near
extern _ZN5CDraw7ms_fFOVE:byte
extern _ZN6CMBlur9DrunknessE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN7CCamera10CamControlEv:near
extern _ZN7CCamera11ProcessFadeEv:near
extern _ZN7CCamera14ProcessFOVLerpEv:near
extern _ZN7CCamera16ProcessMusicFadeEv:near
extern _ZN7CCamera18UpdateTargetEntityEv:near
extern _ZN7CCamera19ProcessWideScreenOnEv:near
extern _ZN7CCamera22CalculateDerivedValuesEbb:near
extern _ZN7CCamera23ProcessVectorMoveLinearEv:near
extern _ZN7CCamera24ProcessVectorTrackLinearEv:near
extern _ZN7CCamera25StoreValuesDuringInterPolER7CVectorS1_S1_Rf:near
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CGeneral11GetATanOfXYEff:near
extern _ZN8CWeather14UnderWaternessE:byte
extern _ZN9CRenderer15ms_lodDistScaleE:byte
extern __ftol2:near
extern _ZN5CDraw13ms_fNearClipZE:byte
extern _minusPi:byte
extern _rand:near
extern _twoPi:byte
extern fOne:byte
extern fVehicleLODDistance:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern sub_415540:near
extern sub_509df0:near
extern sub_50afa0:near
extern sub_515bd0:near
extern sub_516560:near
extern unk_858628:byte
extern unk_858b1c:byte
extern unk_858b8c:byte
extern unk_858c24:byte
extern unk_858c54:byte
extern unk_858c58:byte
extern unk_858c80:byte
extern unk_858ca0:byte
extern unk_858cc4:byte
extern unk_858cc8:byte
extern unk_858ee8:byte
extern unk_858ef4:byte
extern unk_85904c:byte
extern unk_8595ec:byte
extern unk_863278:byte
extern unk_86327c:byte
extern unk_863280:byte
extern unk_8ccf20:byte
extern unk_b5f853:byte
extern unk_b6ec30:byte
extern unk_b70142:byte
extern unk_b70143:byte
extern unk_c81330:byte
public _ZN7CCamera7ProcessEv
public loc_52b75c
public loc_52b75f
public loc_52b78a
public loc_52b791
public loc_52b7b5
public loc_52b7ec
public loc_52b7fe
public loc_52b824
public loc_52b83e
public loc_52b871
public loc_52b87f
public loc_52b88d
public loc_52b8df
public loc_52b8f9
public loc_52b94d
public loc_52b967
public loc_52b98b
public loc_52b9a7
public loc_52b9c0
public loc_52b9d3
public loc_52b9e0
public loc_52b9f3
public loc_52ba06
public loc_52ba2b
public loc_52ba41
public loc_52ba6f
public loc_52ba71
public loc_52ba97
public loc_52baa9
public loc_52babb
public loc_52bad7
public loc_52baf0
public loc_52bb05
public loc_52bb33
public loc_52bb3f
public loc_52bbc6
public loc_52bbf4
public loc_52bc00
public loc_52bc47
public loc_52bcd7
public loc_52bcd9
public loc_52bd09
public loc_52bd19
public loc_52be00
public loc_52bf14
public loc_52bf1d
public loc_52bfa0
public loc_52bfe1
public loc_52c016
public loc_52c05b
public loc_52c06b
public loc_52c14f
public loc_52c258
public loc_52c2c9
public loc_52c30a
public loc_52c33c
public loc_52c340
public loc_52c3d9
public loc_52c4f4
public loc_52c521
public loc_52c53d
public loc_52c587
public loc_52c58a
public loc_52c5ea
public loc_52c735
public loc_52c7f4
public loc_52c81b
public loc_52c834
public loc_52c8e5
public loc_52c8eb
public loc_52c961
public loc_52c971
public loc_52c9d9
public loc_52c9eb
public loc_52ca6b
public loc_52ca93
public loc_52cb10
public loc_52cb8a
public loc_52cba9
public loc_52cc04
public loc_52cc32
public loc_52cc5e
public loc_52cc76
public loc_52cc9d
public loc_52cca0
public loc_52cd20
public loc_52cd26
public loc_52cd4c
public loc_52cd73
.text segment byte public use32 'CODE'
_ZN7CCamera7ProcessEv:
sub esp, 0A0h
push ebx
push ebp
push esi
push edi
mov esi, ecx
call near ptr sub_415540
mov eax, dword ptr [esi + 014h]
xor ebp, ebp
xor bl, bl
cmp eax, ebp
mov dword ptr [esp + 058h], 0
mov byte ptr [esi + 02Ah], bl
je short loc_52b75c
add eax, 030h
jmp short loc_52b75f
loc_52b75c:
lea eax, [esi + 4]
loc_52b75f:
mov edx, dword ptr [eax]
lea ecx, [esi + 0848h]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
cmp byte ptr [esi + 02Bh], 1
je short loc_52b78a
cmp byte ptr [esi + 034h], 1
je short loc_52b78a
cmp dword ptr [esi + 0B0h], 2
jne short loc_52b791
loc_52b78a:
mov ecx, esi
call near ptr _ZN7CCamera18UpdateTargetEntityEv
loc_52b791:
mov eax, dword ptr [esi + 0958h]
cmp eax, ebp
lea edi, [esi + 0958h]
jne short loc_52b7b5
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
push edi
mov ecx, eax
mov dword ptr [edi], eax
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
loc_52b7b5:
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
lea eax, [ecx + esi*1 + 0390h]
cmp dword ptr [eax], ebp
jne short loc_52b7ec
mov edx, dword ptr [edi]
mov dword ptr [eax], edx
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
mov ecx, dword ptr [eax + esi*1 + 0390h]
lea eax, [eax + esi*1 + 0390h]
push eax
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
loc_52b7ec:
movzx ecx, byte ptr [esi + 059h]
inc ecx
and ecx, 080000001h
jns short loc_52b7fe
dec ecx
or ecx, 0FFFFFFFEh
inc ecx
loc_52b7fe:
imul ecx, ecx, 0238h
lea eax, [ecx + esi*1 + 0390h]
cmp dword ptr [eax], ebp
jne short loc_52b83e
mov edx, dword ptr [edi]
mov dword ptr [eax], edx
movzx eax, byte ptr [esi + 059h]
inc eax
and eax, 080000001h
jns short loc_52b824
dec eax
or eax, 0FFFFFFFEh
inc eax
loc_52b824:
imul eax, eax, 0238h
mov ecx, dword ptr [eax + esi*1 + 0390h]
lea eax, [eax + esi*1 + 0390h]
push eax
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
loc_52b83e:
mov ecx, esi
call near ptr _ZN7CCamera10CamControlEv
mov ecx, offset TheCamera
call near ptr _ZN7CCamera23ProcessVectorMoveLinearEv
mov ecx, offset TheCamera
call near ptr _ZN7CCamera24ProcessVectorTrackLinearEv
mov ecx, offset TheCamera
call near ptr _ZN7CCamera14ProcessFOVLerpEv
mov al, byte ptr [esi + 051h]
test al, al
je short loc_52b871
mov ecx, esi
call near ptr _ZN7CCamera11ProcessFadeEv
loc_52b871:
mov al, byte ptr [esi + 052h]
test al, al
je short loc_52b87f
mov ecx, esi
call near ptr _ZN7CCamera16ProcessMusicFadeEv
loc_52b87f:
mov al, byte ptr [esi + 03Dh]
test al, al
je short loc_52b88d
mov ecx, esi
call near ptr _ZN7CCamera19ProcessWideScreenOnEv
loc_52b88d:
mov ecx, dword ptr ds:[Camera]
push 03E99999Ah
push ecx
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
fld dword ptr [edx + esi*1 + 0304h]
fcomp dword ptr ds:[fZero]
fnstsw ax
lea ecx, [edx + esi*1]
add esp, 8
test ah, 044h
jp short loc_52b8df
fld dword ptr [ecx + 0308h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_52b8df
mov dword ptr [esp + 01Ch], 0
jmp short loc_52b8f9
loc_52b8df:
mov eax, dword ptr [ecx + 0308h]
mov ecx, dword ptr [ecx + 0304h]
push eax
push ecx
call near ptr _ZN8CGeneral11GetATanOfXYEff
fstp dword ptr [esp + 024h]
add esp, 8
loc_52b8f9:
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
lea ecx, [edx + esi*1 + 0174h]
call near ptr _ZN4CCam7ProcessEv
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
fld dword ptr [eax + esi*1 + 0304h]
fcomp dword ptr ds:[fZero]
lea ecx, [eax + esi*1]
fnstsw ax
test ah, 044h
jp short loc_52b94d
fld dword ptr [ecx + 0308h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_52b94d
mov dword ptr [esp + 020h], 0
jmp short loc_52b967
loc_52b94d:
mov edx, dword ptr [ecx + 0308h]
mov eax, dword ptr [ecx + 0304h]
push edx
push eax
call near ptr _ZN8CGeneral11GetATanOfXYEff
fstp dword ptr [esp + 028h]
add esp, 8
loc_52b967:
mov al, byte ptr [esi + 058h]
test al, al
je short loc_52b98b
mov ecx, dword ptr [esi + 07Ch]
mov edx, dword ptr [esi + 078h]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, edx
cmp eax, ecx
jbe short loc_52b98b
mov byte ptr [esi + 058h], 0
mov byte ptr [esi + 04Fh], 0
mov byte ptr [esi + 03Ah], 0
loc_52b98b:
mov al, byte ptr [esi + 031h]
test al, al
je short loc_52b9a7
mov edx, dword ptr [esi + 0138h]
mov eax, dword ptr ds:[Camera]
push edx
push eax
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
add esp, 8
loc_52b9a7:
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 01Ch]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 1
jne short loc_52b9d3
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_52b9c0:
fsub dword ptr ds:[_twoPi]
fcom dword ptr ds:[_Pi]
fnstsw ax
test ah, 1
je short loc_52b9c0
loc_52b9d3:
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jp short loc_52b9f3
loc_52b9e0:
fadd dword ptr ds:[_twoPi]
fcom dword ptr ds:[_minusPi]
fnstsw ax
test ah, 5
jnp short loc_52b9e0
loc_52b9f3:
fabs
fcomp dword ptr ds:[unk_858c24]
fnstsw ax
test ah, 041h
jne short loc_52ba06
mov byte ptr [esi + 02Ah], 1
loc_52ba06:
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
cmp dword ptr [ecx + esi*1 + 019Ch], 3
je short loc_52ba2b
mov edx, dword ptr [esi + 0958h]
mov al, byte ptr [edx + 036h]
and al, 7
cmp al, 2
jne short loc_52ba2b
mov bl, 1
loc_52ba2b:
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
fild dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
test ecx, ecx
jge short loc_52ba41
fadd dword ptr ds:[unk_858c54]
loc_52ba41:
fcom dword ptr [esi + 0C98h]
fnstsw ax
test ah, 041h
jp short loc_52ba6f
fsub dword ptr [esi + 0C94h]
push ecx
fld dword ptr [esi + 0C98h]
mov ecx, esi
fsub dword ptr [esi + 0C94h]
fdivp st(1), st(0)
fstp dword ptr [esp]
call near ptr sub_516560
jmp short loc_52ba71
loc_52ba6f:
fstp st(0)
loc_52ba71:
mov al, byte ptr [esi + 058h]
test al, al
je near ptr loc_52c3d9
test bl, bl
jne near ptr loc_52c3d9
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov edi, dword ptr [esi + 078h]
mov ecx, dword ptr [esi + 07Ch]
sub eax, edi
cmp eax, ecx
jb short loc_52ba97
mov eax, ecx
loc_52ba97:
test eax, eax
mov dword ptr [esp + 048h], eax
fild dword ptr [esp + 048h]
jge short loc_52baa9
fadd dword ptr ds:[unk_858c54]
loc_52baa9:
test ecx, ecx
mov dword ptr [esp + 048h], ecx
fild dword ptr [esp + 048h]
jge short loc_52babb
fadd dword ptr ds:[unk_858c54]
loc_52babb:
fdivr st(0), st(1)
mov edx, dword ptr [esi + 080h]
test edx, edx
fstp dword ptr [esp + 01Ch]
fild dword ptr [esi + 080h]
jge short loc_52bad7
fadd dword ptr ds:[unk_858c54]
loc_52bad7:
fdivp st(1), st(0)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_52baf0
fstp st(0)
fld dword ptr ds:[fZero]
jmp short loc_52bb05
loc_52baf0:
fcom dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_52bb05
fstp st(0)
fld dword ptr ds:[fOne]
loc_52bb05:
fcom dword ptr [esi + 0C18h]
fnstsw ax
test ah, 041h
jp near ptr loc_52bbc6
fld dword ptr [esi + 0C18h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_52bb33
fstp st(0)
fld dword ptr ds:[fZero]
jmp short loc_52bb3f
loc_52bb33:
fsubr dword ptr [esi + 0C18h]
fdiv dword ptr [esi + 0C18h]
loc_52bb3f:
fmul dword ptr ds:[_Pi]
lea eax, [esi + 08E4h]
mov edi, eax
fcos
fmul dword ptr ds:[unk_858b8c]
fsubr dword ptr ds:[unk_858b8c]
fld st(0)
fmul dword ptr [esi + 08C0h]
fld st(1)
fmul dword ptr [esi + 08C4h]
fstp dword ptr [esp + 050h]
fxch st(1)
fmul dword ptr [esi + 08C8h]
fstp dword ptr [esp + 054h]
fadd dword ptr [esi + 089Ch]
fstp dword ptr [esp + 010h]
mov eax, dword ptr [esp + 010h]
fld dword ptr [esp + 050h]
mov dword ptr [esp + 04Ch], eax
fadd dword ptr [esi + 08A0h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 014h]
fadd dword ptr [esi + 08A4h]
mov dword ptr [edi], eax
mov dword ptr [edi + 4], ecx
mov dword ptr [esp + 050h], ecx
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
mov dword ptr [edi + 8], edx
mov dword ptr [esp + 054h], edx
jmp near ptr loc_52bcd9
loc_52bbc6:
fcom dword ptr [esi + 0C18h]
fnstsw ax
test ah, 041h
jne near ptr loc_52bcd7
fld dword ptr [esi + 0C1Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_52bbf4
fstp st(0)
fld dword ptr ds:[fOne]
jmp short loc_52bc00
loc_52bbf4:
fsub dword ptr [esi + 0C18h]
fdiv dword ptr [esi + 0C1Ch]
loc_52bc00:
fmul dword ptr ds:[_Pi]
fcos
fmul dword ptr ds:[unk_858b8c]
fsubr dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 020h]
fld dword ptr [esi + 0C18h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_52bc47
lea ecx, [esi + 089Ch]
mov eax, dword ptr [ecx]
lea edx, [esi + 08E4h]
mov dword ptr [edx], eax
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [edx + 4], eax
mov dword ptr [edx + 8], ecx
loc_52bc47:
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
fld dword ptr [edx + esi*1 + 02BCh]
fsub dword ptr [esi + 08E4h]
fld dword ptr [edx + esi*1 + 02C0h]
fsub dword ptr [esi + 08E8h]
fld dword ptr [edx + esi*1 + 02C4h]
fsub dword ptr [esi + 08ECh]
lea eax, [edx + esi*1 + 02BCh]
fstp dword ptr [esp + 018h]
fxch st(1)
fmul dword ptr [esp + 020h]
fstp dword ptr [esp + 04Ch]
fmul dword ptr [esp + 020h]
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 020h]
fld dword ptr [esp + 04Ch]
fadd dword ptr [esi + 08E4h]
fstp dword ptr [esp + 010h]
mov eax, dword ptr [esp + 010h]
fxch st(1)
mov dword ptr [esp + 04Ch], eax
fadd dword ptr [esi + 08E8h]
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
fadd dword ptr [esi + 08ECh]
mov dword ptr [esp + 050h], ecx
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
mov dword ptr [esp + 054h], edx
jmp short loc_52bcd9
loc_52bcd7:
fstp st(0)
loc_52bcd9:
fld dword ptr [esp + 01Ch]
fcomp dword ptr [esi + 0C10h]
fnstsw ax
test ah, 041h
jp near ptr loc_52c016
fld dword ptr [esi + 0C10h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_52bd09
fld dword ptr ds:[fZero]
jmp short loc_52bd19
loc_52bd09:
fld dword ptr [esi + 0C10h]
fsub dword ptr [esp + 01Ch]
fdiv dword ptr [esi + 0C10h]
loc_52bd19:
fmul dword ptr ds:[_Pi]
lea edi, [esi + 08D8h]
mov eax, edi
fcos
fmul dword ptr ds:[unk_858b8c]
fsubr dword ptr ds:[unk_858b8c]
fst dword ptr [esp + 01Ch]
fmul dword ptr [esi + 08B4h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esi + 08B8h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esi + 08BCh]
fstp dword ptr [esp + 074h]
fxch st(1)
fadd dword ptr [esi + 0890h]
fstp dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 010h]
fadd dword ptr [esi + 0894h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 074h]
mov edx, dword ptr [esp + 014h]
fadd dword ptr [esi + 0898h]
mov dword ptr [eax], ecx
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 018h]
mov ecx, dword ptr [esp + 018h]
mov dword ptr [eax + 8], ecx
mov al, byte ptr [esi + 02Bh]
test al, al
je short loc_52be00
fld dword ptr [edi]
fsub dword ptr [esp + 04Ch]
fstp dword ptr [esp + 010h]
fld dword ptr [edi + 4]
fsub dword ptr [esp + 050h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
faddp st(1), st(0)
fsqrt
fcomp dword ptr ds:[unk_8ccf20]
fnstsw ax
test ah, 5
jp short loc_52be00
mov edx, dword ptr [esp + 014h]
mov eax, dword ptr [esp + 010h]
push edx
push eax
call near ptr _ZN8CGeneral11GetATanOfXYEff
fld st(0)
fcos
add esp, 8
fmul dword ptr ds:[unk_8ccf20]
fadd dword ptr [esp + 04Ch]
fstp dword ptr [edi]
fsin
fmul dword ptr ds:[unk_8ccf20]
fadd dword ptr [esp + 050h]
fstp dword ptr [esi + 08DCh]
loc_52be00:
fld dword ptr [esp + 01Ch]
lea ebp, [esi + 08F0h]
fmul dword ptr [esi + 08CCh]
mov ecx, ebp
fld dword ptr [esp + 01Ch]
lea ebx, [esi + 0110h]
fmul dword ptr [esi + 08D0h]
push ebx
fld dword ptr [esp + 020h]
push ebp
fmul dword ptr [esi + 08D4h]
fstp dword ptr [esp + 07Ch]
fxch st(1)
fadd dword ptr [esi + 08A8h]
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
fadd dword ptr [esi + 08ACh]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 07Ch]
mov eax, dword ptr [esp + 01Ch]
fadd dword ptr [esi + 08B0h]
mov dword ptr [ecx], edx
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [edi]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
mov edx, dword ptr [esp + 020h]
fmul dword ptr [esi + 0114h]
mov dword ptr [esp + 038h], eax
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [edi + 4]
mov edx, dword ptr [edi + 8]
fadd dword ptr [esi + 0170h]
mov dword ptr [esp + 03Ch], ecx
mov dword ptr [esp + 040h], edx
fstp dword ptr [ebx]
fld dword ptr [esp + 054h]
fsub dword ptr [esp + 038h]
fstp dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
fld dword ptr [esp + 058h]
mov dword ptr [esp + 044h], eax
fsub dword ptr [esp + 03Ch]
lea eax, [esi + 08E4h]
push eax
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 060h]
mov ecx, dword ptr [esp + 020h]
fsub dword ptr [esp + 044h]
mov dword ptr [esp + 04Ch], ecx
lea ecx, [esp + 03Ch]
push ecx
fstp dword ptr [esp + 028h]
mov edx, dword ptr [esp + 028h]
mov ecx, esi
mov dword ptr [esp + 054h], edx
call near ptr _ZN7CCamera25StoreValuesDuringInterPolER7CVectorS1_S1_Rf
lea ecx, [esp + 03Ch]
call near ptr _ZN7CVector9NormaliseEv
cmp byte ptr [esi + 02Bh], 1
jne short loc_52bf14
mov dword ptr [esp + 010h], 0
mov edx, dword ptr [esp + 010h]
mov dword ptr [esp + 014h], 0
mov eax, dword ptr [esp + 014h]
mov dword ptr [esp + 018h], 03F800000h
mov ecx, dword ptr [esp + 018h]
jmp short loc_52bf1d
loc_52bf14:
mov edx, dword ptr [ebp]
mov eax, dword ptr [ebp + 4]
mov ecx, dword ptr [ebp + 8]
loc_52bf1d:
mov dword ptr [esp + 02Ch], ecx
lea ecx, [esp + 024h]
mov dword ptr [esp + 024h], edx
mov dword ptr [esp + 028h], eax
call near ptr _ZN7CVector9NormaliseEv
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
mov ax, word ptr [edx + esi*1 + 0180h]
db 066h,03Dh,01h,00h ; cmp ax, 1
je short loc_52bfa0
db 066h,03Dh,025h,00h ; cmp ax, 0x25
je short loc_52bfa0
lea ecx, [esp + 03Ch]
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 024h]
call near ptr _ZN7CVector9NormaliseEv
lea eax, [esp + 024h]
push eax
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 074h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 068h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 06Ch], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 05Ch]
mov dword ptr [esp + 064h], eax
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 03Ch]
lea edx, [esp + 05Ch]
jmp short loc_52bfe1
loc_52bfa0:
lea ecx, [esp + 03Ch]
call near ptr _ZN7CVector9NormaliseEv
mov dword ptr [esp + 010h], 0BF800000h
mov ecx, dword ptr [esp + 010h]
mov dword ptr [esp + 014h], 0
mov edx, dword ptr [esp + 014h]
mov dword ptr [esp + 018h], 0
mov eax, dword ptr [esp + 018h]
mov dword ptr [esp + 05Ch], ecx
mov dword ptr [esp + 060h], edx
mov dword ptr [esp + 064h], eax
lea ecx, [esp + 05Ch]
lea edx, [esp + 03Ch]
loc_52bfe1:
push ecx
lea eax, [esp + 070h]
push edx
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 030h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 034h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 030h]
add esp, 0Ch
mov dword ptr [esp + 02Ch], eax
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [ebx]
xor ebp, ebp
jmp near ptr loc_52c33c
loc_52c016:
fld dword ptr [esp + 01Ch]
fcomp dword ptr [esi + 0C10h]
fnstsw ax
test ah, 041h
jne near ptr loc_52c340
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jp near ptr loc_52c340
fld dword ptr [esi + 0C14h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_52c05b
fld dword ptr ds:[fOne]
jmp short loc_52c06b
loc_52c05b:
fld dword ptr [esp + 01Ch]
fsub dword ptr [esi + 0C10h]
fdiv dword ptr [esi + 0C14h]
loc_52c06b:
fmul dword ptr ds:[_Pi]
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
fcos
lea edi, [esi + 08D8h]
lea eax, [edx + esi*1 + 0310h]
lea ecx, [esp + 06Ch]
fmul dword ptr ds:[unk_858b8c]
fsubr dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 01Ch]
mov ebx, dword ptr [esp + 01Ch]
push ebx
push edi
push eax
push ecx
call near ptr CVector__Sub
add esp, 0Ch
push eax
lea edx, [esp + 018h]
push edx
call near ptr CVector__Scale_0
push eax
lea eax, [esp + 088h]
push edi
push eax
call near ptr CVector__Add
mov ecx, dword ptr [eax]
mov dword ptr [esp + 048h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 04Ch], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 050h], eax
mov al, byte ptr [esi + 02Bh]
add esp, 018h
test al, al
je short loc_52c14f
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 04Ch]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 034h]
fsub dword ptr [esp + 050h]
fst dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fsqrt
fcomp dword ptr ds:[unk_8ccf20]
fnstsw ax
test ah, 5
jp short loc_52c14f
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [esp + 010h]
push ecx
push edx
call near ptr _ZN8CGeneral11GetATanOfXYEff
fld st(0)
fcos
add esp, 8
fmul dword ptr ds:[unk_8ccf20]
fadd dword ptr [esp + 04Ch]
fstp dword ptr [esp + 030h]
fsin
fmul dword ptr ds:[unk_8ccf20]
fadd dword ptr [esp + 050h]
fstp dword ptr [esp + 034h]
loc_52c14f:
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
fld dword ptr [eax + esi*1 + 0228h]
fsub dword ptr [esi + 0110h]
add eax, esi
push ebx
fmul dword ptr [esp + 020h]
lea edi, [esi + 08F0h]
push edi
add eax, 0328h
fadd dword ptr [esi + 0110h]
push eax
lea ecx, [esp + 084h]
push ecx
fstp dword ptr [esp + 068h]
call near ptr CVector__Sub
add esp, 0Ch
push eax
lea edx, [esp + 074h]
push edx
call near ptr CVector__Scale_0
push eax
lea eax, [esp + 020h]
push edi
push eax
call near ptr CVector__Add
fld dword ptr [esp + 064h]
mov ecx, dword ptr [eax]
fsub dword ptr [esp + 048h]
mov dword ptr [esp + 03Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 040h], edx
mov eax, dword ptr [eax + 8]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 068h]
mov ecx, dword ptr [esp + 028h]
fsub dword ptr [esp + 04Ch]
add esp, 018h
mov dword ptr [esp + 03Ch], ecx
mov dword ptr [esp + 02Ch], eax
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 054h]
mov edx, dword ptr [esp + 014h]
fsub dword ptr [esp + 038h]
lea ecx, [esp + 058h]
push ecx
mov dword ptr [esp + 044h], edx
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
lea edx, [esp + 028h]
mov dword ptr [esp + 048h], eax
push edx
lea eax, [esp + 054h]
push eax
lea ecx, [esp + 03Ch]
push ecx
mov ecx, esi
call near ptr _ZN7CCamera25StoreValuesDuringInterPolER7CVectorS1_S1_Rf
lea ecx, [esp + 03Ch]
call near ptr _ZN7CVector9NormaliseEv
cmp byte ptr [esi + 02Bh], 1
jne short loc_52c258
mov dword ptr [esp + 010h], 0
mov edx, dword ptr [esp + 010h]
mov dword ptr [esp + 014h], 0
mov eax, dword ptr [esp + 014h]
mov dword ptr [esp + 018h], 03F800000h
mov ecx, dword ptr [esp + 018h]
mov dword ptr [esp + 024h], edx
mov dword ptr [esp + 028h], eax
mov dword ptr [esp + 02Ch], ecx
loc_52c258:
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
mov ax, word ptr [edx + esi*1 + 0180h]
db 066h,03Dh,01h,00h ; cmp ax, 1
je short loc_52c2c9
db 066h,03Dh,025h,00h ; cmp ax, 0x25
je short loc_52c2c9
lea ecx, [esp + 03Ch]
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 024h]
call near ptr _ZN7CVector9NormaliseEv
lea eax, [esp + 024h]
push eax
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 080h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 068h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 06Ch], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 05Ch]
mov dword ptr [esp + 064h], eax
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 03Ch]
lea edx, [esp + 05Ch]
jmp short loc_52c30a
loc_52c2c9:
lea ecx, [esp + 03Ch]
call near ptr _ZN7CVector9NormaliseEv
mov dword ptr [esp + 010h], 0BF800000h
mov ecx, dword ptr [esp + 010h]
mov dword ptr [esp + 014h], 0
mov edx, dword ptr [esp + 014h]
mov dword ptr [esp + 018h], 0
mov eax, dword ptr [esp + 018h]
mov dword ptr [esp + 05Ch], ecx
mov dword ptr [esp + 060h], edx
mov dword ptr [esp + 064h], eax
lea ecx, [esp + 05Ch]
lea edx, [esp + 03Ch]
loc_52c30a:
push ecx
lea eax, [esp + 07Ch]
push edx
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 030h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 034h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 030h]
add esp, 0Ch
mov dword ptr [esp + 02Ch], eax
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esi + 0110h]
loc_52c33c:
mov dword ptr [esp + 058h], ecx
loc_52c340:
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 04Ch]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 034h]
fsub dword ptr [esp + 050h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 038h]
fsub dword ptr [esp + 054h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 014h]
mov edx, dword ptr [esp + 018h]
fmul dword ptr [esp + 014h]
push edx
fld dword ptr [esp + 014h]
push ecx
fmul dword ptr [esp + 018h]
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp]
call near ptr _ZN8CGeneral11GetATanOfXYEff
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 018h]
push eax
push ecx
call near ptr _ZN8CGeneral11GetATanOfXYEff
fstp dword ptr [esp + 030h]
add esp, 010h
lea edx, [esp + 058h]
push edx
lea eax, [esp + 024h]
push eax
lea ecx, [esp + 024h]
push ecx
lea edx, [esp + 030h]
push edx
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
lea eax, [esp + 05Ch]
push eax
lea ecx, [esp + 044h]
push ecx
lea ecx, [edx + esi*1 + 0174h]
call near ptr sub_509df0
jmp near ptr loc_52c53d
loc_52c3d9:
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
add eax, esi
lea ecx, [eax + 0310h]
mov edx, dword ptr [ecx]
mov dword ptr [esp + 030h], edx
mov edx, dword ptr [ecx + 4]
mov dword ptr [esp + 034h], edx
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 038h], ecx
lea ecx, [eax + 0328h]
mov edx, ecx
mov edi, dword ptr [edx]
mov dword ptr [esp + 024h], edi
mov edi, dword ptr [edx + 4]
mov dword ptr [esp + 028h], edi
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 02Ch], edx
mov dl, byte ptr [esi + 02Dh]
test dl, dl
je near ptr loc_52c4f4
fld dword ptr [esp + 030h]
fadd dword ptr [esi + 08FCh]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 034h]
fadd dword ptr [esi + 0900h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 038h]
fadd dword ptr [esi + 0904h]
fstp dword ptr [esp + 038h]
fld dword ptr [eax + 02BCh]
fsub dword ptr [esp + 030h]
fstp dword ptr [esp + 010h]
fld dword ptr [eax + 02C0h]
fsub dword ptr [esp + 034h]
fstp dword ptr [esp + 014h]
fld dword ptr [eax + 02C4h]
mov ecx, dword ptr [esp + 014h]
fsub dword ptr [esp + 038h]
mov eax, dword ptr [esp + 010h]
mov dword ptr [esp + 040h], ecx
lea ecx, [esp + 03Ch]
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
mov dword ptr [esp + 03Ch], eax
mov dword ptr [esp + 044h], edx
call near ptr _ZN7CVector9NormaliseEv
lea eax, [esp + 024h]
push eax
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 018h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
lea eax, [esp + 03Ch]
push eax
lea ecx, [esp + 014h]
push ecx
lea edx, [esp + 080h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 030h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 034h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 024h]
mov dword ptr [esp + 02Ch], eax
call near ptr _ZN7CVector9NormaliseEv
jmp short loc_52c521
loc_52c4f4:
add eax, 0304h
mov edx, dword ptr [eax]
mov dword ptr [esp + 03Ch], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 040h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 044h], eax
mov edx, dword ptr [ecx]
mov dword ptr [esp + 024h], edx
mov eax, dword ptr [ecx + 4]
mov dword ptr [esp + 028h], eax
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 02Ch], ecx
loc_52c521:
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
mov byte ptr ds:[unk_b70143], 0
fld dword ptr [edx + esi*1 + 0228h]
fstp dword ptr [esp + 058h]
loc_52c53d:
mov al, byte ptr [esi + 058h]
test al, al
je near ptr loc_52c5ea
mov al, byte ptr [esi + 02Ch]
test al, al
jne near ptr loc_52c5ea
cmp byte ptr [esi + 02Bh], 1
jne near ptr loc_52c5ea
call near ptr _ZN10CCullZones18CamStairsForPlayerEv
test al, al
jne near ptr loc_52c5ea
mov al, byte ptr [esi + 026h]
test al, al
jne short loc_52c5ea
mov eax, dword ptr [esi + 0958h]
mov dword ptr [esp + 020h], ebp
mov ecx, dword ptr [eax + 014h]
cmp ecx, ebp
je short loc_52c587
lea eax, [ecx + 030h]
jmp short loc_52c58a
loc_52c587:
add eax, 4
loc_52c58a:
push ebp
push 1
push 1
push ebp
push 1
push ebp
push ebp
push 1
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 0A8h]
push edx
lea ecx, [esp + 058h]
push ecx
push eax
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
test al, al
je short loc_52c5ea
mov edx, dword ptr [esp + 084h]
mov eax, dword ptr [esp + 088h]
mov ecx, dword ptr [esp + 08Ch]
mov dword ptr [esp + 030h], edx
mov edx, dword ptr ds:[Camera]
push 03D4CCCCDh
push edx
mov dword ptr [esp + 03Ch], eax
mov dword ptr [esp + 040h], ecx
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
add esp, 8
loc_52c5ea:
fld dword ptr ds:[_ZN6CMBlur9DrunknessE]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_52c735
fld dword ptr ds:[_ZN6CMBlur9DrunknessE]
lea ecx, [esp + 024h]
fmul dword ptr ds:[unk_85904c]
fld dword ptr ds:[unk_b6ec30]
fmul dword ptr ds:[unk_8595ec]
fld st(0)
fcos
fst dword ptr [esp + 020h]
fmul st(0), st(2)
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 030h]
fsin
fst dword ptr [esp + 01Ch]
fmul st(0), st(1)
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 038h]
fstp st(0)
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr ds:[_ZN6CMBlur9DrunknessE]
lea ecx, [esp + 024h]
fmul dword ptr ds:[g_blendDistInv_]
fld dword ptr [esp + 020h]
fmul st(0), st(1)
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 01Ch]
fmul st(0), st(1)
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
fstp st(0)
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 03Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr ds:[_ZN6CMBlur9DrunknessE]
fmul dword ptr ds:[unk_858ef4]
lea ecx, [esp + 03Ch]
fld dword ptr [esp + 020h]
fmul st(0), st(1)
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 01Ch]
fmul st(0), st(1)
fadd dword ptr [esp + 040h]
fstp dword ptr [esp + 040h]
fstp st(0)
call near ptr _ZN7CVector9NormaliseEv
lea eax, [esp + 024h]
push eax
lea ecx, [esp + 040h]
push ecx
lea edx, [esp + 080h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 068h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 06Ch], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 05Ch]
mov dword ptr [esp + 064h], eax
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 03Ch]
push ecx
lea edx, [esp + 060h]
push edx
lea eax, [esp + 080h]
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 030h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 034h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 024h]
mov dword ptr [esp + 02Ch], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr ds:[unk_b6ec30]
fadd dword ptr ds:[unk_858c80]
fstp dword ptr ds:[unk_b6ec30]
loc_52c735:
lea ecx, [esp + 03Ch]
push ecx
lea edx, [esp + 028h]
push edx
lea eax, [esp + 080h]
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 024h], eax
mov eax, dword ptr [esp + 030h]
mov dword ptr [esp + 020h], edx
mov edx, dword ptr [esp + 048h]
mov dword ptr [esp + 01Ch], ecx
mov dword ptr [esi + 0974h], ecx
mov ecx, dword ptr [esp + 020h]
mov dword ptr [esi + 0994h], eax
mov eax, dword ptr [esp + 034h]
mov dword ptr [esi + 0984h], edx
mov edx, dword ptr [esp + 04Ch]
mov dword ptr [esi + 0978h], ecx
mov ecx, dword ptr [esp + 024h]
mov dword ptr [esi + 0998h], eax
mov eax, dword ptr [esp + 038h]
mov dword ptr [esi + 0988h], edx
mov edx, dword ptr [esp + 050h]
mov dword ptr [esi + 097Ch], ecx
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [esi + 099Ch], eax
mov eax, dword ptr [esp + 044h]
mov dword ptr [esi + 098Ch], edx
mov edx, dword ptr [esp + 040h]
mov dword ptr [esi + 09A4h], ecx
mov dword ptr [esi + 09ACh], eax
mov eax, dword ptr [esi + 05Ch]
mov dword ptr [esi + 09A8h], edx
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub ecx, eax
add esp, 0Ch
test ecx, ecx
mov dword ptr [esp + 048h], ecx
fild dword ptr [esp + 048h]
jge short loc_52c7f4
fadd dword ptr ds:[unk_858c54]
loc_52c7f4:
fmul dword ptr ds:[unk_863280]
fsubr dword ptr [esi + 012Ch]
fst dword ptr [esp + 01Ch]
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 5
jnp short loc_52c81b
mov dword ptr [esp + 01Ch], 040000000h
jmp short loc_52c834
loc_52c81b:
fld dword ptr [esp + 01Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_52c834
mov dword ptr [esp + 01Ch], 0
loc_52c834:
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [esp + 048h], edx
call near ptr _rand
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b1c]
movzx eax, ax
mov ecx, eax
and ecx, 0Fh
sub ecx, 7
mov dword ptr [esp + 020h], ecx
mov edx, eax
fild dword ptr [esp + 020h]
shr edx, 4
and edx, 0Fh
sub edx, 7
fmul st(0), st(1)
mov dword ptr [esp + 020h], edx
shr eax, 8
and eax, 0Fh
fadd dword ptr [esi + 09A4h]
sub eax, 7
fstp dword ptr [esi + 09A4h]
fild dword ptr [esp + 020h]
mov dword ptr [esp + 020h], eax
fmul st(0), st(1)
fadd dword ptr [esi + 09A8h]
fstp dword ptr [esi + 09A8h]
fild dword ptr [esp + 020h]
fmul st(0), st(1)
fadd dword ptr [esi + 09ACh]
fstp dword ptr [esi + 09ACh]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_52c8eb
cmp dword ptr [esi + 090h], 1
je short loc_52c8eb
fld dword ptr [esp + 048h]
fmul dword ptr ds:[unk_86327c]
call near ptr __ftol2
mov ecx, 019h
sub ecx, eax
cmp ecx, 096h
jle short loc_52c8e5
mov ecx, 096h
loc_52c8e5:
mov dword ptr [esi + 0A4h], ecx
loc_52c8eb:
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
cmp word ptr [eax + esi*1 + 0180h], 010h
jne short loc_52c961
push ebp
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_52c961
push ebp
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 014h]
fld dword ptr [ecx + 028h]
add esp, 8
fcomp dword ptr ds:[unk_858cc4]
fnstsw ax
test ah, 5
jp short loc_52c961
mov eax, 0FFh
mov dword ptr [esi + 08Ch], eax
mov dword ptr [esi + 088h], eax
mov dword ptr [esi + 084h], eax
mov dword ptr [esi + 090h], 1
mov dword ptr [esi + 0A0h], 0F0h
mov byte ptr ds:[unk_b70142], 1
jmp short loc_52c971
loc_52c961:
mov al, byte ptr ds:[unk_b70142]
test al, al
je short loc_52c971
mov byte ptr ds:[unk_b70142], 0
loc_52c971:
mov edx, dword ptr [esp + 058h]
push edx
call near ptr _ZN5CDraw6SetFOVEf
add esp, 4
push 1
push ebp
mov ecx, esi
call near ptr _ZN7CCamera22CalculateDerivedValuesEbb
push ebp
mov ecx, esi
call near ptr sub_50afa0
mov ecx, dword ptr [esi + 09A8h]
mov eax, dword ptr [esi + 09A4h]
mov edx, dword ptr [esi + 09ACh]
mov dword ptr [esi + 090Ch], ecx
mov ecx, esi
mov dword ptr [esi + 0908h], eax
mov dword ptr [esi + 0910h], edx
call near ptr sub_515bd0
mov al, byte ptr ds:[_ZN12CCutsceneMgr10ms_runningE]
test al, al
je short loc_52c9d9
mov al, byte ptr ds:[unk_b5f853]
test al, al
jne short loc_52c9d9
mov dword ptr [esi + 0F0h], 03F800000h
jmp short loc_52c9eb
loc_52c9d9:
fld dword ptr ds:[fVehicleLODDistance]
fdiv dword ptr ds:[_ZN5CDraw7ms_fFOVE]
fstp dword ptr [esi + 0F0h]
loc_52c9eb:
mov eax, dword ptr [esi + 0F0h]
mov dword ptr [esi + 0F4h], eax
fld dword ptr ds:[_ZN9CRenderer15ms_lodDistScaleE]
fmul dword ptr [esi + 0F0h]
fstp dword ptr [esi + 0F0h]
mov edi, dword ptr ds:[Camera]
fld dword ptr [edi + 084h]
fmul dword ptr ds:[unk_858628]
call near ptr __ftol2
mov dword ptr [esp + 048h], eax
fild dword ptr [esp + 048h]
push ecx
fmul dword ptr ds:[unk_858c58]
fstp dword ptr [esp]
push edi
call near ptr _Z23RwCameraSetFarClipPlaneP8RwCameraf
mov ecx, dword ptr [esi + 0954h]
fld dword ptr [ecx + 080h]
add esp, 8
fstp dword ptr ds:[_ZN5CDraw13ms_fNearClipZE]
mov edx, dword ptr [esi + 0954h]
fld dword ptr [edx + 084h]
fstp dword ptr ds:[_ZN5CDraw12ms_fFarClipZE]
cmp byte ptr [esi + 029h], 1
je short loc_52ca6b
cmp byte ptr [esi + 02Ah], 1
jne short loc_52ca93
loc_52ca6b:
mov eax, dword ptr [esi + 09A4h]
mov ecx, dword ptr [esi + 09A8h]
mov edx, dword ptr [esi + 09ACh]
mov dword ptr [esi + 083Ch], eax
mov dword ptr [esi + 0840h], ecx
mov dword ptr [esi + 0844h], edx
mov byte ptr [esi + 029h], 0
loc_52ca93:
fld dword ptr [esi + 09A4h]
mov edi, dword ptr [esi + 098h]
fsub dword ptr [esi + 083Ch]
mov ecx, dword ptr [esi + 094h]
fld dword ptr [esi + 09A8h]
inc edi
fsub dword ptr [esi + 0840h]
mov eax, edi
cmp eax, ecx
fld dword ptr [esi + 09ACh]
fsub dword ptr [esi + 0844h]
mov dword ptr [esi + 098h], edi
fld st(0)
fmul st(0), st(1)
mov dword ptr [esp + 048h], ecx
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
fadd dword ptr [esi + 0128h]
fst dword ptr [esi + 0128h]
jne short loc_52cb10
fild dword ptr [esp + 048h]
mov dword ptr [esi + 0128h], ebp
mov dword ptr [esi + 098h], ebp
fdivr st(0), st(1)
fstp dword ptr [esi + 0124h]
loc_52cb10:
mov eax, dword ptr [esi + 09A4h]
fstp st(0)
mov ecx, dword ptr [esi + 09A8h]
fld dword ptr [esi + 0150h]
mov edx, dword ptr [esi + 09ACh]
fadd dword ptr ds:[_Pi]
mov dword ptr [esi + 083Ch], eax
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
fstp dword ptr [esp + 020h]
add eax, esi
mov dword ptr [esi + 0840h], ecx
mov dword ptr [esi + 0844h], edx
cmp dword ptr [eax + 019Ch], 3
je short loc_52cb8a
cmp word ptr [eax + 0180h], 025h
je short loc_52cb8a
lea ecx, [eax + 031Ch]
mov edx, dword ptr [ecx]
add eax, 0310h
mov dword ptr [eax], edx
mov edx, dword ptr [ecx + 4]
mov dword ptr [eax + 4], edx
mov ecx, dword ptr [ecx + 8]
mov edx, dword ptr [esp + 020h]
mov dword ptr [eax + 8], ecx
mov dword ptr [esi + 0150h], edx
loc_52cb8a:
mov al, byte ptr [esi + 058h]
test al, al
je near ptr loc_52cc32
movzx eax, byte ptr [esi + 059h]
lea ecx, [eax + 1]
and ecx, 080000001h
jns short loc_52cba9
dec ecx
or ecx, 0FFFFFFFEh
inc ecx
loc_52cba9:
imul ecx, ecx, 0238h
lea ebp, [ecx + esi*1]
mov ecx, dword ptr [ebp + 0390h]
test ecx, ecx
je short loc_52cc32
mov edi, dword ptr [esi + 0958h]
test edi, edi
je short loc_52cc32
mov dl, byte ptr [edi + 036h]
and dl, 7
cmp dl, 3
jne short loc_52cc32
mov cl, byte ptr [ecx + 036h]
and cl, 7
cmp cl, 2
je short loc_52cc32
mov edx, eax
imul edx, edx, 0238h
cmp word ptr [edx + esi*1 + 0180h], 025h
je short loc_52cc32
cmp dword ptr [ebp + 019Ch], 3
je short loc_52cc32
and eax, 080000001h
jns short loc_52cc04
dec eax
or eax, 0FFFFFFFEh
inc eax
loc_52cc04:
imul eax, eax, 0238h
lea eax, [eax + esi*1 + 031Ch]
mov ecx, dword ptr [eax]
add ebp, 0310h
mov dword ptr [ebp], ecx
mov edx, dword ptr [eax + 4]
mov ecx, dword ptr [esp + 020h]
mov dword ptr [ebp + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ebp + 8], eax
mov dword ptr [esi + 0150h], ecx
loc_52cc32:
mov eax, dword ptr [esi + 014h]
test eax, eax
mov byte ptr [esi + 01Ch], 0
mov byte ptr [esi + 02Dh], 0
je short loc_52cc5e
lea edx, [eax + 010h]
mov ecx, dword ptr [edx]
mov dword ptr [esp + 010h], ecx
fld dword ptr [esp + 010h]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 018h], edx
jmp short loc_52cc76
loc_52cc5e:
fld dword ptr [esi + 010h]
mov dword ptr [esp + 018h], 0
fsin
fchs
fld dword ptr [esi + 010h]
fcos
fstp dword ptr [esp + 014h]
loc_52cc76:
test eax, eax
fmul dword ptr ds:[unk_858ee8]
fld dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858ee8]
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858ee8]
fstp dword ptr [esp + 074h]
je short loc_52cc9d
add eax, 030h
jmp short loc_52cca0
loc_52cc9d:
lea eax, [esi + 4]
loc_52cca0:
fxch st(1)
push 0
fadd dword ptr [eax]
push 1
fstp dword ptr [esp + 018h]
fadd dword ptr [eax + 4]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 07Ch]
mov edx, dword ptr [esp + 01Ch]
fadd dword ptr [eax + 8]
lea eax, [esp + 070h]
push eax
mov eax, dword ptr [esp + 01Ch]
fstp dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 024h]
push ecx
push edx
push eax
call near ptr _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector
add esp, 018h
test al, al
pop edi
pop esi
pop ebp
pop ebx
je near ptr loc_52cd73
fld dword ptr [esp + 8]
fsub dword ptr ds:[unk_858cc8]
fcomp dword ptr [esp + 058h]
fnstsw ax
test ah, 041h
je short loc_52cd73
fld dword ptr [esp + 058h]
fsub dword ptr [esp + 8]
fld dword ptr ds:[fZero]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_52cd20
fstp st(0)
mov dword ptr ds:[unk_c81330], 0
jmp short loc_52cd26
loc_52cd20:
fstp dword ptr ds:[unk_c81330]
loc_52cd26:
fld dword ptr [esp + 8]
fadd dword ptr ds:[unk_858cc8]
fcomp dword ptr [esp + 058h]
fnstsw ax
test ah, 5
jp short loc_52cd4c
mov dword ptr ds:[_ZN8CWeather14UnderWaternessE], 03F800000h
add esp, 0A0h
ret
loc_52cd4c:
fld dword ptr [esp + 058h]
fsub dword ptr ds:[unk_858cc8]
fsubr dword ptr [esp + 8]
fmul dword ptr ds:[unk_863278]
fsubr dword ptr ds:[fOne]
fstp dword ptr ds:[_ZN8CWeather14UnderWaternessE]
add esp, 0A0h
ret
loc_52cd73:
mov dword ptr ds:[_ZN8CWeather14UnderWaternessE], 0
add esp, 0A0h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
