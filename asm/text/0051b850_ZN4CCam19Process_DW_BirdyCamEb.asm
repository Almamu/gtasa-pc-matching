.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z11bIsLampPosti:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN11CHandShaker5ResetEv:near
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld13pIgnoreEntityE:byte
extern _ZN6CWorld18FindObjectsInRangeERK7CVectorfbPssPP7CEntitybbbbb:near
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern _ZmlRK7CMatrixRK7CVector:near
extern _eh_handler_51b850:near
extern _rand:near
extern dummy_404350:near
extern fOne:byte
extern gHandShaker:byte
extern sub_50dd70:near
extern sub_517130:near
extern sub_517400:near
extern unk_858b8c:byte
extern unk_858c20:byte
extern unk_858c7c:byte
extern unk_859070:byte
extern unk_8595ec:byte
extern unk_859ef8:byte
extern unk_85a994:byte
extern unk_8cc488:byte
extern unk_8ccb9c:byte
extern unk_8ccba0:byte
extern unk_8ccba4:byte
extern unk_8ccbb0:byte
extern unk_8ccd5c:byte
extern unk_8ccd60:byte
extern unk_8ccd64:byte
extern unk_8ccd68:byte
extern unk_8ccd6c:byte
extern unk_8ccd70:byte
extern unk_8ccd74:byte
extern unk_b6ec72:byte
extern unk_b6f059:byte
extern unk_b7007c:byte
extern unk_b70080:byte
extern unk_b70084:byte
extern unk_b70088:byte
extern unk_b7008c:byte
extern unk_b70090:byte
extern unk_b70094:byte
extern unk_b70098:byte
extern vector_constructor_403D60:near
public _ZN4CCam19Process_DW_BirdyCamEb
public loc_51b930
public loc_51b94a
public loc_51b96e
public loc_51baf0
public loc_51bb05
public loc_51bb1d
public loc_51bb53
public loc_51bb5d
public loc_51bb70
public loc_51bb85
public loc_51bb9d
public loc_51bbdb
public loc_51bbe5
public loc_51bc00
public loc_51bc21
public loc_51bc3b
public loc_51bc9f
public loc_51bdb0
public loc_51bdd1
public loc_51bdeb
public loc_51be4f
public loc_51bf61
public loc_51bf6f
public loc_51bf8f
public loc_51bf9c
public loc_51c168
public loc_51c16a
public loc_51c1e8
public loc_51c1ef
public loc_51c1f1
public loc_51c20c
public loc_51c222
.text segment byte public use32 'CODE'
_ZN4CCam19Process_DW_BirdyCamEb:
push -1
push offset _eh_handler_51b850
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 08F0h
push ebx
push ebp
push esi
push edi
mov edi, ecx
mov byte ptr ds:[unk_b6f059], 0
mov eax, dword ptr [edi + 021Ch]
xor ebx, ebx
cmp eax, ebx
mov dword ptr [esp + 0A8h], edi
je near ptr loc_51c1ef
mov al, byte ptr [eax + 036h]
and al, 7
cmp al, 2
jne near ptr loc_51c1ef
lea ecx, [esp + 0C0h]
push ecx
lea edx, [esp + 020h]
push edx
lea eax, [esp + 08Ch]
push eax
lea ecx, [esp + 08Ch]
push ecx
lea edx, [esp + 078h]
push edx
lea eax, [esp + 044h]
push eax
lea ecx, [esp + 0A8h]
push ecx
lea edx, [esp + 040h]
push edx
lea eax, [esp + 094h]
push eax
lea ecx, [esp + 068h]
push ecx
lea edx, [esp + 078h]
push edx
lea eax, [esp + 0D8h]
push eax
mov ecx, edi
call near ptr sub_517130
test byte ptr ds:[unk_b70098], 1
mov esi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esp + 01Ch], esi
jne short loc_51b930
or dword ptr ds:[unk_b70098], 1
push offset dummy_404350
push 2
push 0Ch
push offset unk_b70080
mov dword ptr [esp + 0918h], ebx
call near ptr vector_constructor_403D60
mov dword ptr [esp + 0908h], 0FFFFFFFFh
loc_51b930:
test byte ptr ds:[unk_b70098], 2
mov eax, dword ptr ds:[unk_8ccd74]
jne short loc_51b94a
or dword ptr ds:[unk_b70098], 2
mov dword ptr ds:[unk_b7007c], eax
loc_51b94a:
mov edx, dword ptr ds:[unk_8cc488]
mov ecx, 03Ah
cmp edx, ecx
jne short loc_51b96e
mov edx, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
mov ebp, dword ptr ds:[unk_8ccb9c]
dec edx
cmp ebp, edx
jae near ptr loc_51bf9c
loc_51b96e:
mov dword ptr ds:[unk_8cc488], ecx
mov ecx, dword ptr ds:[unk_8ccbb0]
add ecx, esi
mov dword ptr ds:[unk_8ccba4], ecx
mov ecx, offset gHandShaker
mov byte ptr ds:[unk_b6ec72], 0
mov dword ptr ds:[unk_8ccba0], esi
mov dword ptr ds:[unk_b7007c], eax
call near ptr _ZN11CHandShaker5ResetEv
fld dword ptr [esp + 030h]
fmul dword ptr ds:[unk_8ccd70]
mov ecx, dword ptr ds:[unk_8ccd70]
fld dword ptr [esp + 034h]
push 1
fmul dword ptr ds:[unk_8ccd70]
push 1
fld dword ptr [esp + 040h]
push ebx
fmul dword ptr ds:[unk_8ccd70]
push ebx
push ebx
lea edx, [esp + 0114h]
fstp dword ptr [esp + 084h]
fxch st(1)
push edx
fmul dword ptr ds:[unk_8ccd6c]
push 07Fh
lea eax, [esp + 03Ch]
push eax
fstp dword ptr [esp + 0B0h]
push 1
push ecx
fmul dword ptr ds:[unk_8ccd6c]
lea edx, [esp + 0B8h]
fld dword ptr [esp + 098h]
push edx
fmul dword ptr ds:[unk_8ccd6c]
fld dword ptr [esp + 0BCh]
fadd dword ptr [esp + 070h]
fstp dword ptr [esp + 0BCh]
fld dword ptr [esp + 074h]
fadd st(0), st(2)
fstp dword ptr [esp + 0C0h]
fld dword ptr [esp + 078h]
fadd st(0), st(1)
fstp dword ptr [esp + 0C4h]
fstp st(0)
fstp st(0)
call near ptr _ZN6CWorld18FindObjectsInRangeERK7CVectorfbPssPP7CEntitybbbbb
fld dword ptr [esp + 05Ch]
fmul dword ptr ds:[unk_8ccd68]
fld dword ptr [esp + 060h]
fmul dword ptr ds:[unk_8ccd68]
fld dword ptr [esp + 064h]
fmul dword ptr ds:[unk_8ccd68]
fstp dword ptr [esp + 064h]
fxch st(1)
fmul dword ptr ds:[unk_8ccd64]
fstp dword ptr [esp + 0B0h]
fmul dword ptr ds:[unk_8ccd64]
fld dword ptr [esp + 064h]
fmul dword ptr ds:[unk_8ccd64]
fld dword ptr [esp + 070h]
fsub dword ptr [esp + 0B0h]
fstp dword ptr [esp + 094h]
fld dword ptr [esp + 074h]
fsub st(0), st(2)
fstp dword ptr [esp + 098h]
fld dword ptr [esp + 078h]
fsub st(0), st(1)
mov edx, dword ptr ds:[unk_8ccd68]
push 1
push 1
push ebx
push ebx
push ebx
lea eax, [esp + 0340h]
push eax
push 07Fh
lea ecx, [esp + 088h]
push ecx
fstp dword ptr [esp + 0BCh]
push 1
push edx
fstp st(0)
lea eax, [esp + 0BCh]
fstp st(0)
push eax
call near ptr _ZN6CWorld18FindObjectsInRangeERK7CVectorfbPssPP7CEntitybbbbb
add esp, 058h
xor ebp, ebp
xor edi, edi
cmp word ptr [esp + 020h], bx
jle short loc_51bb5d
nop
loc_51baf0:
mov esi, dword ptr [esp + edi*4 + 0100h]
mov eax, dword ptr [esi + 01Ch]
test al, 4
jne short loc_51bb05
test eax, 040000h
je short loc_51bb53
loc_51bb05:
cmp dword ptr [esi + 014h], ebx
jne short loc_51bb1d
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_51bb1d:
mov edx, dword ptr [esi + 014h]
fld dword ptr [edx + 028h]
fcomp dword ptr ds:[unk_858c20]
fnstsw ax
test ah, 041h
jne short loc_51bb53
mov esi, dword ptr [esp + edi*4 + 0100h]
movsx eax, word ptr [esi + 022h]
push eax
call near ptr _Z11bIsLampPosti
add esp, 4
test al, al
je short loc_51bb53
movsx ecx, bp
mov dword ptr [esp + ecx*4 + 0500h], esi
inc ebp
loc_51bb53:
movsx edx, word ptr [esp + 020h]
inc edi
cmp edi, edx
jl short loc_51baf0
loc_51bb5d:
xor edi, edi
cmp word ptr [esp + 040h], bx
mov dword ptr [esp + 054h], ebx
jle short loc_51bbe5
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_51bb70:
mov esi, dword ptr [esp + edi*4 + 0300h]
mov eax, dword ptr [esi + 01Ch]
test al, 4
jne short loc_51bb85
test eax, 040000h
je short loc_51bbdb
loc_51bb85:
cmp dword ptr [esi + 014h], ebx
jne short loc_51bb9d
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_51bb9d:
mov ecx, dword ptr [esi + 014h]
fld dword ptr [ecx + 028h]
fcomp dword ptr ds:[unk_858c20]
fnstsw ax
test ah, 041h
jne short loc_51bbdb
mov esi, dword ptr [esp + edi*4 + 0300h]
movsx edx, word ptr [esi + 022h]
push edx
call near ptr _Z11bIsLampPosti
add esp, 4
test al, al
je short loc_51bbdb
mov eax, dword ptr [esp + 054h]
movsx ecx, ax
inc eax
mov dword ptr [esp + ecx*4 + 0700h], esi
mov dword ptr [esp + 054h], eax
loc_51bbdb:
movsx edx, word ptr [esp + 040h]
inc edi
cmp edi, edx
jl short loc_51bb70
loc_51bbe5:
movsx ecx, bp
xor eax, eax
xor bl, bl
test ecx, ecx
mov dword ptr [esp + 03Ch], eax
mov dword ptr [esp + 080h], ecx
jle near ptr loc_51c1e8
nop
loc_51bc00:
test bl, bl
jne near ptr loc_51bf8f
mov esi, dword ptr [esp + eax*4 + 0500h]
mov eax, dword ptr [esi + 01Ch]
test al, 4
jne short loc_51bc21
test eax, 040000h
je near ptr loc_51bf6f
loc_51bc21:
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_51bc3b
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov eax, dword ptr [esi + 014h]
push eax
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_51bc3b:
mov ecx, dword ptr [esi + 014h]
fld dword ptr [ecx + 028h]
fcomp dword ptr ds:[unk_858c20]
fnstsw ax
test ah, 041h
jne near ptr loc_51bf6f
movsx edx, word ptr [esi + 022h]
push edx
call near ptr _Z11bIsLampPosti
add esp, 4
test al, al
je near ptr loc_51bf6f
mov ecx, esi
call near ptr _ZN7CEntity11GetColModelEv
add eax, 0Ch
mov ecx, dword ptr [eax]
mov dword ptr [esp + 010h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 014h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 018h], eax
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_51bc9f
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_51bc9f:
mov eax, dword ptr [esi + 014h]
lea edx, [esp + 010h]
push edx
push eax
lea eax, [esp + 08Ch]
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 01Ch], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 020h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov ecx, esi
mov dword ptr [esp + 018h], eax
call near ptr _ZN7CEntity11GetColModelEv
mov ecx, esi
mov edi, eax
call near ptr _ZN7CEntity11GetColModelEv
fld dword ptr [eax + 8]
fmul dword ptr ds:[unk_858b8c]
fsubr dword ptr [edi + 014h]
fstp dword ptr [esp + 050h]
call near ptr _rand
mov dword ptr [esp + 064h], eax
fild dword ptr [esp + 064h]
fmul dword ptr ds:[unk_858c7c]
fld dword ptr [esp + 050h]
fsub dword ptr ds:[fOne]
fmul st(0), st(1)
fadd dword ptr ds:[fOne]
fsubr dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
fstp st(0)
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 044h]
fstp dword ptr [esp + 030h]
mov ecx, dword ptr [esp + 030h]
fld dword ptr [esp + 014h]
mov dword ptr [esp + 024h], ecx
fsub dword ptr [esp + 048h]
lea ecx, [esp + 024h]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 018h]
mov edx, dword ptr [esp + 034h]
fsub dword ptr [esp + 04Ch]
mov dword ptr [esp + 028h], edx
fstp dword ptr [esp + 038h]
mov eax, dword ptr [esp + 038h]
mov dword ptr [esp + 02Ch], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 044h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 048h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 04Ch]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 02Ch]
fld qword ptr ds:[unk_859ef8]
fabs
fcomp dword ptr ds:[unk_8ccd60]
fnstsw ax
test ah, 5
jp near ptr loc_51bf6f
movsx eax, word ptr [esp + 054h]
mov ebp, dword ptr [esp + 03Ch]
cmp ebp, eax
jge near ptr loc_51bf6f
mov edi, edi
loc_51bdb0:
test bl, bl
jne near ptr loc_51bf6f
mov esi, dword ptr [esp + ebp*4 + 0700h]
mov eax, dword ptr [esi + 01Ch]
test al, 4
jne short loc_51bdd1
test eax, 040000h
je near ptr loc_51bf61
loc_51bdd1:
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_51bdeb
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_51bdeb:
mov edx, dword ptr [esi + 014h]
fld dword ptr [edx + 028h]
fcomp dword ptr ds:[unk_858c20]
fnstsw ax
test ah, 041h
jne near ptr loc_51bf61
movsx eax, word ptr [esi + 022h]
push eax
call near ptr _Z11bIsLampPosti
add esp, 4
test al, al
je near ptr loc_51bf61
mov ecx, esi
call near ptr _ZN7CEntity11GetColModelEv
add eax, 0Ch
mov ecx, dword ptr [eax]
mov dword ptr [esp + 058h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 05Ch], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 060h], eax
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_51be4f
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_51be4f:
mov eax, dword ptr [esi + 014h]
lea edx, [esp + 058h]
push edx
push eax
lea eax, [esp + 0BCh]
push eax
call near ptr _ZmlRK7CMatrixRK7CVector
mov ecx, dword ptr [eax]
mov dword ptr [esp + 064h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 068h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov ecx, esi
mov dword ptr [esp + 060h], eax
call near ptr _ZN7CEntity11GetColModelEv
mov ecx, esi
mov edi, eax
call near ptr _ZN7CEntity11GetColModelEv
fld dword ptr [eax + 8]
fmul dword ptr ds:[unk_858b8c]
fsubr dword ptr [edi + 014h]
fstp dword ptr [esp + 064h]
call near ptr _rand
mov dword ptr [esp + 050h], eax
fild dword ptr [esp + 050h]
push 1
push 1
fmul dword ptr ds:[unk_858c7c]
push 0
fld dword ptr [esp + 070h]
push 0
fsub dword ptr ds:[fOne]
push 0
push 0
push 1
fmul st(0), st(1)
lea ecx, [esp + 074h]
push ecx
fadd dword ptr ds:[fOne]
lea edx, [esp + 030h]
push edx
fsubr dword ptr [esp + 084h]
fstp dword ptr [esp + 084h]
fstp st(0)
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je short loc_51bf61
push 1
push 1
push 0
push 0
push 0
push 0
push 1
lea eax, [esp + 040h]
push eax
lea ecx, [esp + 078h]
push ecx
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je short loc_51bf61
mov eax, dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [esp + 018h]
mov dword ptr [esp + 074h], eax
mov dword ptr [esp + 078h], ecx
mov dword ptr [esp + 07Ch], edx
mov dword ptr ds:[unk_b70080], eax
mov eax, dword ptr [esp + 05Ch]
mov dword ptr ds:[unk_b70084], ecx
mov ecx, dword ptr [esp + 060h]
mov dword ptr ds:[unk_b70088], edx
mov edx, dword ptr [esp + 058h]
mov dword ptr ds:[unk_b7008c], edx
mov dword ptr ds:[unk_b70090], eax
mov dword ptr ds:[unk_b70094], ecx
mov bl, 1
loc_51bf61:
movsx eax, word ptr [esp + 054h]
inc ebp
cmp ebp, eax
jl near ptr loc_51bdb0
loc_51bf6f:
mov eax, dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 080h]
inc eax
cmp eax, ecx
mov dword ptr [esp + 03Ch], eax
jl near ptr loc_51bc00
test bl, bl
je near ptr loc_51c1e8
loc_51bf8f:
mov edi, dword ptr [esp + 0A8h]
mov esi, dword ptr [esp + 01Ch]
xor ebx, ebx
loc_51bf9c:
mov eax, dword ptr ds:[unk_8ccba0]
mov edx, dword ptr ds:[unk_8ccba4]
sub esi, eax
sub edx, eax
mov dword ptr [esp + 01Ch], esi
fild dword ptr [esp + 01Ch]
mov dword ptr [esp + 01Ch], edx
mov ecx, dword ptr ds:[unk_b70090]
fidiv dword ptr [esp + 01Ch]
mov eax, dword ptr ds:[unk_b7008c]
mov edx, dword ptr ds:[unk_b70094]
mov dword ptr [esp + 014h], ecx
mov ecx, dword ptr ds:[unk_b70084]
mov dword ptr [esp + 010h], eax
mov eax, dword ptr ds:[unk_b70080]
mov dword ptr [esp + 018h], edx
mov edx, dword ptr ds:[unk_b70088]
mov dword ptr [esp + 028h], ecx
lea ecx, [esp + 09Ch]
mov dword ptr [esp + 024h], eax
mov dword ptr [esp + 02Ch], edx
fstp dword ptr [esp + 03Ch]
fld dword ptr ds:[unk_b7008c]
fsub dword ptr ds:[unk_b70080]
fstp dword ptr [esp + 09Ch]
fld dword ptr ds:[unk_b70090]
fsub dword ptr ds:[unk_b70084]
fstp dword ptr [esp + 0A0h]
fld dword ptr ds:[unk_b70094]
fsub dword ptr ds:[unk_b70088]
fstp dword ptr [esp + 0A4h]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 09Ch]
fmul dword ptr ds:[unk_8ccd5c]
mov al, byte ptr ds:[unk_b6ec72]
test al, al
fst dword ptr [esp + 084h]
fld dword ptr [esp + 0A0h]
fmul dword ptr ds:[unk_8ccd5c]
fld st(0)
fld dword ptr [esp + 0A4h]
fmul dword ptr ds:[unk_8ccd5c]
fst dword ptr [esp + 01Ch]
fld dword ptr [esp + 010h]
fsub dword ptr [esp + 084h]
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fsub st(0), st(2)
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 018h]
fsub st(0), st(1)
fstp dword ptr [esp + 018h]
fstp st(0)
fstp st(0)
fxch st(1)
fstp dword ptr [esp + 084h]
fld dword ptr [esp + 01Ch]
fld dword ptr [esp + 084h]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 068h]
fxch st(1)
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 06Ch]
db 0DCh,0C0h ; fadd st(0), st(0)
fld dword ptr [esp + 068h]
fadd dword ptr [esp + 024h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 06Ch]
fadd dword ptr [esp + 028h]
fstp dword ptr [esp + 028h]
fadd dword ptr [esp + 02Ch]
jne near ptr loc_51c168
fld dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_85a994]
fsubr dword ptr ds:[unk_859070]
fmul dword ptr ds:[unk_8595ec]
fsin
fld dword ptr ds:[fOne]
fadd st(0), st(1)
fmul dword ptr ds:[unk_858b8c]
fld dword ptr [esp + 024h]
fsub dword ptr [esp + 010h]
fmul st(0), st(1)
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 028h]
mov eax, dword ptr [esp + 030h]
fsub dword ptr [esp + 014h]
mov dword ptr [esp + 074h], eax
fmul st(0), st(1)
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 034h]
mov ecx, dword ptr [esp + 034h]
fstp st(0)
mov dword ptr [esp + 078h], ecx
fadd dword ptr ds:[fOne]
fmul dword ptr ds:[unk_858b8c]
fxch st(1)
fsub dword ptr [esp + 018h]
fmulp st(1), st(0)
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 038h]
mov edx, dword ptr [esp + 038h]
mov dword ptr [esp + 07Ch], edx
jmp short loc_51c16a
loc_51c168:
fstp st(0)
loc_51c16a:
mov eax, dword ptr [esp + 03Ch]
push ebx
push eax
lea ecx, [esp + 04Ch]
push ecx
lea edx, [esp + 080h]
push edx
push 016h
mov ecx, edi
call near ptr sub_517400
test al, al
jne short loc_51c1e8
mov eax, dword ptr [esp + 0ACh]
push ebx
push ebx
push ebx
push ebx
push ebx
push ebx
push 1
push 1
lea ecx, [esp + 0D0h]
push ecx
lea edx, [esp + 0F8h]
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], eax
push edx
lea eax, [esp + 09Ch]
push eax
lea ecx, [esp + 070h]
push ecx
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
neg al
sbb al, al
inc al
mov byte ptr [esp + 020h], al
mov eax, dword ptr ds:[unk_b7007c]
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], ebx
jne short loc_51c20c
mov edx, eax
dec eax
test edx, edx
mov dword ptr ds:[unk_b7007c], eax
jne short loc_51c222
loc_51c1e8:
mov byte ptr ds:[unk_b6ec72], 1
loc_51c1ef:
xor al, al
loc_51c1f1:
mov ecx, dword ptr [esp + 0900h]
pop edi
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 08FCh
ret 4
loc_51c20c:
mov ecx, eax
inc eax
mov dword ptr ds:[unk_b7007c], eax
mov eax, dword ptr ds:[unk_8ccd74]
cmp ecx, eax
jle short loc_51c222
mov dword ptr ds:[unk_b7007c], eax
loc_51c222:
push ebx
push 03E99999Ah
push 0428C0000h
push ebx
lea edx, [esp + 054h]
push edx
lea eax, [esp + 088h]
push eax
mov ecx, edi
call near ptr sub_50dd70
mov al, 1
jmp short loc_51c1f1
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
