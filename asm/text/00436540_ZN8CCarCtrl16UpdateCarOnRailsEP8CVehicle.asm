.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CCarCtrl24StopCarIfNodesAreInvalidEP8CVehicle:near
extern _ZN8CCarCtrl29PickNextNodeAccordingStrategyEP8CVehicle:near
extern sub_41b980:near
extern sub_42ec90:near
extern sub_434790:near
extern sub_43c900:near
extern sub_44db00:near
extern unk_858c48:byte
extern unk_858c50:byte
extern unk_858c54:byte
extern unk_858c58:byte
extern unk_859010:byte
extern unk_859044:byte
extern unk_859048:byte
extern unk_96f974:byte
public _ZN8CCarCtrl16UpdateCarOnRailsEP8CVehicle
public loc_4365aa
public loc_4365b9
public loc_4365de
public loc_43676f
public loc_4369d7
public loc_436a19
public loc_436a81
.text segment byte public use32 'CODE'
_ZN8CCarCtrl16UpdateCarOnRailsEP8CVehicle:
sub esp, 064h
push esi
mov esi, dword ptr [esp + 06Ch]
push edi
push esi
call near ptr _ZN8CCarCtrl24StopCarIfNodesAreInvalidEP8CVehicle
mov al, byte ptr [esi + 03DCh]
add esp, 4
test al, 1
jne near ptr loc_436a81
movsx eax, byte ptr [esi + 03BBh]
dec eax
je near ptr loc_436a19
sub eax, 0Bh
je near ptr loc_4369d7
sub eax, 0Ch
je near ptr loc_436a19
push esi
call near ptr sub_434790
mov ecx, dword ptr [esi + 03A0h]
mov eax, dword ptr [esi + 039Ch]
add eax, ecx
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cdq
xor edi, edi
add esp, 4
cmp edi, edx
jl short loc_4365b9
jg short loc_4365aa
cmp ecx, eax
jb short loc_4365b9
loc_4365aa:
push esi
call near ptr _ZN8CCarCtrl29PickNextNodeAccordingStrategyEP8CVehicle
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add esp, 4
loc_4365b9:
mov al, byte ptr [esi + 036h]
and al, 0F8h
cmp al, 018h
je near ptr loc_436a81
sub ecx, dword ptr [esi + 039Ch]
test ecx, ecx
mov dword ptr [esp + 070h], ecx
fild dword ptr [esp + 070h]
jge short loc_4365de
fadd dword ptr ds:[unk_858c54]
loc_4365de:
fidiv dword ptr [esi + 03A0h]
mov cx, word ptr [esi + 03A4h]
movsx edx, byte ptr [esi + 03B5h]
mov dword ptr [esp + 070h], edx
movzx eax, cx
mov edx, eax
and eax, 03FFh
shr edx, 0Ah
mov edx, dword ptr [edx*4 + unk_96f974]
movsx edi, byte ptr [esi + 03B6h]
imul eax, eax, 0Eh
fstp dword ptr [esp + 020h]
fild dword ptr [esp + 070h]
movsx eax, byte ptr [edx + eax*1 + 8]
mov dword ptr [esp + 070h], eax
movzx eax, cx
fild dword ptr [esp + 070h]
mov edx, eax
and eax, 03FFh
fmul dword ptr ds:[unk_858c58]
imul eax, eax, 0Eh
shr edx, 0Ah
mov edx, dword ptr [edx*4 + unk_96f974]
movsx eax, byte ptr [edx + eax*1 + 9]
mov dx, word ptr [esi + 03A6h]
mov dword ptr [esp + 070h], eax
movzx eax, dx
movzx ecx, cx
fmul st(0), st(1)
fstp dword ptr [esp + 014h]
fild dword ptr [esp + 070h]
mov dword ptr [esp + 070h], edi
mov edi, eax
and eax, 03FFh
fmul dword ptr ds:[unk_858c58]
imul eax, eax, 0Eh
shr edi, 0Ah
mov edi, dword ptr [edi*4 + unk_96f974]
fmul st(0), st(1)
movsx eax, byte ptr [edi + eax*1 + 8]
fstp dword ptr [esp + 018h]
fstp st(0)
fild dword ptr [esp + 070h]
mov dword ptr [esp + 070h], eax
fild dword ptr [esp + 070h]
movzx eax, dx
mov edx, eax
and eax, 03FFh
fmul dword ptr ds:[unk_858c58]
imul eax, eax, 0Eh
shr edx, 0Ah
mov edx, dword ptr [edx*4 + unk_96f974]
movsx eax, byte ptr [edx + eax*1 + 9]
mov dword ptr [esp + 070h], eax
fmul st(0), st(1)
mov edx, ecx
and ecx, 03FFh
imul ecx, ecx, 0Eh
fstp dword ptr [esp + 0Ch]
fild dword ptr [esp + 070h]
fmul dword ptr ds:[unk_858c58]
shr edx, 0Ah
mov eax, dword ptr [edx*4 + unk_96f974]
fmul st(0), st(1)
add ecx, eax
fstp dword ptr [esp + 010h]
fstp st(0)
call near ptr sub_44db00
movsx eax, byte ptr [esi + 03B7h]
movzx ecx, word ptr [esi + 03A6h]
mov dword ptr [esp + 070h], eax
mov edx, ecx
fiadd dword ptr [esp + 070h]
fmul dword ptr ds:[unk_858c50]
fstp dword ptr [esp + 8]
and ecx, 03FFh
imul ecx, ecx, 0Eh
shr edx, 0Ah
add ecx, dword ptr [edx*4 + unk_96f974]
call near ptr sub_44db00
movsx eax, byte ptr [esi + 03B8h]
mov dword ptr [esp + 070h], eax
cmp dword ptr [esi + 0594h], 0Ah
fiadd dword ptr [esp + 070h]
fmul dword ptr ds:[unk_858c50]
fstp dword ptr [esp + 070h]
jne short loc_43676f
fld dword ptr [esp + 8]
fadd dword ptr ds:[unk_859010]
fstp dword ptr [esp + 8]
fld dword ptr [esp + 070h]
fadd dword ptr ds:[unk_859010]
fstp dword ptr [esp + 070h]
loc_43676f:
movzx eax, word ptr [esi + 020h]
movzx ecx, word ptr [esi + 03A4h]
lea edx, [eax + ecx*1]
add ecx, eax
and edx, 7
sar ecx, 3
sub edx, 3
mov dword ptr [esp + 01Ch], edx
and ecx, 7
sub ecx, 3
fild dword ptr [esp + 01Ch]
mov dword ptr [esp + 01Ch], ecx
movzx ecx, word ptr [esi + 03A6h]
fmul dword ptr ds:[unk_859048]
fild dword ptr [esp + 01Ch]
lea edx, [eax + ecx*1]
and edx, 7
sub edx, 3
fmul dword ptr ds:[unk_859048]
add eax, ecx
mov dword ptr [esp + 01Ch], edx
sar eax, 3
and eax, 7
fild dword ptr [esp + 01Ch]
sub eax, 3
mov dword ptr [esp + 01Ch], eax
lea ecx, [esp + 03Ch]
fmul dword ptr ds:[unk_859048]
mov dword ptr [esp + 038h], 0
mov dword ptr [esp + 044h], 0
fstp dword ptr [esp + 030h]
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_859048]
fstp dword ptr [esp + 034h]
fxch st(1)
fadd dword ptr [esp + 014h]
fstp dword ptr [esp + 03Ch]
fadd dword ptr [esp + 018h]
fstp dword ptr [esp + 040h]
fld dword ptr [esp + 030h]
fadd dword ptr [esp + 0Ch]
fstp dword ptr [esp + 030h]
fld dword ptr [esp + 034h]
fadd dword ptr [esp + 010h]
fstp dword ptr [esp + 034h]
call near ptr _ZN7CVector9NormaliseEv
lea ecx, [esp + 030h]
call near ptr _ZN7CVector9NormaliseEv
mov cx, word ptr [esi + 03A6h]
movzx eax, cx
mov edx, eax
and eax, 03FFh
imul eax, eax, 0Eh
shr edx, 0Ah
mov edx, dword ptr [edx*4 + unk_96f974]
movsx eax, word ptr [edx + eax*1 + 2]
mov dword ptr [esp + 01Ch], eax
movzx eax, cx
fild dword ptr [esp + 01Ch]
mov ecx, eax
shr ecx, 0Ah
fmul dword ptr ds:[unk_858c48]
mov edx, dword ptr [ecx*4 + unk_96f974]
fld dword ptr [esp + 070h]
and eax, 03FFh
fmul dword ptr [esp + 0Ch]
imul eax, eax, 0Eh
movsx eax, word ptr [edx + eax*1]
mov cx, word ptr [esi + 03A4h]
mov dword ptr [esp + 01Ch], eax
fsubp st(1), st(0)
mov dword ptr [esp + 050h], 0
fild dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858c48]
fld dword ptr [esp + 070h]
fmul dword ptr [esp + 010h]
faddp st(1), st(0)
fstp dword ptr [esp + 048h]
fstp dword ptr [esp + 04Ch]
movzx eax, cx
mov edx, eax
and eax, 03FFh
imul eax, eax, 0Eh
shr edx, 0Ah
mov edx, dword ptr [edx*4 + unk_96f974]
movsx eax, word ptr [edx + eax*1 + 2]
mov dword ptr [esp + 070h], eax
movzx eax, cx
fild dword ptr [esp + 070h]
mov ecx, eax
and eax, 03FFh
fmul dword ptr ds:[unk_858c48]
imul eax, eax, 0Eh
fld dword ptr [esp + 8]
fmul dword ptr [esp + 014h]
shr ecx, 0Ah
mov edx, dword ptr [ecx*4 + unk_96f974]
movsx eax, word ptr [edx + eax*1]
mov dword ptr [esp + 070h], eax
mov eax, dword ptr [esi + 03A0h]
lea ecx, [esp + 024h]
fsubp st(1), st(0)
push ecx
fild dword ptr [esp + 074h]
mov ecx, dword ptr [esp + 024h]
lea edx, [esp + 064h]
push edx
fmul dword ptr ds:[unk_858c48]
push eax
fld dword ptr [esp + 014h]
push ecx
fmul dword ptr [esp + 028h]
lea edx, [esp + 040h]
push edx
faddp st(1), st(0)
lea eax, [esp + 050h]
push eax
lea ecx, [esp + 060h]
fstp dword ptr [esp + 06Ch]
push ecx
lea edx, [esp + 070h]
push edx
fstp dword ptr [esp + 078h]
mov dword ptr [esp + 07Ch], 0
call near ptr sub_43c900
lea eax, [esp + 080h]
push eax
push esi
mov dword ptr [esp + 090h], 041700000h
call near ptr sub_42ec90
fld dword ptr [esp + 04Ch]
fmul dword ptr ds:[unk_859044]
mov cx, word ptr [esi + 03A4h]
add esp, 028h
cmp cx, word ptr [esi + 03A6h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 028h]
fmul dword ptr ds:[unk_859044]
fstp dword ptr [esp + 028h]
fld dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_859044]
fstp dword ptr [esp + 02Ch]
je near ptr loc_436a81
mov edx, dword ptr [esp + 024h]
mov eax, dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 02Ch]
add esi, 044h
mov dword ptr [esi], edx
mov dword ptr [esi + 4], eax
pop edi
mov dword ptr [esi + 8], ecx
pop esi
add esp, 064h
ret
loc_4369d7:
mov dword ptr [esp + 030h], 0
mov eax, dword ptr [esp + 030h]
lea edx, [esi + 044h]
mov dword ptr [edx], eax
mov dword ptr [esp + 034h], 0
mov ecx, dword ptr [esp + 034h]
mov dword ptr [edx + 4], ecx
mov dword ptr [esp + 038h], 0
mov eax, dword ptr [esp + 038h]
push 0
lea ecx, [esi + 0390h]
mov dword ptr [edx + 8], eax
call near ptr sub_41b980
pop edi
pop esi
add esp, 064h
ret
loc_436a19:
mov dword ptr [esp + 030h], 0
mov edx, dword ptr [esp + 030h]
lea ecx, [esi + 044h]
mov dword ptr [ecx], edx
mov dword ptr [esp + 034h], 0
mov eax, dword ptr [esp + 034h]
mov dword ptr [ecx + 4], eax
mov dword ptr [esp + 038h], 0
mov edx, dword ptr [esp + 038h]
mov dword ptr [ecx + 8], edx
push 0
lea ecx, [esi + 0390h]
call near ptr sub_41b980
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
cmp eax, dword ptr [esi + 03BCh]
jbe short loc_436a81
mov byte ptr [esi + 03BBh], 0
mov ecx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 03ACh], ecx
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 03B0h], edx
loc_436a81:
pop edi
pop esi
add esp, 064h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
