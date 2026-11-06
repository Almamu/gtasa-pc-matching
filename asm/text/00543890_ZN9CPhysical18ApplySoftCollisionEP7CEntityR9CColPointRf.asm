.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern SOFTCOL_CARLINE_SPEED_MULT:byte
extern SOFTCOL_DEPTH_MIN:byte
extern SOFTCOL_DEPTH_MULT:byte
extern SOFTCOL_SPEED_MULT:byte
extern SOFTCOL_SPEED_MULT2:byte
extern _Z11Multiply3x3RK7CMatrixRK7CVector:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN9CPhysical10ApplyForceE7CVectorS0_b:near
extern _ZN9CPhysical14ApplyCollisionEP7CEntityR9CColPointRf:near
extern _ZN9CPhysical8GetSpeedE7CVector:near
extern fMinusOne:byte
extern fOne:byte
extern fZero:byte
extern gravity:byte
extern unk_858b8c:byte
extern unk_858c20:byte
extern unk_858cac:byte
public _ZN9CPhysical18ApplySoftCollisionEP7CEntityR9CColPointRf
public loc_5438b3
public loc_5439c1
public loc_5439d8
public loc_543a47
public loc_543b2a
public loc_543b87
public loc_543c0c
public loc_543c18
public loc_543c30
public loc_543c33
public loc_543c73
public loc_543c7b
.text segment byte public use32 'CODE'
_ZN9CPhysical18ApplySoftCollisionEP7CEntityR9CColPointRf:
sub esp, 03Ch
push ebx
mov ebx, dword ptr [esp + 04Ch]
push ebp
push esi
mov esi, ecx
test byte ptr [esi + 040h], 010h
push edi
mov edi, dword ptr [esp + 054h]
je short loc_5438b3
mov eax, dword ptr [esp + 050h]
push ebx
push edi
push eax
call near ptr _ZN9CPhysical14ApplyCollisionEP7CEntityR9CColPointRf
loc_5438b3:
mov eax, dword ptr [esi + 014h]
fld dword ptr [edi]
fsub dword ptr [eax + 030h]
add eax, 030h
sub esp, 0Ch
mov ecx, esp
fstp dword ptr [esp + 028h]
mov ebp, dword ptr [esp + 028h]
fld dword ptr [edi + 4]
mov dword ptr [ecx], ebp
fsub dword ptr [eax + 4]
fstp dword ptr [esp + 02Ch]
fld dword ptr [edi + 8]
mov edx, dword ptr [esp + 02Ch]
fsub dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
fstp dword ptr [esp + 030h]
mov eax, dword ptr [esp + 030h]
mov dword ptr [ecx + 8], eax
lea ecx, [esp + 040h]
push ecx
mov ecx, esi
call near ptr _ZN9CPhysical8GetSpeedE7CVector
lea edx, [edi + 010h]
mov eax, dword ptr [edx]
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 014h], ecx
mov cl, byte ptr [esi + 036h]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr ds:[SOFTCOL_SPEED_MULT]
and cl, 7
cmp cl, 2
mov dword ptr [esp + 018h], edx
mov dword ptr [esp + 050h], eax
jne near ptr loc_5439d8
cmp dword ptr [esi + 0594h], 1
jne near ptr loc_5439d8
mov ecx, dword ptr [esi + 014h]
fld dword ptr [esp + 014h]
fmul dword ptr [ecx + 024h]
fld dword ptr [esp + 018h]
fmul dword ptr [ecx + 028h]
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [ecx + 020h]
faddp st(1), st(0)
fst dword ptr [esp + 058h]
fcomp dword ptr ds:[unk_858cac]
fnstsw ax
test ah, 5
jnp near ptr loc_543c7b
fld dword ptr [esp + 058h]
fcomp dword ptr ds:[fZero]
fld dword ptr [esp + 058h]
fnstsw ax
test ah, 5
jp short loc_5439c1
fmul dword ptr [ecx + 020h]
fld dword ptr [esp + 058h]
fmul dword ptr [ecx + 024h]
fld dword ptr [esp + 058h]
fmul dword ptr [ecx + 028h]
lea ecx, [esp + 010h]
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 010h]
fsub st(0), st(2)
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fsub st(0), st(1)
fstp dword ptr [esp + 014h]
fstp st(0)
fstp st(0)
fld dword ptr [esp + 018h]
fsub dword ptr [esp + 048h]
fstp dword ptr [esp + 018h]
call near ptr _ZN7CVector9NormaliseEv
jmp short loc_5439d8
loc_5439c1:
fcomp dword ptr ds:[unk_858b8c]
fnstsw ax
test ah, 041h
jne short loc_5439d8
mov edx, dword ptr ds:[SOFTCOL_SPEED_MULT2]
mov dword ptr [esp + 050h], edx
loc_5439d8:
fld dword ptr [esp + 038h]
mov ecx, dword ptr [esi + 014h]
fmul dword ptr [esp + 014h]
lea eax, [esi + 0A4h]
fld dword ptr [esp + 03Ch]
push eax
fmul dword ptr [esp + 01Ch]
push ecx
lea edx, [esp + 030h]
push edx
faddp st(1), st(0)
fld dword ptr [esp + 040h]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fstp dword ptr [esp + 060h]
call near ptr _Z11Multiply3x3RK7CMatrixRK7CVector
mov al, byte ptr [esi + 040h]
add esp, 0Ch
test al, 040h
je short loc_543a47
mov dword ptr [esp + 034h], 0
mov eax, dword ptr [esp + 034h]
mov dword ptr [esp + 038h], 0
mov ecx, dword ptr [esp + 038h]
mov dword ptr [esp + 03Ch], 0
mov edx, dword ptr [esp + 03Ch]
mov dword ptr [esp + 028h], eax
mov dword ptr [esp + 02Ch], ecx
mov dword ptr [esp + 030h], edx
loc_543a47:
fld dword ptr [esp + 01Ch]
lea eax, [esp + 010h]
fsub dword ptr [esp + 028h]
push eax
lea ecx, [esp + 038h]
push ecx
fstp dword ptr [esp + 03Ch]
lea edx, [esp + 048h]
fld dword ptr [esp + 028h]
push edx
fsub dword ptr [esp + 038h]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 03Ch]
fstp dword ptr [esp + 048h]
call near ptr _Z12CrossProductRK7CVectorS1_
fld dword ptr [eax + 8]
fld dword ptr [eax + 4]
add esp, 0Ch
fld dword ptr [eax]
mov al, byte ptr [esi + 036h]
fld st(0)
and al, 7
cmp al, 2
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fdiv dword ptr [esi + 090h]
fld dword ptr ds:[fOne]
fdiv dword ptr [esi + 08Ch]
faddp st(1), st(0)
fdivr dword ptr ds:[fOne]
fstp dword ptr [esp + 058h]
fstp st(0)
fstp st(0)
fstp st(0)
jne near ptr loc_543c18
mov eax, dword ptr [esi + 0594h]
test eax, eax
jne near ptr loc_543c18
mov al, byte ptr [edi + 021h]
cmp al, 0Dh
jb near ptr loc_543c18
cmp al, 010h
ja near ptr loc_543c18
fld dword ptr [edi + 028h]
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[SOFTCOL_DEPTH_MULT]
fmul dword ptr [esp + 058h]
fmul dword ptr ds:[gravity]
fst dword ptr [ebx]
fld dword ptr [esp + 054h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_543b2a
fld dword ptr ds:[SOFTCOL_CARLINE_SPEED_MULT]
fmul dword ptr [esp + 058h]
fmul dword ptr [esp + 054h]
fsubr st(0), st(1)
fstp dword ptr [ebx]
loc_543b2a:
mov eax, dword ptr [esi + 014h]
fstp st(0)
fld dword ptr [esp + 014h]
fmul dword ptr [eax + 4]
fld dword ptr [esp + 018h]
fmul dword ptr [eax + 8]
faddp st(1), st(0)
fld dword ptr [esp + 010h]
fmul dword ptr [eax]
faddp st(1), st(0)
fmul dword ptr ds:[unk_858c20]
fld st(0)
fmul dword ptr [eax]
fld st(1)
fmul dword ptr [eax + 4]
fstp dword ptr [esp + 038h]
fxch st(1)
fmul dword ptr [eax + 8]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 010h]
fsub st(0), st(1)
fstp dword ptr [esp + 010h]
fstp st(0)
fld dword ptr [esp + 014h]
fsub dword ptr [esp + 038h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
fsub dword ptr [esp + 03Ch]
fstp dword ptr [esp + 018h]
loc_543b87:
fld dword ptr [ebx]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jnp near ptr loc_543c7b
fld dword ptr [ebx]
mov edx, dword ptr [esp + 020h]
fld dword ptr [esp + 010h]
mov eax, dword ptr [esp + 024h]
fmul st(0), st(1)
push 1
sub esp, 0Ch
mov ecx, esp
fstp dword ptr [esp + 044h]
mov dword ptr [ecx], ebp
fld dword ptr [esp + 024h]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 044h]
fmul st(0), st(1)
mov dword ptr [ecx + 8], eax
sub esp, 0Ch
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 034h]
mov eax, dword ptr [esp + 054h]
fmul st(0), st(1)
mov ecx, esp
mov dword ptr [ecx], edx
mov dword ptr [ecx + 4], eax
fstp dword ptr [esp + 058h]
mov edx, dword ptr [esp + 058h]
mov dword ptr [ecx + 8], edx
fstp st(0)
mov ecx, esi
call near ptr _ZN9CPhysical10ApplyForceE7CVectorS0_b
fld dword ptr [ebx]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_543c0c
fld dword ptr [ebx]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [ebx]
loc_543c0c:
mov al, 1
pop edi
pop esi
pop ebp
pop ebx
add esp, 03Ch
ret 0Ch
loc_543c18:
fld dword ptr ds:[SOFTCOL_DEPTH_MIN]
fcomp dword ptr [edi + 028h]
fnstsw ax
test ah, 5
jp short loc_543c30
fld dword ptr ds:[SOFTCOL_DEPTH_MIN]
jmp short loc_543c33
loc_543c30:
fld dword ptr [edi + 028h]
loc_543c33:
fmul dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[SOFTCOL_DEPTH_MULT]
fmul dword ptr [esp + 058h]
fmul dword ptr ds:[gravity]
fst dword ptr [ebx]
fld dword ptr [esp + 054h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_543c73
fld dword ptr [esp + 058h]
fmul dword ptr [esp + 054h]
fmul dword ptr [esp + 050h]
fsubr st(0), st(1)
fstp dword ptr [ebx]
fstp st(0)
jmp near ptr loc_543b87
loc_543c73:
fstp st(0)
mov dword ptr [ebx], 0
loc_543c7b:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 03Ch
ret 0Ch
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
