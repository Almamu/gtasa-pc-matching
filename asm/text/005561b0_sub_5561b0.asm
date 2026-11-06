.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN7CVector9NormaliseEv:near
extern fOne:byte
public sub_5561b0
public loc_556280
public loc_556295
public loc_5563ee
public loc_5563f0
public loc_556401
public loc_556420
public loc_5564f7
public loc_5564f9
public loc_556503
public loc_556526
public loc_55661e
public loc_556620
public loc_55662e
public loc_5566a4
public loc_556745
.text segment byte public use32 'CODE'
sub_5561b0:
sub esp, 080h
push ebx
push esi
mov esi, ecx
movzx eax, byte ptr [esi + 0324h]
lea ecx, [eax + eax*2]
lea edx, [esi + ecx*4]
mov ecx, dword ptr [edx]
mov dword ptr [esp + 01Ch], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 020h], ecx
mov ecx, 01Fh
sub ecx, eax
mov dword ptr [esp + 0Ch], ecx
mov dword ptr [esp + 024h], edx
mov eax, dword ptr [esp + 08Ch]
fild dword ptr [esp + 0Ch]
mov ecx, dword ptr [esp + 090h]
lea edx, [esi + 0174h]
mov dword ptr [edx], eax
fmul dword ptr [esi + 030Ch]
mov eax, dword ptr [esp + 094h]
fld dword ptr [esp + 08Ch]
mov dword ptr [edx + 4], ecx
fsub dword ptr [esp + 01Ch]
mov dword ptr [edx + 8], eax
push edi
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 094h]
fsub dword ptr [esp + 024h]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 098h]
fsub dword ptr [esp + 028h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 01Ch]
faddp st(1), st(0)
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 018h]
faddp st(1), st(0)
fsqrt
fcom st(1)
fnstsw ax
test ah, 5
jp near ptr loc_55662e
fstp st(0)
mov ebx, 6
fstp st(0)
push ebp
jmp short loc_556280
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
nop
loc_556280:
movzx ecx, byte ptr [esi + 0324h]
mov edi, 01Fh
inc ecx
cmp ecx, edi
jge near ptr loc_556401
loc_556295:
lea edx, [edi + edi*2]
fld dword ptr [esi + edx*4]
lea edx, [esi + edx*4]
fsub dword ptr [edx - 0Ch]
lea ecx, [edx - 0Ch]
fld dword ptr [edx + 4]
mov eax, ecx
fsub dword ptr [ecx + 4]
mov ebp, dword ptr [eax]
fld dword ptr [edx + 8]
mov dword ptr [esp + 03Ch], ebp
fsub dword ptr [ecx + 8]
mov ebp, dword ptr [eax + 4]
fld st(2)
mov eax, dword ptr [eax + 8]
fmulp st(3), st(0)
mov dword ptr [esp + 044h], eax
mov dword ptr [esp + 040h], ebp
fld st(0)
fmul st(0), st(1)
faddp st(3), st(0)
fld st(1)
fmul st(0), st(2)
faddp st(3), st(0)
fxch st(2)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr [esi + 030Ch]
fnstsw ax
test ah, 041h
jne near ptr loc_5563ee
fld dword ptr [edx]
fsub dword ptr [ecx]
fld dword ptr [edx + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [edx + 8]
fsub dword ptr [ecx + 8]
fld dword ptr [ecx]
fsub dword ptr [edx]
fstp dword ptr [esp + 024h]
fld dword ptr [ecx + 4]
fsub dword ptr [edx + 4]
fstp dword ptr [esp + 028h]
fld dword ptr [ecx + 8]
fsub dword ptr [edx + 8]
fstp dword ptr [esp + 02Ch]
fld st(2)
fmulp st(3), st(0)
fld st(0)
fmul st(0), st(1)
faddp st(3), st(0)
fld st(1)
fmul st(0), st(2)
faddp st(3), st(0)
fxch st(2)
fsqrt
fstp st(2)
fstp st(0)
fdivr dword ptr [esi + 030Ch]
fld dword ptr [esp + 024h]
fmul st(0), st(1)
fld dword ptr [esp + 028h]
fmul st(0), st(2)
fstp dword ptr [esp + 070h]
fld dword ptr [esp + 02Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 074h]
fadd dword ptr [edx]
fstp dword ptr [esp + 030h]
mov eax, dword ptr [esp + 030h]
fstp st(0)
fld dword ptr [esp + 070h]
fadd dword ptr [edx + 4]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 074h]
fadd dword ptr [edx + 8]
mov edx, ecx
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 034h]
mov dword ptr [edx + 4], eax
fstp dword ptr [esp + 038h]
mov eax, dword ptr [esp + 038h]
mov dword ptr [edx + 8], eax
fld dword ptr [ecx]
fsub dword ptr [esp + 03Ch]
fld dword ptr [ecx + 4]
fsub dword ptr [esp + 040h]
fld dword ptr [ecx + 8]
fsub dword ptr [esp + 044h]
fstp dword ptr [esp + 08Ch]
fld dword ptr ds:[fOne]
fdiv dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fst dword ptr [esp + 010h]
fmul st(0), st(2)
fstp dword ptr [esp + 048h]
fmul dword ptr [esp + 010h]
mov eax, dword ptr [esp + 048h]
fstp dword ptr [esp + 04Ch]
lea ecx, [edi + edi*2 + 05Dh]
fstp st(0)
lea edx, [esi + ecx*4]
fld dword ptr [esp + 08Ch]
mov ecx, dword ptr [esp + 04Ch]
fmul dword ptr [esp + 010h]
mov dword ptr [edx], eax
mov dword ptr [edx + 4], ecx
fstp dword ptr [esp + 050h]
mov eax, dword ptr [esp + 050h]
mov dword ptr [edx + 8], eax
jmp short loc_5563f0
loc_5563ee:
xor edi, edi
loc_5563f0:
movzx ecx, byte ptr [esi + 0324h]
dec edi
inc ecx
cmp edi, ecx
jg near ptr loc_556295
loc_556401:
movzx eax, byte ptr [esi + 0324h]
inc eax
cmp eax, 01Fh
jge near ptr loc_556503
lea edx, [eax + eax*2]
lea ecx, [esi + edx*4 - 4]
mov edx, 01Fh
sub edx, eax
loc_556420:
fld dword ptr [ecx + 4]
fsub dword ptr [ecx - 8]
fld st(0)
fld dword ptr [ecx + 8]
fsub dword ptr [ecx - 4]
fst dword ptr [esp + 010h]
fld dword ptr [ecx + 0Ch]
fsub dword ptr [ecx]
fst dword ptr [esp + 014h]
fld st(2)
fmulp st(3), st(0)
fld st(0)
fmul st(0), st(1)
faddp st(3), st(0)
fld st(1)
fmul st(0), st(2)
faddp st(3), st(0)
fxch st(2)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr [esi + 030Ch]
fnstsw ax
test ah, 041h
jne near ptr loc_5564f7
fld st(0)
mov eax, dword ptr [esp + 010h]
fld dword ptr [esp + 010h]
mov dword ptr [esp + 058h], eax
fld dword ptr [esp + 014h]
mov eax, dword ptr [esp + 014h]
fxch st(3)
mov dword ptr [esp + 05Ch], eax
fstp dword ptr [esp + 054h]
fld st(1)
fmul st(0), st(2)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fld st(1)
fmul st(0), st(2)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fdivr dword ptr [esi + 030Ch]
fld dword ptr [esp + 054h]
fmul st(0), st(1)
fld dword ptr [esp + 058h]
fmul st(0), st(2)
fstp dword ptr [esp + 07Ch]
fld dword ptr [esp + 05Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 080h]
fadd dword ptr [ecx - 8]
fstp dword ptr [esp + 060h]
mov eax, dword ptr [esp + 060h]
fstp st(0)
fld dword ptr [esp + 07Ch]
fadd dword ptr [ecx - 4]
fstp dword ptr [esp + 064h]
fld dword ptr [esp + 080h]
fadd dword ptr [ecx]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 064h]
mov dword ptr [ecx + 8], eax
fstp dword ptr [esp + 068h]
mov eax, dword ptr [esp + 068h]
mov dword ptr [ecx + 0Ch], eax
jmp short loc_5564f9
loc_5564f7:
fstp st(0)
loc_5564f9:
add ecx, 0Ch
dec edx
jne near ptr loc_556420
loc_556503:
dec ebx
jne near ptr loc_556280
movzx ecx, byte ptr [esi + 0324h]
mov edx, 01Fh
inc ecx
cmp ecx, edx
pop ebp
jge near ptr loc_556620
lea ecx, [esi + 0170h]
loc_556526:
fld dword ptr [ecx + 4]
fsub dword ptr [ecx - 8]
fld st(0)
fld dword ptr [ecx + 8]
fsub dword ptr [ecx - 4]
fst dword ptr [esp + 010h]
fld dword ptr [ecx + 0Ch]
fsub dword ptr [ecx]
fst dword ptr [esp + 0Ch]
fld st(2)
fmulp st(3), st(0)
fld st(0)
fmul st(0), st(1)
faddp st(3), st(0)
fld st(1)
fmul st(0), st(2)
faddp st(3), st(0)
fxch st(2)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr [esi + 030Ch]
fnstsw ax
test ah, 041h
jne near ptr loc_55661e
fld dword ptr [esp + 010h]
dec edx
fld dword ptr [esp + 0Ch]
sub ecx, 0Ch
fld dword ptr [ecx + 4]
fsub dword ptr [ecx + 010h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [ecx + 8]
fsub dword ptr [ecx + 014h]
fstp dword ptr [esp + 060h]
fld dword ptr [ecx + 0Ch]
fsub dword ptr [ecx + 018h]
fstp dword ptr [esp + 064h]
fld st(2)
fmulp st(3), st(0)
fld st(0)
fmul st(0), st(1)
faddp st(3), st(0)
fld st(1)
fmul st(0), st(2)
faddp st(3), st(0)
fxch st(2)
fsqrt
fstp st(2)
fstp st(0)
fdivr dword ptr [esi + 030Ch]
fld dword ptr [esp + 05Ch]
fmul st(0), st(1)
fld dword ptr [esp + 060h]
fmul st(0), st(2)
fstp dword ptr [esp + 078h]
fld dword ptr [esp + 064h]
fmul st(0), st(2)
fstp dword ptr [esp + 07Ch]
fadd dword ptr [ecx + 010h]
fstp dword ptr [esp + 050h]
mov eax, dword ptr [esp + 050h]
fstp st(0)
fld dword ptr [esp + 078h]
fadd dword ptr [ecx + 014h]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 07Ch]
fadd dword ptr [ecx + 018h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 054h]
mov dword ptr [ecx + 8], eax
fstp dword ptr [esp + 058h]
mov eax, dword ptr [esp + 058h]
mov dword ptr [ecx + 0Ch], eax
movzx eax, byte ptr [esi + 0324h]
inc eax
cmp edx, eax
jg near ptr loc_556526
pop edi
pop esi
xor al, al
pop ebx
add esp, 080h
ret 014h
loc_55661e:
fstp st(0)
loc_556620:
pop edi
pop esi
xor al, al
pop ebx
add esp, 080h
ret 014h
loc_55662e:
fxch st(1)
mov ecx, dword ptr [esp + 0A0h]
fdiv st(0), st(1)
fxch st(1)
fstp st(0)
fld dword ptr [esp + 014h]
fmul st(0), st(1)
fld dword ptr [esp + 018h]
fmul st(0), st(2)
fstp dword ptr [esp + 078h]
fld dword ptr [esp + 01Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 07Ch]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 05Ch]
mov edx, dword ptr [esp + 05Ch]
mov dword ptr [ecx], edx
fstp st(0)
fld dword ptr [esp + 078h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 07Ch]
mov eax, dword ptr [esp + 060h]
fadd dword ptr [esp + 028h]
mov dword ptr [ecx + 4], eax
fstp dword ptr [esp + 064h]
mov edx, dword ptr [esp + 064h]
mov dword ptr [ecx + 8], edx
movzx edi, byte ptr [esi + 0324h]
inc edi
cmp edi, 020h
jge near ptr loc_556745
lea eax, [edi + edi*2]
lea ebx, [esi + eax*4]
loc_5566a4:
lea ecx, [esp + 014h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esi + 030Ch]
fld dword ptr [esp + 014h]
movzx ecx, byte ptr [esi + 0324h]
fmul st(0), st(1)
mov edx, edi
sub edx, ecx
mov dword ptr [esp + 010h], edx
fstp dword ptr [esp + 014h]
mov eax, ebx
fld dword ptr [esp + 018h]
inc edi
fmul st(0), st(1)
add ebx, 0Ch
cmp edi, 020h
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fmul st(0), st(1)
fstp dword ptr [esp + 01Ch]
fstp st(0)
fild dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fmul st(0), st(1)
fld dword ptr [esp + 018h]
fmul st(0), st(2)
fstp dword ptr [esp + 078h]
fld dword ptr [esp + 01Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 07Ch]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 05Ch]
mov ecx, dword ptr [esp + 05Ch]
mov dword ptr [eax], ecx
fstp st(0)
fld dword ptr [esp + 078h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 060h]
fld dword ptr [esp + 07Ch]
mov edx, dword ptr [esp + 060h]
fadd dword ptr [esp + 028h]
mov dword ptr [eax + 4], edx
fstp dword ptr [esp + 064h]
mov ecx, dword ptr [esp + 064h]
mov dword ptr [eax + 8], ecx
jl near ptr loc_5566a4
loc_556745:
pop edi
pop esi
mov al, 1
pop ebx
add esp, 080h
ret 014h
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
