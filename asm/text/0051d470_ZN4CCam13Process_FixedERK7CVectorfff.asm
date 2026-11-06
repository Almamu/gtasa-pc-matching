.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern TheCamera:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z17FindPlayerVehicleib:near
extern _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector:near
extern _ZN6CWorld13pIgnoreEntityE:byte
extern _ZN7CVector9NormaliseEv:near
extern __ftol2:near
extern a5:byte
extern gAllowScriptedFixedCameraCollision:byte
extern sub_509ce0:near
extern sub_51a5d0:near
extern unk_8cc7a8:byte
extern unk_b6f05e:byte
extern unk_b6f0ac:byte
extern unk_b6f0b0:byte
extern unk_b6f0b4:byte
extern unk_b6f0b8:byte
extern unk_b6f0c8:byte
extern unk_b6f158:byte
extern unk_b7c508:byte
extern unk_b7c50c:byte
extern unk_b7c510:byte
public _ZN4CCam13Process_FixedERK7CVectorfff
public loc_51d488
public loc_51d5c9
public loc_51d693
public loc_51d6cf
public loc_51d6d9
public loc_51d752
public loc_51d758
.text segment byte public use32 'CODE'
_ZN4CCam13Process_FixedERK7CVectorfff:
sub esp, 028h
push ebx
push ebp
push esi
push edi
mov edi, ecx
mov ecx, dword ptr [edi + 028h]
mov eax, 3
cmp ecx, eax
je short loc_51d488
mov dword ptr [edi + 028h], eax
loc_51d488:
mov ebp, dword ptr [esp + 03Ch]
lea ebx, [edi + 019Ch]
lea eax, [edi + 0160h]
mov edx, dword ptr [eax]
mov ecx, ebx
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
fld dword ptr [ebp]
fsub dword ptr [ebx]
lea ecx, [edi + 0190h]
mov edx, ecx
fstp dword ptr [esp + 014h]
mov eax, dword ptr [esp + 014h]
fld dword ptr [ebp + 4]
fsub dword ptr [ebx + 4]
fstp dword ptr [esp + 018h]
fld dword ptr [ebp + 8]
fsub dword ptr [ebx + 8]
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 018h]
mov dword ptr [edx + 4], eax
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [edx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
mov edx, ebp
mov eax, dword ptr [edx]
lea ecx, [edi + 0148h]
mov dword ptr [ecx], eax
mov eax, dword ptr [edx + 4]
mov dword ptr [ecx + 4], eax
mov edx, dword ptr [edx + 8]
mov dword ptr [ecx + 8], edx
mov ecx, edi
call near ptr sub_509ce0
lea esi, [edi + 01B4h]
mov dword ptr [esp + 014h], 0
mov ecx, dword ptr [esp + 014h]
mov eax, esi
mov dword ptr [eax], ecx
mov dword ptr [esp + 018h], 0
mov edx, dword ptr [esp + 018h]
mov dword ptr [eax + 4], edx
mov dword ptr [esp + 01Ch], 03F800000h
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [eax + 8], ecx
fld dword ptr [esi]
fadd dword ptr [edi + 016Ch]
mov ecx, esi
fstp dword ptr [esi]
fld dword ptr [edi + 0170h]
fadd dword ptr [esi + 4]
fstp dword ptr [esi + 4]
fld dword ptr [edi + 0174h]
fadd dword ptr [esi + 8]
fstp dword ptr [esi + 8]
call near ptr _ZN7CVector9NormaliseEv
push esi
lea eax, [edi + 0190h]
push eax
lea edx, [esp + 034h]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
lea ecx, [esp + 02Ch]
call near ptr _ZN7CVector9NormaliseEv
lea eax, [edi + 0190h]
push eax
lea eax, [esp + 030h]
push eax
lea ecx, [esp + 028h]
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
add esp, 0Ch
mov dword ptr [esi], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esi + 4], ecx
mov edx, dword ptr [eax + 8]
mov dword ptr [esi + 8], edx
mov dword ptr [edi + 0B4h], 0428C0000h
cmp byte ptr ds:[unk_b6f05e], 1
jne short loc_51d5c9
mov eax, dword ptr ds:[unk_b6f158]
mov dword ptr [edi + 0B4h], eax
loc_51d5c9:
mov edx, dword ptr [edi + 01A4h]
mov eax, dword ptr [edi + 01A0h]
push 0
push 1
lea ecx, [esp + 044h]
push ecx
mov ecx, dword ptr [ebx]
push edx
push eax
push ecx
mov dword ptr [esp + 054h], 0
call near ptr _ZN11CWaterLevel13GetWaterLevelEfffPfbP7CVector
add esp, 018h
test al, al
je near ptr loc_51d6d9
fld dword ptr [edi + 01A4h]
fcomp dword ptr [esp + 03Ch]
fnstsw ax
test ah, 5
jp near ptr loc_51d6d9
fld dword ptr ds:[unk_b7c510]
fmul dword ptr ds:[unk_b7c510]
fld dword ptr ds:[unk_b7c50c]
fmul dword ptr ds:[unk_b7c50c]
faddp st(1), st(0)
fld dword ptr ds:[unk_b7c508]
fmul dword ptr ds:[unk_b7c508]
faddp st(1), st(0)
fsqrt
fcom dword ptr ds:[unk_8cc7a8]
fnstsw ax
test ah, 041h
jne short loc_51d693
fdivr dword ptr ds:[unk_8cc7a8]
fld dword ptr ds:[unk_b7c508]
fmul st(0), st(1)
call near ptr __ftol2
fld dword ptr ds:[unk_b7c50c]
fmul st(0), st(1)
mov dword ptr ds:[unk_b6f0b4], eax
call near ptr __ftol2
fld dword ptr ds:[unk_b7c510]
fmul st(0), st(1)
mov dword ptr ds:[unk_b6f0b0], eax
call near ptr __ftol2
fstp st(0)
mov edx, dword ptr ds:[a5]
mov dword ptr ds:[unk_b6f0ac], eax
mov dword ptr ds:[unk_b6f0c8], edx
jmp short loc_51d6cf
loc_51d693:
fstp st(0)
fld dword ptr ds:[unk_b7c508]
call near ptr __ftol2
fld dword ptr ds:[unk_b7c50c]
mov dword ptr ds:[unk_b6f0b4], eax
call near ptr __ftol2
fld dword ptr ds:[unk_b7c510]
mov dword ptr ds:[unk_b6f0b0], eax
call near ptr __ftol2
mov dword ptr ds:[unk_b6f0ac], eax
mov eax, dword ptr ds:[a5]
mov dword ptr ds:[unk_b6f0c8], eax
loc_51d6cf:
mov dword ptr ds:[unk_b6f0b8], 2
loc_51d6d9:
mov al, byte ptr ds:[gAllowScriptedFixedCameraCollision]
test al, al
je short loc_51d758
mov ecx, dword ptr [ebp]
mov edx, dword ptr [ebp + 4]
mov eax, dword ptr [ebp + 8]
mov esi, dword ptr ds:[_ZN6CWorld13pIgnoreEntityE]
push 0
push -1
mov dword ptr [esp + 018h], 03F800000h
mov dword ptr [esp + 01Ch], ecx
mov dword ptr [esp + 020h], edx
mov dword ptr [esp + 024h], eax
call near ptr _Z17FindPlayerVehicleib
add esp, 8
lea ecx, [esp + 010h]
push ecx
push 03DCCCCCDh
push 040000000h
lea edx, [esp + 02Ch]
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], eax
push edx
lea eax, [esp + 024h]
push eax
push ebx
mov ecx, offset TheCamera
call near ptr sub_51a5d0
test al, al
je short loc_51d752
mov ecx, dword ptr [esp + 020h]
mov edx, dword ptr [esp + 024h]
mov eax, dword ptr [esp + 028h]
mov dword ptr [ebx], ecx
mov dword ptr [ebx + 4], edx
mov dword ptr [ebx + 8], eax
loc_51d752:
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], esi
loc_51d758:
pop edi
pop esi
pop ebp
pop ebx
add esp, 028h
ret 010h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
