.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AudioEngine:byte
extern CAudio__playEventAudioAtObject:near
extern _ZNK10CPlaceable10GetHeadingEv:near
extern _Pi:byte
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN6CTimer12ms_fTimeStepE:byte
extern _ZN6CWorld15SnookerTableMaxE:byte
extern _ZN6CWorld15SnookerTableMinE:byte
extern _ZN9CPhysical13ApplyFrictionEfR9CColPoint:near
extern _twoPi:byte
extern fMinusOne:byte
extern fZero:byte
extern sub_541f40:near
extern sub_542dd0:near
extern sub_542e20:near
extern unk_858b8c:byte
extern unk_858c14:byte
extern unk_858c4c:byte
extern unk_858cdc:byte
extern unk_859948:byte
extern unk_863b60:byte
extern unk_863b64:byte
extern unk_863b6c:byte
extern unk_8cd7e4:byte
extern unk_8cd7e8:byte
extern unk_8cdef8:byte
extern unk_8cdf04:byte
extern unk_8cdf08:byte
public _ZN9CPhysical10ApplySpeedEv
public loc_547c2e
public loc_547c6b
public loc_547c8e
public loc_547c98
public loc_547ccb
public loc_547cee
public loc_547cf8
public loc_547d1e
public loc_547d87
public loc_547e0d
public loc_547e46
public loc_547e48
public loc_547e61
public loc_547e83
public loc_547e90
public loc_547ece
public loc_547f54
public loc_547f7f
public loc_547f81
public loc_547f8c
public loc_547fab
public loc_547fae
public loc_547fb6
public loc_54800e
public loc_548011
public loc_5480ad
public loc_5480ae
public loc_5480d7
public loc_5480dd
public loc_5480e2
public loc_548123
public loc_54812a
public loc_54814b
public loc_54816a
public loc_54816e
public loc_5481b3
public loc_5481b5
public loc_5481f2
public loc_5481f4
public loc_548246
public loc_548290
public loc_5482a9
public loc_5482d4
public loc_5482ed
.text segment byte public use32 'CODE'
_ZN9CPhysical10ApplySpeedEv:
sub esp, 060h
mov eax, dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
push esi
mov esi, ecx
mov dword ptr [esp + 8], eax
mov eax, dword ptr [esi + 040h]
test al, al
jns near ptr loc_5480e2
test al, 2
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
mov ecx, dword ptr [esi + 014h]
je near ptr loc_547c2e
fmul dword ptr [esi + 04Ch]
fadd dword ptr [ecx + 038h]
fcomp dword ptr ds:[unk_8cdf08]
fnstsw ax
test ah, 5
jp near ptr loc_5480ae
mov edx, dword ptr ds:[unk_8cdf08]
mov dword ptr [ecx + 038h], edx
mov dword ptr [esp + 014h], 0
mov ecx, dword ptr [esp + 014h]
lea eax, [esi + 044h]
mov dword ptr [eax], ecx
mov dword ptr [esp + 018h], 0
mov edx, dword ptr [esp + 018h]
mov dword ptr [eax + 4], edx
mov dword ptr [esp + 01Ch], 0
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [eax + 8], ecx
mov dword ptr [esp + 014h], 0
mov eax, dword ptr [esp + 014h]
lea edx, [esi + 050h]
mov dword ptr [edx], eax
mov dword ptr [esp + 018h], 0
mov ecx, dword ptr [esp + 018h]
mov dword ptr [esp + 01Ch], 0
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
jmp near ptr loc_5480ae
loc_547c2e:
fmul dword ptr [esi + 044h]
mov dword ptr [esp + 0Ch], 0447A0000h
mov dword ptr [esp + 4], 0447A0000h
fadd dword ptr [ecx + 030h]
fcom dword ptr ds:[_ZN6CWorld15SnookerTableMaxE]
fnstsw ax
test ah, 041h
jne short loc_547c6b
fld dword ptr [esi + 044h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_547c6b
fstp st(0)
fld dword ptr ds:[_ZN6CWorld15SnookerTableMaxE]
jmp short loc_547c8e
loc_547c6b:
fcomp dword ptr ds:[_ZN6CWorld15SnookerTableMinE]
fnstsw ax
test ah, 5
jp short loc_547c98
fld dword ptr [esi + 044h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_547c98
fld dword ptr ds:[_ZN6CWorld15SnookerTableMinE]
loc_547c8e:
fsub dword ptr [ecx + 030h]
fdiv dword ptr [esi + 044h]
fstp dword ptr [esp + 0Ch]
loc_547c98:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [esi + 048h]
fadd dword ptr [ecx + 034h]
fcom dword ptr ds:[unk_8cdef8]
fnstsw ax
test ah, 041h
jne short loc_547ccb
fld dword ptr [esi + 048h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_547ccb
fstp st(0)
fld dword ptr ds:[unk_8cdef8]
jmp short loc_547cee
loc_547ccb:
fcomp dword ptr ds:[unk_8cdf04]
fnstsw ax
test ah, 5
jp short loc_547cf8
fld dword ptr [esi + 048h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_547cf8
fld dword ptr ds:[unk_8cdf04]
loc_547cee:
fsub dword ptr [ecx + 034h]
fdiv dword ptr [esi + 048h]
fstp dword ptr [esp + 4]
loc_547cf8:
fld dword ptr ds:[unk_8cdef8]
push ebx
fsub dword ptr ds:[unk_8cdf04]
mov bl, 1
fld dword ptr ds:[_ZN6CWorld15SnookerTableMaxE]
fsub dword ptr ds:[_ZN6CWorld15SnookerTableMinE]
fcompp
fnstsw ax
test ah, 5
jp short loc_547d1e
xor bl, bl
loc_547d1e:
fld dword ptr [esp + 010h]
mov dword ptr [esp + 018h], 0
fcomp dword ptr [esp + 8]
mov dword ptr [esp + 01Ch], 0
mov dword ptr [esp + 020h], 0
fnstsw ax
test ah, 5
jp near ptr loc_547e90
fld dword ptr [esp + 010h]
fcomp dword ptr ds:[unk_858c4c]
fnstsw ax
test ah, 5
jp near ptr loc_547e90
fld dword ptr [esi + 044h]
mov dword ptr [esp + 018h], 0BF800000h
fabs
fstp dword ptr [esp + 014h]
fld dword ptr [esi + 044h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_547d87
mov dword ptr [esp + 018h], 03F800000h
loc_547d87:
mov ecx, dword ptr [esp + 010h]
push ecx
call near ptr sub_541f40
add esp, 4
mov ecx, esi
call near ptr sub_542dd0
call near ptr sub_542e20
fld dword ptr ds:[unk_8cdef8]
fsub dword ptr ds:[unk_863b64]
mov ecx, dword ptr [esi + 014h]
fcomp dword ptr [ecx + 034h]
fnstsw ax
test ah, 5
jnp short loc_547e0d
fld dword ptr ds:[unk_863b64]
fadd dword ptr ds:[unk_8cdf04]
fcomp dword ptr [ecx + 034h]
fnstsw ax
test ah, 041h
je short loc_547e0d
test bl, bl
jne short loc_547e48
fld dword ptr ds:[unk_8cdf04]
fadd dword ptr ds:[unk_8cdef8]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr ds:[unk_863b64]
fsubr st(0), st(1)
fcomp dword ptr [ecx + 034h]
fnstsw ax
test ah, 5
jp short loc_547e46
fld dword ptr ds:[unk_863b64]
fadd st(0), st(1)
fld dword ptr [ecx + 034h]
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_547e48
loc_547e0d:
fld dword ptr [esp + 0Ch]
mov eax, dword ptr [esi + 040h]
fmul dword ptr [esi + 044h]
or eax, 2
mov dword ptr [esi + 040h], eax
fcom dword ptr ds:[unk_863b6c]
fnstsw ax
test ah, 041h
jne short loc_547e61
fstp st(0)
fld dword ptr ds:[unk_863b6c]
fdiv dword ptr [esp + 0Ch]
fstp dword ptr [esi + 044h]
fld dword ptr [esp + 0Ch]
fsub dword ptr [esp + 010h]
jmp near ptr loc_547fb6
loc_547e46:
fstp st(0)
loc_547e48:
fld dword ptr [esi + 044h]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esi + 044h]
fld dword ptr [esp + 0Ch]
fsub dword ptr [esp + 010h]
jmp near ptr loc_547fb6
loc_547e61:
fld dword ptr ds:[unk_863b6c]
fchs
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_547e83
fld dword ptr ds:[unk_863b6c]
fdiv dword ptr [esp + 0Ch]
fchs
fstp dword ptr [esi + 044h]
loc_547e83:
fld dword ptr [esp + 0Ch]
fsub dword ptr [esp + 010h]
jmp near ptr loc_547fb6
loc_547e90:
fld dword ptr [esp + 8]
fcomp dword ptr ds:[unk_858c4c]
fnstsw ax
test ah, 5
jp near ptr loc_5480ad
fld dword ptr [esi + 048h]
mov dword ptr [esp + 01Ch], 0BF800000h
fabs
fstp dword ptr [esp + 014h]
fld dword ptr [esi + 048h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
je short loc_547ece
mov dword ptr [esp + 01Ch], 03F800000h
loc_547ece:
mov edx, dword ptr [esp + 8]
push edx
call near ptr sub_541f40
add esp, 4
mov ecx, esi
call near ptr sub_542dd0
call near ptr sub_542e20
fld dword ptr ds:[_ZN6CWorld15SnookerTableMaxE]
fsub dword ptr ds:[unk_863b64]
mov ecx, dword ptr [esi + 014h]
fcomp dword ptr [ecx + 030h]
fnstsw ax
test ah, 5
jnp short loc_547f54
fld dword ptr ds:[unk_863b64]
fadd dword ptr ds:[_ZN6CWorld15SnookerTableMinE]
fcomp dword ptr [ecx + 030h]
fnstsw ax
test ah, 041h
je short loc_547f54
test bl, bl
je short loc_547f81
fld dword ptr ds:[_ZN6CWorld15SnookerTableMinE]
fadd dword ptr ds:[_ZN6CWorld15SnookerTableMaxE]
fmul dword ptr ds:[unk_858b8c]
fld dword ptr ds:[unk_863b64]
fsubr st(0), st(1)
fcomp dword ptr [ecx + 030h]
fnstsw ax
test ah, 5
jp short loc_547f7f
fld dword ptr ds:[unk_863b64]
fadd st(0), st(1)
fld dword ptr [ecx + 030h]
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jp short loc_547f81
loc_547f54:
fld dword ptr [esp + 0Ch]
mov eax, dword ptr [esi + 040h]
fmul dword ptr [esi + 048h]
or eax, 2
mov dword ptr [esi + 040h], eax
fcom dword ptr ds:[unk_863b6c]
fnstsw ax
test ah, 041h
jne short loc_547f8c
fstp st(0)
fld dword ptr ds:[unk_863b6c]
fdiv dword ptr [esp + 0Ch]
jmp short loc_547fab
loc_547f7f:
fstp st(0)
loc_547f81:
fld dword ptr [esi + 048h]
fmul dword ptr ds:[fMinusOne]
jmp short loc_547fab
loc_547f8c:
fld dword ptr ds:[unk_863b6c]
fchs
fxch st(1)
fcompp
fnstsw ax
test ah, 5
jp short loc_547fae
fld dword ptr ds:[unk_863b6c]
fdiv dword ptr [esp + 0Ch]
fchs
loc_547fab:
fstp dword ptr [esi + 048h]
loc_547fae:
fld dword ptr [esp + 0Ch]
fsub dword ptr [esp + 8]
loc_547fb6:
push ecx
fstp dword ptr [esp]
call near ptr sub_541f40
fld dword ptr [esp + 018h]
add esp, 4
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_5480ad
movsx eax, word ptr [esi + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx + 014h]
mov eax, dword ptr [esi + 014h]
test eax, eax
fld dword ptr [edx + 024h]
fld dword ptr [esp + 018h]
fmul st(0), st(1)
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 01Ch]
fmul st(0), st(1)
fstp dword ptr [esp + 034h]
fmul dword ptr ds:[fZero]
je short loc_54800e
add eax, 030h
jmp short loc_548011
loc_54800e:
lea eax, [esi + 4]
loc_548011:
fld dword ptr [eax]
fsub dword ptr [esp + 030h]
fstp dword ptr [esp + 024h]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 034h]
fstp dword ptr [esp + 028h]
fld dword ptr [eax + 8]
mov eax, dword ptr [esp + 024h]
mov ecx, dword ptr [esp + 028h]
fsub st(0), st(1)
mov dword ptr [esp + 03Ch], eax
mov eax, dword ptr [esp + 018h]
fstp dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 02Ch]
fstp st(0)
mov dword ptr [esp + 04Ch], eax
fld dword ptr ds:[unk_863b60]
mov dword ptr [esp + 040h], ecx
mov ecx, dword ptr [esp + 01Ch]
fmul dword ptr [esp + 014h]
lea eax, [esp + 03Ch]
push eax
mov dword ptr [esp + 048h], edx
mov edx, dword ptr [esp + 024h]
push ecx
mov dword ptr [esp + 058h], ecx
fstp dword ptr [esp]
mov ecx, esi
mov dword ptr [esp + 05Ch], edx
call near ptr _ZN9CPhysical13ApplyFrictionEfR9CColPoint
mov cl, byte ptr [esi + 036h]
and cl, 7
cmp cl, 4
jne short loc_5480ad
push esi
push 03F8h
mov ecx, offset AudioEngine
call near ptr CAudio__playEventAudioAtObject
cmp byte ptr [esi + 0148h], 0FFh
sete dl
lea edx, [edx*4 + 032h]
mov byte ptr [esi + 0148h], dl
loc_5480ad:
pop ebx
loc_5480ae:
mov ecx, esi
call near ptr sub_542dd0
call near ptr sub_542e20
fld dword ptr [esp + 8]
fld dword ptr [esp + 8]
fcomp dword ptr ds:[unk_858c14]
fnstsw ax
test ah, 041h
jp short loc_5480d7
fstp st(0)
fld dword ptr ds:[unk_858c14]
loc_5480d7:
fstp dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
loc_5480dd:
pop esi
add esp, 060h
ret
loc_5480e2:
test al, 020h
je short loc_5480ae
mov al, byte ptr [esi + 036h]
and al, 7
cmp al, 4
jne short loc_5480ae
fld dword ptr [esi + 0158h]
fcomp dword ptr ds:[unk_859948]
fnstsw ax
test ah, 041h
jne short loc_5480ae
mov eax, dword ptr [esi + 014h]
test eax, eax
mov ecx, dword ptr [esi + 0158h]
mov dword ptr [esp + 0Ch], ecx
je short loc_548123
fld dword ptr [eax + 010h]
fchs
fld dword ptr [eax + 014h]
fpatan
fstp dword ptr [esp + 4]
jmp short loc_54812a
loc_548123:
mov edx, dword ptr [esi + 010h]
mov dword ptr [esp + 4], edx
loc_54812a:
fld dword ptr [esp + 0Ch]
fadd dword ptr ds:[_Pi]
fcomp dword ptr [esp + 4]
fnstsw ax
test ah, 5
jp short loc_54814b
fld dword ptr [esp + 4]
fsub dword ptr ds:[_twoPi]
jmp short loc_54816a
loc_54814b:
fld dword ptr [esp + 0Ch]
fsub dword ptr ds:[_Pi]
fcomp dword ptr [esp + 4]
fnstsw ax
test ah, 041h
jne short loc_54816e
fld dword ptr [esp + 4]
fadd dword ptr ds:[_twoPi]
loc_54816a:
fstp dword ptr [esp + 4]
loc_54816e:
fld dword ptr [esi + 058h]
mov dword ptr [esp + 010h], 0C47A0000h
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_5481b5
fld dword ptr ds:[unk_8cd7e8]
fadd dword ptr [esp + 0Ch]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [esi + 058h]
fadd dword ptr [esp + 4]
fcomp st(1)
fnstsw ax
test ah, 041h
jne short loc_5481b3
fsub dword ptr [esp + 4]
fdiv dword ptr [esi + 058h]
fstp dword ptr [esp + 010h]
jmp short loc_5481f4
loc_5481b3:
fstp st(0)
loc_5481b5:
fld dword ptr [esi + 058h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_5481f4
fld dword ptr [esp + 0Ch]
fsub dword ptr ds:[unk_8cd7e8]
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fmul dword ptr [esi + 058h]
fadd dword ptr [esp + 4]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_5481f2
fsub dword ptr [esp + 4]
fdiv dword ptr [esi + 058h]
fstp dword ptr [esp + 010h]
jmp short loc_5481f4
loc_5481f2:
fstp st(0)
loc_5481f4:
fld dword ptr ds:[_ZN6CTimer12ms_fTimeStepE]
fchs
fcomp dword ptr [esp + 010h]
fnstsw ax
test ah, 041h
jp short loc_548246
mov eax, dword ptr [esp + 010h]
push eax
call near ptr sub_541f40
add esp, 4
mov ecx, esi
call near ptr sub_542e20
fld dword ptr ds:[unk_8cd7e4]
fmul dword ptr [esi + 058h]
push ecx
fstp dword ptr [esi + 058h]
fld dword ptr [esp + 0Ch]
fsub dword ptr [esp + 014h]
fstp dword ptr [esp]
call near ptr sub_541f40
mov eax, dword ptr [esi + 040h]
add esp, 4
or eax, 040000000h
mov dword ptr [esi + 040h], eax
loc_548246:
mov ecx, esi
call near ptr sub_542dd0
call near ptr sub_542e20
mov ecx, dword ptr [esp + 8]
push ecx
call near ptr sub_541f40
mov eax, dword ptr [esi + 0140h]
add esp, 4
test ah, 040h
je near ptr loc_5480dd
mov ecx, esi
call near ptr _ZNK10CPlaceable10GetHeadingEv
fld dword ptr ds:[_Pi]
fadd st(0), st(1)
fcomp dword ptr [esp + 0Ch]
fnstsw ax
test ah, 5
jp short loc_548290
fadd dword ptr ds:[_twoPi]
jmp short loc_5482a9
loc_548290:
fld dword ptr ds:[_Pi]
fsubr st(0), st(1)
fcomp dword ptr [esp + 0Ch]
fnstsw ax
test ah, 041h
jne short loc_5482a9
fsub dword ptr ds:[_twoPi]
loc_5482a9:
fld dword ptr [esp + 4]
fsub dword ptr [esp + 0Ch]
fstp dword ptr [esp + 4]
fsub dword ptr [esp + 0Ch]
fld dword ptr [esp + 4]
fabs
fcomp dword ptr ds:[unk_858cdc]
fnstsw ax
test ah, 5
jp short loc_5482d4
mov dword ptr [esp + 4], 0
loc_5482d4:
fld st(0)
fabs
fcomp dword ptr ds:[unk_858cdc]
fnstsw ax
test ah, 5
jp short loc_5482ed
fstp st(0)
fld dword ptr ds:[fZero]
loc_5482ed:
fld dword ptr [esp + 4]
fmul st(0), st(1)
fcomp dword ptr ds:[fZero]
fnstsw ax
fstp st(0)
test ah, 5
jp near ptr loc_5480dd
mov dword ptr [esi + 058h], 0
pop esi
add esp, 060h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
