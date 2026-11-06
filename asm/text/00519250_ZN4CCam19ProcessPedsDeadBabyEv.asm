.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern TheCamera:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN11CWaterLevel20GetWaterLevelNoWavesEfffPfS0_S0_:near
extern _ZN4CPed15GetBonePositionER5RwV3djb:near
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN6CWorld22TestSphereAgainstWorldE7CVectorfP7CEntitybbbbbb:near
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern sub_514030:near
extern unk_858c4c:byte
extern unk_858c54:byte
extern unk_858cc4:byte
extern unk_858cdc:byte
extern unk_858ce8:byte
extern unk_859978:byte
extern unk_8631f0:byte
extern unk_8cc804:byte
extern unk_8cc808:byte
extern unk_8cc80c:byte
extern unk_8cc810:byte
extern unk_8cc814:byte
extern unk_b6f055:byte
extern unk_b6f094:byte
extern unk_b6f980:byte
extern unk_b70050:byte
extern unk_b70054:byte
public _ZN4CCam19ProcessPedsDeadBabyEv
public loc_519278
public loc_51928c
public loc_51928f
public loc_5192b3
public loc_5192d3
public loc_51934d
public loc_51934f
public loc_51938d
public loc_519448
public loc_5194cb
public loc_519509
public loc_519564
public loc_519581
public loc_519585
public loc_5196aa
public loc_5196f7
public loc_5196fb
public loc_5197b8
public loc_5197fb
.text segment byte public use32 'CODE'
_ZN4CCam19ProcessPedsDeadBabyEv:
sub esp, 05Ch
push ebx
push ebp
push esi
push edi
mov edi, ecx
mov ecx, dword ptr ds:[unk_b6f980]
mov al, byte ptr [ecx + 036h]
and al, 7
cmp al, 3
jne short loc_519278
push 1
push 3
lea eax, [esp + 038h]
push eax
call near ptr _ZN4CPed15GetBonePositionER5RwV3djb
jmp short loc_5192b3
loc_519278:
cmp al, 2
jne near ptr loc_5197fb
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_51928c
add eax, 030h
jmp short loc_51928f
loc_51928c:
lea eax, [ecx + 4]
loc_51928f:
mov edx, dword ptr [eax]
mov dword ptr [esp + 030h], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 034h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 038h], eax
call near ptr _ZN7CEntity11GetColModelEv
fld dword ptr [esp + 038h]
fadd dword ptr [eax + 014h]
fstp dword ptr [esp + 038h]
loc_5192b3:
mov al, byte ptr [edi + 0Ah]
test al, al
je near ptr loc_519448
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
fild dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
test eax, eax
jge short loc_5192d3
fadd dword ptr ds:[unk_858c54]
loc_5192d3:
mov ecx, dword ptr [esp + 038h]
fstp dword ptr ds:[unk_b70054]
fld dword ptr ds:[unk_8cc804]
mov ebx, dword ptr [esp + 034h]
fadd dword ptr [esp + 038h]
mov ebp, dword ptr [esp + 030h]
push 0
push 0
mov dword ptr [esp + 028h], ecx
fstp dword ptr [esp + 028h]
lea edx, [esp + 01Ch]
push edx
mov dword ptr ds:[unk_b6f094], eax
mov eax, dword ptr [esp + 02Ch]
push eax
push ebx
push ebp
mov dword ptr ds:[unk_b70050], 0
mov dword ptr [esp + 030h], ebp
mov dword ptr [esp + 034h], ebx
mov dword ptr [esp + 02Ch], 0
call near ptr _ZN11CWaterLevel20GetWaterLevelNoWavesEfffPfS0_S0_
add esp, 018h
test al, al
je short loc_51934f
fld dword ptr [esp + 014h]
fadd dword ptr ds:[unk_858ce8]
fcom dword ptr [esp + 020h]
fnstsw ax
test ah, 041h
jne short loc_51934d
fstp dword ptr [esp + 020h]
jmp short loc_51934f
loc_51934d:
fstp st(0)
loc_51934f:
mov ecx, dword ptr ds:[unk_b6f980]
lea esi, [ecx + 014h]
mov dword ptr [esp + 054h], 0
mov dword ptr [esp + 058h], 0
mov dword ptr [esp + 05Ch], 03F800000h
cmp dword ptr [esi], 0
mov dword ptr [esp + 010h], ecx
jne short loc_51938d
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi]
push ecx
mov ecx, dword ptr [esp + 014h]
add ecx, 4
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_51938d:
mov esi, dword ptr [esi]
lea edx, [esp + 054h]
push edx
add esi, 010h
lea eax, [esp + 064h]
push esi
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 030h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 034h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 038h], eax
add esp, 0Ch
lea ecx, [esp + 024h]
mov dword ptr [esp + 02Ch], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 030h]
fsub dword ptr [esp + 018h]
lea esi, [edi + 0190h]
mov ecx, esi
fstp dword ptr [esp + 048h]
mov edx, dword ptr [esp + 048h]
fld dword ptr [esp + 034h]
mov dword ptr [ecx], edx
fsub dword ptr [esp + 01Ch]
fstp dword ptr [esp + 04Ch]
fld dword ptr [esp + 038h]
mov eax, dword ptr [esp + 04Ch]
fsub dword ptr [esp + 020h]
mov dword ptr [ecx + 4], eax
fstp dword ptr [esp + 050h]
mov edx, dword ptr [esp + 050h]
mov dword ptr [ecx + 8], edx
call near ptr _ZN7CVector9NormaliseEv
push esi
lea eax, [esp + 028h]
push eax
lea ecx, [esp + 068h]
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov esi, dword ptr [eax]
lea ecx, [edi + 01B4h]
mov edx, ecx
mov dword ptr [edx], esi
mov esi, dword ptr [eax + 4]
mov dword ptr [edx + 4], esi
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [edx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
mov byte ptr [edi + 0Ah], 0
jmp near ptr loc_5197b8
loc_519448:
push 1
push 0
push 1
lea ecx, [edi + 019Ch]
mov ebp, dword ptr [ecx]
mov ebx, dword ptr [ecx + 4]
mov edx, dword ptr [ecx + 8]
mov ecx, dword ptr ds:[unk_b6f980]
push 0
push 1
push 1
mov dword ptr [esp + 034h], ebx
fld dword ptr [esp + 034h]
mov dword ptr [esp + 038h], edx
push ecx
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 068h]
fadd dword ptr ds:[unk_858cc4]
push 03E99999Ah
sub esp, 0Ch
mov eax, ebp
mov edx, esp
mov dword ptr [edx], eax
mov dword ptr [esp + 074h], eax
fstp dword ptr [esp + 07Ch]
mov eax, dword ptr [esp + 07Ch]
mov dword ptr [edx + 4], ecx
mov dword ptr [esp + 044h], ebp
mov dword ptr [edx + 8], eax
call near ptr _ZN6CWorld22TestSphereAgainstWorldE7CVectorfP7CEntitybbbbbb
add esp, 02Ch
test eax, eax
jne short loc_5194cb
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_8cc808]
fadd dword ptr [esp + 020h]
fstp dword ptr [esp + 020h]
loc_5194cb:
mov ecx, dword ptr ds:[unk_b6f980]
lea esi, [ecx + 014h]
mov dword ptr [esp + 054h], 0
mov dword ptr [esp + 058h], 0
mov dword ptr [esp + 05Ch], 03F800000h
cmp dword ptr [esi], 0
mov dword ptr [esp + 014h], ecx
jne short loc_519509
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi]
push ecx
mov ecx, dword ptr [esp + 018h]
add ecx, 4
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_519509:
mov esi, dword ptr [esi]
lea edx, [esp + 054h]
push edx
add esi, 010h
lea eax, [esp + 064h]
push esi
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 030h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 034h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 038h], eax
add esp, 0Ch
lea ecx, [esp + 024h]
mov dword ptr [esp + 02Ch], 0
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
sub ecx, dword ptr ds:[unk_b6f094]
test ecx, ecx
mov dword ptr [esp + 014h], ecx
fild dword ptr [esp + 014h]
jge short loc_519564
fadd dword ptr ds:[unk_858c54]
loc_519564:
fstp dword ptr [esp + 010h]
fld dword ptr ds:[unk_858c4c]
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 5
jp short loc_519581
fld dword ptr ds:[unk_858c4c]
jmp short loc_519585
loc_519581:
fld dword ptr [esp + 010h]
loc_519585:
fld dword ptr [esp + 010h]
mov edx, dword ptr [esp + 020h]
fdiv dword ptr ds:[unk_8cc810]
lea ecx, [esp + 048h]
mov dword ptr [esp + 044h], edx
mov dword ptr [esp + 050h], 0
fsin
fxch st(1)
fmul dword ptr ds:[unk_858cdc]
fmulp st(1), st(0)
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_8cc80c]
fld dword ptr [esp + 028h]
fmul dword ptr ds:[unk_8cc80c]
fstp dword ptr [esp + 058h]
fmul st(0), st(1)
fld dword ptr [esp + 058h]
fmul st(0), st(2)
fstp dword ptr [esp + 040h]
fadd dword ptr [esp + 030h]
fstp dword ptr [esp + 03Ch]
fstp st(0)
fld dword ptr [esp + 040h]
fadd dword ptr [esp + 034h]
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 03Ch]
fsub dword ptr [esp + 018h]
fstp dword ptr [esp + 048h]
fld dword ptr [esp + 040h]
fsub dword ptr [esp + 01Ch]
fstp dword ptr [esp + 04Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 048h]
fmul dword ptr ds:[unk_858cc4]
mov eax, dword ptr ds:[unk_b6f980]
fld dword ptr [esp + 04Ch]
push 1
fmul dword ptr ds:[unk_858cc4]
push 0
fld dword ptr [esp + 058h]
push 1
fmul dword ptr ds:[unk_858cc4]
push 0
push 1
push 1
fstp dword ptr [esp + 080h]
fxch st(1)
push eax
fadd dword ptr [esp + 034h]
push 03E99999Ah
sub esp, 0Ch
mov ecx, esp
fstp dword ptr [esp + 080h]
mov edx, dword ptr [esp + 080h]
mov dword ptr [ecx], edx
fadd dword ptr [esp + 048h]
fstp dword ptr [esp + 084h]
fld dword ptr [esp + 094h]
mov eax, dword ptr [esp + 084h]
fadd dword ptr [esp + 04Ch]
mov dword ptr [ecx + 4], eax
fstp dword ptr [esp + 088h]
mov edx, dword ptr [esp + 088h]
mov dword ptr [ecx + 8], edx
call near ptr _ZN6CWorld22TestSphereAgainstWorldE7CVectorfP7CEntitybbbbbb
add esp, 02Ch
test eax, eax
jne short loc_5196aa
mov eax, dword ptr [esp + 044h]
mov ebp, dword ptr [esp + 03Ch]
mov ebx, dword ptr [esp + 040h]
mov dword ptr [esp + 020h], eax
loc_5196aa:
fld dword ptr ds:[unk_8631f0]
lea esi, [edi + 0190h]
fcomp dword ptr [esp + 010h]
mov dword ptr [esp + 054h], 0
mov edx, dword ptr [esp + 054h]
mov ecx, esi
mov dword ptr [ecx], edx
mov dword ptr [esp + 058h], 0
mov eax, dword ptr [esp + 058h]
mov dword ptr [ecx + 4], eax
fnstsw ax
mov dword ptr [esp + 05Ch], 0BF800000h
test ah, 5
mov edx, dword ptr [esp + 05Ch]
mov dword ptr [ecx + 8], edx
jp short loc_5196f7
fld dword ptr ds:[unk_8631f0]
jmp short loc_5196fb
loc_5196f7:
fld dword ptr [esp + 010h]
loc_5196fb:
fld dword ptr [esp + 024h]
mov ecx, esi
fmul dword ptr ds:[unk_8cc814]
fld dword ptr [esp + 028h]
fmul dword ptr ds:[unk_8cc814]
fstp dword ptr [esp + 058h]
fld dword ptr ds:[unk_8cc814]
fmul dword ptr [esp + 02Ch]
fstp dword ptr [esp + 05Ch]
fxch st(1)
fmul dword ptr ds:[unk_859978]
fstp dword ptr [esp + 014h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 058h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 05Ch]
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 068h]
fld dword ptr [esp + 010h]
fdiv dword ptr ds:[unk_8cc810]
fcos
fstp dword ptr [esp + 014h]
fxch st(1)
fmul dword ptr [esp + 014h]
fstp dword ptr [esp + 054h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 068h]
fmul dword ptr [esp + 014h]
fld dword ptr [esp + 054h]
fadd dword ptr [esi]
fstp dword ptr [esi]
fxch st(1)
fadd dword ptr [esi + 4]
fstp dword ptr [esi + 4]
fadd dword ptr [esi + 8]
fstp dword ptr [esi + 8]
call near ptr _ZN7CVector9NormaliseEv
push esi
lea eax, [esp + 028h]
push eax
lea ecx, [esp + 068h]
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov esi, dword ptr [eax]
lea ecx, [edi + 01B4h]
mov edx, ecx
mov dword ptr [edx], esi
mov esi, dword ptr [eax + 4]
mov dword ptr [edx + 4], esi
mov eax, dword ptr [eax + 8]
add esp, 0Ch
mov dword ptr [edx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
loc_5197b8:
mov ecx, dword ptr [esp + 020h]
lea eax, [edi + 019Ch]
mov edx, eax
mov dword ptr [edx], ebp
mov dword ptr [edx + 4], ebx
mov dword ptr [edx + 8], ecx
mov dword ptr [esp + 05Ch], ecx
mov ecx, dword ptr [edi + 0B4h]
push ecx
push eax
lea edx, [esp + 038h]
push edx
lea eax, [esp + 060h]
push eax
mov ecx, offset TheCamera
mov dword ptr [esp + 064h], ebp
mov dword ptr [esp + 068h], ebx
call near ptr sub_514030
mov byte ptr ds:[unk_b6f055], 0
loc_5197fb:
pop edi
pop esi
pop ebp
pop ebx
add esp, 05Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
