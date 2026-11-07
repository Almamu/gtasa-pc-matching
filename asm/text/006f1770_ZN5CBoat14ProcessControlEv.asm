.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CEntity11GetRwMatrixEv:near
extern CEventVehicleOnFire__ctor:near
extern CEventVehicleOnFire__dtor:near
extern _Z13FindPlayerPedi:near
extern _Z17FindPlayerVehicleib:near
extern _Z19GetEventGlobalGroupv:near
extern _Z37FindPlayerCentreOfWorld_NoSniperShifti:near
extern _ZN10FxSystem_c4KillEv:near
extern _ZN10FxSystem_c4PlayEv:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN11FxManager_c14CreateFxSystemEPcP5RwV3dP11RwMatrixTagh:near
extern _ZN21CAEVehicleAudioEntity7ServiceEv:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN5CBoat14PruneWakeTrailEv:near
extern _ZN6CCarAI11UpdateCarAIEP8CVehicle:near
extern _ZN6CStats21GetPercentageProgressEv:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CMatrix7RotateZEf:near
extern _ZN8CCarCtrl21SteerAICarWithPhysicsEP8CVehicle:near
extern _ZN8CVehicle13FlyingControlE12eFlightModelffff:near
extern _ZN8CVehicle15ProcessCarAlarmEv:near
extern _ZN8CVehicle16UpdateClumpAlphaEv:near
extern _ZN8CVehicle18DoDriveByShootingsEv:near
extern _ZN8CVehicle18DoFixedMachineGunsEv:near
extern _ZN8CVehicle18ProcessBoatControlEP17tBoatHandlingDataRfbb:near
extern _ZN8CVehicle23ProcessDelayedExplosionEv:near
extern _ZN9CPhysical14ProcessControlEv:near
extern _ZNK8CVehicle20GetVehicleAppearanceEv:near
extern __ftol2:near
extern _eh_handler_6f1770:near
extern _rand:near
extern aFire_car:byte
extern fOne:byte
extern fZero:byte
extern g_fxMan:byte
extern unk_858628:byte
extern unk_858a48:byte
extern unk_858b1c:byte
extern unk_858b34:byte
extern unk_858b38:byte
extern unk_858b8c:byte
extern unk_858c4c:byte
extern unk_858c54:byte
extern unk_858c80:byte
extern unk_858c84:byte
extern unk_858ef0:byte
extern unk_858fe8:byte
extern unk_859068:byte
extern unk_859f80:byte
extern unk_85f0a0:byte
extern unk_85f0fc:byte
extern unk_862d24:byte
extern unk_86cd78:byte
extern unk_871244:byte
extern unk_871248:byte
extern unk_872188:byte
extern unk_8d33cc:byte
extern unk_8d33d0:byte
extern unk_8d33d4:byte
extern unk_8d33d8:byte
extern unk_969153:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
public _ZN5CBoat14ProcessControlEv
public loc_6f17de
public loc_6f17f8
public loc_6f17fa
public loc_6f1836
public loc_6f185b
public loc_6f187c
public loc_6f18ad
public loc_6f18bc
public def_6F1875
public loc_6f190b
public loc_6f1960
public loc_6f198c
public loc_6f19d8
public loc_6f1a8a
public loc_6f1aac
public loc_6f1acf
public loc_6f1af2
public loc_6f1b13
public loc_6f1b1f
public loc_6f1b35
public loc_6f1b3b
public loc_6f1bb0
public loc_6f1bdb
public loc_6f1be3
public loc_6f1c0a
public loc_6f1c26
public loc_6f1c2c
public loc_6f1c72
public loc_6f1ca3
public loc_6f1cb5
public loc_6f1cd0
public loc_6f1cdc
public loc_6f1ce4
public loc_6f1ceb
public loc_6f1cf7
public loc_6f1cfb
public loc_6f1d16
public loc_6f1d22
public loc_6f1d3e
public loc_6f1d41
public loc_6f1d4d
public loc_6f1d57
public loc_6f1d60
public loc_6f1d63
public loc_6f1d6f
public loc_6f1d75
public loc_6f1dae
public loc_6f1dc8
public loc_6f1de0
public loc_6f1e88
public loc_6f1eb1
public loc_6f1ede
public loc_6f1ef9
public loc_6f1f35
public loc_6f1fa2
public loc_6f1fba
public loc_6f1fd8
public loc_6f1fdf
public loc_6f2027
public loc_6f2042
public loc_6f2055
public loc_6f2058
public loc_6f2070
public loc_6f20ac
public jpt_6F1875
.text segment byte public use32 'CODE'
_ZN5CBoat14ProcessControlEv:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_6f1770
push eax
mov dword ptr fs:[0], esp
sub esp, 038h
push ebx
push esi
mov esi, ecx
push edi
lea ecx, [esi + 0138h]
call near ptr _ZN21CAEVehicleAudioEntity7ServiceEv
mov ecx, esi
call near ptr _ZN5CBoat14PruneWakeTrailEv
call near ptr _ZN8CVehicle23ProcessDelayedExplosionEv
test dword ptr [esi + 040h], 020000000h
je short loc_6f17de
fld dword ptr [esi + 08Ch]
fmul dword ptr ds:[unk_871248]
fcomp dword ptr [esi + 0A0h]
fnstsw ax
test ah, 5
jp short loc_6f17de
fld dword ptr [esi + 08Ch]
fmul dword ptr ds:[unk_871244]
fsubr dword ptr [esi + 0A0h]
fstp dword ptr [esi + 0A0h]
loc_6f17de:
push -1
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 0480h]
xor ebx, ebx
add esp, 4
cmp eax, ebx
je short loc_6f17f8
mov eax, dword ptr [eax]
jmp short loc_6f17fa
loc_6f17f8:
xor eax, eax
loc_6f17fa:
mov eax, dword ptr [eax + 02Ch]
cmp eax, ebx
jle short loc_6f185b
cmp word ptr [esi + 022h], 01AEh
jne short loc_6f185b
push ebx
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
cmp eax, ebx
je short loc_6f185b
mov ecx, eax
call near ptr _ZNK8CVehicle20GetVehicleAppearanceEv
cmp eax, 4
jne short loc_6f185b
mov al, byte ptr [esi + 03BAh]
cmp al, 2
jl short loc_6f185b
cmp al, 5
jle short loc_6f1836
cmp al, 015h
jne short loc_6f185b
loc_6f1836:
mov edi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp edi, dword ptr [esi + 0600h]
jbe short loc_6f185b
call near ptr _rand
and eax, 0FFFh
lea eax, [eax + edi*1 + 01194h]
mov dword ptr [esi + 0600h], eax
loc_6f185b:
mov ecx, esi
call near ptr _ZN8CVehicle16UpdateClumpAlphaEv
mov ecx, esi
call near ptr _ZN8CVehicle15ProcessCarAlarmEv
movzx eax, byte ptr [esi + 036h]
shr eax, 3
cmp eax, 5
db 077h,04Eh ; ja 0x6f18c3
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x6f20c0]
dd offset jpt_6F1875
loc_6f187c:
mov dl, byte ptr [esi + 05ACh]
mov eax, dword ptr [esi + 0460h]
and dl, 0FBh
cmp eax, ebx
mov byte ptr [esi + 05ACh], dl
mov dword ptr [esi + 05FCh], 0C61C3FF6h
je short loc_6f18ad
mov eax, dword ptr [eax + 0598h]
mov edx, dword ptr [esi]
push eax
mov ecx, esi
call dword ptr [edx + 060h]
loc_6f18ad:
cmp word ptr [esi + 022h], 01AEh
jne short loc_6f18bc
mov ecx, esi
call near ptr _ZN8CVehicle18DoFixedMachineGunsEv
loc_6f18bc:
mov ecx, esi
call near ptr _ZN8CVehicle18DoDriveByShootingsEv
def_6F1875:
mov cl, byte ptr [esi + 036h]
shr cl, 3
db 03Ah,0CBh ; cmp cl, bl
je near ptr loc_6f1a8a
cmp cl, 8
je near ptr loc_6f1a8a
cmp cl, 3
je near ptr loc_6f1a8a
fld dword ptr [esi + 05A4h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_6f1b3b
fld dword ptr [esi + 05A4h]
fmul dword ptr ds:[unk_858ef0]
jmp near ptr loc_6f1b35
loc_6f190b:
mov bl, byte ptr [esi + 05ACh]
and bl, 0FBh
push esi
mov byte ptr [esi + 05ACh], bl
mov dword ptr [esi + 05FCh], 0C61C3FF6h
call near ptr _ZN6CCarAI11UpdateCarAIEP8CVehicle
add esp, 4
mov ecx, esi
call near ptr _ZN9CPhysical14ProcessControlEv
mov cl, byte ptr [esi + 05ACh]
mov eax, dword ptr [esi + 040h]
or cl, 3
or eax, 0100h
pop edi
mov byte ptr [esi + 05ACh], cl
mov dword ptr [esi + 040h], eax
pop esi
pop ebx
mov ecx, dword ptr [esp + 038h]
mov dword ptr fs:[0], ecx
add esp, 044h
ret
loc_6f1960:
mov al, byte ptr [esi + 05ACh]
and al, 0FBh
push esi
mov byte ptr [esi + 05ACh], al
mov dword ptr [esi + 05FCh], 0C61C3FF6h
call near ptr _ZN6CCarAI11UpdateCarAIEP8CVehicle
push esi
call near ptr _ZN8CCarCtrl21SteerAICarWithPhysicsEP8CVehicle
add esp, 8
jmp near ptr def_6F1875
loc_6f198c:
mov al, byte ptr [esi + 05ACh]
mov edi, dword ptr [esi + 040h]
mov dl, byte ptr [esi + 0428h]
or al, 3
or edi, 0100h
mov byte ptr [esi + 05ACh], al
mov eax, dword ptr [esi + 014h]
and dl, 0DFh
cmp eax, ebx
mov dword ptr [esi + 040h], edi
mov dword ptr [esi + 0494h], ebx
mov byte ptr [esi + 0428h], dl
mov dword ptr [esi + 04A0h], 03F000000h
mov dword ptr [esi + 049Ch], ebx
lea edi, [eax + 030h]
jne short loc_6f19d8
lea edi, [esi + 4]
loc_6f19d8:
push ebx
call near ptr _Z37FindPlayerCentreOfWorld_NoSniperShifti
fld dword ptr [edi + 8]
fsub dword ptr [eax + 8]
add esp, 4
fld dword ptr [edi + 4]
fsub dword ptr [eax + 4]
fld dword ptr [edi]
fsub dword ptr [eax]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fstp st(3)
fstp st(0)
fstp st(0)
fsqrt
fcomp dword ptr ds:[unk_872188]
fnstsw ax
test ah, 041h
jne near ptr def_6F1875
lea eax, [esi + 044h]
mov dword ptr [esp + 014h], 0
mov ecx, dword ptr [esp + 014h]
mov dword ptr [eax], ecx
mov dword ptr [esp + 018h], 0
mov edx, dword ptr [esp + 018h]
mov dword ptr [esp + 01Ch], 0
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [eax + 4], edx
add esi, 050h
mov dword ptr [esp + 014h], 0
mov edx, dword ptr [esp + 014h]
mov dword ptr [eax + 8], ecx
mov dword ptr [esi], edx
mov dword ptr [esp + 018h], 0
mov eax, dword ptr [esp + 018h]
mov dword ptr [esp + 01Ch], 0
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [esi + 4], eax
pop edi
mov dword ptr [esi + 8], ecx
pop esi
pop ebx
mov ecx, dword ptr [esp + 038h]
mov dword ptr fs:[0], ecx
add esp, 044h
ret
loc_6f1a8a:
cmp word ptr [esi + 022h], 01CCh
fld dword ptr ds:[fZero]
mov edx, dword ptr ds:[unk_8d33d8]
mov dword ptr [esp + 0Ch], edx
jne short loc_6f1aac
fstp st(0)
fld dword ptr ds:[unk_8d33d0]
jmp short loc_6f1acf
loc_6f1aac:
fld dword ptr [esi + 049Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp short loc_6f1acf
fld dword ptr ds:[unk_8d33d8]
fmul dword ptr ds:[unk_858c80]
fstp dword ptr [esp + 0Ch]
loc_6f1acf:
fld dword ptr [esi + 049Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6f1af2
fstp st(0)
fld dword ptr ds:[unk_8d33d4]
fsub dword ptr ds:[unk_8d33d0]
jmp short loc_6f1b13
loc_6f1af2:
fld dword ptr [esi + 049Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_6f1b1f
fstp st(0)
fld dword ptr ds:[unk_8d33d0]
fsub dword ptr ds:[unk_8d33cc]
loc_6f1b13:
fmul dword ptr [esi + 049Ch]
fadd dword ptr ds:[unk_8d33d0]
loc_6f1b1f:
fsub dword ptr [esi + 05A4h]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [esp + 0Ch]
fadd dword ptr [esi + 05A4h]
loc_6f1b35:
fstp dword ptr [esi + 05A4h]
loc_6f1b3b:
mov eax, dword ptr [esi + 0384h]
fld dword ptr [esi + 0D8h]
fmul dword ptr [eax + 0C8h]
fst dword ptr [esp + 0Ch]
fcomp dword ptr ds:[unk_858fe8]
fnstsw ax
test ah, 041h
jne near ptr loc_6f1c72
cmp cl, 5
je near ptr loc_6f1c72
fld dword ptr [esi + 04C0h]
fcomp dword ptr ds:[unk_859f80]
fnstsw ax
test ah, 1
jne near ptr loc_6f1c72
db 03Ah,0CBh ; cmp cl, bl
mov edx, dword ptr [esi + 04C0h]
mov dword ptr [esp + 010h], edx
jne short loc_6f1bb0
call near ptr _ZN6CStats21GetPercentageProgressEv
fcomp dword ptr ds:[unk_858628]
fnstsw ax
test ah, 1
jne short loc_6f1bb0
fld dword ptr [esp + 0Ch]
fmul dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 0Ch]
loc_6f1bb0:
push ebx
push -1
call near ptr _Z17FindPlayerVehicleib
fld dword ptr [esp + 014h]
add esp, 8
cmp esi, eax
jne short loc_6f1be3
fsub dword ptr ds:[unk_858fe8]
mov al, byte ptr [esi + 0429h]
test al, al
js short loc_6f1bdb
fmul dword ptr ds:[unk_858b8c]
jmp short loc_6f1c2c
loc_6f1bdb:
fmul dword ptr ds:[unk_85f0a0]
jmp short loc_6f1c2c
loc_6f1be3:
fcomp dword ptr ds:[unk_858b34]
fnstsw ax
test ah, 041h
jne short loc_6f1c0a
mov ecx, dword ptr [esi + 0460h]
cmp ecx, ebx
je short loc_6f1c0a
push ebx
push ebx
push ebx
push 03F800000h
push ebx
push 044h
call near ptr _ZN4CPed3SayEtjfhhh
loc_6f1c0a:
fld dword ptr [esp + 0Ch]
mov al, byte ptr [esi + 0429h]
test al, al
fsub dword ptr ds:[unk_858fe8]
js short loc_6f1c26
fmul dword ptr ds:[unk_858c84]
jmp short loc_6f1c2c
loc_6f1c26:
fmul dword ptr ds:[unk_85f0fc]
loc_6f1c2c:
fsubr dword ptr [esi + 04C0h]
fstp dword ptr [esi + 04C0h]
fld dword ptr [esi + 04C0h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp short loc_6f1c72
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_6f1c72
mov eax, dword ptr [esi + 0DCh]
mov dword ptr [esi + 04C0h], 03F800000h
mov dword ptr [esi + 060Ch], eax
loc_6f1c72:
fld dword ptr [esi + 04C0h]
fcomp dword ptr ds:[unk_862d24]
fnstsw ax
test ah, 041h
jp near ptr loc_6f1ede
mov al, byte ptr [esi + 036h]
and al, 0F8h
cmp al, 028h
je near ptr loc_6f1ede
mov ecx, dword ptr [esi + 014h]
cmp ecx, ebx
lea edx, [ecx + 030h]
jne short loc_6f1ca3
lea edx, [esi + 4]
loc_6f1ca3:
mov edi, dword ptr ds:[unk_b6f03c]
cmp edi, ebx
lea eax, [edi + 030h]
jne short loc_6f1cb5
mov eax, offset unk_b6f02c
loc_6f1cb5:
fld dword ptr [edx]
lea edx, [ecx + 030h]
fsub dword ptr [eax]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_6f1ce4
cmp ecx, ebx
jne short loc_6f1cd0
lea edx, [esi + 4]
loc_6f1cd0:
cmp edi, ebx
lea eax, [edi + 030h]
jne short loc_6f1cdc
mov eax, offset unk_b6f02c
loc_6f1cdc:
fld dword ptr [edx]
fsub dword ptr [eax]
fchs
jmp short loc_6f1cfb
loc_6f1ce4:
cmp ecx, ebx
jne short loc_6f1ceb
lea edx, [esi + 4]
loc_6f1ceb:
cmp edi, ebx
lea eax, [edi + 030h]
jne short loc_6f1cf7
mov eax, offset unk_b6f02c
loc_6f1cf7:
fld dword ptr [edx]
fsub dword ptr [eax]
loc_6f1cfb:
fcomp dword ptr ds:[unk_858a48]
fnstsw ax
test ah, 5
jp near ptr loc_6f1ef9
cmp ecx, ebx
lea edx, [ecx + 030h]
jne short loc_6f1d16
lea edx, [esi + 4]
loc_6f1d16:
cmp edi, ebx
lea eax, [edi + 030h]
jne short loc_6f1d22
mov eax, offset unk_b6f02c
loc_6f1d22:
fld dword ptr [edx + 4]
fsub dword ptr [eax + 4]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_6f1d57
cmp ecx, ebx
je short loc_6f1d3e
add ecx, 030h
jmp short loc_6f1d41
loc_6f1d3e:
lea ecx, [esi + 4]
loc_6f1d41:
cmp edi, ebx
lea eax, [edi + 030h]
jne short loc_6f1d4d
mov eax, offset unk_b6f02c
loc_6f1d4d:
fld dword ptr [ecx + 4]
fsub dword ptr [eax + 4]
fchs
jmp short loc_6f1d75
loc_6f1d57:
cmp ecx, ebx
je short loc_6f1d60
add ecx, 030h
jmp short loc_6f1d63
loc_6f1d60:
lea ecx, [esi + 4]
loc_6f1d63:
cmp edi, ebx
lea eax, [edi + 030h]
jne short loc_6f1d6f
mov eax, offset unk_b6f02c
loc_6f1d6f:
fld dword ptr [ecx + 4]
fsub dword ptr [eax + 4]
loc_6f1d75:
fcomp dword ptr ds:[unk_858a48]
fnstsw ax
test ah, 5
jp near ptr loc_6f1ef9
movsx eax, word ptr [esi + 022h]
sub eax, 01C4h
je short loc_6f1dc8
dec eax
je short loc_6f1dae
mov dword ptr [esp + 020h], 0BFC00000h
mov dword ptr [esp + 024h], 0BF000000h
mov dword ptr [esp + 028h], 03F99999Ah
jmp short loc_6f1de0
loc_6f1dae:
mov dword ptr [esp + 020h], 040000000h
mov dword ptr [esp + 024h], 0BF800000h
mov dword ptr [esp + 028h], 03F000000h
jmp short loc_6f1de0
loc_6f1dc8:
mov dword ptr [esp + 020h], 03ECCCCCDh
mov dword ptr [esp + 024h], 0C019999Ah
mov dword ptr [esp + 028h], 03F4CCCCDh
loc_6f1de0:
mov eax, dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 020h]
mov edx, dword ptr [esp + 024h]
mov dword ptr [esp + 01Ch], eax
fld dword ptr [esp + 01Ch]
fadd dword ptr ds:[fOne]
mov dword ptr [esp + 014h], ecx
mov dword ptr [esp + 018h], edx
fstp dword ptr [esp + 01Ch]
fld dword ptr [esi + 04C0h]
fcomp dword ptr ds:[unk_859f80]
fnstsw ax
test ah, 5
jp near ptr loc_6f1ef9
cmp dword ptr [esi + 057Ch], ebx
jne short loc_6f1e88
mov ecx, esi
call near ptr _ZN7CEntity11GetRwMatrixEv
cmp eax, ebx
je short loc_6f1e88
push ebx
push eax
lea ecx, [esp + 01Ch]
push ecx
push offset aFire_car
mov ecx, offset g_fxMan
call near ptr _ZN11FxManager_c14CreateFxSystemEPcP5RwV3dP11RwMatrixTagh
cmp eax, ebx
mov dword ptr [esi + 057Ch], eax
je short loc_6f1e88
mov ecx, eax
call near ptr _ZN10FxSystem_c4PlayEv
push esi
lea ecx, [esp + 030h]
call near ptr CEventVehicleOnFire__ctor
lea edx, [esp + 02Ch]
push ebx
push edx
mov dword ptr [esp + 054h], ebx
call near ptr _Z19GetEventGlobalGroupv
mov ecx, eax
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 02Ch]
mov dword ptr [esp + 04Ch], 0FFFFFFFFh
call near ptr CEventVehicleOnFire__dtor
loc_6f1e88:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858b38]
fmul dword ptr ds:[unk_858c4c]
call near ptr __ftol2
test eax, eax
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
jge short loc_6f1eb1
fadd dword ptr ds:[unk_858c54]
loc_6f1eb1:
fadd dword ptr [esi + 0608h]
fst dword ptr [esi + 0608h]
fcomp dword ptr ds:[unk_86cd78]
fnstsw ax
test ah, 041h
jne short loc_6f1ef9
mov ecx, dword ptr [esi + 060Ch]
mov eax, dword ptr [esi]
push ebx
push ecx
mov ecx, esi
call dword ptr [eax + 0A4h]
jmp short loc_6f1ef9
loc_6f1ede:
mov ecx, dword ptr [esi + 057Ch]
cmp ecx, ebx
mov dword ptr [esi + 0608h], ebx
je short loc_6f1ef9
call near ptr _ZN10FxSystem_c4KillEv
mov dword ptr [esi + 057Ch], ebx
loc_6f1ef9:
fld dword ptr [esi + 0D8h]
mov edx, dword ptr [esi + 01Ch]
fcomp dword ptr ds:[fZero]
shr edx, 0Ch
and dl, 1
mov byte ptr [esp + 010h], dl
mov byte ptr [esp + 0Ch], bl
fnstsw ax
test ah, 041h
jne short loc_6f1f35
fld dword ptr [esi + 0E8h]
fcomp dword ptr ds:[unk_858b1c]
fnstsw ax
test ah, 041h
jne short loc_6f1f35
mov byte ptr [esp + 0Ch], 1
loc_6f1f35:
mov ecx, esi
call near ptr _ZN9CPhysical14ProcessControlEv
mov eax, dword ptr [esp + 0Ch]
mov ecx, dword ptr [esp + 010h]
push eax
mov eax, dword ptr [esi + 05F8h]
push ecx
lea edx, [esi + 0640h]
push edx
push eax
mov ecx, esi
call near ptr _ZN8CVehicle18ProcessBoatControlEP17tBoatHandlingDataRfbb
cmp word ptr [esi + 022h], 01CCh
jne short loc_6f1fba
fld dword ptr [esi + 05A4h]
fcomp dword ptr ds:[unk_8d33cc]
fnstsw ax
test ah, 041h
je short loc_6f1fa2
fld dword ptr [esi + 04Ch]
fld dword ptr [esi + 048h]
fld dword ptr [esi + 044h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fcomp qword ptr ds:[unk_859068]
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 041h
fstp st(0)
jne short loc_6f1fdf
loc_6f1fa2:
push 0C61C3FF6h
push 0C61C3FF6h
push 0C61C3FF6h
push 0C61C3FF6h
push 3
jmp short loc_6f1fd8
loc_6f1fba:
cmp byte ptr ds:[unk_969153], bl
je short loc_6f1fdf
push 0C61C3FF6h
push 0C61C3FF6h
push 0C61C3FF6h
push 0C61C3FF6h
push 5
loc_6f1fd8:
mov ecx, esi
call near ptr _ZN8CVehicle13FlyingControlE12eFlightModelffff
loc_6f1fdf:
test byte ptr [esi + 05ACh], 4
je near ptr loc_6f20ac
cmp dword ptr [esi + 05FCh], 0C61C3FF6h
mov dword ptr [esi + 044h], ebx
mov dword ptr [esi + 048h], ebx
jne short loc_6f2042
mov eax, dword ptr [esi + 014h]
cmp eax, ebx
je short loc_6f2027
fld dword ptr [eax + 010h]
pop edi
fchs
fld dword ptr [eax + 014h]
fpatan
fstp dword ptr [esi + 05FCh]
pop esi
pop ebx
mov ecx, dword ptr [esp + 038h]
mov dword ptr fs:[0], ecx
add esp, 044h
ret
loc_6f2027:
fld dword ptr [esi + 010h]
pop edi
fstp dword ptr [esi + 05FCh]
pop esi
pop ebx
mov ecx, dword ptr [esp + 038h]
mov dword ptr fs:[0], ecx
add esp, 044h
ret
loc_6f2042:
mov ecx, dword ptr [esi + 014h]
cmp ecx, ebx
je short loc_6f2055
fld dword ptr [ecx + 010h]
fchs
fld dword ptr [ecx + 014h]
fpatan
jmp short loc_6f2058
loc_6f2055:
fld dword ptr [esi + 010h]
loc_6f2058:
cmp ecx, ebx
fld dword ptr [esi + 05FCh]
fsub st(0), st(1)
lea eax, [ecx + 030h]
fstp dword ptr [esp + 010h]
fstp st(0)
jne short loc_6f2070
lea eax, [esi + 4]
loc_6f2070:
mov edx, dword ptr [eax]
mov dword ptr [esp + 020h], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 024h], edx
mov edx, dword ptr [esp + 010h]
push edx
mov dword ptr [esp + 02Ch], eax
call near ptr _ZN7CMatrix7RotateZEf
mov eax, dword ptr [esi + 014h]
mov ecx, dword ptr [esp + 020h]
mov dword ptr [eax + 030h], ecx
mov edx, dword ptr [esi + 014h]
mov eax, dword ptr [esp + 024h]
mov dword ptr [edx + 034h], eax
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr [esp + 028h]
mov dword ptr [ecx + 038h], edx
loc_6f20ac:
mov ecx, dword ptr [esp + 044h]
pop edi
pop esi
pop ebx
mov dword ptr fs:[0], ecx
add esp, 044h
ret
mov edi, edi
jpt_6F1875:
dd offset loc_6f187c
dd offset def_6F1875
dd offset loc_6f190b
dd offset loc_6f1960
dd offset loc_6f198c
dd offset loc_6f198c
nop
nop
nop
nop
nop
nop
nop
nop
.text ends
end
