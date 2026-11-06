.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CEventGunShotWhizzedBy__ctor:near
extern CEventGunShotWhizzedBy__dtor:near
extern CEventGunShot__ctor:near
extern CEventGunShot__dtor:near
extern TheCamera:byte
extern _Z13CamShakeNoPosP7CCameraf:near
extern _Z13FindPlayerPedi:near
extern _Z19GetEventGlobalGroupv:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN18CInterestingEvents3AddENS_5ETypeEP7CEntity:near
extern _ZN4CPad19StartShake_DistanceEshfff:near
extern _ZN4CPad6GetPadEi:near
extern _ZN6CCrime11ReportCrimeE10eCrimeTypeP7CEntityP4CPed:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CCoronas8MoonSizeE:byte
extern _eh_handler_73aac0:near
extern fZero:byte
extern g_InterestingEvents:byte
extern sub_736010:near
extern unk_858a10:byte
extern unk_8599d0:byte
extern unk_86d2c8:byte
extern unk_872c1c:byte
extern unk_872c20:byte
extern unk_b6f081:byte
extern unk_b6f1a8:byte
extern unk_b6f32c:byte
extern unk_b6f330:byte
extern unk_b6f334:byte
extern unk_b6f338:byte
public _ZN7CWeapon10FireSniperEP4CPedP7CEntityP7CVector
public loc_73ab4b
public loc_73abe1
public loc_73ac66
public loc_73ac7d
public loc_73ac94
public loc_73acaa
public loc_73acad
public loc_73acea
public loc_73acf6
public loc_73ad05
public loc_73ad10
public loc_73ad21
public loc_73ad23
public loc_73ade1
public loc_73ade3
public loc_73ae8d
.text segment byte public use32 'CODE'
_ZN7CWeapon10FireSniperEP4CPedP7CEntityP7CVector:
push -1
mov eax, dword ptr fs:[0]
push offset _eh_handler_73aac0
push eax
mov dword ptr fs:[0], esp
sub esp, 09Ch
push ebx
push ebp
push esi
push edi
push -1
mov ebp, ecx
xor bl, bl
call near ptr _Z13FindPlayerPedi
mov esi, dword ptr [esp + 0C0h]
add esp, 4
cmp eax, esi
jne short loc_73ab4b
movzx eax, byte ptr ds:[unk_b6f081]
imul eax, eax, 0238h
mov ax, word ptr [eax + unk_b6f1a8]
db 066h,03Dh,022h,00h ; cmp ax, 0x22
mov bl, 1
je short loc_73ab4b
db 066h,03Dh,07h,00h ; cmp ax, 7
je short loc_73ab4b
db 066h,03Dh,02Eh,00h ; cmp ax, 0x2e
je short loc_73ab4b
db 066h,03Dh,08h,00h ; cmp ax, 8
je short loc_73ab4b
db 066h,03Dh,033h,00h ; cmp ax, 0x33
je short loc_73ab4b
db 066h,03Dh,02Ah,00h ; cmp ax, 0x2a
je short loc_73ab4b
db 066h,03Dh,027h,00h ; cmp ax, 0x27
je short loc_73ab4b
db 066h,03Dh,028h,00h ; cmp ax, 0x28
je short loc_73ab4b
db 066h,03Dh,034h,00h ; cmp ax, 0x34
je short loc_73ab4b
xor al, al
jmp near ptr loc_73ae8d
loc_73ab4b:
mov ecx, dword ptr [ebp]
push 1
push ecx
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
movzx eax, byte ptr ds:[unk_b6f081]
imul eax, eax, 0238h
fld dword ptr [eax + unk_b6f334]
fmul dword ptr ds:[unk_872c20]
fld dword ptr [eax + unk_b6f330]
fmul dword ptr ds:[unk_872c1c]
fsubp st(1), st(0)
fld dword ptr [eax + unk_b6f32c]
lea edx, [eax + unk_b6f338]
fmul dword ptr ds:[fZero]
mov ecx, dword ptr [edx]
lea eax, [eax + unk_b6f32c]
mov dword ptr [esp + 024h], ecx
mov ecx, dword ptr [edx + 4]
faddp st(1), st(0)
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 028h], ecx
mov ecx, eax
mov dword ptr [esp + 02Ch], edx
mov edx, dword ptr [ecx]
fcomp dword ptr ds:[unk_86d2c8]
mov dword ptr [esp + 018h], edx
mov edx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
fnstsw ax
add esp, 8
test ah, 041h
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 018h], ecx
jne short loc_73abe1
mov edx, dword ptr ds:[_ZN8CCoronas8MoonSizeE]
inc edx
and edx, 7
mov dword ptr ds:[_ZN8CCoronas8MoonSizeE], edx
loc_73abe1:
lea ecx, [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_8599d0]
sub esp, 0Ch
mov eax, esp
sub esp, 0Ch
fstp dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 028h]
fld dword ptr [esp + 02Ch]
mov dword ptr [eax], ecx
fmul dword ptr ds:[unk_8599d0]
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
fld dword ptr [esp + 030h]
mov dword ptr [eax + 4], edx
fmul dword ptr ds:[unk_8599d0]
mov edx, esp
fstp dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 030h]
mov dword ptr [eax + 8], ecx
mov eax, dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 038h]
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [ebp]
push ecx
push esi
mov dword ptr [edx + 8], eax
call near ptr sub_736010
mov eax, dword ptr [esi + 0598h]
add esp, 020h
test eax, eax
je short loc_73ac66
cmp eax, 1
jne near ptr loc_73acea
loc_73ac66:
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
test ecx, ecx
lea ebx, [ecx + 030h]
jne short loc_73ac7d
lea ebx, [eax + 4]
loc_73ac7d:
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
test ecx, ecx
lea edi, [ecx + 030h]
jne short loc_73ac94
lea edi, [eax + 4]
loc_73ac94:
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
test ecx, ecx
je short loc_73acaa
add ecx, 030h
jmp short loc_73acad
loc_73acaa:
lea ecx, [eax + 4]
loc_73acad:
mov edx, dword ptr [ebx + 8]
mov ecx, dword ptr [ecx]
mov eax, dword ptr [esi + 0598h]
push edx
mov edx, dword ptr [edi + 4]
push edx
push ecx
push 080h
push 0F0h
push eax
call near ptr _ZN4CPad6GetPadEi
add esp, 4
mov ecx, eax
call near ptr _ZN4CPad19StartShake_DistanceEshfff
push 03E4CCCCDh
push offset TheCamera
call near ptr _Z13CamShakeNoPosP7CCameraf
add esp, 8
loc_73acea:
mov al, byte ptr [esi + 036h]
and al, 7
cmp al, 3
jne short loc_73acf6
push esi
jmp short loc_73ad05
loc_73acf6:
cmp al, 2
jne short loc_73ad10
mov eax, dword ptr [esi + 0460h]
test eax, eax
je short loc_73ad10
push eax
loc_73ad05:
push esi
push 1
call near ptr _ZN6CCrime11ReportCrimeE10eCrimeTypeP7CEntityP4CPed
add esp, 0Ch
loc_73ad10:
mov eax, dword ptr [ebp]
cmp eax, 017h
je short loc_73ad21
cmp eax, 011h
je short loc_73ad21
xor al, al
jmp short loc_73ad23
loc_73ad21:
mov al, 1
loc_73ad23:
fld dword ptr [esp + 018h]
push eax
fmul dword ptr ds:[unk_858a10]
sub esp, 0Ch
fld dword ptr [esp + 024h]
mov edx, esp
fmul dword ptr ds:[unk_858a10]
sub esp, 0Ch
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858a10]
fstp dword ptr [esp + 048h]
fadd dword ptr [esp + 040h]
fld dword ptr [esp + 03Ch]
fadd dword ptr [esp + 044h]
fld dword ptr [esp + 048h]
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 048h]
mov eax, dword ptr [esp + 048h]
mov dword ptr [edx], eax
fstp dword ptr [esp + 04Ch]
mov ecx, dword ptr [esp + 04Ch]
mov dword ptr [edx + 4], ecx
fstp dword ptr [esp + 050h]
mov eax, dword ptr [esp + 050h]
mov dword ptr [edx + 8], eax
mov edx, dword ptr [esp + 038h]
mov eax, dword ptr [esp + 03Ch]
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 040h]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
push esi
lea ecx, [esp + 098h]
call near ptr CEventGunShot__ctor
lea eax, [esp + 078h]
push 0
push eax
mov dword ptr [esp + 0BCh], 0
call near ptr _Z19GetEventGlobalGroupv
mov ecx, eax
call near ptr _ZN11CEventGroup3AddER6CEventb
lea ecx, [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [ebp]
cmp eax, 017h
je short loc_73ade1
cmp eax, 011h
je short loc_73ade1
xor al, al
jmp short loc_73ade3
loc_73ade1:
mov al, 1
loc_73ade3:
fld dword ptr [esp + 018h]
push eax
fmul dword ptr ds:[unk_858a10]
lea ecx, [esp + 03Ch]
fld dword ptr [esp + 018h]
push ecx
fmul dword ptr ds:[unk_858a10]
lea edx, [esp + 024h]
push edx
push esi
fstp dword ptr [esp + 038h]
lea ecx, [esp + 054h]
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858a10]
fstp dword ptr [esp + 048h]
fadd dword ptr [esp + 034h]
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 038h]
fld dword ptr [esp + 048h]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 048h]
fstp dword ptr [esp + 04Ch]
fstp dword ptr [esp + 050h]
call near ptr CEventGunShotWhizzedBy__ctor
lea eax, [esp + 044h]
push 0
push eax
mov byte ptr [esp + 0BCh], 1
call near ptr _Z19GetEventGlobalGroupv
mov ecx, eax
call near ptr _ZN11CEventGroup3AddER6CEventb
push esi
push 016h
mov ecx, offset g_InterestingEvents
call near ptr _ZN18CInterestingEvents3AddENS_5ETypeEP7CEntity
lea ecx, [esp + 044h]
mov byte ptr [esp + 0B4h], 0
call near ptr CEventGunShotWhizzedBy__dtor
lea ecx, [esp + 078h]
mov dword ptr [esp + 0B4h], 0FFFFFFFFh
call near ptr CEventGunShot__dtor
mov al, 1
loc_73ae8d:
mov ecx, dword ptr [esp + 0ACh]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
pop ebx
add esp, 0A8h
ret 0Ch
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
