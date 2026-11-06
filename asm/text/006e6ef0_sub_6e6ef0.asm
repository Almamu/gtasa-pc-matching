.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CWaterManager__WaveLevel:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CVector9NormaliseEv:near
extern __ftol2:near
extern fZero:byte
extern unk_858c54:byte
extern unk_858c80:byte
extern unk_859000:byte
extern unk_859a44:byte
extern unk_85a778:byte
extern unk_862cd0:byte
extern unk_871ff8:byte
extern unk_871ffc:byte
extern unk_872000:byte
extern unk_872004:byte
extern unk_872008:byte
extern unk_87200c:byte
extern unk_872010:byte
extern unk_872014:byte
extern unk_872018:byte
extern unk_87201c:byte
extern unk_872020:byte
extern unk_8d38c8:byte
extern unk_8d38e8:byte
extern unk_8d3920:byte
extern unk_8d3924:byte
extern unk_bb3e00:byte
extern unk_c228a4:byte
extern unk_c812e0:byte
public sub_6e6ef0
public loc_6e6f01
public loc_6e6f0f
public loc_6e6f69
public loc_6e7025
public loc_6e70cb
public loc_6e716b
public loc_6e71e7
public loc_6e71fe
.text segment byte public use32 'CODE'
sub_6e6ef0:
mov eax, dword ptr [esp + 4]
sub esp, 0Ch
test eax, eax
jge short loc_6e6f01
neg eax
mov dword ptr [esp + 010h], eax
loc_6e6f01:
mov ecx, dword ptr [esp + 014h]
test ecx, ecx
jge short loc_6e6f0f
neg ecx
mov dword ptr [esp + 014h], ecx
loc_6e6f0f:
cdq
sub eax, edx
push esi
mov esi, eax
mov eax, ecx
mov ecx, dword ptr ds:[unk_c228a4]
cdq
sub eax, edx
sar eax, 1
sar esi, 1
and eax, 7
and esi, 7
xor edx, edx
push edi
fld dword ptr [esi*4 + unk_8d38c8]
fmul dword ptr [eax*4 + unk_8d38e8]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub eax, ecx
mov ecx, 01388h
div ecx
fmul dword ptr ds:[CWaterManager__WaveLevel]
fild dword ptr [esp + 018h]
fild dword ptr [esp + 01Ch]
test edx, edx
mov dword ptr [esp + 018h], edx
fild dword ptr [esp + 018h]
jge short loc_6e6f69
fadd dword ptr ds:[unk_858c54]
loc_6e6f69:
fmul dword ptr ds:[unk_872020]
fld st(1)
fadd st(0), st(3)
fmul dword ptr ds:[unk_87201c]
faddp st(1), st(0)
fmul dword ptr ds:[unk_85a778]
fld st(0)
call near ptr __ftol2
mov edi, dword ptr [esp + 028h]
and eax, 0FFh
fld dword ptr [eax*4 + unk_bb3e00]
fmul dword ptr ds:[unk_871ff8]
fmul st(0), st(4)
fmul dword ptr [esp + 020h]
fadd dword ptr [edi]
fstp dword ptr [edi]
fadd dword ptr ds:[unk_859a44]
call near ptr __ftol2
mov esi, dword ptr [esp + 034h]
and eax, 0FFh
fld dword ptr [eax*4 + unk_bb3e00]
mov edx, esi
fmul dword ptr ds:[unk_871ff8]
mov dword ptr [esp + 010h], 03F800000h
fmul st(0), st(3)
fmul dword ptr [esp + 020h]
fmul dword ptr ds:[unk_87201c]
fchs
fst dword ptr [esp + 8]
mov eax, dword ptr [esp + 8]
mov dword ptr [edx], eax
fstp dword ptr [esp + 0Ch]
mov ecx, dword ptr [esp + 0Ch]
mov eax, dword ptr [esp + 010h]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
mov edx, dword ptr ds:[unk_c228a4]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub eax, edx
xor edx, edx
mov ecx, 0DACh
div ecx
test edx, edx
mov dword ptr [esp + 018h], edx
fild dword ptr [esp + 018h]
jge short loc_6e7025
fadd dword ptr ds:[unk_858c54]
loc_6e7025:
fmul dword ptr ds:[unk_872018]
fld st(1)
fmul dword ptr ds:[unk_872014]
faddp st(1), st(0)
fld st(2)
fmul dword ptr ds:[unk_872010]
faddp st(1), st(0)
fmul dword ptr ds:[unk_85a778]
fld st(0)
call near ptr __ftol2
and eax, 0FFh
fld dword ptr [eax*4 + unk_bb3e00]
fmul dword ptr ds:[unk_871ffc]
fmul st(0), st(4)
fmul dword ptr [esp + 024h]
fadd dword ptr [edi]
fstp dword ptr [edi]
fadd dword ptr ds:[unk_859a44]
call near ptr __ftol2
and eax, 0FFh
fld dword ptr [eax*4 + unk_bb3e00]
mov edx, dword ptr [esi + 8]
fmul dword ptr ds:[unk_871ffc]
mov dword ptr [esi + 8], edx
xor edx, edx
fmul st(0), st(3)
fmul dword ptr [esp + 024h]
fmul dword ptr ds:[unk_872010]
fld st(0)
fadd dword ptr [esi]
fstp dword ptr [esi]
fadd dword ptr [esi + 4]
fstp dword ptr [esi + 4]
mov ecx, dword ptr ds:[unk_c228a4]
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub eax, ecx
mov ecx, 0BB8h
div ecx
test edx, edx
mov dword ptr [esp + 018h], edx
fild dword ptr [esp + 018h]
jge short loc_6e70cb
fadd dword ptr ds:[unk_858c54]
loc_6e70cb:
fmul dword ptr ds:[unk_87200c]
fxch st(1)
fmul dword ptr ds:[unk_872008]
faddp st(1), st(0)
fstp st(1)
fmul dword ptr ds:[unk_85a778]
fld st(0)
call near ptr __ftol2
and eax, 0FFh
fld dword ptr [eax*4 + unk_bb3e00]
fmul dword ptr ds:[unk_872000]
fmul st(0), st(2)
fmul dword ptr [esp + 024h]
fadd dword ptr [edi]
fstp dword ptr [edi]
fadd dword ptr ds:[unk_859a44]
call near ptr __ftol2
mov edx, dword ptr [esi + 4]
and eax, 0FFh
fld dword ptr [eax*4 + unk_bb3e00]
mov eax, dword ptr [esi + 8]
fmul dword ptr ds:[unk_872000]
mov ecx, esi
mov dword ptr [esi + 4], edx
fmulp st(1), st(0)
mov dword ptr [esi + 8], eax
fmul dword ptr [esp + 024h]
fmul dword ptr ds:[unk_872008]
fadd dword ptr [esi]
fstp dword ptr [esi]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esi + 8]
fadd dword ptr [esi + 4]
fadd dword ptr [esi]
fmul dword ptr ds:[unk_872004]
fld dword ptr ds:[fZero]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_6e716b
fstp st(0)
fld dword ptr ds:[fZero]
loc_6e716b:
fmul dword ptr ds:[unk_8d3924]
mov ecx, dword ptr [esp + 02Ch]
pop edi
fadd dword ptr ds:[unk_8d3920]
fstp dword ptr [ecx]
mov ecx, dword ptr [esp + 02Ch]
fld dword ptr [esi + 8]
fmul dword ptr ds:[unk_872004]
fld dword ptr [esi + 4]
fmul dword ptr ds:[unk_872004]
faddp st(1), st(0)
fld dword ptr ds:[unk_872004]
fmul dword ptr [esi]
pop esi
faddp st(1), st(0)
fld st(0)
fstp dword ptr [ecx]
fmul dword ptr ds:[unk_859000]
fsub dword ptr ds:[unk_858c80]
fld dword ptr ds:[unk_862cd0]
fcomp st(1)
fnstsw ax
test ah, 5
jnp short loc_6e71e7
fld st(0)
fld dword ptr ds:[fZero]
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 041h
jne short loc_6e71e7
fstp st(0)
fld dword ptr ds:[fZero]
fmul dword ptr ds:[unk_c812e0]
fstp dword ptr [ecx]
add esp, 0Ch
ret
loc_6e71e7:
fld dword ptr ds:[unk_862cd0]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_6e71fe
fstp st(0)
fld dword ptr ds:[unk_862cd0]
loc_6e71fe:
fmul dword ptr ds:[unk_c812e0]
fstp dword ptr [ecx]
add esp, 0Ch
ret
db 090h,090h,090h,090h,090h,090h
.text ends
end
