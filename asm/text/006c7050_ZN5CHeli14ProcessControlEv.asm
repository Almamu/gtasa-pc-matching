.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AudioEngine:byte
extern CPlaceable__getTopVector:near
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _Z13FindPlayerPedi:near
extern _Z16FindPlayerEntityi:near
extern _Z16FindPlayerWantedi:near
extern _Z17FindPlayerVehicleib:near
extern _Z22FireOneInstantHitRoundP7CVectorS0_i:near
extern _ZN10CCullZones12PlayerNoRainEv:near
extern _ZN10CCullZones8NoPoliceEv:near
extern _ZN10FxSystem_c4KillEv:near
extern _ZN11CAutomobile14ProcessControlEv:near
extern _ZN12CAudioEngine10SayPedlessEisP7CEntityjfhhh:near
extern _ZN12CAudioEngine17ReportWeaponEventEi11eWeaponTypeP9CPhysical:near
extern _ZN18CInterestingEvents3AddENS_5ETypeEP7CEntity:near
extern _ZN4CPad12HornJustDownEv:near
extern _ZN4CPad6GetPadEi:near
extern _ZN5CHeli12SendDownSwatEv:near
extern _ZN6CRopes12RegisterRopeEjj7CVectorbhbP9CPhysicali:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CTimer30m_snPreviousTimeInMillisecondsE:byte
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CVehicle14ProcessWeaponsEv:near
extern _ZmlRK7CMatrixRK7CVector:near
extern _rand:near
extern fOne:byte
extern g_InterestingEvents:byte
extern g_blendDistInv_:byte
extern randomf:near
extern sub_50e420:near
extern sub_555df0:near
extern sub_6c4760:near
extern sub_6d3b80:near
extern unk_858628:byte
extern unk_85862c:byte
extern unk_858a10:byte
extern unk_858b1c:byte
extern unk_858b34:byte
extern unk_858b38:byte
extern unk_858b3c:byte
extern unk_858c20:byte
extern unk_858c7c:byte
extern unk_858cdc:byte
extern unk_859ce4:byte
extern unk_8717c4:byte
extern unk_8d33a4:byte
extern unk_c0b184:byte
public _ZN5CHeli14ProcessControlEv
public loc_6c7085
public loc_6c709f
public loc_6c70c4
public loc_6c7129
public loc_6c7141
public loc_6c716c
public loc_6c7191
public loc_6c7195
public loc_6c71a3
public loc_6c71c1
public loc_6c71c4
public loc_6c71dc
public loc_6c7248
public loc_6c724b
public loc_6c7294
public loc_6c7302
public loc_6c7310
public loc_6c7352
public loc_6c73b0
public loc_6c73bd
public loc_6c73f8
public loc_6c73fd
public loc_6c7402
public loc_6c741f
public loc_6c743b
public loc_6c74a2
public loc_6c74a4
public loc_6c74b7
public loc_6c74db
public loc_6c74dd
public loc_6c74ec
public loc_6c74f3
public loc_6c74fa
public loc_6c7501
public loc_6c7508
public loc_6c750f
public loc_6c7513
public loc_6c752b
public loc_6c752d
public loc_6c7553
public loc_6c7565
public loc_6c7578
public loc_6c760f
public loc_6c77bd
public loc_6c77d1
public loc_6c77e6
public loc_6c77ec
public loc_6c7813
public loc_6c7824
public loc_6c78fe
public loc_6c794d
public loc_6c7978
public loc_6c7980
.text segment byte public use32 'CODE'
_ZN5CHeli14ProcessControlEv:
sub esp, 054h
push ebx
push ebp
push esi
push edi
mov esi, ecx
call near ptr _ZN11CAutomobile14ProcessControlEv
mov al, byte ptr [esi + 0428h]
xor ebp, ebp
test al, 010h
jne short loc_6c7085
mov ecx, dword ptr [esi + 0580h]
cmp ecx, ebp
je short loc_6c7085
call near ptr _ZN10FxSystem_c4KillEv
mov dword ptr [esi + 0580h], ebp
mov dword ptr [esi + 0984h], ebp
loc_6c7085:
mov eax, dword ptr [esi + 0460h]
xor ecx, ecx
cmp eax, ebp
je short loc_6c709f
cmp dword ptr [eax + 0598h], 1
jne short loc_6c709f
mov ecx, 1
loc_6c709f:
push ecx
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad12HornJustDownEv
test al, al
je short loc_6c70c4
mov al, byte ptr [esi + 0A11h]
test al, al
sete al
mov byte ptr [esi + 0A11h], al
loc_6c70c4:
mov eax, dword ptr [esi + 040h]
xor bl, bl
test eax, 020000000h
mov byte ptr [esp + 013h], bl
db 0Fh,085h,0Eh,07h,00h,00h ; jne 0x6c77e6
call near ptr _ZN10CCullZones12PlayerNoRainEv
test al, al
db 0Fh,085h,01h,07h,00h,00h ; jne 0x6c77e6
cmp byte ptr [esi + 03BAh], 028h
jne short loc_6c7141
push ebp
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
test eax, eax
je short loc_6c7129
push ebp
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0594h]
add esp, 8
cmp ecx, 3
je short loc_6c7141
push ebp
push -1
call near ptr _Z17FindPlayerVehicleib
mov ecx, dword ptr [eax + 0594h]
add esp, 8
cmp ecx, 4
je short loc_6c7141
loc_6c7129:
mov bl, 1
push -1
mov byte ptr [esp + 017h], bl
call near ptr _Z16FindPlayerEntityi
mov ebp, eax
add esp, 4
mov dword ptr [esp + 014h], ebp
jmp short loc_6c7195
loc_6c7141:
cmp byte ptr [esi + 03BAh], 027h
jne short loc_6c716c
mov eax, dword ptr [esi + 041Ch]
cmp eax, ebp
je short loc_6c716c
test byte ptr [esi + 0988h], 2
je short loc_6c716c
mov ebp, eax
mov bl, 1
mov byte ptr [esp + 013h], 0
mov dword ptr [esp + 014h], ebp
jmp short loc_6c7195
loc_6c716c:
test byte ptr [esi + 036h], 0F8h
jne short loc_6c7191
cmp word ptr [esi + 022h], 01F1h
jne short loc_6c7191
mov al, byte ptr [esi + 0A11h]
test al, al
je short loc_6c7191
mov bl, 1
mov byte ptr [esp + 013h], 0
mov dword ptr [esp + 014h], ebp
jmp short loc_6c7195
loc_6c7191:
mov ebp, dword ptr [esp + 014h]
loc_6c7195:
mov eax, dword ptr [esi + 040h]
test ah, 1
je short loc_6c71a3
xor bl, bl
mov byte ptr [esp + 013h], bl
loc_6c71a3:
test bl, bl
mov byte ptr [esi + 0A11h], bl
db 0Fh,084h,03Bh,06h,00h,00h ; je 0x6c77ec
test ebp, ebp
je short loc_6c71dc
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_6c71c1
add eax, 030h
jmp short loc_6c71c4
loc_6c71c1:
lea eax, [ebp + 4]
loc_6c71c4:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 01Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 020h], edx
mov eax, dword ptr [eax + 8]
lea ecx, [ebp + 044h]
jmp near ptr loc_6c7294
loc_6c71dc:
lea edx, [esp + 040h]
push edx
mov ecx, esi
call near ptr sub_50e420
fld dword ptr [eax]
fmul dword ptr ds:[unk_859ce4]
mov ecx, esi
fstp dword ptr [esp + 04Ch]
fld dword ptr [eax + 4]
fmul dword ptr ds:[unk_859ce4]
fstp dword ptr [esp + 050h]
fld dword ptr [eax + 8]
lea eax, [esp + 034h]
fmul dword ptr ds:[unk_859ce4]
push eax
fstp dword ptr [esp + 058h]
call near ptr CPlaceable__getTopVector
fld dword ptr [eax]
fmul dword ptr ds:[unk_85862c]
fld dword ptr [eax + 4]
fmul dword ptr ds:[unk_85862c]
fstp dword ptr [esp + 05Ch]
fld dword ptr [eax + 8]
mov eax, dword ptr [esi + 014h]
test eax, eax
fmul dword ptr ds:[unk_85862c]
fstp dword ptr [esp + 060h]
je short loc_6c7248
add eax, 030h
jmp short loc_6c724b
loc_6c7248:
lea eax, [esi + 4]
loc_6c724b:
fadd dword ptr [eax]
fld dword ptr [esp + 05Ch]
fadd dword ptr [eax + 4]
fld dword ptr [esp + 060h]
fadd dword ptr [eax + 8]
fstp dword ptr [esp + 060h]
fxch st(1)
fadd dword ptr [esp + 04Ch]
fstp dword ptr [esp + 040h]
mov ecx, dword ptr [esp + 040h]
mov dword ptr [esp + 01Ch], ecx
fadd dword ptr [esp + 050h]
lea ecx, [esi + 044h]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 060h]
mov edx, dword ptr [esp + 044h]
fadd dword ptr [esp + 054h]
mov dword ptr [esp + 020h], edx
fstp dword ptr [esp + 048h]
mov eax, dword ptr [esp + 048h]
loc_6c7294:
mov edx, dword ptr [ecx]
mov dword ptr [esp + 024h], eax
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 048h], ecx
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esp + 040h], edx
sub ecx, dword ptr [esi + 09F0h]
mov ebx, 03E8h
cmp ecx, ebx
mov dword ptr [esp + 044h], eax
mov dword ptr [esp + 018h], ecx
jle near ptr loc_6c7352
fld dword ptr [esp + 040h]
lea edx, [ecx - 03E9h]
fmul dword ptr ds:[unk_858628]
mov eax, 010624DD3h
mul edx
fld dword ptr [esp + 044h]
fmul dword ptr ds:[unk_858628]
shr edx, 6
inc edx
mov eax, edx
imul eax, eax, 0FFFFFC18h
add ecx, eax
lea edi, [esi + 09D4h]
mov dword ptr [esp + 018h], ecx
loc_6c7302:
mov eax, edi
mov ecx, 5
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_6c7310:
mov ebp, dword ptr [eax - 4]
mov dword ptr [eax], ebp
mov ebp, dword ptr [eax + 014h]
mov dword ptr [eax + 018h], ebp
add eax, -4
dec ecx
jne short loc_6c7310
mov ecx, dword ptr [esi + 09F0h]
fld st(1)
fadd dword ptr [esp + 01Ch]
add ecx, ebx
dec edx
mov dword ptr [esi + 09F0h], ecx
fstp dword ptr [esi + 09C0h]
fld dword ptr [esp + 020h]
fadd st(0), st(1)
fstp dword ptr [esi + 09D8h]
jne short loc_6c7302
mov ebp, dword ptr [esp + 014h]
fstp st(0)
fstp st(0)
loc_6c7352:
fild dword ptr [esp + 018h]
mov eax, dword ptr [esi + 014h]
test eax, eax
mov ecx, dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858cdc]
mov dword ptr [esi + 09FCh], ecx
fld dword ptr ds:[fOne]
lea edi, [eax + 030h]
fsub st(0), st(1)
fld st(0)
fmul dword ptr [esi + 09C8h]
fld st(2)
fmul dword ptr [esi + 09C4h]
faddp st(1), st(0)
fst dword ptr [esp + 018h]
fstp dword ptr [esi + 09F4h]
fmul dword ptr [esi + 09E0h]
fxch st(1)
fmul dword ptr [esi + 09DCh]
faddp st(1), st(0)
fst dword ptr [esi + 09F8h]
jne short loc_6c73f8
lea edi, [esi + 4]
lea edx, [esi + 4]
loc_6c73b0:
test eax, eax
lea ecx, [eax + 030h]
jne short loc_6c73fd
lea ecx, [esi + 4]
lea eax, [esi + 4]
loc_6c73bd:
fld st(0)
fsub dword ptr [eax + 4]
fld st(1)
fsub dword ptr [ecx + 4]
fmulp st(1), st(0)
fld dword ptr [esp + 018h]
fsub dword ptr [edi]
fld dword ptr [esp + 018h]
fsub dword ptr [edx]
fmulp st(1), st(0)
faddp st(1), st(0)
fsqrt
fst dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858b34]
fnstsw ax
test ah, 041h
jne short loc_6c7402
mov dword ptr [esi + 0A00h], 0
jmp short loc_6c743b
loc_6c73f8:
lea edx, [eax + 030h]
jmp short loc_6c73b0
loc_6c73fd:
add eax, 030h
jmp short loc_6c73bd
loc_6c7402:
fld dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858a10]
fnstsw ax
test ah, 5
jp short loc_6c741f
mov dword ptr [esi + 0A00h], 03F800000h
jmp short loc_6c743b
loc_6c741f:
fld dword ptr [esp + 014h]
fsub dword ptr ds:[unk_858a10]
fmul dword ptr ds:[g_blendDistInv_]
fsubr dword ptr ds:[fOne]
fstp dword ptr [esi + 0A00h]
loc_6c743b:
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
fsubr dword ptr [esp + 020h]
fld dword ptr [esi + 0A00h]
fcomp dword ptr ds:[unk_858c20]
fnstsw ax
test ah, 5
jnp short loc_6c74a2
fld st(0)
fmul st(0), st(1)
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 018h]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_8717c4]
fnstsw ax
fstp st(0)
test ah, 041h
je short loc_6c74a4
mov edi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp edi, dword ptr [esi + 0A08h]
jbe short loc_6c74b7
call near ptr _rand
and eax, 0FFFh
lea edx, [eax + edi*1 + 01194h]
mov dword ptr [esi + 0A08h], edx
jmp short loc_6c74b7
loc_6c74a2:
fstp st(0)
loc_6c74a4:
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov ecx, eax
mov dword ptr [esi + 0A04h], eax
mov dword ptr [esi + 0504h], ecx
loc_6c74b7:
mov al, byte ptr [esp + 013h]
test al, al
db 0Fh,084h,029h,03h,00h,00h ; je 0x6c77ec
push -1
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 0480h]
add esp, 4
test eax, eax
je short loc_6c74db
mov eax, dword ptr [eax]
jmp short loc_6c74dd
loc_6c74db:
xor eax, eax
loc_6c74dd:
mov eax, dword ptr [eax + 02Ch]
cmp eax, 6
db 077h,02Ah ; ja 0x6c750f
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x6c7980]
dd offset loc_6c7980
loc_6c74ec:
mov edi, 0F423Fh
jmp short loc_6c7513
loc_6c74f3:
mov edi, 02710h
jmp short loc_6c7513
loc_6c74fa:
mov edi, 01388h
jmp short loc_6c7513
loc_6c7501:
mov edi, 0DACh
jmp short loc_6c7513
loc_6c7508:
mov edi, 07D0h
jmp short loc_6c7513
loc_6c750f:
mov edi, dword ptr [esp + 018h]
loc_6c7513:
push -1
call near ptr _Z13FindPlayerPedi
mov eax, dword ptr [eax + 0480h]
add esp, 4
test eax, eax
je short loc_6c752b
mov eax, dword ptr [eax]
jmp short loc_6c752d
loc_6c752b:
xor eax, eax
loc_6c752d:
mov ecx, dword ptr [eax + 02Ch]
test ecx, ecx
je short loc_6c7553
push 0
push 0
push 0
push 03F800000h
push 0
push esi
push 0AEh
push 034h
mov ecx, offset AudioEngine
call near ptr _ZN12CAudioEngine10SayPedlessEisP7CEntityjfhhh
loc_6c7553:
call near ptr _ZN10CCullZones8NoPoliceEv
test al, al
je short loc_6c7565
mov eax, edi
cdq
sub eax, edx
sar eax, 1
mov edi, eax
loc_6c7565:
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
cmp ebp, eax
je short loc_6c7578
mov edi, 01388h
loc_6c7578:
push -1
call near ptr _Z16FindPlayerWantedi
mov cl, byte ptr [eax + 01Eh]
add esp, 4
test cl, 7
jne near ptr loc_6c77d1
mov eax, dword ptr [esi + 014h]
lea edx, [esp + 058h]
push edx
push eax
lea ecx, [esp + 03Ch]
push ecx
mov dword ptr [esp + 064h], 0
mov dword ptr [esp + 068h], 040600000h
mov dword ptr [esp + 06Ch], 0BF800000h
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [esi + 0A04h]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
lea eax, [edx + edi*1]
add esp, 0Ch
cmp ecx, eax
jbe short loc_6c760f
cmp dword ptr ds:[_ZN6CTimer30m_snPreviousTimeInMillisecondsE], eax
ja short loc_6c760f
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea eax, [esp + 038h]
push eax
lea ecx, [esp + 054h]
push ecx
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
jne short loc_6c760f
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov eax, edx
mov dword ptr [esi + 0A04h], edx
mov dword ptr [esi + 0504h], eax
loc_6c760f:
mov ecx, dword ptr [esi + 0A04h]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, edi
cmp eax, ecx
jbe near ptr loc_6c77ec
cmp eax, dword ptr [esi + 0504h]
jbe near ptr loc_6c77ec
mov edx, dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 024h]
mov dword ptr [esp + 028h], edx
mov dword ptr [esp + 02Ch], eax
mov dword ptr [esp + 030h], ecx
call near ptr _rand
and eax, 0FFh
sub eax, 080h
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858b38]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
call near ptr _rand
and eax, 0FFh
sub eax, 080h
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858b38]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 01Ch]
fsub dword ptr [esp + 034h]
fstp dword ptr [esp + 058h]
mov edx, dword ptr [esp + 058h]
fld dword ptr [esp + 020h]
mov dword ptr [esp + 04Ch], edx
fsub dword ptr [esp + 038h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 024h]
mov eax, dword ptr [esp + 05Ch]
fsub dword ptr [esp + 03Ch]
mov dword ptr [esp + 050h], eax
fstp dword ptr [esp + 060h]
mov ecx, dword ptr [esp + 060h]
mov dword ptr [esp + 054h], ecx
lea ecx, [esp + 04Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 04Ch]
fmul dword ptr ds:[unk_858b3c]
mov edx, dword ptr [esp + 034h]
mov eax, dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 03Ch]
fst dword ptr [esp + 058h]
mov dword ptr [esp + 040h], edx
fld dword ptr [esp + 050h]
mov dword ptr [esp + 044h], eax
fmul dword ptr ds:[unk_858b3c]
mov dword ptr [esp + 048h], ecx
push 014h
fld st(0)
fld dword ptr [esp + 058h]
fmul dword ptr ds:[unk_858b3c]
fst dword ptr [esp + 01Ch]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
fxch st(1)
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 034h]
fadd st(0), st(1)
fstp dword ptr [esp + 034h]
fstp st(0)
fxch st(1)
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 01Ch]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 048h]
fadd st(0), st(2)
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 04Ch]
fadd st(0), st(1)
fstp dword ptr [esp + 04Ch]
fstp st(0)
fstp st(0)
lea edx, [esp + 02Ch]
push edx
lea eax, [esp + 048h]
push eax
call near ptr _Z22FireOneInstantHitRoundP7CVectorS0_i
add esp, 0Ch
push esi
push 01Fh
push 091h
mov ecx, offset AudioEngine
call near ptr _ZN12CAudioEngine17ReportWeaponEventEi11eWeaponTypeP9CPhysical
push 03F800000h
push 0
call near ptr randomf
fcomp dword ptr ds:[unk_8d33a4]
add esp, 8
fnstsw ax
test ah, 5
jp short loc_6c77bd
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, 0190h
mov dword ptr [esi + 0504h], ecx
jmp short loc_6c77ec
loc_6c77bd:
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add edx, 096h
mov dword ptr [esi + 0504h], edx
jmp short loc_6c77ec
loc_6c77d1:
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov ecx, eax
mov dword ptr [esi + 0A04h], eax
mov dword ptr [esi + 0504h], ecx
jmp short loc_6c77ec
loc_6c77e6:
mov dword ptr [esi + 0A00h], ebp
loc_6c77ec:
cmp byte ptr [esi + 03BAh], 028h
jne short loc_6c7813
mov al, byte ptr [esi + 09B9h]
test al, al
jbe short loc_6c7813
mov ecx, esi
call near ptr _ZN5CHeli12SendDownSwatEv
push esi
push 01Ah
mov ecx, offset g_InterestingEvents
call near ptr _ZN18CInterestingEvents3AddENS_5ETypeEP7CEntity
loc_6c7813:
mov eax, 0FFFFF646h
sub eax, esi
lea edi, [esi + 09BAh]
mov dword ptr [esp + 018h], eax
loc_6c7824:
mov al, byte ptr [edi]
test al, al
je near ptr loc_6c78fe
dec al
mov byte ptr [edi], al
mov eax, dword ptr [esp + 018h]
mov edx, dword ptr [esi + 014h]
lea ebp, [eax + edi*1]
push ebp
lea ecx, [esp + 044h]
push ecx
mov ecx, esi
call near ptr sub_6c4760
push eax
push edx
lea edx, [esp + 03Ch]
push edx
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [eax]
add esp, 0Ch
push 04E20h
push 0
push 0
push 0
push 0
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
lea ebx, [edi - 09BAh]
mov dword ptr [ecx + 4], edx
push 8
push ebx
mov dword ptr [ecx + 8], eax
call near ptr _ZN6CRopes12RegisterRopeEjj7CVectorbhbP9CPhysicali
mov al, byte ptr [edi]
add esp, 028h
test al, al
jne short loc_6c78fe
push ebp
lea ecx, [esp + 02Ch]
push ecx
mov ecx, esi
call near ptr sub_6c4760
fld dword ptr [eax + 8]
fmul dword ptr ds:[g_blendDistInv_]
lea edx, [esp + 04Ch]
fld dword ptr [eax + 4]
push edx
fmul dword ptr ds:[g_blendDistInv_]
lea ecx, [esp + 05Ch]
fld dword ptr [eax]
mov eax, dword ptr [esi + 014h]
fmul dword ptr ds:[g_blendDistInv_]
push eax
push ecx
fstp dword ptr [esp + 058h]
fstp dword ptr [esp + 05Ch]
fstp dword ptr [esp + 060h]
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
mov eax, dword ptr [esp + 064h]
mov ecx, dword ptr [esp + 068h]
mov edx, esp
mov dword ptr [edx], eax
mov dword ptr [esp + 06Ch], 0
mov eax, dword ptr [esp + 06Ch]
mov dword ptr [edx + 4], ecx
push ebx
mov dword ptr [edx + 8], eax
call near ptr sub_555df0
add esp, 010h
loc_6c78fe:
mov ecx, dword ptr [esp + 018h]
inc edi
add ecx, edi
cmp ecx, 4
jl near ptr loc_6c7824
mov ecx, esi
call near ptr sub_6d3b80
mov ecx, esi
call near ptr _ZN8CVehicle14ProcessWeaponsEv
test byte ptr ds:[unk_c0b184], 1
je short loc_6c7978
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov al, byte ptr [esp + 013h]
test al, al
fmul dword ptr ds:[unk_858b38]
fmul dword ptr ds:[unk_858b1c]
fstp dword ptr [esp + 018h]
je short loc_6c794d
fld dword ptr [esp + 018h]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 018h]
loc_6c794d:
call near ptr _rand
mov dword ptr [esp + 014h], eax
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858c7c]
fcomp dword ptr [esp + 018h]
fnstsw ax
test ah, 5
jp short loc_6c7978
push esi
push 015h
mov ecx, offset g_InterestingEvents
call near ptr _ZN18CInterestingEvents3AddENS_5ETypeEP7CEntity
loc_6c7978:
pop edi
pop esi
pop ebp
pop ebx
add esp, 054h
ret
loc_6c7980:
dd offset loc_6c74ec
dd offset loc_6c74ec
dd offset loc_6c74ec
dd offset loc_6c74f3
dd offset loc_6c74fa
dd offset loc_6c7501
dd offset loc_6c7508
nop
nop
nop
nop
.text ends
end
