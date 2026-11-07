.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CCamera__IsSphereVisible:near
extern _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix:near
extern CPathNode__GetCoors:near
extern TheCamera:byte
extern _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity:near
extern _ZN9CPathFind18FindRegionForCoorsEff:near
extern __ftol2:near
extern _rand:near
extern fOne:byte
extern unk_858b14:byte
extern unk_858b3c:byte
extern unk_858b48:byte
extern unk_858c48:byte
extern unk_858ca0:byte
extern unk_858ca4:byte
extern unk_859aa0:byte
public _ZN9CPathFind24GeneratePedCreationCoorsEffffffP7CVectorP12CNodeAddressS3_PfbP7CMatrix
public loc_44e810
public loc_44e900
public loc_44e95b
public loc_44e96a
public loc_44ea2e
public loc_44ea30
public loc_44ea38
public loc_44eb4f
public loc_44eb63
public loc_44eb91
public loc_44ebba
public loc_44ec0e
public loc_44ec28
public loc_44ec2c
public loc_44ec3d
public loc_44ec60
public loc_44ec86
.text segment byte public use32 'CODE'
_ZN9CPathFind24GeneratePedCreationCoorsEffffffP7CVectorP12CNodeAddressS3_PfbP7CMatrix:
sub esp, 0C0h
push ebx
push ebp
push esi
push edi
mov edi, ecx
mov dword ptr [esp + 040h], edi
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 024h], eax
fild dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_858b48]
call near ptr __ftol2
fld dword ptr [esp + 0E0h]
fadd dword ptr ds:[unk_858ca4]
mov ecx, dword ptr [esp + 0D4h]
mov dword ptr [esp + 038h], eax
mov eax, dword ptr [esp + 0D8h]
fld st(0)
push eax
fmul st(0), st(1)
push ecx
mov ecx, edi
mov dword ptr [esp + 02Ch], 0
fstp dword ptr [esp + 05Ch]
fstp st(0)
call near ptr _ZN9CPathFind18FindRegionForCoorsEff
mov ebp, eax
mov dword ptr [esp + 044h], ebp
jmp short loc_44e810
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_44e810:
mov eax, dword ptr [edi + ebp*4 + 0804h]
test eax, eax
je near ptr loc_44ec3d
mov eax, dword ptr [edi + ebp*4 + 011E4h]
test eax, eax
je near ptr loc_44ec3d
call near ptr _rand
sar eax, 6
cdq
idiv dword ptr [edi + ebp*4 + 011E4h]
mov ecx, dword ptr [edi + ebp*4 + 010C4h]
mov eax, dword ptr [edi + ebp*4 + 0804h]
add edx, ecx
imul edx, edx, 01Ch
add edx, eax
mov ebx, edx
movsx edx, word ptr [ebx + 8]
movsx eax, word ptr [ebx + 0Ah]
mov dword ptr [esp + 014h], edx
fild dword ptr [esp + 014h]
mov dword ptr [esp + 014h], eax
fmul dword ptr ds:[unk_858c48]
fst dword ptr [esp + 064h]
fild dword ptr [esp + 014h]
fmul dword ptr ds:[unk_858c48]
fst dword ptr [esp + 074h]
fsub dword ptr [esp + 0D8h]
fld dword ptr [esp + 074h]
fsub dword ptr [esp + 0D8h]
fmulp st(1), st(0)
fxch st(1)
fsub dword ptr [esp + 0D4h]
fld dword ptr [esp + 064h]
fsub dword ptr [esp + 0D4h]
fmulp st(1), st(0)
faddp st(1), st(0)
fst dword ptr [esp + 020h]
fcomp dword ptr [esp + 054h]
fnstsw ax
test ah, 5
jp near ptr loc_44ec3d
mov eax, dword ptr [esp + 038h]
xor ecx, ecx
mov cl, byte ptr [ebx + 01Ah]
and ecx, 0Fh
cmp ecx, eax
jle near ptr loc_44ec3d
xor eax, eax
mov al, byte ptr [ebx + 018h]
and eax, 0Fh
mov dword ptr [esp + 03Ch], eax
je near ptr loc_44ec3d
xor ecx, ecx
test eax, eax
mov dword ptr [esp + 028h], ecx
jle near ptr loc_44ec3d
jmp short loc_44e900
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_44e900:
movsx eax, word ptr [ebx + 010h]
mov edx, dword ptr [edi + ebp*4 + 0C84h]
add edx, eax
test byte ptr [edx + ecx*1], 1
jne near ptr loc_44ec2c
mov edx, dword ptr [edi + ebp*4 + 0A44h]
add eax, ecx
mov eax, dword ptr [edx + eax*4]
db 066h,03Dh,040h,00h ; cmp ax, 0x40
mov dword ptr [esp + 014h], eax
jae near ptr loc_44ec2c
movzx eax, ax
mov eax, dword ptr [edi + eax*4 + 0804h]
test eax, eax
je near ptr loc_44ec2c
mov esi, dword ptr [esp + 014h]
shr esi, 010h
imul esi, esi, 01Ch
add esi, eax
test byte ptr [ebx + 018h], 020h
jne short loc_44e95b
test byte ptr [esi + 018h], 020h
je short loc_44e96a
loc_44e95b:
mov al, byte ptr [esp + 0FCh]
test al, al
je near ptr loc_44ec2c
loc_44e96a:
mov eax, dword ptr [esp + 038h]
xor edx, edx
mov dl, byte ptr [esi + 01Ah]
and edx, 0Fh
cmp edx, eax
jle near ptr loc_44ec2c
fld dword ptr [esp + 020h]
lea eax, [esp + 0A0h]
fsqrt
push eax
mov ecx, esi
fstp dword ptr [esp + 024h]
call near ptr CPathNode__GetCoors
lea ecx, [esp + 088h]
push ecx
mov ecx, esi
mov dword ptr [esp + 020h], eax
call near ptr CPathNode__GetCoors
lea edx, [esp + 0B8h]
push edx
mov ecx, esi
mov dword ptr [esp + 014h], eax
call near ptr CPathNode__GetCoors
fld dword ptr [eax + 4]
fsub dword ptr [esp + 0D8h]
lea eax, [esp + 094h]
push eax
mov ecx, esi
fstp dword ptr [esp + 018h]
call near ptr CPathNode__GetCoors
fld dword ptr [eax + 4]
fsub dword ptr [esp + 0D8h]
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr [esp + 01Ch]
fmul dword ptr [esp + 014h]
fld dword ptr [ecx]
fsub dword ptr [esp + 0D4h]
fld dword ptr [edx]
fsub dword ptr [esp + 0D4h]
fmulp st(1), st(0)
faddp st(1), st(0)
fld dword ptr [esp + 020h]
fcomp dword ptr [esp + 0E0h]
fnstsw ax
test ah, 5
jnp short loc_44ea2e
fsqrt
fcomp dword ptr [esp + 0E0h]
fnstsw ax
test ah, 5
jp near ptr loc_44ec28
jmp short loc_44ea30
loc_44ea2e:
fstp st(0)
loc_44ea30:
mov dword ptr [esp + 014h], 0
loc_44ea38:
call near ptr _rand
and eax, 0FFh
mov dword ptr [esp + 01Ch], eax
fild dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 0F8h]
lea ecx, [esp + 0ACh]
push ecx
fmul dword ptr ds:[unk_859aa0]
mov ecx, esi
fst dword ptr [esp + 020h]
fld st(0)
fstp dword ptr [eax]
fstp dword ptr [esp + 014h]
call near ptr CPathNode__GetCoors
fld dword ptr [esp + 010h]
lea edx, [esp + 0C4h]
fmul dword ptr [eax]
push edx
mov ecx, ebx
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 014h]
fmul dword ptr [eax + 4]
fstp dword ptr [esp + 050h]
fld dword ptr [esp + 014h]
fmul dword ptr [eax + 8]
fstp dword ptr [esp + 054h]
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 020h]
fstp dword ptr [esp + 014h]
call near ptr CPathNode__GetCoors
fld dword ptr [esp + 010h]
fmul dword ptr [eax]
fld dword ptr [esp + 010h]
fmul dword ptr [eax + 4]
fld dword ptr [esp + 010h]
fmul dword ptr [eax + 8]
fstp dword ptr [esp + 084h]
fxch st(1)
fadd dword ptr [esp + 048h]
fstp dword ptr [esp + 02Ch]
mov edi, dword ptr [esp + 02Ch]
mov dword ptr [esp + 058h], edi
fadd dword ptr [esp + 04Ch]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 084h]
mov ebp, dword ptr [esp + 030h]
fadd dword ptr [esp + 050h]
mov dword ptr [esp + 05Ch], ebp
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 034h]
fsub dword ptr [esp + 0D4h]
mov dword ptr [esp + 060h], eax
fld dword ptr [esp + 030h]
mov eax, dword ptr [esp + 0100h]
test eax, eax
fsub dword ptr [esp + 0D8h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fstp dword ptr [esp + 010h]
je short loc_44eb4f
push eax
push 040000000h
lea ecx, [esp + 060h]
push ecx
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
jmp short loc_44eb63
loc_44eb4f:
push 040000000h
lea edx, [esp + 05Ch]
push edx
mov ecx, offset TheCamera
call near ptr CCamera__IsSphereVisible
loc_44eb63:
test al, al
fld dword ptr [esp + 010h]
je short loc_44eb91
fcomp dword ptr [esp + 0DCh]
fnstsw ax
test ah, 041h
jne near ptr loc_44ec0e
fld dword ptr [esp + 010h]
fcomp dword ptr [esp + 0E0h]
fnstsw ax
test ah, 5
jnp short loc_44ebba
jmp short loc_44ec0e
loc_44eb91:
fcomp dword ptr [esp + 0E4h]
fnstsw ax
test ah, 041h
jne short loc_44ec0e
fld dword ptr [esp + 010h]
fcomp dword ptr [esp + 0E8h]
fnstsw ax
test ah, 5
jp short loc_44ec0e
call near ptr _rand
test al, 1
je short loc_44ec0e
loc_44ebba:
mov eax, dword ptr [ebx + 012h]
fld dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 0F0h]
fadd dword ptr ds:[unk_858ca0]
mov dword ptr [ecx], eax
mov edx, dword ptr [esi + 012h]
mov eax, dword ptr [esp + 0F4h]
mov ecx, dword ptr [esp + 0ECh]
mov dword ptr [eax], edx
mov edx, dword ptr [esp + 034h]
push 0
mov dword ptr [ecx], edi
lea eax, [esp + 01Fh]
push eax
mov dword ptr [ecx + 4], ebp
push ecx
fstp dword ptr [esp]
push ebp
push edi
mov dword ptr [ecx + 8], edx
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
mov al, byte ptr [esp + 02Fh]
add esp, 014h
test al, al
jne short loc_44ec60
fstp st(0)
loc_44ec0e:
mov eax, dword ptr [esp + 014h]
inc eax
cmp eax, 5
mov dword ptr [esp + 014h], eax
jl near ptr loc_44ea38
mov edi, dword ptr [esp + 040h]
mov ebp, dword ptr [esp + 044h]
loc_44ec28:
mov ecx, dword ptr [esp + 028h]
loc_44ec2c:
mov eax, dword ptr [esp + 03Ch]
inc ecx
cmp ecx, eax
mov dword ptr [esp + 028h], ecx
jl near ptr loc_44e900
loc_44ec3d:
mov eax, dword ptr [esp + 024h]
inc eax
cmp eax, 012Ch
mov dword ptr [esp + 024h], eax
jl near ptr loc_44e810
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 0C0h
ret 030h
loc_44ec60:
fld dword ptr [esp + 034h]
fsubr st(0), st(1)
fabs
fcomp dword ptr ds:[unk_858b3c]
fnstsw ax
test ah, 041h
jne short loc_44ec86
pop edi
fstp st(0)
pop esi
pop ebp
xor al, al
pop ebx
add esp, 0C0h
ret 030h
loc_44ec86:
mov ecx, dword ptr [esp + 0ECh]
pop edi
fstp dword ptr [ecx + 8]
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 0C0h
ret 030h
db 090h
.text ends
end
