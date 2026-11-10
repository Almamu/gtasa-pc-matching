.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Magnitude:near
extern CVector__Sub:near
extern Camera:byte
extern _Z15FindPlayerCoorsi:near
extern _Z15FindPlayerSpeedi:near
extern _Z17FindPlayerVehicleib:near
extern _Z24RwCameraSetNearClipPlaneP8RwCameraf:near
extern _ZN4CCam19Process_DW_BirdyCamEb:near
extern _ZN4CCam20Process_DW_CamManCamEb:near
extern _ZN4CCam20Process_DW_PlaneCam1Eb:near
extern _ZN4CCam20Process_DW_PlaneCam2Eb:near
extern _ZN4CCam20Process_DW_PlaneCam3Eb:near
extern _ZN4CCam23Process_DW_HeliChaseCamEb:near
extern _ZN4CCam26Process_DW_PlaneSpotterCamEb:near
extern _ZN4CPad6GetPadEi:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN7CEntity13GetIsOnScreenEv:near
extern fOne:byte
extern fZero:byte
extern g_blendDistInv_:byte
extern unk_858a10:byte
extern unk_858b3c:byte
extern unk_858b40:byte
extern unk_858b8c:byte
extern unk_858c54:byte
extern unk_858ca0:byte
extern unk_858ff8:byte
extern unk_85950c:byte
extern unk_862d38:byte
extern unk_863204:byte
extern unk_863208:byte
extern unk_86320c:byte
extern unk_863210:byte
extern unk_863214:byte
extern unk_863218:byte
extern unk_8cc471:byte
extern unk_8ccdf0:byte
extern unk_8ccdf4:byte
extern unk_8ccdf8:byte
extern unk_b6f059:byte
public _ZN7CCamera17IsItTimeForNewcamEii
public loc_51d79e
public loc_51d7ec
public loc_51d7fc
public loc_51d831
public loc_51d845
public loc_51d870
public loc_51d88e
public loc_51d891
public loc_51d8c2
public loc_51d8e9
public loc_51d937
public loc_51d9f7
public loc_51da1e
public loc_51da6c
public loc_51db1b
public loc_51db25
public loc_51db70
public loc_51db95
public loc_51db9d
public loc_51dbaa
public loc_51dc82
public loc_51dc93
public loc_51dcba
public loc_51dd08
public loc_51ddd9
public loc_51de00
public loc_51de42
public loc_51de90
public loc_51dea2
public loc_51dea5
public loc_51df0b
public loc_51e002
public loc_51e0b7
public loc_51e0de
public loc_51e1db
public loc_51e2a1
public loc_51e348
public loc_51e36f
public loc_51e39c
public loc_51e3c9
public loc_51e3f6
public loc_51e423
public loc_51e437
public loc_51e464
public loc_51e491
public loc_51e4be
public loc_51e4d8
public loc_51e4e8
.text segment byte public use32 'CODE'
_ZN7CCamera17IsItTimeForNewcamEii:
sub esp, 0158h
push esi
push edi
mov edi, dword ptr [esp + 0164h]
test edi, edi
mov esi, ecx
db 0Fh,08Ch,04Fh,0Dh,00h,00h ; jl 0x51e4d8
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
fild dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
test eax, eax
jge short loc_51d79e
fadd dword ptr ds:[unk_858c54]
loc_51d79e:
fisub dword ptr [esp + 0168h]
fst dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_8ccdf8]
fnstsw ax
test ah, 041h
db 0Fh,084h,01Eh,0Dh,00h,00h ; je 0x51e4d8
push 0
call near ptr _ZN4CPad6GetPadEi
movsx ecx, word ptr [eax + 4]
mov dword ptr [esp + 01Ch], ecx
add esp, 4
fild dword ptr [esp + 018h]
fst dword ptr [esp + 018h]
fabs
fcom dword ptr ds:[unk_85950c]
fnstsw ax
test ah, 041h
db 07Ah,019h ; jp 0x51d7fc
fstp st(0)
mov byte ptr ds:[unk_8ccdf4], 1
loc_51d7ec:
cmp edi, 01Dh
db 0Fh,087h,0A8h,03h,00h,00h ; ja 0x51db9d
db 0FFh,024h,0BDh ; jmp dword ptr [edi*4 + 0x51e4e8]
dd offset loc_51e4e8
loc_51d7fc:
fcomp dword ptr ds:[unk_863218]
fnstsw ax
test ah, 041h
db 075h,0E3h ; jne 0x51d7ec
mov al, byte ptr ds:[unk_8ccdf4]
test al, al
db 074h,0DAh ; je 0x51d7ec
fld dword ptr [esp + 018h]
mov byte ptr ds:[unk_8cc471], 1
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_51d831
mov byte ptr ds:[unk_8cc471], 0FFh
loc_51d831:
pop edi
mov byte ptr ds:[unk_8ccdf4], 0
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51d845:
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_51d8c2
cmp dword ptr [eax + 0590h], 5
jne short loc_51d870
mov edx, dword ptr [esi + 0958h]
cmp word ptr [edx + 022h], 01CCh
jne near ptr loc_51e4d8
loc_51d870:
cmp word ptr [eax + 022h], 01B0h
je near ptr loc_51e4d8
mov eax, dword ptr [esi + 0958h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_51d88e
lea eax, [ecx + 030h]
jmp short loc_51d891
loc_51d88e:
add eax, 4
loc_51d891:
movzx ecx, byte ptr [esi + 059h]
push 0
imul ecx, ecx, 0238h
push 0
push 0
push 0
push 0
push 0
push 1
lea edx, [ecx + esi*1 + 0310h]
push edx
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51e4d8
loc_51d8c2:
mov eax, dword ptr [esp + 0168h]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add eax, 01388h
cmp ecx, eax
jbe near ptr loc_51dc82
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51d8e9:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_8ccdf0]
fnstsw ax
test ah, 041h
je near ptr loc_51e4d8
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_51d937
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 8
cmp ecx, 5
jne short loc_51d937
mov edx, dword ptr [esi + 0958h]
cmp word ptr [edx + 022h], 01CCh
jne near ptr loc_51e4d8
loc_51d937:
push 0
push 0
push 0
push 0
push 0
push 0
push 1
add esi, 086Ch
push esi
lea eax, [esp + 0120h]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51e4d8
push esi
lea ecx, [esp + 0134h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea edx, [esp + 048h]
push edx
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 01Ch], eax
add esp, 0Ch
lea ecx, [esp + 8]
mov dword ptr [esp + 0Ch], edx
mov dword ptr [esp + 010h], 0
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858a10]
fnstsw ax
test ah, 041h
jne short loc_51d9f7
push -1
call near ptr _Z15FindPlayerSpeedi
fld dword ptr [esp + 010h]
fmul dword ptr [eax + 4]
add esp, 4
fld dword ptr [eax + 8]
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fld dword ptr [esp + 8]
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je near ptr loc_51e4d8
loc_51d9f7:
lea ecx, [esp + 8]
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_863214]
fnstsw ax
test ah, 5
jp near ptr loc_51db9d
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51da1e:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_8ccdf0]
fnstsw ax
test ah, 041h
je near ptr loc_51e4d8
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_51da6c
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 8
cmp ecx, 5
jne short loc_51da6c
mov ecx, dword ptr [esi + 0958h]
cmp word ptr [ecx + 022h], 01CCh
jne near ptr loc_51e4d8
loc_51da6c:
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea edi, [esi + 086Ch]
push edi
lea edx, [esp + 0F0h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51e4d8
push edi
lea eax, [esp + 05Ch]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea ecx, [esp + 0120h]
push ecx
call near ptr CVector__Sub
mov edx, dword ptr [eax]
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 014h], edx
mov edx, dword ptr [eax + 8]
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 01Ch], edx
add esp, 0Ch
lea ecx, [esp + 8]
mov dword ptr [esp + 010h], 0
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 5
jp short loc_51db25
lea ecx, [esp + 8]
call near ptr CVector__Magnitude
fmul dword ptr ds:[unk_858b8c]
fcom dword ptr ds:[g_blendDistInv_]
fnstsw ax
test ah, 5
jp short loc_51db1b
fstp st(0)
fld dword ptr ds:[g_blendDistInv_]
loc_51db1b:
fstp dword ptr [esi + 0138h]
mov byte ptr [esi + 031h], 1
loc_51db25:
lea ecx, [esp + 8]
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_863210]
fnstsw ax
test ah, 041h
jne short loc_51db70
push -1
call near ptr _Z15FindPlayerSpeedi
fld dword ptr [esp + 010h]
fmul dword ptr [eax + 4]
add esp, 4
fld dword ptr [eax + 8]
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fld dword ptr [esp + 8]
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je near ptr loc_51e4d8
loc_51db70:
lea ecx, [esp + 8]
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 5
jnp near ptr loc_51e4d8
mov eax, dword ptr ds:[Camera]
push 03E19999Ah
push eax
loc_51db95:
call near ptr _Z24RwCameraSetNearClipPlaneP8RwCameraf
add esp, 8
loc_51db9d:
pop edi
xor al, al
pop esi
add esp, 0158h
ret 8
loc_51dbaa:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_8ccdf0]
fnstsw ax
test ah, 041h
je near ptr loc_51e4d8
push 0
push 0
push 0
push 0
push 0
push 0
push 1
add esi, 086Ch
push esi
lea ecx, [esp + 090h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51e4d8
push esi
lea edx, [esp + 0ECh]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea eax, [esp + 090h]
push eax
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 01Ch], eax
add esp, 0Ch
lea ecx, [esp + 8]
mov dword ptr [esp + 0Ch], edx
mov dword ptr [esp + 010h], 0
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_862d38]
fnstsw ax
test ah, 041h
jne short loc_51dc82
push -1
call near ptr _Z15FindPlayerSpeedi
fld dword ptr [esp + 010h]
fmul dword ptr [eax + 4]
add esp, 4
fld dword ptr [esp + 8]
fmul dword ptr [eax]
faddp st(1), st(0)
fld dword ptr [eax + 8]
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je near ptr loc_51e4d8
loc_51dc82:
mov ecx, dword ptr ds:[Camera]
push 03E19999Ah
push ecx
jmp near ptr loc_51db95
loc_51dc93:
mov edx, dword ptr [esp + 0168h]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, 0BB8h
cmp eax, edx
jbe near ptr loc_51db9d
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51dcba:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_8ccdf0]
fnstsw ax
test ah, 041h
je near ptr loc_51e4d8
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_51dd08
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 8
cmp ecx, 5
jne short loc_51dd08
mov eax, dword ptr [esi + 0958h]
cmp word ptr [eax + 022h], 01CCh
jne near ptr loc_51e4d8
loc_51dd08:
push 0
push 0
push 0
push 0
push 0
push 0
push 1
add esi, 086Ch
push esi
lea ecx, [esp + 0168h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51e4d8
push esi
lea edx, [esp + 0A4h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea eax, [esp + 024h]
push eax
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 01Ch], eax
add esp, 0Ch
lea ecx, [esp + 8]
mov dword ptr [esp + 0Ch], edx
mov dword ptr [esp + 010h], 0
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_86320c]
fnstsw ax
test ah, 041h
jne near ptr loc_51db9d
push -1
call near ptr _Z15FindPlayerSpeedi
fld dword ptr [esp + 010h]
fmul dword ptr [eax + 4]
add esp, 4
fld dword ptr [eax + 8]
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fld dword ptr [esp + 8]
fmul dword ptr [eax]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_51db9d
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51ddd9:
mov ecx, dword ptr [esp + 0168h]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, 0BB8h
cmp eax, ecx
jbe near ptr loc_51db9d
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51de00:
mov edx, dword ptr [esp + 0168h]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, 07D0h
cmp eax, edx
jbe near ptr loc_51db9d
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
mov ecx, eax
call near ptr _ZN7CEntity13GetIsOnScreenEv
test al, al
jne near ptr loc_51db9d
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51de42:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_8ccdf0]
fnstsw ax
test ah, 041h
je near ptr loc_51e4d8
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_51de90
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0590h]
add esp, 8
cmp ecx, 5
jne short loc_51de90
mov eax, dword ptr [esi + 0958h]
cmp word ptr [eax + 022h], 01CCh
jne near ptr loc_51e4d8
loc_51de90:
mov eax, dword ptr [esi + 0958h]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_51dea2
lea eax, [ecx + 030h]
jmp short loc_51dea5
loc_51dea2:
add eax, 4
loc_51dea5:
movzx ecx, byte ptr [esi + 059h]
push 0
imul ecx, ecx, 0238h
push 0
push 0
push 0
push 0
push 0
push 1
lea edx, [ecx + esi*1 + 0310h]
push edx
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51e4d8
mov eax, dword ptr [esp + 0168h]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add eax, 03E8h
cmp ecx, eax
ja near ptr loc_51e4d8
pop edi
mov dword ptr [esi + 0138h], 03F19999Ah
mov byte ptr [esi + 031h], 1
xor al, al
pop esi
add esp, 0158h
ret 8
loc_51df0b:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_8ccdf0]
fnstsw ax
test ah, 041h
je near ptr loc_51e4d8
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je near ptr loc_51db9d
push 0
push 0
push 0
push 0
push 0
push 0
push 1
add esi, 086Ch
push esi
lea ecx, [esp + 0D8h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51e4d8
push esi
lea edx, [esp + 02Ch]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea eax, [esp + 03Ch]
push eax
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 01Ch], eax
add esp, 0Ch
lea ecx, [esp + 8]
mov dword ptr [esp + 0Ch], edx
mov dword ptr [esp + 010h], 0
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858ff8]
fnstsw ax
test ah, 041h
jne near ptr loc_51e0b7
push -1
call near ptr _Z15FindPlayerSpeedi
fld dword ptr [esp + 010h]
fmul dword ptr [eax + 4]
add esp, 4
fld dword ptr [esp + 8]
fmul dword ptr [eax]
faddp st(1), st(0)
fld dword ptr [eax + 8]
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_51e0b7
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51e002:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_8ccdf0]
fnstsw ax
test ah, 041h
je near ptr loc_51e4d8
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je near ptr loc_51db9d
push 0
push 0
push 0
push 0
push 0
push 0
push 1
add esi, 086Ch
push esi
lea ecx, [esp + 06Ch]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51e4d8
push esi
lea edx, [esp + 068h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea eax, [esp + 084h]
push eax
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 01Ch], eax
add esp, 0Ch
lea ecx, [esp + 8]
mov dword ptr [esp + 0Ch], edx
mov dword ptr [esp + 010h], 0
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858b40]
fnstsw ax
test ah, 041h
je near ptr loc_51e4d8
loc_51e0b7:
lea ecx, [esp + 8]
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858b3c]
fnstsw ax
test ah, 5
jp near ptr loc_51db9d
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51e0de:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_8ccdf0]
fnstsw ax
test ah, 041h
je near ptr loc_51e4d8
push 0
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je near ptr loc_51db9d
push 0
push 0
push 0
push 0
push 0
push 0
push 1
add esi, 086Ch
push esi
lea ecx, [esp + 0B4h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51e4d8
push esi
lea edx, [esp + 0B0h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea eax, [esp + 0CCh]
push eax
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 01Ch], eax
add esp, 0Ch
lea ecx, [esp + 8]
mov dword ptr [esp + 0Ch], edx
mov dword ptr [esp + 010h], 0
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858b40]
fnstsw ax
test ah, 041h
jne near ptr loc_51e348
push -1
call near ptr _Z15FindPlayerSpeedi
fld dword ptr [esp + 010h]
fmul dword ptr [eax + 4]
add esp, 4
fld dword ptr [esp + 8]
fmul dword ptr [eax]
faddp st(1), st(0)
fld dword ptr [eax + 8]
fmul dword ptr ds:[fZero]
faddp st(1), st(0)
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_51e348
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51e1db:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_8ccdf0]
fnstsw ax
test ah, 041h
je near ptr loc_51e4d8
push 0
push 0
push 0
push 0
push 0
push 0
push 1
add esi, 086Ch
push esi
lea ecx, [esp + 0FCh]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51e4d8
push esi
lea edx, [esp + 0F8h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea eax, [esp + 0114h]
push eax
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 014h], ecx
add esp, 0Ch
lea ecx, [esp + 8]
mov dword ptr [esp + 0Ch], edx
mov dword ptr [esp + 010h], eax
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_863208]
fnstsw ax
test ah, 041h
je near ptr loc_51e4d8
lea ecx, [esp + 8]
call near ptr CVector__Magnitude
fcomp dword ptr ds:[fOne]
fnstsw ax
test ah, 5
jp near ptr loc_51db9d
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51e2a1:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_8ccdf0]
fnstsw ax
test ah, 041h
je near ptr loc_51e4d8
push 0
push 0
push 0
push 0
push 0
push 0
push 1
add esi, 086Ch
push esi
lea ecx, [esp + 0144h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_51e4d8
push esi
lea edx, [esp + 0140h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
add esp, 8
push eax
lea eax, [esp + 015Ch]
push eax
call near ptr CVector__Sub
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 01Ch], eax
add esp, 0Ch
lea ecx, [esp + 8]
mov dword ptr [esp + 0Ch], edx
mov dword ptr [esp + 010h], 0
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_863204]
fnstsw ax
test ah, 041h
je near ptr loc_51e4d8
loc_51e348:
lea ecx, [esp + 8]
call near ptr CVector__Magnitude
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 5
jp near ptr loc_51db9d
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51e36f:
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
push 1
lea ecx, [ecx + esi*1 + 0174h]
call near ptr _ZN4CCam23Process_DW_HeliChaseCamEb
test al, al
jne near ptr loc_51db9d
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51e39c:
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
push 1
lea ecx, [edx + esi*1 + 0174h]
call near ptr _ZN4CCam20Process_DW_CamManCamEb
test al, al
jne near ptr loc_51db9d
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51e3c9:
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
push 1
lea ecx, [eax + esi*1 + 0174h]
call near ptr _ZN4CCam19Process_DW_BirdyCamEb
test al, al
jne near ptr loc_51db9d
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51e3f6:
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
push 1
lea ecx, [ecx + esi*1 + 0174h]
call near ptr _ZN4CCam26Process_DW_PlaneSpotterCamEb
test al, al
jne near ptr loc_51db9d
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51e423:
pop edi
mov byte ptr ds:[unk_b6f059], 0
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51e437:
movzx edx, byte ptr [esi + 059h]
imul edx, edx, 0238h
push 1
lea ecx, [edx + esi*1 + 0174h]
call near ptr _ZN4CCam20Process_DW_PlaneCam1Eb
test al, al
jne near ptr loc_51db9d
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51e464:
movzx eax, byte ptr [esi + 059h]
imul eax, eax, 0238h
push 1
lea ecx, [eax + esi*1 + 0174h]
call near ptr _ZN4CCam20Process_DW_PlaneCam2Eb
test al, al
jne near ptr loc_51db9d
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51e491:
movzx ecx, byte ptr [esi + 059h]
imul ecx, ecx, 0238h
push 1
lea ecx, [ecx + esi*1 + 0174h]
call near ptr _ZN4CCam20Process_DW_PlaneCam3Eb
test al, al
jne near ptr loc_51db9d
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
loc_51e4be:
mov edx, dword ptr [esp + 0168h]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, 01388h
cmp eax, edx
jbe near ptr loc_51db9d
loc_51e4d8:
pop edi
mov al, 1
pop esi
add esp, 0158h
ret 8
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_51e4e8:
dd offset loc_51d845
dd offset loc_51d8e9
dd offset loc_51da1e
dd offset loc_51dbaa
dd offset loc_51dc93
dd offset loc_51dcba
dd offset loc_51ddd9
dd offset loc_51de00
dd offset loc_51de42
dd offset loc_51db9d
dd offset loc_51db9d
dd offset loc_51db9d
dd offset loc_51db9d
dd offset loc_51db9d
dd offset loc_51db9d
dd offset loc_51df0b
dd offset loc_51e002
dd offset loc_51e0de
dd offset loc_51e1db
dd offset loc_51e2a1
dd offset loc_51e36f
dd offset loc_51e39c
dd offset loc_51e3c9
dd offset loc_51e3f6
dd offset loc_51e423
dd offset loc_51e423
dd offset loc_51e437
dd offset loc_51e464
dd offset loc_51e491
dd offset loc_51e4be
.text ends
end
