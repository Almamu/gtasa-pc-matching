.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN6CTimer22ms_fTimeStepNonClippedE:byte
extern _ZN7CVector9NormaliseEv:near
extern __ftol2:near
extern sub_5b2090:near
extern sub_5b2330:near
extern unk_858b38:byte
extern unk_858c4c:byte
extern unk_858c54:byte
extern unk_858fe4:byte
extern unk_8595ec:byte
extern unk_b6f045:byte
extern unk_b6f05b:byte
extern unk_b6f168:byte
extern unk_b6f988:byte
extern unk_b6f98c:byte
extern unk_b6f990:byte
extern unk_b6f994:byte
extern unk_bc4074:byte
extern unk_bc4078:byte
extern unk_bc407c:byte
extern unk_bc4080:byte
extern unk_bc4084:byte
extern unk_bc4088:byte
public _ZN4CCam13Process_FlyByERK7CVectorfff
public loc_5b26b4
public loc_5b26d8
public loc_5b26f5
public loc_5b2709
public loc_5b2750
public loc_5b2770
public loc_5b27b0
public loc_5b27d0
public loc_5b2810
public loc_5b2830
public loc_5b2890
public loc_5b28b0
public loc_5b28cd
public loc_5b29e0
public loc_5b2a8d
.text segment byte public use32 'CODE'
_ZN4CCam13Process_FlyByERK7CVectorfff:
sub esp, 024h
mov al, byte ptr ds:[unk_b6f045]
test al, al
push edi
mov edi, ecx
mov dword ptr [esp + 8], 0
jne near ptr loc_5b2a8d
push ebx
lea ebx, [edi + 01B4h]
mov dword ptr [esp + 014h], 0
mov ecx, dword ptr [esp + 014h]
mov eax, ebx
mov dword ptr [eax], ecx
mov dword ptr [esp + 018h], 0
mov edx, dword ptr [esp + 018h]
mov dword ptr [esp + 01Ch], 03F800000h
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
mov al, byte ptr ds:[unk_b6f05b]
test al, al
push ebp
push esi
jne short loc_5b26b4
mov dword ptr [edi + 090h], 0
mov esi, dword ptr ds:[unk_b6f990]
fld dword ptr [esi]
call near ptr __ftol2
lea edx, [eax + eax*4]
fld dword ptr [esi + edx*8 - 024h]
fmul dword ptr ds:[unk_858c4c]
call near ptr __ftol2
mov dword ptr [edi + 010h], eax
mov eax, 5
mov esi, 0Bh
mov dword ptr ds:[unk_bc4088], eax
mov dword ptr ds:[unk_bc4084], eax
mov eax, dword ptr ds:[unk_b6f988]
mov byte ptr ds:[unk_b6f05b], 1
mov dword ptr ds:[unk_bc4080], esi
mov dword ptr ds:[unk_bc407c], esi
fld dword ptr [eax + 8]
fst dword ptr ds:[unk_bc4078]
fstp dword ptr ds:[unk_bc4074]
jmp short loc_5b26d8
loc_5b26b4:
fld dword ptr ds:[_ZN6CTimer22ms_fTimeStepNonClippedE]
fmul dword ptr ds:[unk_858b38]
fmul dword ptr ds:[unk_858c4c]
fadd dword ptr [edi + 090h]
fstp dword ptr [edi + 090h]
mov esi, dword ptr ds:[unk_bc4080]
loc_5b26d8:
fld dword ptr [edi + 090h]
call near ptr __ftol2
test eax, eax
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
jge short loc_5b26f5
fadd dword ptr ds:[unk_858c54]
loc_5b26f5:
mov ecx, dword ptr [edi + 010h]
fstp dword ptr [esp + 010h]
test ecx, ecx
fild dword ptr [edi + 010h]
jge short loc_5b2709
fadd dword ptr ds:[unk_858c54]
loc_5b2709:
fld dword ptr [esp + 010h]
fcomp st(1)
fnstsw ax
test ah, 5
jp near ptr loc_5b28cd
fld dword ptr [esp + 010h]
mov ecx, dword ptr ds:[unk_b6f990]
fdiv st(0), st(1)
fstp dword ptr ds:[unk_b6f168]
fstp st(0)
fld dword ptr [ecx + esi*4]
fsub dword ptr [ecx + 4]
fmul dword ptr ds:[unk_858c4c]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jp short loc_5b2770
jmp short loc_5b2750
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
mov edi, edi
loc_5b2750:
add esi, 0Ah
mov dword ptr ds:[unk_bc4080], esi
fld dword ptr [ecx + esi*4]
fsub dword ptr [ecx + 4]
fmul dword ptr ds:[unk_858c4c]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jnp short loc_5b2750
loc_5b2770:
mov edx, dword ptr [esp + 010h]
push offset unk_bc4080
push edx
push ecx
lea ebp, [edi + 019Ch]
push ebp
call near ptr sub_5b2090
mov ecx, dword ptr ds:[unk_b6f994]
mov edx, dword ptr ds:[unk_bc407c]
fld dword ptr [ecx + edx*4]
add esp, 010h
fsub dword ptr [ecx + 4]
fmul dword ptr ds:[unk_858c4c]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jp short loc_5b27d0
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5b27b0:
add edx, 0Ah
mov dword ptr ds:[unk_bc407c], edx
fld dword ptr [ecx + edx*4]
fsub dword ptr [ecx + 4]
fmul dword ptr ds:[unk_858c4c]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jnp short loc_5b27b0
loc_5b27d0:
mov eax, dword ptr [esp + 010h]
push offset unk_bc407c
push eax
push ecx
lea esi, [edi + 0190h]
push esi
call near ptr sub_5b2090
mov ecx, dword ptr ds:[unk_b6f98c]
mov edx, dword ptr ds:[unk_bc4088]
fld dword ptr [ecx + edx*4]
add esp, 010h
fsub dword ptr [ecx + 4]
fmul dword ptr ds:[unk_858c4c]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jp short loc_5b2830
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5b2810:
add edx, 4
mov dword ptr ds:[unk_bc4088], edx
fld dword ptr [ecx + edx*4]
fsub dword ptr [ecx + 4]
fmul dword ptr ds:[unk_858c4c]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jnp short loc_5b2810
loc_5b2830:
mov edx, dword ptr [esp + 010h]
push offset unk_bc4088
push edx
push ecx
lea eax, [esp + 020h]
push eax
call near ptr sub_5b2330
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_8595ec]
add esp, 010h
fadd dword ptr ds:[unk_858fe4]
fld st(0)
fcos
fstp dword ptr [ebx]
fsin
fstp dword ptr [edi + 01BCh]
mov ecx, dword ptr ds:[unk_b6f988]
mov edx, dword ptr ds:[unk_bc4084]
fld dword ptr [ecx + edx*4]
fsub dword ptr [ecx + 4]
fmul dword ptr ds:[unk_858c4c]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jp short loc_5b28b0
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_5b2890:
add edx, 4
mov dword ptr ds:[unk_bc4084], edx
fld dword ptr [ecx + edx*4]
fsub dword ptr [ecx + 4]
fmul dword ptr ds:[unk_858c4c]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jnp short loc_5b2890
loc_5b28b0:
mov edx, dword ptr [esp + 010h]
push offset unk_bc4084
push edx
push ecx
push offset unk_bc4074
call near ptr sub_5b2330
add esp, 010h
jmp near ptr loc_5b29e0
loc_5b28cd:
mov esi, dword ptr ds:[unk_b6f990]
fstp st(0)
fld dword ptr [esi]
call near ptr __ftol2
dec eax
lea ecx, [eax + eax*4]
mov eax, dword ptr ds:[unk_b6f994]
lea edx, [ecx + ecx*1 + 1]
mov dword ptr ds:[unk_bc4080], edx
fld dword ptr [eax]
call near ptr __ftol2
dec eax
lea ecx, [eax + eax*4]
mov eax, dword ptr ds:[unk_b6f98c]
lea edx, [ecx + ecx*1 + 1]
mov dword ptr ds:[unk_bc407c], edx
fld dword ptr [eax]
call near ptr __ftol2
mov edx, dword ptr ds:[unk_b6f988]
lea ecx, [eax*4 - 3]
mov dword ptr ds:[unk_bc4088], ecx
fld dword ptr [edx]
call near ptr __ftol2
mov ecx, dword ptr [esp + 010h]
push offset unk_bc4080
push ecx
lea eax, [eax*4 - 3]
lea ebp, [edi + 019Ch]
push esi
push ebp
mov dword ptr ds:[unk_bc4084], eax
call near ptr sub_5b2090
mov edx, dword ptr [esp + 020h]
mov eax, dword ptr ds:[unk_b6f994]
push offset unk_bc407c
push edx
push eax
lea esi, [edi + 0190h]
push esi
call near ptr sub_5b2090
mov ecx, dword ptr [esp + 030h]
mov edx, dword ptr ds:[unk_b6f98c]
push offset unk_bc4088
push ecx
push edx
lea eax, [esp + 040h]
push eax
call near ptr sub_5b2330
fld dword ptr [esp + 044h]
fmul dword ptr ds:[unk_8595ec]
mov ecx, dword ptr [esp + 040h]
push offset unk_bc4084
push ecx
fadd dword ptr ds:[unk_858fe4]
fld st(0)
fcos
fstp dword ptr [ebx]
fsin
fstp dword ptr [edi + 01BCh]
mov edx, dword ptr ds:[unk_b6f988]
push edx
push offset unk_bc4074
call near ptr sub_5b2330
add esp, 040h
xor eax, eax
mov dword ptr ds:[unk_b6f168], 03F800000h
mov dword ptr ds:[unk_bc4080], eax
mov dword ptr ds:[unk_bc407c], eax
mov dword ptr ds:[unk_bc4088], eax
mov dword ptr ds:[unk_bc4084], eax
loc_5b29e0:
mov ecx, esi
mov edx, dword ptr [ecx]
lea eax, [edi + 0148h]
mov dword ptr [eax], edx
mov edx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [eax + 4], edx
mov dword ptr [eax + 8], ecx
fld dword ptr [esi]
fsub dword ptr [ebp]
mov edx, esi
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
fld dword ptr [esi + 4]
fsub dword ptr [ebp + 4]
fstp dword ptr [esp + 020h]
fld dword ptr [esi + 8]
mov ecx, dword ptr [esp + 020h]
fsub dword ptr [ebp + 8]
mov dword ptr [edx], eax
mov dword ptr [edx + 4], ecx
mov ecx, esi
fstp dword ptr [esp + 024h]
mov eax, dword ptr [esp + 024h]
mov dword ptr [edx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
push esi
lea ecx, [esp + 02Ch]
push ebx
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov dword ptr [esp + 028h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 02Ch], ecx
mov edx, dword ptr [eax + 8]
lea eax, [esp + 028h]
push eax
lea ecx, [esp + 038h]
push esi
push ecx
mov dword ptr [esp + 03Ch], edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov edx, ebx
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov eax, dword ptr [eax + 8]
mov ecx, ebx
add esp, 018h
mov dword ptr [edx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr ds:[unk_bc4074]
pop esi
pop ebp
mov dword ptr [edi + 0B4h], ecx
pop ebx
loc_5b2a8d:
pop edi
add esp, 024h
ret 010h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
