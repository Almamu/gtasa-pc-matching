.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CCreepingFire__TryToStartFireAtCoors:near
extern TheCamera:byte
extern _Z13FindPlayerPedi:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN4CCam22Using3rdPersonMouseCamEv:near
extern _ZN4CPed15GetBonePositionER5RwV3djb:near
extern _ZN6CCrime11ReportCrimeE10eCrimeTypeP7CEntityP4CPed:near
extern _ZN6CStats13IncrementStatEtf:near
extern _ZN7CCamera28Find3rdPersonCamTargetVectorEf7CVectorRS0_S1_:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN7CWeapon14DoWeaponEffectE7CVectorS0_:near
extern _ZN8CGeneral21GetAngleBetweenPointsEffff:near
extern _radToDeg:byte
extern _rand:near
extern _scaleVector:near
extern sub_739c30:near
extern unk_858b8c:byte
extern unk_858c7c:byte
extern unk_858fa0:byte
extern unk_859028:byte
extern unk_872c60:byte
extern unk_b6f19c:byte
public _ZN7CWeapon14FireAreaEffectEP7CEntityP7CVectorS1_S3_
public loc_73e853
public loc_73e856
public loc_73e880
public loc_73e942
public loc_73e94a
public loc_73e95a
public loc_73e97e
public loc_73e990
public loc_73e9dd
public loc_73ea1e
public loc_73ea68
public loc_73ea85
public loc_73ea91
public loc_73ea94
public loc_73eaa8
public loc_73eaed
public loc_73ec1c
.text segment byte public use32 'CODE'
_ZN7CWeapon14FireAreaEffectEP7CEntityP7CVectorS1_S3_:
sub esp, 040h
push ebx
push ebp
push esi
push edi
mov ebp, ecx
mov eax, dword ptr [ebp]
push 1
push eax
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ecx, dword ptr [esp + 060h]
mov edi, dword ptr [ecx]
mov ebx, dword ptr [ecx + 4]
mov esi, dword ptr [esp + 064h]
mov edx, dword ptr [ecx + 8]
add esp, 8
test esi, esi
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 02Ch], edi
mov dword ptr [esp + 030h], ebx
mov dword ptr [esp + 034h], edx
je near ptr loc_73e94a
mov eax, dword ptr [esi + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne near ptr loc_73e942
lea ecx, [esi + 4]
lea eax, [esi + 4]
loc_73e853:
mov ecx, dword ptr [ecx + 4]
loc_73e856:
mov edx, dword ptr [eax]
push ebx
push edi
push ecx
push edx
call near ptr _ZN8CGeneral21GetAngleBetweenPointsEffff
fstp dword ptr [esp + 068h]
mov eax, dword ptr [esp + 070h]
add esp, 010h
test eax, eax
jne near ptr loc_73ea1e
test esi, esi
jne near ptr loc_73ea1e
mov esi, dword ptr [esp + 054h]
loc_73e880:
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
cmp esi, eax
jne near ptr loc_73e990
mov ecx, offset unk_b6f19c
call near ptr _ZN4CCam22Using3rdPersonMouseCamEv
test al, al
je near ptr loc_73e990
mov esi, dword ptr [esp + 010h]
lea eax, [esp + 020h]
push eax
mov eax, dword ptr [esp + 038h]
lea ecx, [esp + 048h]
push ecx
mov ecx, dword ptr [esi + 8]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], edi
mov dword ptr [edx + 4], ebx
push ecx
mov ecx, offset TheCamera
mov dword ptr [edx + 8], eax
call near ptr _ZN7CCamera28Find3rdPersonCamTargetVectorEf7CVectorRS0_S1_
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 044h]
fstp dword ptr [esp + 038h]
mov edx, dword ptr [esp + 038h]
fld dword ptr [esp + 024h]
mov dword ptr [esp + 014h], edx
fsub dword ptr [esp + 048h]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 028h]
mov eax, dword ptr [esp + 03Ch]
fsub dword ptr [esp + 04Ch]
mov dword ptr [esp + 018h], eax
fstp dword ptr [esp + 040h]
mov ecx, dword ptr [esp + 040h]
mov dword ptr [esp + 01Ch], ecx
mov edx, dword ptr [esi + 8]
mov eax, edx
push eax
lea ecx, [esp + 018h]
mov dword ptr [esp + 064h], edx
push ecx
lea edx, [esp + 040h]
push edx
call near ptr _scaleVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 020h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 024h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [esp + 01Ch], eax
jmp near ptr loc_73eaed
loc_73e942:
add eax, 030h
jmp near ptr loc_73e853
loc_73e94a:
mov eax, dword ptr [esp + 060h]
test eax, eax
je short loc_73e95a
mov ecx, dword ptr [eax + 4]
jmp near ptr loc_73e856
loc_73e95a:
mov esi, dword ptr [esp + 054h]
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_73e97e
fld dword ptr [eax + 010h]
fchs
fld dword ptr [eax + 014h]
fpatan
fmul dword ptr ds:[_radToDeg]
fstp dword ptr [esp + 058h]
jmp near ptr loc_73e880
loc_73e97e:
fld dword ptr [esi + 010h]
fmul dword ptr ds:[_radToDeg]
fstp dword ptr [esp + 058h]
jmp near ptr loc_73e880
loc_73e990:
fld dword ptr [esp + 058h]
mov cl, byte ptr [esi + 036h]
fmul dword ptr ds:[unk_872c60]
and cl, 7
cmp cl, 3
mov dword ptr [esp + 01Ch], 0
fld st(0)
fsin
fchs
fstp dword ptr [esp + 014h]
fcos
fstp dword ptr [esp + 018h]
jne short loc_73e9dd
mov esi, dword ptr [esi + 0480h]
test esi, esi
je short loc_73e9dd
fld dword ptr [esi + 054h]
lea ecx, [esp + 014h]
fptan
fstp st(0)
fchs
fstp dword ptr [esp + 01Ch]
call near ptr _ZN7CVector9NormaliseEv
loc_73e9dd:
fld dword ptr [esp + 014h]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 038h]
mov edx, dword ptr [esp + 038h]
fld dword ptr [esp + 018h]
mov dword ptr [esp + 020h], edx
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 034h]
mov eax, dword ptr [esp + 03Ch]
fadd dword ptr [esp + 01Ch]
mov dword ptr [esp + 024h], eax
fstp dword ptr [esp + 040h]
mov ecx, dword ptr [esp + 040h]
mov dword ptr [esp + 028h], ecx
jmp near ptr loc_73eaed
loc_73ea1e:
test eax, eax
mov dword ptr [esp + 038h], 0
mov edx, dword ptr [esp + 038h]
mov dword ptr [esp + 03Ch], 0
mov ecx, dword ptr [esp + 03Ch]
mov dword ptr [esp + 040h], 0
mov dword ptr [esp + 020h], edx
mov edx, dword ptr [esp + 040h]
mov dword ptr [esp + 024h], ecx
mov dword ptr [esp + 028h], edx
je short loc_73ea68
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 020h], ecx
mov dword ptr [esp + 024h], edx
mov dword ptr [esp + 028h], eax
jmp short loc_73eaa8
loc_73ea68:
mov cl, byte ptr [esi + 036h]
and cl, 7
cmp cl, 3
jne short loc_73ea85
push 0
push 3
lea edx, [esp + 028h]
push edx
mov ecx, esi
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
jmp short loc_73eaa8
loc_73ea85:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_73ea91
lea esi, [eax + 030h]
jmp short loc_73ea94
loc_73ea91:
add esi, 4
loc_73ea94:
mov eax, dword ptr [esi]
mov dword ptr [esp + 020h], eax
mov ecx, dword ptr [esi + 4]
mov dword ptr [esp + 024h], ecx
mov edx, dword ptr [esi + 8]
mov dword ptr [esp + 028h], edx
loc_73eaa8:
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 02Ch]
fstp dword ptr [esp + 038h]
mov eax, dword ptr [esp + 038h]
fld dword ptr [esp + 024h]
mov dword ptr [esp + 014h], eax
fsub dword ptr [esp + 030h]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 03Ch]
fsub dword ptr [esp + 034h]
mov dword ptr [esp + 018h], ecx
lea ecx, [esp + 014h]
fstp dword ptr [esp + 040h]
mov edx, dword ptr [esp + 040h]
mov dword ptr [esp + 01Ch], edx
call near ptr _ZN7CVector9NormaliseEv
loc_73eaed:
mov ecx, dword ptr [esp + 020h]
mov edx, dword ptr [esp + 024h]
mov esi, dword ptr [esp + 034h]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 034h]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [ebp]
mov ecx, dword ptr [esp + 060h]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], edi
push eax
mov dword ptr [edx + 4], ebx
push ecx
mov dword ptr [edx + 8], esi
call near ptr sub_739c30
mov eax, dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 038h]
add esp, 014h
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 028h]
mov dword ptr [edx + 4], ecx
sub esp, 0Ch
mov dword ptr [edx + 8], eax
mov ecx, esp
mov dword ptr [ecx], edi
mov dword ptr [ecx + 4], ebx
mov dword ptr [ecx + 8], esi
mov ecx, ebp
call near ptr _ZN7CWeapon14DoWeaponEffectE7CVectorS0_
cmp dword ptr [ebp], 025h
jne near ptr loc_73ec1c
call near ptr _rand
and al, 3
cmp al, 2
jne near ptr loc_73ec1c
call near ptr _rand
mov dword ptr [esp + 060h], eax
fild dword ptr [esp + 060h]
push 040133333h
push 0
push 1
fmul dword ptr ds:[unk_858c7c]
push 0
sub esp, 0Ch
mov edx, esp
fmul dword ptr ds:[unk_858fa0]
fadd dword ptr ds:[unk_859028]
fld dword ptr [esp + 030h]
fmul st(0), st(1)
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 034h]
fmul st(0), st(1)
fstp dword ptr [esp + 058h]
fmul dword ptr [esp + 038h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 054h]
fadd dword ptr [esp + 048h]
fld dword ptr [esp + 058h]
fadd dword ptr [esp + 04Ch]
fld dword ptr [esp + 05Ch]
fadd dword ptr [esp + 050h]
fstp dword ptr [esp + 068h]
fxch st(1)
fstp dword ptr [esp + 054h]
mov eax, dword ptr [esp + 054h]
mov dword ptr [edx], eax
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 068h]
mov ecx, dword ptr [esp + 058h]
fadd dword ptr ds:[unk_858b8c]
mov dword ptr [edx + 4], ecx
fstp dword ptr [esp + 05Ch]
mov eax, dword ptr [esp + 05Ch]
mov dword ptr [edx + 8], eax
call near ptr CCreepingFire__TryToStartFireAtCoors
add esp, 01Ch
test al, al
je short loc_73ec1c
push 03F800000h
push 0D8h
call near ptr _ZN6CStats13IncrementStatEtf
add esp, 8
loc_73ec1c:
mov ecx, dword ptr [esp + 054h]
push ecx
push 0
push 1
call near ptr _ZN6CCrime11ReportCrimeE10eCrimeTypeP7CEntityP4CPed
add esp, 0Ch
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 040h
ret 010h
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
