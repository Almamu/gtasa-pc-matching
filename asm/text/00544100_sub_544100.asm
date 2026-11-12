.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN9CPhysical10ApplyForceE7CVectorS0_b:near
extern _ZN9CPhysical8GetSpeedE7CVector:near
extern fOne:byte
extern fZero:byte
extern unk_858b3c:byte
extern unk_858b8c:byte
extern unk_863c04:byte
public _sub_544100
public _sub_544144
public loc_54418c
public loc_544192
public loc_5441af
public loc_5441f6
public loc_544211
public loc_544222
public loc_544224
.text segment byte public use32 'CODE'
_sub_544100:
sub esp, 0Ch
mov eax, dword ptr [esp + 020h]
fld dword ptr [eax + 4]
push ebx
mov ebx, dword ptr [esp + 020h]
push esi
mov esi, dword ptr [esp + 020h]
fmul dword ptr [esi + 4]
push edi
fld dword ptr [eax + 8]
mov edi, ecx
fmul dword ptr [esi + 8]
sub esp, 0Ch
mov ecx, esp
faddp st(1), st(0)
fld dword ptr [esi]
fmul dword ptr [eax]
mov eax, ebx
mov edx, dword ptr [eax]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
faddp st(1), st(0)
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
lea ecx, [esp + 018h]
push ecx
_sub_544144:
fstp dword ptr [esp + 03Ch]
mov ecx, edi
call near ptr _ZN9CPhysical8GetSpeedE7CVector
fld dword ptr [eax + 4]
fmul dword ptr [esi + 4]
fld dword ptr [eax + 8]
fmul dword ptr [esi + 8]
faddp st(1), st(0)
fld dword ptr [eax]
fmul dword ptr [esi]
faddp st(1), st(0)
fst dword ptr [esp + 024h]
fadd dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fcomp dword ptr ds:[unk_858b3c]
fnstsw ax
test ah, 5
jp short loc_54418c
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
jmp short loc_544192
loc_54418c:
fld dword ptr ds:[unk_858b3c]
loc_544192:
fmul dword ptr [edi + 08Ch]
mov al, byte ptr [edi + 040h]
test al, 1
fmulp st(1), st(0)
fmul dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_863c04]
je short loc_5441af
fld st(0)
faddp st(1), st(0)
loc_5441af:
fld dword ptr [ebx + 8]
fld dword ptr [ebx + 4]
fld dword ptr [ebx]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fadd dword ptr ds:[fOne]
fmul dword ptr [edi + 08Ch]
db 0DCh,0C0h ; fadd st(0), st(0)
fdivr dword ptr [edi + 090h]
fstp st(3)
fstp st(0)
fstp st(0)
fcom dword ptr ds:[fOne]
fnstsw ax
test ah, 041h
jne short loc_5441f6
fstp st(0)
fld dword ptr ds:[fOne]
loc_5441f6:
fld dword ptr [esp + 024h]
fmul dword ptr [edi + 08Ch]
fdivr st(0), st(2)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_544211
fchs
loc_544211:
fcom st(1)
fnstsw ax
test ah, 041h
jne short loc_544222
fxch st(1)
fdiv st(0), st(1)
fmulp st(2), st(0)
jmp short loc_544224
loc_544222:
fstp st(0)
loc_544224:
mov eax, dword ptr [ebx]
fstp st(0)
mov ecx, dword ptr [ebx + 4]
fld st(0)
fmul dword ptr [esi]
push 1
sub esp, 0Ch
mov edx, esp
fstp dword ptr [esp + 01Ch]
mov dword ptr [edx], eax
mov eax, dword ptr [ebx + 8]
fld st(0)
mov dword ptr [edx + 4], ecx
fmul dword ptr [esi + 4]
mov dword ptr [edx + 8], eax
mov edx, dword ptr [esp + 01Ch]
sub esp, 0Ch
fstp dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 02Ch]
fmul dword ptr [esi + 8]
mov ecx, esp
mov dword ptr [ecx], edx
mov dword ptr [ecx + 4], eax
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
mov dword ptr [ecx + 8], edx
mov ecx, edi
call near ptr _ZN9CPhysical10ApplyForceE7CVectorS0_b
pop edi
pop esi
mov al, 1
pop ebx
add esp, 0Ch
ret 014h
.text ends
end
