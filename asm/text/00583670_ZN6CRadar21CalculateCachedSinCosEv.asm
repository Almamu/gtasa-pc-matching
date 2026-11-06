.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern TheCamera:byte
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN7CCamera16GetLookDirectionEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern fRadarRotationCos:byte
extern fRadarRotationSin:byte
extern unk_b6f038:byte
extern unk_b6f03c:byte
extern unk_b6f081:byte
extern unk_b6f1a8:byte
extern unk_b6f344:byte
extern unk_b6f348:byte
extern unk_b6f34c:byte
extern unk_b6f3b8:byte
extern unk_ba67a1:byte
extern unk_ba8310:byte
public _ZN6CRadar21CalculateCachedSinCosEv
public loc_583694
public loc_5836df
public loc_583704
public loc_583716
public loc_583719
public loc_583757
public loc_583792
public loc_5837b5
public loc_5837e0
public loc_5837f5
public loc_5837fb
.text segment byte public use32 'CODE'
_ZN6CRadar21CalculateCachedSinCosEv:
mov al, byte ptr ds:[unk_ba67a1]
sub esp, 018h
test al, al
je short loc_583694
mov dword ptr ds:[fRadarRotationSin], 0
mov dword ptr ds:[fRadarRotationCos], 03F800000h
add esp, 018h
ret
loc_583694:
mov ecx, offset TheCamera
call near ptr _ZN7CCamera16GetLookDirectionEv
cmp eax, 3
je near ptr loc_5837e0
movzx eax, byte ptr ds:[unk_b6f081]
imul eax, eax, 0238h
cmp word ptr [eax + unk_b6f1a8], 010h
push esi
jne short loc_583704
mov esi, dword ptr [eax + unk_b6f3b8]
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_5836df
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5836df:
mov esi, dword ptr [esi + 014h]
add esi, 010h
mov ecx, dword ptr [esi]
mov dword ptr [esp + 4], ecx
mov edx, dword ptr [esi + 4]
mov dword ptr [esp + 8], edx
mov eax, dword ptr [esi + 8]
lea ecx, [esp + 4]
mov dword ptr [esp + 0Ch], eax
call near ptr _ZN7CVector9NormaliseEv
jmp short loc_583757
loc_583704:
mov ecx, dword ptr [eax + unk_b6f3b8]
mov edx, dword ptr [ecx + 014h]
test edx, edx
je short loc_583716
lea ecx, [edx + 030h]
jmp short loc_583719
loc_583716:
add ecx, 4
loc_583719:
fld dword ptr [ecx]
fsub dword ptr [eax + unk_b6f344]
fstp dword ptr [esp + 010h]
fld dword ptr [ecx + 4]
fsub dword ptr [eax + unk_b6f348]
fstp dword ptr [esp + 014h]
fld dword ptr [ecx + 8]
mov ecx, dword ptr [esp + 010h]
fsub dword ptr [eax + unk_b6f34c]
mov edx, dword ptr [esp + 014h]
mov dword ptr [esp + 4], ecx
mov dword ptr [esp + 8], edx
fstp dword ptr [esp + 018h]
mov eax, dword ptr [esp + 018h]
mov dword ptr [esp + 0Ch], eax
loc_583757:
mov ecx, offset TheCamera
call near ptr _ZN7CCamera16GetLookDirectionEv
test eax, eax
jne short loc_5837b5
movzx ecx, byte ptr ds:[unk_b6f081]
imul ecx, ecx, 0238h
mov esi, dword ptr [ecx + unk_b6f3b8]
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_583792
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov edx, dword ptr [esi + 014h]
push edx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_583792:
mov esi, dword ptr [esi + 014h]
add esi, 010h
mov eax, dword ptr [esi]
mov dword ptr [esp + 4], eax
mov ecx, dword ptr [esi + 4]
mov dword ptr [esp + 8], ecx
mov edx, dword ptr [esi + 8]
lea ecx, [esp + 4]
mov dword ptr [esp + 0Ch], edx
call near ptr _ZN7CVector9NormaliseEv
loc_5837b5:
fld dword ptr [esp + 4]
pop esi
fchs
fld dword ptr [esp + 4]
fpatan
fld st(0)
fsin
fstp dword ptr ds:[fRadarRotationSin]
fld st(0)
fcos
fstp dword ptr ds:[fRadarRotationCos]
fstp dword ptr ds:[unk_ba8310]
add esp, 018h
ret
loc_5837e0:
mov eax, dword ptr ds:[unk_b6f03c]
test eax, eax
je short loc_5837f5
fld dword ptr [eax + 010h]
fchs
fld dword ptr [eax + 014h]
fpatan
jmp short loc_5837fb
loc_5837f5:
fld dword ptr ds:[unk_b6f038]
loc_5837fb:
fst dword ptr ds:[unk_ba8310]
fld st(0)
fsin
fstp dword ptr ds:[fRadarRotationSin]
fcos
fstp dword ptr ds:[fRadarRotationCos]
add esp, 018h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
