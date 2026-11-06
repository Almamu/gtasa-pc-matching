.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__Scale:near
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN9CPhysical10ApplyForceE7CVectorS0_b:near
extern _ZN9CPhysical8GetSpeedE7CVector:near
extern _max_0:near
extern _scaleVector:near
extern dummy_406D70:near
extern fOne:byte
extern unk_871df8:byte
extern unk_871dfc:byte
extern unk_8d313c:byte
public sub_6e0050
public loc_6e0100
public loc_6e0119
public loc_6e012b
public loc_6e012e
public loc_6e015a
public loc_6e015d
public loc_6e0293
public loc_6e02e8
public loc_6e03f6
.text segment byte public use32 'CODE'
sub_6e0050:
sub esp, 06Ch
push esi
mov esi, ecx
mov ecx, dword ptr [esi + 04C8h]
test ecx, ecx
je near ptr loc_6e03f6
push esi
push 1
lea edx, [esp + 024h]
mov dword ptr [esp + 018h], 0
mov dword ptr [esp + 01Ch], 0
mov dword ptr [esp + 020h], 0
mov dword ptr [esp + 024h], 0
mov dword ptr [esp + 028h], 0
mov dword ptr [esp + 02Ch], 0
mov eax, dword ptr [ecx]
push edx
call dword ptr [eax + 0ECh]
test al, al
je near ptr loc_6e03f6
mov ecx, dword ptr [esi + 04C8h]
mov eax, dword ptr [esi]
push ecx
push 1
lea edx, [esp + 018h]
push edx
mov ecx, esi
call dword ptr [eax + 0F0h]
test al, al
je near ptr loc_6e03f6
fld dword ptr [esp + 01Ch]
mov ax, word ptr [esi + 022h]
cmp ax, 020Dh
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 020h]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 024h]
fsub dword ptr [esp + 018h]
fstp dword ptr [esp + 030h]
je short loc_6e0100
cmp ax, 0213h
jne short loc_6e0119
loc_6e0100:
movzx ecx, word ptr ds:[unk_8d313c]
movzx eax, word ptr [esi + 086Ch]
sub ecx, 064h
cmp eax, ecx
jg near ptr loc_6e03f6
loc_6e0119:
mov ecx, dword ptr [esi + 04C8h]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_6e012b
add eax, 030h
jmp short loc_6e012e
loc_6e012b:
lea eax, [ecx + 4]
loc_6e012e:
fld dword ptr [esp + 01Ch]
fsub dword ptr [eax]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
fsub dword ptr [eax + 8]
mov eax, dword ptr [esi + 014h]
test eax, eax
fstp dword ptr [esp + 024h]
je short loc_6e015a
add eax, 030h
jmp short loc_6e015d
loc_6e015a:
lea eax, [esi + 4]
loc_6e015d:
fld dword ptr [esp + 010h]
sub esp, 0Ch
fsub dword ptr [eax]
mov edx, esp
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 024h]
fsub dword ptr [eax + 8]
mov eax, dword ptr [esp + 028h]
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 02Ch]
mov dword ptr [edx + 4], eax
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 030h]
mov dword ptr [edx + 8], eax
lea edx, [esp + 04Ch]
push edx
call near ptr _ZN9CPhysical8GetSpeedE7CVector
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr [esp + 014h]
sub esp, 0Ch
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 024h]
mov dword ptr [eax + 4], edx
lea edx, [esp + 058h]
mov dword ptr [eax + 8], ecx
push edx
mov ecx, esi
call near ptr _ZN9CPhysical8GetSpeedE7CVector
fld dword ptr [esp + 040h]
fsub dword ptr [esp + 04Ch]
mov al, byte ptr [esp + 074h]
test al, al
fstp dword ptr [esp + 4]
fld dword ptr [esp + 044h]
fsub dword ptr [esp + 050h]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 048h]
fsub dword ptr [esp + 054h]
fstp dword ptr [esp + 0Ch]
jne near ptr loc_6e0293
mov eax, dword ptr [esi + 04C8h]
fld dword ptr [eax + 08Ch]
mov al, byte ptr [esp + 078h]
test al, al
fadd dword ptr [esi + 08Ch]
fdivr dword ptr [esi + 08Ch]
fsubr dword ptr ds:[fOne]
fmul dword ptr ds:[unk_871df8]
fld dword ptr [esp + 4]
fmul st(0), st(1)
fstp dword ptr [esp + 4]
fld dword ptr [esp + 8]
fmul st(0), st(1)
fstp dword ptr [esp + 8]
fld dword ptr [esp + 0Ch]
fmul st(0), st(1)
fstp dword ptr [esp + 0Ch]
fstp st(0)
je short loc_6e0293
mov ecx, dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
push ecx
push 03F800000h
call near ptr _max_0
fstp dword ptr [esp + 4]
mov eax, dword ptr ds:[unk_871dfc]
add esp, 4
lea edx, [esp + 02Ch]
push edx
push eax
lea ecx, [esp + 070h]
push ecx
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea edx, [esp + 030h]
push edx
call near ptr _scaleVector
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [esp + 4], ecx
mov dword ptr [esp + 8], edx
mov dword ptr [esp + 0Ch], eax
loc_6e0293:
mov eax, dword ptr [esi + 04C8h]
cmp dword ptr [eax + 0594h], 0Bh
jne short loc_6e02e8
cmp dword ptr [eax + 09ECh], 0C47A0000h
jne short loc_6e02e8
mov eax, dword ptr [eax + 014h]
fld dword ptr [esp + 0Ch]
fmul dword ptr [eax + 028h]
add eax, 020h
fld dword ptr [esp + 8]
push eax
fmul dword ptr [eax + 4]
push ecx
lea ecx, [esp + 06Ch]
faddp st(1), st(0)
fld dword ptr [esp + 0Ch]
fmul dword ptr [eax]
faddp st(1), st(0)
fstp dword ptr [esp]
push ecx
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea ecx, [esp + 8]
call near ptr dummy_406D70
loc_6e02e8:
mov eax, dword ptr [esi + 014h]
lea edx, [esi + 0A4h]
push edx
push eax
lea ecx, [esp + 060h]
push ecx
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
mov ecx, dword ptr [esp + 018h]
mov edx, dword ptr [esp + 010h]
mov eax, dword ptr [esp + 014h]
mov dword ptr [esp + 048h], ecx
add esp, 0Ch
lea ecx, [esp + 034h]
mov dword ptr [esp + 034h], edx
mov dword ptr [esp + 038h], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 058h]
lea edx, [esp + 034h]
push edx
lea eax, [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
push eax
fld dword ptr [esp + 01Ch]
lea ecx, [esp + 06Ch]
fsub dword ptr [esp + 064h]
push ecx
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 024h]
fsub dword ptr [esp + 06Ch]
fstp dword ptr [esp + 03Ch]
call near ptr _Z12CrossProductRK7CVectorS1_
fld dword ptr [eax + 8]
fld dword ptr [eax + 4]
mov ecx, dword ptr [esp + 020h]
fld dword ptr [eax]
mov eax, dword ptr [esp + 01Ch]
fld st(0)
add esp, 0Ch
fmul st(0), st(1)
push 1
fld st(2)
sub esp, 0Ch
fmul st(0), st(3)
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 028h]
faddp st(1), st(0)
mov dword ptr [edx + 4], ecx
fld st(3)
mov dword ptr [edx + 8], eax
fmul st(0), st(4)
sub esp, 0Ch
mov ecx, esp
faddp st(1), st(0)
fdiv dword ptr [esi + 090h]
fld dword ptr ds:[fOne]
fdiv dword ptr [esi + 08Ch]
faddp st(1), st(0)
fdivr dword ptr ds:[fOne]
fstp st(3)
fstp st(0)
fstp st(0)
fld dword ptr [esp + 020h]
fmul st(0), st(1)
fstp dword ptr [esp + 044h]
mov edx, dword ptr [esp + 044h]
fld dword ptr [esp + 024h]
mov dword ptr [ecx], edx
fmul st(0), st(1)
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 028h]
fmul st(0), st(1)
fstp dword ptr [esp + 04Ch]
fstp st(0)
mov eax, dword ptr [esp + 048h]
mov edx, dword ptr [esp + 04Ch]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
mov ecx, esi
call near ptr _ZN9CPhysical10ApplyForceE7CVectorS0_b
mov byte ptr [esi + 0B8h], 0
loc_6e03f6:
pop esi
add esp, 06Ch
ret 8
db 090h,090h,090h
.text ends
end
