.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CVector9NormaliseEv:near
extern _rand:near
extern fVehicleLODDistance:byte
extern fZero:byte
extern unk_858b48:byte
extern unk_858cb0:byte
public sub_429300
public loc_429328
public loc_429334
public loc_429337
public loc_4293b7
public loc_4293c1
public loc_4293de
public loc_4293e1
public loc_4293eb
public loc_4293f5
public loc_4293fe
public loc_429401
public loc_42940b
public loc_429411
public loc_42943f
public loc_42947e
public loc_429498
public loc_4294b0
public loc_4294d3
public loc_429508
public loc_429509
public loc_429510
.text segment byte public use32 'CODE'
sub_429300:
sub esp, 0Ch
push esi
mov esi, dword ptr [esp + 014h]
mov al, byte ptr [esi + 03BBh]
test al, al
db 0Fh,085h,0F3h,01h,00h,00h ; jne 0x429509
push ebx
mov ebx, dword ptr [esp + 01Ch]
mov eax, dword ptr [ebx + 014h]
test eax, eax
lea ecx, [eax + 030h]
jne short loc_429328
lea ecx, [ebx + 4]
loc_429328:
mov eax, dword ptr [esi + 014h]
test eax, eax
je short loc_429334
add eax, 030h
jmp short loc_429337
loc_429334:
lea eax, [esi + 4]
loc_429337:
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fld dword ptr [eax]
fsub dword ptr [ecx]
fstp dword ptr [esp + 8]
fst dword ptr [esp + 0Ch]
fld st(1)
fstp dword ptr [esp + 010h]
fld dword ptr [esp + 8]
fmul dword ptr [esp + 8]
fld st(1)
fmul st(0), st(2)
faddp st(1), st(0)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fcomp dword ptr ds:[fVehicleLODDistance]
fnstsw ax
test ah, 5
db 0Fh,08Ah,088h,01h,00h,00h ; jp 0x429508
push edi
lea ecx, [esp + 0Ch]
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 014h]
mov ecx, dword ptr [ebx + 014h]
fmul dword ptr [ecx + 018h]
mov edx, dword ptr [esi + 014h]
test edx, edx
fld dword ptr [esp + 010h]
fmul dword ptr [ecx + 014h]
lea edi, [edx + 030h]
faddp st(1), st(0)
fld dword ptr [esp + 0Ch]
fmul dword ptr [ecx + 010h]
faddp st(1), st(0)
fstp dword ptr [esp + 01Ch]
jne short loc_4293b7
lea edi, [esi + 4]
loc_4293b7:
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_4293c1
lea eax, [ebx + 4]
loc_4293c1:
fld dword ptr [edi + 8]
pop edi
fsub dword ptr [eax + 8]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_4293f5
test edx, edx
je short loc_4293de
add edx, 030h
jmp short loc_4293e1
loc_4293de:
lea edx, [esi + 4]
loc_4293e1:
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_4293eb
lea eax, [ebx + 4]
loc_4293eb:
fld dword ptr [edx + 8]
fsub dword ptr [eax + 8]
fchs
jmp short loc_429411
loc_4293f5:
test edx, edx
je short loc_4293fe
add edx, 030h
jmp short loc_429401
loc_4293fe:
lea edx, [esi + 4]
loc_429401:
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_42940b
lea eax, [ebx + 4]
loc_42940b:
fld dword ptr [edx + 8]
fsub dword ptr [eax + 8]
loc_429411:
fcomp dword ptr ds:[unk_858b48]
fnstsw ax
test ah, 5
db 0Fh,08Ah,0E6h,00h,00h,00h ; jp 0x429508
call near ptr _rand
and eax, 0FFh
add eax, -0Ch
cmp eax, 3
db 0Fh,087h,0D0h,00h,00h,00h ; ja 0x429508
db 0FFh,024h,085h ; jmp dword ptr [eax*4 + 0x429510]
dd offset loc_429510
loc_42943f:
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne near ptr loc_429508
mov byte ptr [esi + 03BBh], 010h
call near ptr _rand
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
and eax, 03FFh
lea edx, [eax + ecx*1 + 05DCh]
pop ebx
mov dword ptr [esi + 03BCh], edx
pop esi
add esp, 0Ch
ret
loc_42947e:
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_429508
mov byte ptr [esi + 03BBh], 011h
jmp short loc_4294b0
loc_429498:
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_429508
mov byte ptr [esi + 03BBh], 012h
loc_4294b0:
call near ptr _rand
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
and eax, 01FFh
lea edx, [eax + ecx*1 + 02BCh]
pop ebx
mov dword ptr [esi + 03BCh], edx
pop esi
add esp, 0Ch
ret
loc_4294d3:
fld dword ptr [esp + 018h]
fcomp dword ptr ds:[unk_858cb0]
fnstsw ax
test ah, 041h
jne short loc_429508
mov byte ptr [esi + 03BBh], 0Fh
call near ptr _rand
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
and eax, 07FFh
lea edx, [eax + ecx*1 + 0BB8h]
mov dword ptr [esi + 03BCh], edx
loc_429508:
pop ebx
loc_429509:
pop esi
add esp, 0Ch
ret
mov edi, edi
loc_429510:
dd offset loc_42943f
dd offset loc_42947e
dd offset loc_429498
dd offset loc_4294d3
.text ends
end
