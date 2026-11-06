.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld13pIgnoreEntityE:byte
extern _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern _rand:near
extern fMinusOne:byte
extern fOne:byte
extern sub_50dd70:near
extern sub_517130:near
extern sub_517400:near
extern unk_8595ec:byte
extern unk_859e2c:byte
extern unk_8cc488:byte
extern unk_8ccb9c:byte
extern unk_8ccba0:byte
extern unk_8ccba4:byte
extern unk_8ccbc4:byte
extern unk_8ccdc0:byte
extern unk_8ccdc4:byte
extern unk_8ccdc8:byte
extern unk_8ccdcc:byte
extern unk_8ccdd0:byte
extern unk_8ccdd4:byte
extern unk_8ccdd8:byte
extern unk_8ccddc:byte
extern unk_b6ec77:byte
extern unk_b6f059:byte
extern unk_b700c4:byte
extern unk_b700c8:byte
extern unk_b700cc:byte
extern unk_b700d0:byte
public _ZN4CCam20Process_DW_PlaneCam2Eb
public loc_51ccf5
public loc_51cd7c
public loc_51cda4
public loc_51cdba
public loc_51d069
public loc_51d06f
public loc_51d080
public loc_51d087
public loc_51d096
public loc_51d0a7
.text segment byte public use32 'CODE'
_ZN4CCam20Process_DW_PlaneCam2Eb:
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
je near ptr loc_51d087
mov al, byte ptr [eax + 036h]
and al, 7
cmp al, 2
jne near ptr loc_51d087
lea ecx, [esp + 090h]
push ecx
lea edx, [esp + 060h]
push edx
lea eax, [esp + 08Ch]
push eax
lea ecx, [esp + 07Ch]
push ecx
lea edx, [esp + 088h]
push edx
lea eax, [esp + 058h]
push eax
lea ecx, [esp + 050h]
push ecx
lea edx, [esp + 07Ch]
push edx
lea eax, [esp + 034h]
push eax
lea ecx, [esp + 074h]
push ecx
lea edx, [esp + 094h]
push edx
lea eax, [esp + 03Ch]
push eax
mov ecx, ebp
call near ptr sub_517130
fld dword ptr [esp + 058h]
fcomp dword ptr ds:[unk_8ccddc]
mov esi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esp + 05Ch], esi
fnstsw ax
test ah, 5
jnp near ptr loc_51d080
mov ecx, dword ptr ds:[unk_8cc488]
mov edi, dword ptr [esp + 010h]
mov eax, 03Fh
cmp ecx, eax
jne short loc_51ccf5
mov ecx, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
mov edx, dword ptr ds:[unk_8ccb9c]
dec ecx
cmp edx, ecx
jae near ptr loc_51cdba
loc_51ccf5:
mov edx, dword ptr ds:[unk_8ccbc4]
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
lea eax, [esp + 08Ch]
push eax
lea ecx, [esp + 0C8h]
mov dword ptr ds:[unk_8ccba4], edx
push ecx
lea edx, [esp + 03Ch]
push edx
lea eax, [esp + 07Ch]
push eax
mov byte ptr ds:[unk_b6ec77], bl
mov dword ptr ds:[unk_8ccba0], esi
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], edi
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
add esp, 030h
db 03Ah,0C3h ; cmp al, bl
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], ebx
jne near ptr loc_51d080
mov dword ptr ds:[unk_b700d0], 03F800000h
call near ptr _rand
cmp eax, 03FFFh
jge short loc_51cd7c
fld dword ptr ds:[unk_b700d0]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr ds:[unk_b700d0]
loc_51cd7c:
mov dword ptr ds:[unk_b700cc], 03F800000h
call near ptr _rand
cmp eax, 03FFFh
jge short loc_51cda4
fld dword ptr ds:[unk_b700cc]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr ds:[unk_b700cc]
loc_51cda4:
call near ptr _rand
cmp eax, 03FFFh
jge short loc_51cdba
mov dword ptr ds:[unk_8ccdd8], 0BF800000h
loc_51cdba:
mov eax, dword ptr ds:[unk_8ccba0]
mov ecx, dword ptr ds:[unk_8ccba4]
sub esi, eax
sub ecx, eax
mov dword ptr [esp + 010h], esi
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], ecx
mov ecx, dword ptr [esp + 04Ch]
fidiv dword ptr [esp + 010h]
mov edx, dword ptr [esp + 044h]
mov eax, dword ptr [esp + 048h]
mov dword ptr [esp + 028h], ecx
mov ecx, dword ptr [esp + 040h]
mov dword ptr [esp + 020h], edx
mov edx, dword ptr [esp + 038h]
mov dword ptr [esp + 024h], eax
mov eax, dword ptr [esp + 03Ch]
mov dword ptr [esp + 034h], ecx
lea ecx, [esp + 020h]
mov dword ptr [esp + 02Ch], edx
mov dword ptr [esp + 030h], eax
fstp dword ptr [esp + 010h]
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 02Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 010h]
fld dword ptr [esp + 02Ch]
fmul st(0), st(1)
fld dword ptr [esp + 030h]
fmul st(0), st(2)
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 034h]
fmul st(0), st(2)
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 010h]
db 0DCh,0C0h ; fadd st(0), st(0)
fsubr dword ptr ds:[fOne]
fld dword ptr [esp + 020h]
fmul st(0), st(1)
fld dword ptr [esp + 024h]
fmul st(0), st(2)
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fmul st(0), st(2)
fstp dword ptr [esp + 028h]
fmul dword ptr ds:[unk_b700cc]
fstp dword ptr [esp + 020h]
fstp st(0)
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_b700cc]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fmul dword ptr ds:[unk_b700cc]
fstp dword ptr [esp + 028h]
fmul dword ptr ds:[unk_8ccdd8]
fstp dword ptr [esp + 02Ch]
fstp st(0)
fld dword ptr [esp + 030h]
fmul dword ptr ds:[unk_8ccdd8]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 034h]
fmul dword ptr ds:[unk_8ccdd8]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_8ccdd4]
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_8ccdd4]
fld dword ptr [esp + 028h]
fmul dword ptr ds:[unk_8ccdd4]
fstp dword ptr [esp + 040h]
fxch st(1)
fadd dword ptr [esp + 050h]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 054h]
fadd st(0), st(1)
fstp dword ptr [esp + 048h]
fstp st(0)
mov edx, dword ptr [esp + 044h]
fld dword ptr [esp + 040h]
mov eax, dword ptr [esp + 048h]
fadd dword ptr [esp + 058h]
mov dword ptr [esp + 014h], edx
mov dword ptr [esp + 018h], eax
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 02Ch]
mov ecx, dword ptr [esp + 04Ch]
fmul dword ptr ds:[unk_8ccdd0]
mov dword ptr [esp + 01Ch], ecx
fld dword ptr [esp + 030h]
fmul dword ptr ds:[unk_8ccdd0]
fld dword ptr [esp + 034h]
fmul dword ptr ds:[unk_8ccdd0]
fstp dword ptr [esp + 040h]
fxch st(1)
fadd dword ptr [esp + 044h]
fstp dword ptr [esp + 014h]
fadd dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fadd dword ptr [esp + 040h]
fld dword ptr [esp + 060h]
fmul dword ptr ds:[unk_8ccdcc]
fld dword ptr [esp + 064h]
fmul dword ptr ds:[unk_8ccdcc]
fld dword ptr [esp + 068h]
fmul dword ptr ds:[unk_8ccdcc]
fstp dword ptr [esp + 040h]
fxch st(1)
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 014h]
fadd st(0), st(2)
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 040h]
fadd st(0), st(1)
fstp st(2)
fstp st(0)
fild dword ptr ds:[unk_8ccba0]
fild dword ptr [esp + 05Ch]
fsub st(0), st(1)
fild dword ptr ds:[unk_8ccba4]
fsub st(0), st(2)
fdivp st(1), st(0)
fild dword ptr ds:[unk_8ccdc8]
fmulp st(1), st(0)
fmul dword ptr ds:[unk_859e2c]
fmul dword ptr ds:[unk_8595ec]
fsin
fstp st(1)
fld dword ptr [esp + 060h]
fmul dword ptr ds:[unk_8ccdc4]
fld dword ptr [esp + 064h]
fmul dword ptr ds:[unk_8ccdc4]
fld dword ptr [esp + 068h]
fmul dword ptr ds:[unk_8ccdc4]
fstp dword ptr [esp + 068h]
fxch st(1)
fmul st(0), st(2)
fstp dword ptr [esp + 038h]
fmul st(0), st(1)
fld dword ptr [esp + 068h]
fmul st(0), st(2)
fstp dword ptr [esp + 040h]
push ebx
fld dword ptr [esp + 03Ch]
push ebx
fadd dword ptr [esp + 01Ch]
push ebx
push ebx
push ebx
fstp dword ptr [esp + 028h]
push ebx
push 1
fadd dword ptr [esp + 034h]
push 1
lea edx, [esp + 094h]
push edx
fstp dword ptr [esp + 03Ch]
lea eax, [esp + 0F4h]
push eax
fstp st(0)
lea ecx, [esp + 03Ch]
fld dword ptr [esp + 068h]
push ecx
fadd st(0), st(1)
lea edx, [esp + 07Ch]
push edx
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], edi
fstp dword ptr [esp + 04Ch]
fstp st(0)
call near ptr _ZN6CWorld18ProcessLineOfSightERK7CVectorS2_R9CColPointRP7CEntitybbbbbbbb
mov cl, byte ptr ds:[unk_b700c8]
mov edx, dword ptr ds:[unk_8ccdc0]
add esp, 030h
neg al
sbb al, al
inc al
test cl, 1
mov dword ptr ds:[_ZN6CWorld13pIgnoreEntityE], ebx
jne short loc_51d069
or dword ptr ds:[unk_b700c8], 1
mov ecx, edx
jmp short loc_51d06f
loc_51d069:
mov ecx, dword ptr ds:[unk_b700c4]
loc_51d06f:
db 03Ah,0C3h ; cmp al, bl
mov eax, ecx
jne short loc_51d096
dec ecx
test eax, eax
mov dword ptr ds:[unk_b700c4], ecx
jne short loc_51d0a7
loc_51d080:
mov byte ptr ds:[unk_b6ec77], 1
loc_51d087:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 0ECh
ret 4
loc_51d096:
inc ecx
cmp eax, edx
mov dword ptr ds:[unk_b700c4], ecx
jle short loc_51d0a7
mov dword ptr ds:[unk_b700c4], edx
loc_51d0a7:
mov ecx, dword ptr [esp + 010h]
push ebx
push ecx
lea edx, [esp + 058h]
push edx
lea eax, [esp + 020h]
push eax
push 01Bh
mov ecx, ebp
call near ptr sub_517400
test al, al
jne short loc_51d080
push 03F800000h
push 040A00000h
push 0428C0000h
push ebx
lea ecx, [esp + 060h]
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
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
