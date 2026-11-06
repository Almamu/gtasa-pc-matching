.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN6CGlass11aGlassPanesE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity:near
extern _ZN7CVector9NormaliseEv:near
extern __ftol2:near
extern _rand:near
extern fOne:byte
extern fZero:byte
extern unk_858628:byte
extern unk_858c54:byte
extern unk_858ca0:byte
extern unk_858f34:byte
extern unk_858f44:byte
extern unk_863e38:byte
extern unk_c71b30:byte
extern unk_c71b34:byte
extern unk_c71c65:byte
extern unk_c73015:byte
public sub_71b620
public loc_71b6af
public loc_71b6d7
public loc_71b707
public loc_71b711
public loc_71b72b
public loc_71b735
public loc_71b747
public loc_71b76d
public loc_71b7c1
public loc_71b7d7
public loc_71b7f7
public loc_71b803
public loc_71b815
public loc_71b823
public loc_71b830
public loc_71b845
public loc_71baf0
public loc_71bb6d
public loc_71bb76
public loc_71bba0
public loc_71bbc3
public loc_71bbd1
public loc_71bbdb
public loc_71bc2d
.text segment byte public use32 'CODE'
sub_71b620:
sub esp, 0A4h
fld dword ptr [esp + 0C0h]
fmul dword ptr [esp + 0C0h]
fld dword ptr [esp + 0BCh]
fmul dword ptr [esp + 0BCh]
faddp st(1), st(0)
fld dword ptr [esp + 0B8h]
fmul dword ptr [esp + 0B8h]
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 0CCh]
fmul dword ptr [esp + 0CCh]
fld dword ptr [esp + 0C8h]
fmul dword ptr [esp + 0C8h]
faddp st(1), st(0)
fld dword ptr [esp + 0C4h]
fmul dword ptr [esp + 0C4h]
faddp st(1), st(0)
fsqrt
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 014h]
fadd dword ptr ds:[unk_858f34]
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_71b6af
fstp st(0)
fld dword ptr ds:[fOne]
loc_71b6af:
call near ptr __ftol2
fld dword ptr [esp + 020h]
fadd dword ptr ds:[unk_858f34]
mov ecx, eax
fld dword ptr ds:[fOne]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_71b6d7
fstp st(0)
fld dword ptr ds:[fOne]
loc_71b6d7:
push ebx
push esi
mov esi, dword ptr [esp + 0FCh]
imul ecx, esi
mov ebx, ecx
push edi
mov dword ptr [esp + 018h], ebx
call near ptr __ftol2
mov edi, eax
imul edi, esi
mov eax, 3
cmp ebx, eax
mov dword ptr [esp + 01Ch], edi
jbe short loc_71b707
mov dword ptr [esp + 018h], eax
mov ebx, eax
loc_71b707:
cmp edi, eax
jbe short loc_71b711
mov dword ptr [esp + 01Ch], eax
mov edi, eax
loc_71b711:
mov al, byte ptr [esp + 0FCh]
test al, al
je short loc_71b735
mov eax, 1
cmp ebx, eax
jbe short loc_71b72b
mov dword ptr [esp + 018h], eax
mov ebx, eax
loc_71b72b:
cmp edi, eax
jbe short loc_71b735
mov dword ptr [esp + 01Ch], eax
mov edi, eax
loc_71b735:
test ebx, ebx
mov dword ptr [esp + 04Ch], ebx
fild dword ptr [esp + 04Ch]
jge short loc_71b747
fadd dword ptr ds:[unk_858c54]
loc_71b747:
test edi, edi
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 020h]
mov dword ptr [esp + 030h], edi
fdiv dword ptr [esp + 040h]
fst dword ptr [esp + 04Ch]
fstp dword ptr [esp + 028h]
fild dword ptr [esp + 030h]
jge short loc_71b76d
fadd dword ptr ds:[unk_858c54]
loc_71b76d:
fstp dword ptr [esp + 044h]
mov ecx, dword ptr [esp + 0C0h]
fld dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 0BCh]
fdiv dword ptr [esp + 044h]
push 0
lea eax, [esp + 017h]
push eax
mov eax, dword ptr [esp + 0C0h]
push ecx
push edx
push eax
fstp dword ptr [esp + 038h]
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
fstp dword ptr [esp + 05Ch]
mov al, byte ptr [esp + 027h]
add esp, 014h
test al, al
jne short loc_71b7c1
fld dword ptr [esp + 0C0h]
fsub dword ptr ds:[unk_858ca0]
fstp dword ptr [esp + 048h]
loc_71b7c1:
xor ecx, ecx
test ebx, ebx
mov dword ptr [esp + 038h], ecx
jbe near ptr loc_71bbd1
push ebp
mov ebp, dword ptr [esp + 0B8h]
loc_71b7d7:
xor eax, eax
test edi, edi
mov dword ptr [esp + 038h], eax
jbe near ptr loc_71bbc3
test ecx, ecx
mov dword ptr [esp + 034h], ecx
fild dword ptr [esp + 034h]
jge short loc_71b7f7
fadd dword ptr ds:[unk_858c54]
loc_71b7f7:
fmul dword ptr [esp + 024h]
fdiv dword ptr [esp + 044h]
fstp dword ptr [esp + 034h]
loc_71b803:
test eax, eax
mov dword ptr [esp + 040h], eax
fild dword ptr [esp + 040h]
jge short loc_71b815
fadd dword ptr ds:[unk_858c54]
loc_71b815:
fmul dword ptr [esp + 030h]
xor ebx, ebx
fdiv dword ptr [esp + 048h]
fstp dword ptr [esp + 040h]
loc_71b823:
xor esi, esi
mov eax, offset unk_c71c65
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_71b830:
cmp byte ptr [eax], 0
je short loc_71b845
add eax, 070h
inc esi
cmp eax, offset unk_c73015
jl short loc_71b830
jmp near ptr loc_71bba0
loc_71b845:
imul esi, esi, 070h
add esi, offset _ZN6CGlass11aGlassPanesE
test esi, esi
je near ptr loc_71bba0
fld dword ptr ds:[fOne]
lea eax, [esi + 020h]
fdiv dword ptr [esp + 030h]
push eax
lea ecx, [esp + 0ACh]
push esi
push ecx
mov byte ptr [esi + 06Ch], bl
fst dword ptr [esp + 01Ch]
fmul dword ptr [esp + 0E0h]
fmul dword ptr [esp + 034h]
fstp dword ptr [esi]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 0E4h]
fmul dword ptr [esp + 034h]
fstp dword ptr [esi + 4]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 0E8h]
fmul dword ptr [esp + 034h]
fstp dword ptr [esi + 8]
fld dword ptr ds:[fOne]
fdiv dword ptr [esp + 030h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 0D4h]
fmul dword ptr [esp + 038h]
fstp dword ptr [eax]
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 0D8h]
fmul dword ptr [esp + 038h]
fstp dword ptr [esi + 024h]
fld dword ptr [esp + 024h]
fmul dword ptr [esp + 0DCh]
fmul dword ptr [esp + 038h]
fstp dword ptr [esi + 028h]
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov dword ptr [esp + 060h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 064h], ecx
mov edx, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 054h]
mov dword ptr [esp + 05Ch], edx
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 028h]
fmul dword ptr [ebx*8 + unk_c71b30]
mov eax, dword ptr [esp + 054h]
mov ecx, dword ptr [esp + 058h]
mov edx, dword ptr [esp + 05Ch]
fadd dword ptr [esp + 040h]
mov dword ptr [esi + 010h], eax
fld dword ptr [esp + 02Ch]
mov dword ptr [esi + 014h], ecx
fmul dword ptr [ebx*8 + unk_c71b34]
mov dword ptr [esi + 018h], edx
fadd dword ptr [esp + 034h]
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 0C8h]
fmul st(0), st(1)
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 0D4h]
fmul st(0), st(3)
faddp st(1), st(0)
fadd dword ptr [esp + 0BCh]
fstp dword ptr [esi + 030h]
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 0CCh]
fmul st(0), st(1)
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 0D8h]
fmul st(0), st(3)
faddp st(1), st(0)
fadd dword ptr [esp + 0C0h]
fstp dword ptr [esi + 034h]
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 0D0h]
fmul st(0), st(1)
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 0DCh]
fmul st(0), st(3)
faddp st(1), st(0)
fadd dword ptr [esp + 0C4h]
fstp dword ptr [esi + 038h]
fstp st(0)
fstp st(0)
call near ptr _rand
and eax, 07Fh
sub eax, 040h
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_863e38]
fstp dword ptr [esp + 090h]
call near ptr _rand
and eax, 07Fh
sub eax, 040h
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
lea edi, [esi + 048h]
mov eax, edi
fmul dword ptr ds:[unk_863e38]
fld dword ptr [esp + 0E0h]
fadd dword ptr [esp + 090h]
fstp dword ptr [esp + 084h]
mov ecx, dword ptr [esp + 084h]
fld dword ptr [esp + 0E4h]
mov dword ptr [eax], ecx
fadd st(0), st(1)
fstp dword ptr [esp + 088h]
mov edx, dword ptr [esp + 088h]
fstp st(0)
mov dword ptr [eax + 4], edx
fld dword ptr [esp + 0E8h]
fstp dword ptr [esp + 08Ch]
fld dword ptr [esp + 0F8h]
mov ecx, dword ptr [esp + 08Ch]
fcomp dword ptr ds:[fZero]
mov dword ptr [eax + 8], ecx
fnstsw ax
test ah, 044h
jnp near ptr loc_71baf0
fld dword ptr [esi + 030h]
fsub dword ptr [esp + 0ECh]
fstp dword ptr [esp + 078h]
mov edx, dword ptr [esp + 078h]
fld dword ptr [esi + 034h]
mov dword ptr [esp + 060h], edx
fsub dword ptr [esp + 0F0h]
fstp dword ptr [esp + 07Ch]
fld dword ptr [esi + 038h]
mov eax, dword ptr [esp + 07Ch]
fsub dword ptr [esp + 0F4h]
mov dword ptr [esp + 064h], eax
fstp dword ptr [esp + 080h]
mov ecx, dword ptr [esp + 080h]
mov dword ptr [esp + 068h], ecx
lea ecx, [esp + 060h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 060h]
fmul dword ptr [esp + 0F8h]
fld dword ptr [esp + 064h]
fmul dword ptr [esp + 0F8h]
fld dword ptr [esp + 068h]
fmul dword ptr [esp + 0F8h]
fstp dword ptr [esp + 0A4h]
fxch st(1)
fadd dword ptr [edi]
fstp dword ptr [edi]
fadd dword ptr [edi + 4]
fstp dword ptr [edi + 4]
fld dword ptr [esp + 0A4h]
fadd dword ptr [edi + 8]
fstp dword ptr [edi + 8]
loc_71baf0:
call near ptr _rand
mov edi, eax
call near ptr _rand
and eax, 07Fh
sub eax, 040h
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
and edi, 07Fh
sub edi, 040h
mov dword ptr [esp + 010h], edi
fmul dword ptr ds:[unk_858f44]
fstp dword ptr [esp + 06Ch]
fild dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858f44]
fstp dword ptr [esp + 070h]
call near ptr _rand
mov ecx, dword ptr [esp + 070h]
and eax, 07Fh
sub eax, 040h
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
mov eax, dword ptr [esp + 06Ch]
lea edx, [esi + 054h]
mov dword ptr [edx], eax
fmul dword ptr ds:[unk_858f44]
mov dword ptr [edx + 4], ecx
fstp dword ptr [esp + 074h]
mov eax, dword ptr [esp + 074h]
mov dword ptr [edx + 8], eax
mov eax, ebp
sub eax, 0
je short loc_71bb6d
dec eax
je short loc_71bbdb
dec eax
jne short loc_71bb76
loc_71bb6d:
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 060h], edx
loc_71bb76:
mov eax, dword ptr [esp + 04Ch]
mov cl, byte ptr [esp + 0FCh]
mov edx, dword ptr [esp + 050h]
mov edi, dword ptr [esp + 020h]
mov dword ptr [esi + 064h], eax
mov al, byte ptr [esp + 0108h]
mov byte ptr [esi + 06Eh], cl
mov dword ptr [esi + 068h], edx
mov byte ptr [esi + 06Fh], al
mov byte ptr [esi + 06Dh], 1
loc_71bba0:
inc ebx
cmp ebx, 5
jb near ptr loc_71b823
mov eax, dword ptr [esp + 038h]
inc eax
cmp eax, edi
mov dword ptr [esp + 038h], eax
jb near ptr loc_71b803
mov ebx, dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 03Ch]
loc_71bbc3:
inc ecx
cmp ecx, ebx
mov dword ptr [esp + 03Ch], ecx
jb near ptr loc_71b7d7
pop ebp
loc_71bbd1:
pop edi
pop esi
pop ebx
add esp, 0A4h
ret
loc_71bbdb:
fld dword ptr [esi + 030h]
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
test ecx, ecx
fsub dword ptr [esp + 0ECh]
fld dword ptr [esi + 034h]
fsub dword ptr [esp + 0F0h]
fld dword ptr [esi + 038h]
fsub dword ptr [esp + 0F4h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
fmul dword ptr ds:[unk_858628]
fild dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
jge short loc_71bc2d
fadd dword ptr ds:[unk_858c54]
loc_71bc2d:
faddp st(1), st(0)
call near ptr __ftol2
mov dword ptr [esi + 060h], eax
jmp near ptr loc_71bb76
db 090h,090h,090h,090h
.text ends
end
