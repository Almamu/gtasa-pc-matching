.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb:near
extern _ZN7CVector9NormaliseEv:near
extern _rand:near
extern sub_63a040:near
extern sub_654b80:near
extern sub_656f80:near
extern unk_858b8c:byte
extern unk_858c7c:byte
extern unk_858cb0:byte
extern unk_858cc4:byte
extern unk_858ee8:byte
extern unk_858f9c:byte
public sub_657ba0
public loc_657c11
public loc_657d47
public loc_657d4a
public loc_657da5
public loc_657da8
public loc_657efb
public loc_657f21
public loc_657f24
public loc_657f6a
public loc_657f90
public loc_657f96
public loc_657f9a
public loc_657fc6
public loc_657fee
public loc_658003
public loc_65800f
public loc_658013
.text segment byte public use32 'CODE'
sub_657ba0:
sub esp, 088h
push ebx
push ebp
push esi
mov esi, ecx
mov bl, byte ptr [esi + 049h]
mov ecx, dword ptr [esi + 0Ch]
test bl, 1
mov eax, 0
setne al
mov dword ptr [ecx], 0
mov dl, byte ptr [esi + 04Ah]
push edi
mov dword ptr [esp + 03Ch], 0
inc eax
inc dl
mov dword ptr [esp + 064h], eax
mov al, dl
cmp al, 014h
mov byte ptr [esi + 04Ah], dl
jge near ptr loc_657fee
fld dword ptr [esi + 02Ch]
mov ebp, dword ptr [esp + 09Ch]
db 0DCh,0C0h ; fadd st(0), st(0)
mov dword ptr [esp + 020h], 1
mov ebx, 8
fstp dword ptr [esp + 04Ch]
fld dword ptr [esi + 030h]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 050h]
fld dword ptr [esi + 034h]
db 0DCh,0C0h ; fadd st(0), st(0)
fstp dword ptr [esp + 054h]
loc_657c11:
lea edx, [esp + 080h]
push edx
push ebp
mov ecx, esi
call near ptr sub_654b80
mov eax, dword ptr [esp + 080h]
mov ecx, dword ptr [esp + 084h]
mov edx, dword ptr [esp + 088h]
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 018h], ecx
mov dword ptr [esp + 01Ch], edx
call near ptr _rand
mov dword ptr [esp + 010h], eax
fild dword ptr [esp + 010h]
movsx eax, byte ptr [esi + 04Ah]
mov dword ptr [esp + 010h], eax
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858ee8]
fsub dword ptr ds:[unk_858cc4]
fiadd dword ptr [esp + 010h]
fld dword ptr [esp + 014h]
fmul st(0), st(1)
fld dword ptr [esp + 018h]
fmul st(0), st(2)
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 01Ch]
fmul st(0), st(2)
fstp dword ptr [esp + 01Ch]
fild dword ptr [esp + 020h]
fst dword ptr [esp + 010h]
fmul st(0), st(1)
fstp st(2)
fstp st(0)
fld dword ptr [esp + 018h]
fmul dword ptr [esp + 010h]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 010h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esi + 02Ch]
fmul dword ptr ds:[unk_858f9c]
fld dword ptr [esi + 030h]
fmul dword ptr ds:[unk_858f9c]
fstp dword ptr [esp + 06Ch]
fld dword ptr [esi + 034h]
fmul dword ptr ds:[unk_858f9c]
fstp dword ptr [esp + 070h]
fadd st(0), st(2)
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
fld dword ptr [esp + 06Ch]
mov dword ptr [esp + 030h], ecx
fadd st(0), st(1)
lea ecx, [esp + 030h]
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
mov dword ptr [esp + 034h], edx
fstp st(0)
fstp st(0)
fld dword ptr [esp + 070h]
fadd dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 01Ch]
mov dword ptr [esp + 038h], eax
call near ptr _ZN7CVector9NormaliseEv
fld dword ptr [esp + 030h]
fmul dword ptr ds:[unk_858cb0]
mov al, byte ptr [esi + 049h]
test al, 1
mov eax, dword ptr [esp + 020h]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 034h]
fmul dword ptr ds:[unk_858cb0]
fstp dword ptr [esp + 034h]
fld dword ptr [esp + 038h]
fmul dword ptr ds:[unk_858cb0]
fstp dword ptr [esp + 038h]
je short loc_657d47
sub eax, 2
jmp short loc_657d4a
loc_657d47:
sub eax, 3
loc_657d4a:
fld dword ptr [esp + 014h]
mov dword ptr [esp + 020h], eax
fadd dword ptr [esi + 020h]
mov eax, dword ptr [ebp + 014h]
test eax, eax
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 018h]
fadd dword ptr [esi + 024h]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 01Ch]
fadd dword ptr [esi + 028h]
fsub dword ptr ds:[unk_858b8c]
fstp dword ptr [esp + 02Ch]
fld dword ptr [esp + 024h]
fsub dword ptr [esp + 030h]
fstp dword ptr [esp + 058h]
fld dword ptr [esp + 028h]
fsub dword ptr [esp + 034h]
fstp dword ptr [esp + 05Ch]
fld dword ptr [esp + 02Ch]
fsub dword ptr [esp + 038h]
fstp dword ptr [esp + 060h]
je short loc_657da5
add eax, 030h
jmp short loc_657da8
loc_657da5:
lea eax, [ebp + 4]
loc_657da8:
fld dword ptr [eax + 8]
mov ecx, dword ptr [eax]
fsub dword ptr ds:[unk_858b8c]
push 0
fld dword ptr [eax + 4]
push 0
push 0
fstp dword ptr [esp + 084h]
push 0
push 0
fstp dword ptr [esp + 090h]
push 0
push 1
lea edx, [esp + 040h]
push edx
lea eax, [esp + 094h]
push eax
mov dword ptr [esp + 098h], ecx
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_657f96
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea edi, [esi + 014h]
lea ecx, [esp + 040h]
push edi
push ecx
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
jne near ptr loc_657fc6
fld dword ptr [esp + 024h]
push 0
fsub dword ptr [esp + 050h]
push 0
push 0
push 0
fstp dword ptr [esp + 050h]
push 0
fld dword ptr [esp + 03Ch]
push 0
fsub dword ptr [esp + 068h]
push 1
lea edx, [esp + 05Ch]
push edx
fstp dword ptr [esp + 064h]
lea eax, [esp + 044h]
fld dword ptr [esp + 04Ch]
push eax
fsub dword ptr [esp + 078h]
fstp dword ptr [esp + 06Ch]
fld dword ptr [esp + 07Ch]
fsub dword ptr [esp + 070h]
fstp dword ptr [esp + 0B0h]
fld dword ptr [esp + 080h]
fsub dword ptr [esp + 074h]
fstp dword ptr [esp + 0B4h]
fld dword ptr [esp + 084h]
fsub dword ptr [esp + 078h]
fstp dword ptr [esp + 0B8h]
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_657f9a
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea ecx, [esp + 0A8h]
push ecx
lea edx, [esp + 078h]
push edx
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je near ptr loc_657f9a
test byte ptr [esi + 049h], bl
jne short loc_657f24
mov eax, dword ptr [esi + 010h]
mov dword ptr [eax], 0
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax]
cmp ecx, ebx
jge short loc_657efb
lea ecx, [ecx + ecx*2]
lea edx, [eax + ecx*4 + 4]
mov ecx, dword ptr [esp + 024h]
mov dword ptr [edx], ecx
mov ecx, dword ptr [esp + 028h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [edx + 8], ecx
inc dword ptr [eax]
loc_657efb:
mov eax, dword ptr [esi + 010h]
mov ecx, dword ptr [eax]
cmp ecx, ebx
jge short loc_657f21
lea edx, [ecx + ecx*2]
lea ecx, [eax + edx*4 + 4]
mov edx, dword ptr [esp + 040h]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 044h]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 048h]
mov dword ptr [ecx + 8], edx
inc dword ptr [eax]
loc_657f21:
or byte ptr [esi + 049h], bl
loc_657f24:
push 0
push 0
push 0
push 0
push 0
push 0
push 1
lea eax, [esp + 05Ch]
push edi
push eax
call near ptr _ZN6CWorld21GetIsLineOfSightClearERK7CVectorS2_bbbbbbb
add esp, 024h
test al, al
je short loc_657f9a
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax]
cmp ecx, ebx
jge short loc_657f6a
lea ecx, [ecx + ecx*2]
lea edx, [eax + ecx*4 + 4]
mov ecx, dword ptr [esp + 024h]
mov dword ptr [edx], ecx
mov ecx, dword ptr [esp + 028h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [edx + 8], ecx
inc dword ptr [eax]
loc_657f6a:
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax]
cmp ecx, ebx
jge short loc_657f90
lea edx, [ecx + ecx*2]
lea ecx, [eax + edx*4 + 4]
mov edx, dword ptr [esp + 040h]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 044h]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 048h]
mov dword ptr [ecx + 8], edx
inc dword ptr [eax]
loc_657f90:
or byte ptr [esi + 049h], 2
jmp short loc_657f9a
loc_657f96:
inc dword ptr [esp + 03Ch]
loc_657f9a:
cmp dword ptr [esp + 020h], -1
jge near ptr loc_657c11
cmp byte ptr [esi + 04Ah], 1
jne short loc_658013
mov edx, dword ptr [esp + 064h]
cmp dword ptr [esp + 03Ch], edx
jne short loc_658013
pop edi
mov byte ptr [esi + 04Ah], 014h
pop esi
pop ebp
pop ebx
add esp, 088h
ret 4
loc_657fc6:
mov eax, dword ptr [esi + 0Ch]
mov ecx, dword ptr [eax]
cmp ecx, ebx
jge short loc_65800f
lea ecx, [ecx + ecx*2]
lea edx, [eax + ecx*4 + 4]
mov ecx, dword ptr [esp + 024h]
mov dword ptr [edx], ecx
mov ecx, dword ptr [esp + 028h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 02Ch]
mov dword ptr [edx + 8], ecx
inc dword ptr [eax]
jmp short loc_65800f
loc_657fee:
test byte ptr [esi + 049h], 8
jne short loc_658003
mov eax, dword ptr [esp + 09Ch]
push eax
mov ecx, esi
call near ptr sub_656f80
loc_658003:
mov ecx, dword ptr [esi + 010h]
push ecx
mov ecx, dword ptr [esi + 0Ch]
call near ptr sub_63a040
loc_65800f:
or byte ptr [esi + 049h], 2
loc_658013:
pop edi
pop esi
pop ebp
pop ebx
add esp, 088h
ret 4
.text ends
end
