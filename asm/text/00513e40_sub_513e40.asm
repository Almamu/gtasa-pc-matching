.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea:near
extern _ZN4CPed14GetWeaponSkillEv:near
extern _ZN5CDraw15ms_fAspectRatioE:byte
extern _ZN6CWorld7PlayersE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN7CWeapon38FindNearestTargetEntityWithScreenCoorsEfff7CVectorPfS1_:near
extern unk_8631d4:byte
extern unk_b7cf28:byte
public sub_513e40
public loc_513e67
public loc_513e95
public loc_513e98
public loc_513ee2
public loc_513ee5
public loc_513f10
public loc_513fdb
.text segment byte public use32 'CODE'
sub_513e40:
sub esp, 028h
push ebx
push ebp
push esi
push edi
mov edi, dword ptr ds:[_ZN6CWorld7PlayersE]
mov eax, dword ptr [edi + 058Ch]
test eax, eax
mov esi, ecx
je short loc_513e67
cmp dword ptr [eax + 0460h], edi
je short loc_513e67
mov edi, dword ptr ds:[unk_b7cf28]
loc_513e67:
movsx eax, byte ptr [edi + 0718h]
imul eax, eax, 01Ch
mov ebx, dword ptr [eax + edi*1 + 05A0h]
mov ecx, edi
call near ptr _ZN4CPed14GetWeaponSkillEv
push eax
push ebx
call near ptr _ZN11CWeaponInfo13GetWeaponInfoE11eWeaponTypea
mov ecx, dword ptr [edi + 014h]
add esp, 8
test ecx, ecx
je short loc_513e95
add ecx, 030h
jmp short loc_513e98
loc_513e95:
lea ecx, [edi + 4]
loc_513e98:
fld dword ptr [eax + 8]
mov eax, dword ptr [ecx]
push 0
db 0DCh,0C0h ; fadd st(0), st(0)
push 0
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [edx + 4], eax
mov eax, dword ptr [esi + 0108h]
push ecx
mov dword ptr [edx + 8], ecx
fstp dword ptr [esp]
mov edx, dword ptr [esi + 010Ch]
push edx
push eax
call near ptr _ZN7CWeapon38FindNearestTargetEntityWithScreenCoorsEfff7CVectorPfS1_
mov ebp, eax
add esp, 020h
test ebp, ebp
je short loc_513f10
mov eax, dword ptr [ebp + 014h]
test eax, eax
je short loc_513ee2
add eax, 030h
jmp short loc_513ee5
loc_513ee2:
lea eax, [ebp + 4]
loc_513ee5:
fld dword ptr [eax]
fsub dword ptr [esi + 019Ch]
fstp dword ptr [esp + 014h]
fld dword ptr [eax + 4]
fsub dword ptr [esi + 01A0h]
fstp dword ptr [esp + 018h]
fld dword ptr [eax + 8]
fsub dword ptr [esi + 01A4h]
fstp dword ptr [esp + 01Ch]
jmp near ptr loc_513fdb
loc_513f10:
lea edi, [esi + 01B4h]
push edi
lea ebx, [esi + 0190h]
lea ecx, [esp + 018h]
push ebx
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
fld dword ptr [esi + 0B4h]
fmul dword ptr ds:[unk_8631d4]
add esp, 0Ch
fptan
fstp st(0)
fld dword ptr ds:[_ZN5CDraw15ms_fAspectRatioE]
fdivr st(0), st(1)
fmul dword ptr [esi + 010Ch]
fld st(0)
fmul dword ptr [edi]
fstp dword ptr [esp + 02Ch]
fld st(0)
fmul dword ptr [edi + 4]
fstp dword ptr [esp + 030h]
fmul dword ptr [edi + 8]
fld dword ptr [esi + 0108h]
fld dword ptr [esp + 014h]
fmul st(0), st(1)
fld dword ptr [esp + 018h]
fmul st(0), st(2)
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 01Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 028h]
fxch st(3)
fstp dword ptr [esp + 010h]
fxch st(2)
fmul dword ptr [esp + 010h]
fstp st(2)
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 01Ch]
fxch st(2)
fadd dword ptr [ebx]
fstp dword ptr [esp + 020h]
fxch st(1)
fadd dword ptr [ebx + 4]
fxch st(1)
fld dword ptr [esp + 01Ch]
fadd dword ptr [ebx + 8]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 02Ch]
fstp dword ptr [esp + 014h]
fxch st(1)
fsub dword ptr [esp + 030h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 028h]
fsub st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
loc_513fdb:
mov ecx, dword ptr [esp + 03Ch]
mov eax, dword ptr [esp + 014h]
mov edx, ecx
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 018h]
mov dword ptr [edx + 4], eax
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [edx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
pop edi
pop esi
mov eax, ebp
pop ebp
pop ebx
add esp, 028h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
