.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity:near
extern _ZN7CVector9NormaliseEv:near
extern unk_858c80:byte
extern unk_8cc7f0:byte
extern unk_8cc7f4:byte
extern unk_8cc7f8:byte
public sub_516010
public loc_516037
public loc_51603a
public loc_51617e
public loc_51618a
.text segment byte public use32 'CODE'
sub_516010:
mov eax, dword ptr [esp + 4]
sub esp, 024h
test eax, eax
je near ptr loc_51618a
mov ecx, dword ptr [esp + 02Ch]
test ecx, ecx
je near ptr loc_51618a
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_516037
add eax, 030h
jmp short loc_51603a
loc_516037:
lea eax, [ecx + 4]
loc_51603a:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
push esi
push edi
mov edi, dword ptr [esp + 038h]
fld dword ptr [edi]
mov dword ptr [esp + 014h], ecx
fsub dword ptr [esp + 014h]
mov dword ptr [esp + 018h], edx
lea ecx, [esp + 8]
mov dword ptr [esp + 01Ch], eax
fstp dword ptr [esp + 8]
mov dword ptr [esp + 010h], 0
fld dword ptr [edi + 4]
fsub dword ptr [esp + 018h]
fstp dword ptr [esp + 0Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr ds:[unk_8cc7f0]
fmul dword ptr [esp + 8]
mov esi, dword ptr [esp + 03Ch]
fld dword ptr [esp + 0Ch]
mov ecx, esi
fmul dword ptr ds:[unk_8cc7f0]
fld dword ptr ds:[unk_8cc7f0]
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 028h]
fxch st(1)
fadd dword ptr [edi]
fstp dword ptr [esp + 014h]
mov edx, dword ptr [esp + 014h]
mov dword ptr [esp + 014h], 0
fadd dword ptr [edi + 4]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 028h]
mov eax, dword ptr [esp + 018h]
fadd dword ptr [edi + 8]
mov dword ptr [ecx], edx
mov dword ptr [ecx + 4], eax
lea eax, [esp + 014h]
fstp dword ptr [esp + 01Ch]
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [ecx + 8], edx
push eax
lea ecx, [esp + 0Ch]
push ecx
lea edx, [esp + 028h]
push edx
mov dword ptr [esp + 024h], 0
mov dword ptr [esp + 028h], 03F800000h
call near ptr _Z12CrossProductRK7CVectorS1_
fld dword ptr ds:[unk_8cc7f4]
fmul dword ptr [eax]
push 0
fld dword ptr ds:[unk_8cc7f4]
fmul dword ptr [eax + 4]
fld dword ptr ds:[unk_8cc7f4]
fmul dword ptr [eax + 8]
mov byte ptr [esp + 040h], 0
fstp dword ptr [esp + 038h]
fxch st(1)
fadd dword ptr [esi]
fst dword ptr [esp + 04Ch]
fstp dword ptr [esi]
fadd dword ptr [esi + 4]
fst dword ptr [esp + 048h]
fstp dword ptr [esi + 4]
fld dword ptr [esp + 038h]
fadd dword ptr [esi + 8]
fstp dword ptr [esi + 8]
fld dword ptr [edi + 8]
fadd dword ptr ds:[unk_858c80]
fst dword ptr [esp + 044h]
fstp dword ptr [esi + 8]
mov ecx, dword ptr [esp + 044h]
mov edx, dword ptr [esp + 048h]
lea eax, [esp + 040h]
push eax
mov eax, dword ptr [esp + 050h]
push ecx
push edx
push eax
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
mov al, byte ptr [esp + 050h]
add esp, 020h
test al, al
je short loc_51617e
fld dword ptr ds:[unk_8cc7f8]
fadd st(0), st(1)
fstp dword ptr [esi + 8]
loc_51617e:
pop edi
fstp st(0)
mov al, 1
pop esi
add esp, 024h
ret 010h
loc_51618a:
xor al, al
add esp, 024h
ret 010h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
