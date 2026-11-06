.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CVector__MagnitudeSqr:near
extern CVector__Scale:near
extern CVector__Scale_0:near
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN9CPhysical10ApplyForceE7CVectorS0_b:near
extern _ZN9CPhysical8GetSpeedE7CVector:near
extern _max_0:near
extern _scaleVector:near
extern dotProduct:near
extern dummy_406D70:near
extern dummy_6D0AF0:near
extern fOne:byte
extern fZero:byte
extern unk_858cb0:byte
extern unk_858ee4:byte
extern unk_871df0:byte
extern unk_871df4:byte
extern unk_8d313c:byte
public sub_6dfc50
public loc_6dfca8
public loc_6dfd3b
public loc_6dfd41
public loc_6dfdc2
public loc_6dfddb
public loc_6dfde4
public loc_6dfde7
public loc_6dfdfd
public loc_6dfe00
public loc_6dfee5
public loc_6dff33
public loc_6e0023
public loc_6e0036
public loc_6e0040
.text segment byte public use32 'CODE'
sub_6dfc50:
sub esp, 070h
push ebx
push esi
mov esi, ecx
mov ecx, dword ptr [esi + 04C4h]
test ecx, ecx
push edi
mov dword ptr [esp + 028h], 0
mov dword ptr [esp + 02Ch], 0
mov dword ptr [esp + 030h], 0
mov dword ptr [esp + 010h], 0
mov dword ptr [esp + 014h], 0
mov dword ptr [esp + 018h], 0
je near ptr loc_6e0036
mov al, byte ptr [esi + 036h]
shr al, 3
cmp al, 0Ah
je short loc_6dfca8
cmp al, 0Bh
jne near ptr loc_6e0036
loc_6dfca8:
mov eax, dword ptr [esi]
push ecx
push 1
lea ecx, [esp + 018h]
push ecx
mov ecx, esi
call dword ptr [eax + 0ECh]
test al, al
je near ptr loc_6e0036
mov ecx, dword ptr [esi + 04C4h]
mov edx, dword ptr [ecx]
push esi
push 1
lea eax, [esp + 030h]
push eax
call dword ptr [edx + 0F0h]
test al, al
je near ptr loc_6e0036
fld dword ptr [esp + 028h]
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp + 038h]
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 018h]
fst dword ptr [esp + 03Ch]
fmul dword ptr [esp + 03Ch]
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 038h]
faddp st(1), st(0)
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 034h]
faddp st(1), st(0)
fstp dword ptr [esp + 0Ch]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fcomp dword ptr ds:[unk_858cb0]
fnstsw ax
test ah, 041h
jne short loc_6dfd3b
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
jmp short loc_6dfd41
loc_6dfd3b:
fld dword ptr ds:[unk_858cb0]
loc_6dfd41:
fld dword ptr [esp + 0Ch]
fsqrt
fld dword ptr ds:[unk_871df0]
fmul st(0), st(2)
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jnp near ptr loc_6e0023
mov ebx, dword ptr [esi + 04C4h]
mov ecx, dword ptr [ebx + 014h]
mov edi, dword ptr [esi + 014h]
fld dword ptr [ecx + 018h]
fmul dword ptr [edi + 018h]
fld dword ptr [ecx + 014h]
fmul dword ptr [edi + 014h]
faddp st(1), st(0)
fld dword ptr [ecx + 010h]
fmul dword ptr [edi + 010h]
faddp st(1), st(0)
fcomp dword ptr ds:[unk_858ee4]
fnstsw ax
test ah, 5
jnp near ptr loc_6e0023
lea edx, [edi + 020h]
push edx
add ecx, 020h
push ecx
call near ptr dotProduct
fcomp dword ptr ds:[fZero]
add esp, 8
fnstsw ax
test ah, 5
jnp near ptr loc_6e0023
mov ax, word ptr [ebx + 022h]
cmp ax, 020Dh
je short loc_6dfdc2
cmp ax, 0213h
jne short loc_6dfddb
loc_6dfdc2:
movzx ecx, word ptr ds:[unk_8d313c]
movzx eax, word ptr [ebx + 086Ch]
sub ecx, 064h
cmp eax, ecx
jg near ptr loc_6e0040
loc_6dfddb:
test edi, edi
je short loc_6dfde4
add edi, 030h
jmp short loc_6dfde7
loc_6dfde4:
lea edi, [esi + 4]
loc_6dfde7:
push edi
lea ecx, [esp + 014h]
call near ptr dummy_406D70
mov eax, dword ptr [ebx + 014h]
test eax, eax
je short loc_6dfdfd
add eax, 030h
jmp short loc_6dfe00
loc_6dfdfd:
lea eax, [ebx + 4]
loc_6dfe00:
push eax
lea ecx, [esp + 02Ch]
call near ptr dummy_406D70
mov eax, dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 014h]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 024h]
mov dword ptr [edx + 4], ecx
lea ecx, [esp + 064h]
push ecx
mov ecx, esi
mov dword ptr [edx + 8], eax
call near ptr _ZN9CPhysical8GetSpeedE7CVector
mov eax, dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 02Ch]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [edx + 4], ecx
lea ecx, [esp + 058h]
push ecx
mov ecx, dword ptr [esi + 04C4h]
mov dword ptr [edx + 8], eax
call near ptr _ZN9CPhysical8GetSpeedE7CVector
fld dword ptr [esp + 04Ch]
fsub dword ptr [esp + 058h]
mov al, byte ptr [esp + 080h]
test al, al
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 050h]
fsub dword ptr [esp + 05Ch]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 054h]
fsub dword ptr [esp + 060h]
fstp dword ptr [esp + 024h]
jne short loc_6dfee5
mov al, byte ptr [esp + 084h]
test al, al
je short loc_6dfee5
mov edx, dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
push edx
push 03F800000h
call near ptr _max_0
fstp dword ptr [esp + 4]
mov ecx, dword ptr ds:[unk_871df4]
add esp, 4
lea eax, [esp + 038h]
push eax
push ecx
lea edx, [esp + 07Ch]
push edx
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea eax, [esp + 03Ch]
push eax
call near ptr _scaleVector
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [esp + 01Ch], ecx
mov dword ptr [esp + 020h], edx
mov dword ptr [esp + 024h], eax
loc_6dfee5:
cmp dword ptr [esi + 0594h], 0Bh
jne short loc_6dff33
mov ecx, esi
call near ptr dummy_6D0AF0
test al, al
je short loc_6dff33
mov eax, dword ptr [esi + 014h]
fld dword ptr [esp + 024h]
fmul dword ptr [eax + 028h]
add eax, 020h
fld dword ptr [esp + 020h]
push eax
fmul dword ptr [eax + 4]
push ecx
lea ecx, [esp + 078h]
faddp st(1), st(0)
fld dword ptr [esp + 024h]
fmul dword ptr [eax]
faddp st(1), st(0)
fstp dword ptr [esp]
push ecx
call near ptr CVector__Scale
add esp, 0Ch
push eax
lea ecx, [esp + 020h]
call near ptr dummy_406D70
loc_6dff33:
mov eax, dword ptr [esi + 014h]
lea edx, [esi + 0A4h]
push edx
push eax
lea ecx, [esp + 06Ch]
push ecx
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
mov ecx, dword ptr [esp + 030h]
mov edx, dword ptr [esp + 028h]
mov eax, dword ptr [esp + 02Ch]
mov dword ptr [esp + 054h], ecx
add esp, 0Ch
lea ecx, [esp + 040h]
mov dword ptr [esp + 040h], edx
mov dword ptr [esp + 044h], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 064h]
lea edx, [esp + 040h]
push edx
lea eax, [esp + 038h]
fstp dword ptr [esp + 038h]
push eax
fld dword ptr [esp + 01Ch]
lea ecx, [esp + 078h]
fsub dword ptr [esp + 070h]
push ecx
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 024h]
fsub dword ptr [esp + 078h]
fstp dword ptr [esp + 048h]
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 0Ch
mov ecx, eax
call near ptr CVector__MagnitudeSqr
fdiv dword ptr [esi + 090h]
lea eax, [esp + 01Ch]
lea ecx, [esp + 070h]
fld dword ptr ds:[fOne]
fdiv dword ptr [esi + 08Ch]
faddp st(1), st(0)
fdivr dword ptr ds:[fOne]
fstp dword ptr [esp + 0Ch]
mov edx, dword ptr [esp + 0Ch]
push edx
push eax
push ecx
call near ptr CVector__Scale_0
mov ecx, dword ptr [esp + 01Ch]
add esp, 0Ch
push 1
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [esp + 024h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 028h]
mov dword ptr [edx + 8], ecx
mov ecx, dword ptr [eax]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
mov ecx, esi
mov dword ptr [edx + 8], eax
call near ptr _ZN9CPhysical10ApplyForceE7CVectorS0_b
pop edi
pop esi
pop ebx
add esp, 070h
ret 8
loc_6e0023:
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 0F8h]
pop edi
pop esi
pop ebx
add esp, 070h
ret 8
loc_6e0036:
mov eax, dword ptr [esi]
mov ecx, esi
call dword ptr [eax + 0F8h]
loc_6e0040:
pop edi
pop esi
pop ebx
add esp, 070h
ret 8
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
