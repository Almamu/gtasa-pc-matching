.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern TheCamera:byte
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld13pIgnoreEntityE:byte
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern _rand:near
extern fMinusOne:byte
extern sub_50dd70:near
extern sub_516b00:near
extern sub_517130:near
extern sub_517400:near
extern unk_858b8c:byte
extern unk_8595ec:byte
extern unk_859e2c:byte
extern unk_8cc488:byte
extern unk_8ccb9c:byte
extern unk_8ccba0:byte
extern unk_8ccba4:byte
extern unk_8ccbc0:byte
extern unk_8ccd98:byte
extern unk_8ccd9c:byte
extern unk_8ccda0:byte
extern unk_8ccda4:byte
extern unk_8ccda8:byte
extern unk_8ccdac:byte
extern unk_8ccdb0:byte
extern unk_8ccdb4:byte
extern unk_8ccdb8:byte
extern unk_8ccdbc:byte
extern unk_b6ec76:byte
extern unk_b6f059:byte
extern unk_b700b8:byte
extern unk_b700bc:byte
extern unk_b700c0:byte
public _ZN4CCam20Process_DW_PlaneCam1Eb
public loc_51c838
public loc_51c83f
public loc_51c84e
public loc_51c8d4
public loc_51c8ea
public loc_51cbac
public loc_51cbb2
public loc_51cbc8
public loc_51cbd9
.text segment byte public use32 'CODE'
_ZN4CCam20Process_DW_PlaneCam1Eb:
sub esp, 0ECh
push ebx
push ebp
xor ebx, ebx
mov ebp, ecx
mov byte ptr ds:[unk_b6f059], bl
mov eax, dword ptr [ebp + 021Ch]
cmp eax, ebx
push esi
push edi
je near ptr loc_51c83f
mov al, byte ptr [eax + 036h]
and al, 7
cmp al, 2
jne near ptr loc_51c83f
lea ecx, [esp + 090h]
push ecx
lea edx, [esp + 064h]
push edx
lea eax, [esp + 080h]
push eax
lea ecx, [esp + 044h]
push ecx
lea edx, [esp + 094h]
push edx
lea eax, [esp + 040h]
push eax
lea ecx, [esp + 038h]
push ecx
lea edx, [esp + 064h]
push edx
lea eax, [esp + 034h]
push eax
lea ecx, [esp + 078h]
push ecx
lea edx, [esp + 098h]
push edx
lea eax, [esp + 03Ch]
push eax
mov ecx, ebp
call near ptr sub_517130
fld dword ptr [esp + 05Ch]
fcomp dword ptr ds:[unk_8ccdbc]
mov esi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esp + 060h], esi
fnstsw ax
test ah, 5
jnp short loc_51c838
mov ecx, dword ptr ds:[unk_8cc488]
mov edi, dword ptr [esp + 010h]
mov eax, 03Eh
cmp ecx, eax
jne short loc_51c84e
mov ecx, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
mov edx, dword ptr ds:[unk_8ccb9c]
dec ecx
cmp edx, ecx
jb short loc_51c84e
mov ecx, offset TheCamera
call near ptr sub_516b00
fcomp dword ptr ds:[unk_8ccdb8]
fnstsw ax
test ah, 5
jp near ptr loc_51c8ea
loc_51c838:
mov byte ptr ds:[unk_b6ec76], 1
loc_51c83f:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 0ECh
ret 4
loc_51c84e:
mov edx, dword ptr ds:[unk_8ccbc0]
push ebx
push ebx
push ebx
push ebx
push ebx
push ebx
push 1
mov dword ptr ds:[unk_8cc488], eax
push 1
add edx, esi
lea eax, [esp + 090h]
push eax
lea ecx, [esp + 0C8h]
mov dword ptr ds:[unk_8ccba4], edx
push ecx
lea edx, [esp + 03Ch]
push edx
lea eax, [esp + 080h]
push eax
mov byte ptr ds:[unk_b6ec76], bl
mov dword ptr ds:[unk_8ccba0], esi
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], edi
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
db 03Ah,0C3h ; cmp al, bl
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], ebx
jne short loc_51c838
mov dword ptr ds:[unk_b700c0], 03F800000h
call near ptr _rand
cmp eax, 03FFFh
jge short loc_51c8d4
fld dword ptr ds:[unk_b700c0]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr ds:[unk_b700c0]
loc_51c8d4:
call near ptr _rand
cmp eax, 03FFFh
jge short loc_51c8ea
mov dword ptr ds:[unk_8ccdb4], 0BF800000h
loc_51c8ea:
mov eax, dword ptr ds:[unk_8ccba0]
mov ecx, dword ptr ds:[unk_8ccba4]
sub esi, eax
sub ecx, eax
mov dword ptr [esp + 010h], esi
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], ecx
mov ecx, dword ptr [esp + 034h]
fidiv dword ptr [esp + 010h]
mov edx, dword ptr [esp + 02Ch]
mov eax, dword ptr [esp + 030h]
mov dword ptr [esp + 06Ch], ecx
mov ecx, dword ptr [esp + 028h]
mov dword ptr [esp + 064h], edx
mov edx, dword ptr [esp + 020h]
mov dword ptr [esp + 068h], eax
mov eax, dword ptr [esp + 024h]
mov dword ptr [esp + 044h], ecx
lea ecx, [esp + 064h]
mov dword ptr [esp + 03Ch], edx
mov dword ptr [esp + 040h], eax
fstp dword ptr [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 03Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_8ccdb4]
fstp dword ptr [esp + 03Ch]
fld dword ptr [esp + 040h]
fmul dword ptr ds:[unk_8ccdb4]
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 044h]
fmul dword ptr ds:[unk_8ccdb4]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 064h]
fmul dword ptr ds:[unk_8ccdb0]
fld dword ptr [esp + 068h]
fmul dword ptr ds:[unk_8ccdb0]
fld dword ptr [esp + 06Ch]
fmul dword ptr ds:[unk_8ccdb0]
fstp dword ptr [esp + 028h]
fxch st(1)
fadd dword ptr [esp + 054h]
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
fld dword ptr [esp + 058h]
mov dword ptr [esp + 014h], edx
fadd st(0), st(1)
fstp dword ptr [esp + 030h]
mov eax, dword ptr [esp + 030h]
fstp st(0)
mov dword ptr [esp + 018h], eax
fld dword ptr [esp + 028h]
fadd dword ptr [esp + 05Ch]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 034h]
fmul dword ptr ds:[unk_8ccdac]
mov dword ptr [esp + 01Ch], ecx
fld dword ptr [esp + 040h]
fmul dword ptr ds:[unk_8ccdac]
fld dword ptr [esp + 044h]
fmul dword ptr ds:[unk_8ccdac]
fstp dword ptr [esp + 028h]
fxch st(1)
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 014h]
fadd dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fadd dword ptr [esp + 028h]
fld dword ptr [esp + 048h]
fmul dword ptr ds:[unk_8ccda8]
fld dword ptr [esp + 04Ch]
fmul dword ptr ds:[unk_8ccda8]
fld dword ptr [esp + 050h]
fmul dword ptr ds:[unk_8ccda8]
fstp dword ptr [esp + 028h]
fxch st(1)
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fadd st(0), st(2)
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 028h]
fadd st(0), st(1)
fstp st(2)
fstp st(0)
fld dword ptr [esp + 048h]
fmul dword ptr ds:[unk_8ccda4]
fld dword ptr [esp + 04Ch]
fmul dword ptr ds:[unk_8ccda4]
fld dword ptr [esp + 050h]
fmul dword ptr ds:[unk_8ccda4]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 010h]
fsub dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 038h]
fxch st(1)
fmul dword ptr [esp + 038h]
fstp dword ptr [esp + 02Ch]
fmul dword ptr [esp + 038h]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 038h]
fld dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_b700c0]
fstp dword ptr [esp + 020h]
fxch st(1)
fmul dword ptr ds:[unk_b700c0]
fstp dword ptr [esp + 024h]
fmul dword ptr ds:[unk_b700c0]
fld dword ptr [esp + 020h]
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 024h]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 018h]
faddp st(1), st(0)
fild dword ptr ds:[unk_8ccba0]
fild dword ptr [esp + 060h]
fsub st(0), st(1)
fild dword ptr ds:[unk_8ccba4]
fsub st(0), st(2)
fdivp st(1), st(0)
fild dword ptr ds:[unk_8ccda0]
fmulp st(1), st(0)
fmul dword ptr ds:[unk_859e2c]
fmul dword ptr ds:[unk_8595ec]
fsin
fstp st(1)
fld dword ptr [esp + 048h]
fmul dword ptr ds:[unk_8ccd9c]
fld dword ptr [esp + 04Ch]
fmul dword ptr ds:[unk_8ccd9c]
fld dword ptr [esp + 050h]
fmul dword ptr ds:[unk_8ccd9c]
fstp dword ptr [esp + 034h]
fxch st(1)
fmul st(0), st(2)
fstp dword ptr [esp + 020h]
push ebx
push ebx
fmul st(0), st(1)
push ebx
fld dword ptr [esp + 040h]
push ebx
fmul st(0), st(2)
push ebx
push ebx
push 1
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 03Ch]
push 1
fadd dword ptr [esp + 034h]
lea edx, [esp + 094h]
push edx
lea eax, [esp + 0F4h]
fstp dword ptr [esp + 038h]
push eax
lea ecx, [esp + 03Ch]
fadd dword ptr [esp + 040h]
push ecx
lea edx, [esp + 080h]
push edx
fstp dword ptr [esp + 048h]
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], edi
fstp st(0)
fld dword ptr [esp + 058h]
fadd st(0), st(1)
fstp dword ptr [esp + 04Ch]
fstp st(0)
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
mov cl, byte ptr ds:[unk_b700bc]
mov edx, dword ptr ds:[unk_8ccd98]
add esp, 030h
neg al
sbb al, al
inc al
test cl, 1
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], ebx
jne short loc_51cbac
or dword ptr ds:[unk_b700bc], 1
mov ecx, edx
jmp short loc_51cbb2
loc_51cbac:
mov ecx, dword ptr ds:[unk_b700b8]
loc_51cbb2:
db 03Ah,0C3h ; cmp al, bl
mov eax, ecx
jne short loc_51cbc8
dec ecx
test eax, eax
mov dword ptr ds:[unk_b700b8], ecx
jne short loc_51cbd9
jmp near ptr loc_51c838
loc_51cbc8:
inc ecx
cmp eax, edx
mov dword ptr ds:[unk_b700b8], ecx
jle short loc_51cbd9
mov dword ptr ds:[unk_b700b8], edx
loc_51cbd9:
mov ecx, dword ptr [esp + 010h]
push ebx
push ecx
lea edx, [esp + 05Ch]
push edx
lea eax, [esp + 020h]
push eax
push 01Ah
mov ecx, ebp
call near ptr sub_517400
test al, al
jne near ptr loc_51c838
push 03F800000h
push 040A00000h
push 0428C0000h
push ebx
lea ecx, [esp + 064h]
push ecx
lea edx, [esp + 028h]
push edx
mov ecx, ebp
call near ptr sub_50dd70
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 0ECh
ret 4
db 090h,090h,090h,090h,090h,090h
.text ends
end
