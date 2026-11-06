.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ?birdsInfo:byte
extern _ZN11CWaterLevel20GetWaterLevelNoWavesEfffPfS0_S0_:near
extern _ZN5CGame8currAreaE:byte
extern _ZN6CBirds13NumberOfBirdsE:byte
extern _ZN6CBirds19CreateNumberOfBirdsE7CVectorS0_iib:near
extern _ZN6CBirds6aBirdsE:byte
extern _ZN6CClock18ms_nGameClockHoursE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CWeather13WeatherRegionE:byte
extern _rand:near
extern fOne:byte
extern fZero:byte
extern random:near
extern randomf:near
extern unk_858b38:byte
extern unk_858b8c:byte
extern unk_858b90:byte
extern unk_858c80:byte
extern unk_858ca4:byte
extern unk_858f44:byte
extern unk_859000:byte
extern unk_859aa0:byte
extern unk_859c44:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b6f10c:byte
extern unk_b6f9ac:byte
extern unk_b6f9b0:byte
extern unk_b6f9b4:byte
extern unk_c6a8b4:byte
extern unk_c6a8c4:byte
extern unk_c6a8e4:byte
extern unk_c6aa5c:byte
public _ZN6CBirds6UpdateEv
public loc_712345
public loc_71234a
public loc_7123cf
public loc_7123f1
public loc_712426
public loc_71242d
public loc_712446
public loc_71245d
public loc_71249f
public loc_7124dd
public loc_712523
public loc_712584
public loc_712632
public loc_712695
public loc_7126a0
public loc_7126fd
public loc_71273f
public loc_7127f3
.text segment byte public use32 'CODE'
_ZN6CBirds6UpdateEv:
mov eax, dword ptr ds:[unk_b6f03c]
sub esp, 054h
test eax, eax
push ebx
push ebp
push esi
push edi
je short loc_712345
add eax, 030h
jmp short loc_71234a
loc_712345:
mov eax, offset unk_b6f02c
loc_71234a:
mov ecx, dword ptr [eax]
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 030h], eax
mov eax, dword ptr ds:[_ZN5CGame8currAreaE]
test eax, eax
mov dword ptr [esp + 028h], ecx
mov dword ptr [esp + 02Ch], edx
jne near ptr loc_712632
mov ecx, dword ptr ds:[_ZN6CBirds13NumberOfBirdsE]
cmp ecx, 6
jge near ptr loc_712632
mov al, byte ptr ds:[_ZN6CClock18ms_nGameClockHoursE]
cmp al, 016h
jae near ptr loc_712632
cmp al, 5
jbe near ptr loc_712632
mov edx, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
and edx, 01FFh
cmp edx, 6
jne near ptr loc_712632
mov eax, 7
sub eax, ecx
push eax
push 1
call near ptr random
fld dword ptr ds:[unk_b6f10c]
fcomp dword ptr ds:[unk_858ca4]
mov esi, eax
add esp, 8
fnstsw ax
test ah, 5
jp short loc_7123cf
xor ebx, ebx
jmp short loc_7123f1
loc_7123cf:
cmp word ptr ds:[_ZN8CWeather13WeatherRegionE], 4
jne short loc_712426
mov edx, dword ptr ds:[_ZN6CBirds13NumberOfBirdsE]
mov eax, 3
sub eax, edx
cmp esi, eax
mov ebx, 1
jl short loc_7123f1
mov esi, eax
loc_7123f1:
test esi, esi
jle near ptr loc_712632
call near ptr _rand
call near ptr _rand
mov eax, ebx
sub eax, 0
je short loc_712446
dec eax
je short loc_71242d
push 041200000h
push 040000000h
call near ptr randomf
mov dword ptr [esp + 018h], 042200000h
jmp short loc_71245d
loc_712426:
mov ebx, 2
jmp short loc_7123f1
loc_71242d:
push 041C80000h
push 041700000h
call near ptr randomf
mov dword ptr [esp + 018h], 042A00000h
jmp short loc_71245d
loc_712446:
push 041500000h
push 040800000h
call near ptr randomf
mov dword ptr [esp + 018h], 042340000h
loc_71245d:
fadd dword ptr [esp + 038h]
add esp, 8
fst dword ptr [esp + 014h]
fcomp dword ptr ds:[unk_858c80]
fnstsw ax
test ah, 041h
jne near ptr loc_712632
call near ptr _rand
test al, 1
je short loc_71249f
call near ptr _rand
and eax, 0FFh
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_859c44]
jmp near ptr loc_712523
loc_71249f:
mov ecx, dword ptr ds:[unk_b6f9ac]
mov eax, dword ptr ds:[unk_b6f9b4]
mov edx, dword ptr ds:[unk_b6f9b0]
mov dword ptr [esp + 034h], ecx
fld dword ptr [esp + 034h]
fcomp dword ptr ds:[fZero]
mov dword ptr [esp + 03Ch], eax
mov dword ptr [esp + 038h], edx
mov dword ptr [esp + 03Ch], 0
fnstsw ax
test ah, 044h
jp short loc_7124dd
mov dword ptr [esp + 034h], 03C23D70Ah
loc_7124dd:
lea ecx, [esp + 034h]
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esp + 038h]
mov edx, dword ptr [esp + 034h]
mov dword ptr [esp + 020h], ecx
mov dword ptr [esp + 01Ch], edx
call near ptr _rand
and eax, 0FFh
sub eax, 080h
mov dword ptr [esp + 018h], eax
fild dword ptr [esp + 018h]
fmul dword ptr ds:[unk_859aa0]
fld dword ptr [esp + 01Ch]
fld dword ptr [esp + 020h]
fpatan
fxch st(1)
fxch st(1)
faddp st(1), st(0)
loc_712523:
fld st(0)
mov eax, dword ptr [esp + 014h]
fsin
push 0
push 0
lea ecx, [esp + 02Ch]
push ecx
mov edx, eax
push edx
mov dword ptr [esp + 064h], eax
fmul dword ptr [esp + 020h]
fadd dword ptr [esp + 038h]
fstp dword ptr [esp + 05Ch]
mov ebp, dword ptr [esp + 05Ch]
fcos
fmul dword ptr [esp + 020h]
fadd dword ptr [esp + 03Ch]
fstp dword ptr [esp + 060h]
mov edi, dword ptr [esp + 060h]
push edi
push ebp
call near ptr _ZN11CWaterLevel20GetWaterLevelNoWavesEfffPfS0_S0_
add esp, 018h
test al, al
je short loc_712584
fld dword ptr [esp + 024h]
fadd dword ptr ds:[unk_858b90]
fcomp dword ptr [esp + 014h]
fnstsw ax
test ah, 5
jp near ptr loc_712632
loc_712584:
mov ecx, dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 030h]
mov eax, dword ptr [esp + 028h]
mov dword ptr [esp + 038h], ecx
mov ecx, dword ptr ds:[unk_b6f9b0]
mov dword ptr [esp + 03Ch], edx
mov edx, dword ptr ds:[unk_b6f9b4]
mov dword ptr [esp + 034h], eax
mov eax, dword ptr ds:[unk_b6f9ac]
mov dword ptr [esp + 044h], ecx
mov dword ptr [esp + 048h], edx
lea ecx, [esp + 040h]
mov dword ptr [esp + 040h], eax
mov dword ptr [esp + 048h], 0
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 040h]
fmul dword ptr ds:[unk_859000]
mov eax, dword ptr [esp + 014h]
fld dword ptr [esp + 044h]
push 1
fmul dword ptr ds:[unk_859000]
push ebx
fxch st(1)
push esi
fadd dword ptr [esp + 034h]
mov dword ptr [esp + 048h], eax
sub esp, 0Ch
mov ecx, esp
fstp dword ptr [esp + 04Ch]
mov edx, dword ptr [esp + 04Ch]
fld dword ptr [esp + 050h]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 054h]
fadd st(0), st(1)
sub esp, 0Ch
fstp dword ptr [esp + 05Ch]
mov eax, dword ptr [esp + 05Ch]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
fstp st(0)
mov ecx, dword ptr [esp + 078h]
mov eax, esp
mov dword ptr [eax], ebp
mov dword ptr [eax + 4], edi
mov dword ptr [eax + 8], ecx
call near ptr _ZN6CBirds19CreateNumberOfBirdsE7CVectorS0_iib
add esp, 024h
loc_712632:
mov eax, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
xor edx, edx
mov ecx, 6
div ecx
imul edx, edx, 044h
cmp byte ptr [edx + _ZN6CBirds6aBirdsE], 1
jne short loc_712695
fld dword ptr [edx + unk_c6a8b4]
fsub dword ptr [esp + 02Ch]
fld dword ptr [edx + ?birdsInfo]
fsub dword ptr [esp + 028h]
fld dword ptr [edx + unk_c6a8e4]
fld st(1)
fmul st(0), st(2)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fld st(1)
fmul st(0), st(2)
fcompp
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 5
fstp st(0)
jp short loc_712695
mov eax, dword ptr ds:[_ZN6CBirds13NumberOfBirdsE]
dec eax
mov byte ptr [edx + _ZN6CBirds6aBirdsE], 0
mov dword ptr ds:[_ZN6CBirds13NumberOfBirdsE], eax
loc_712695:
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov ecx, offset unk_c6a8c4
loc_7126a0:
cmp byte ptr [ecx + 02Bh], 1
jne near ptr loc_7127f3
movzx eax, byte ptr [ecx + 024h]
dec eax
jne near ptr loc_7127f3
cmp edx, dword ptr [ecx + 014h]
jbe near ptr loc_7127f3
mov al, byte ptr [ecx + 02Ch]
test al, al
je short loc_7126fd
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr ds:[unk_858f44]
fld dword ptr [ecx + 4]
fld dword ptr [ecx + 8]
fld st(2)
fsin
fxch st(3)
fcos
fld st(0)
fmul st(0), st(3)
fld st(4)
fmul st(0), st(3)
faddp st(1), st(0)
fstp dword ptr [ecx + 4]
fmul st(0), st(1)
fxch st(3)
fmul st(0), st(2)
fsubp st(3), st(0)
fxch st(2)
fstp dword ptr [ecx + 8]
fstp st(1)
fstp st(0)
loc_7126fd:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
lea eax, [ecx + 4]
fmul dword ptr ds:[unk_858b38]
mov esi, dword ptr [eax]
fld dword ptr ds:[unk_858b8c]
mov dword ptr [esp + 034h], esi
mov esi, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
fmul st(0), st(1)
fld dword ptr ds:[fOne]
mov dword ptr [esp + 03Ch], eax
mov dword ptr [esp + 038h], esi
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_71273f
fstp st(0)
fld dword ptr ds:[fOne]
loc_71273f:
fld dword ptr [esp + 034h]
lea eax, [ecx - 8]
fmul st(0), st(1)
mov esi, eax
fld dword ptr [esp + 038h]
fmul st(0), st(2)
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 03Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 030h]
fld dword ptr ds:[fOne]
fsub st(0), st(2)
fld st(0)
fmul dword ptr [eax]
fstp dword ptr [esp + 04Ch]
fld st(0)
fmul dword ptr [ecx - 4]
fstp dword ptr [esp + 050h]
fmul dword ptr [ecx]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 04Ch]
fadd st(0), st(1)
fstp dword ptr [esp + 040h]
mov edi, dword ptr [esp + 040h]
mov dword ptr [esi], edi
fstp st(0)
fstp st(0)
fld dword ptr [esp + 050h]
fadd dword ptr [esp + 02Ch]
fstp dword ptr [esp + 044h]
fld dword ptr [esp + 054h]
mov edi, dword ptr [esp + 044h]
fadd dword ptr [esp + 030h]
mov dword ptr [esi + 4], edi
fstp dword ptr [esp + 048h]
mov edi, dword ptr [esp + 048h]
fld st(0)
mov dword ptr [esi + 8], edi
fmul dword ptr [eax]
fld st(1)
fmul dword ptr [ecx - 4]
fstp dword ptr [esp + 05Ch]
fxch st(1)
fmul dword ptr [ecx]
fstp dword ptr [esp + 060h]
fadd dword ptr [ecx - 014h]
fstp dword ptr [ecx - 014h]
fld dword ptr [esp + 05Ch]
fadd dword ptr [ecx - 010h]
fstp dword ptr [ecx - 010h]
fld dword ptr [esp + 060h]
fadd dword ptr [ecx - 0Ch]
fstp dword ptr [ecx - 0Ch]
fld dword ptr [esp + 034h]
fld dword ptr [esp + 038h]
fpatan
fstp dword ptr [ecx + 010h]
loc_7127f3:
add ecx, 044h
cmp ecx, offset unk_c6aa5c
jl near ptr loc_7126a0
pop edi
pop esi
pop ebp
pop ebx
add esp, 054h
ret
db 090h,090h,090h,090h,090h,090h
.text ends
end
