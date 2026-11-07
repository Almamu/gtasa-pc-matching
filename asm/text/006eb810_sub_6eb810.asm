.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix:near
extern TheCamera:byte
extern _ZN11CWaterLevel20RenderWaterRectangleEiiii7CRenParS0_S0_S0_:near
extern sub_6e5280:near
extern sub_6e73a0:near
extern sub_6e91d0:near
extern sub_6ea9f0:near
extern unk_858b8c:byte
extern unk_b6f998:byte
extern unk_b6fa74:byte
extern unk_b6fabc:byte
public sub_6eb810
public loc_6eb8dc
public loc_6eb8e8
public loc_6eb8ee
public loc_6ebb08
public loc_6ebbdc
public loc_6ebeb3
.text segment byte public use32 'CODE'
sub_6eb810:
sub esp, 024h
push ebx
mov ebx, dword ptr [esp + 030h]
push ebp
mov ebp, dword ptr [esp + 03Ch]
push esi
mov esi, dword ptr [esp + 03Ch]
push edi
mov edi, dword ptr [esp + 038h]
lea eax, [edi + ebx*1]
mov dword ptr [esp + 038h], eax
fild dword ptr [esp + 038h]
lea ecx, [esi + ebp*1]
mov dword ptr [esp + 038h], ecx
mov eax, ebx
fmul dword ptr ds:[unk_858b8c]
sub eax, edi
mov dword ptr [esp + 040h], eax
mov eax, esi
fstp dword ptr [esp + 014h]
sub eax, ebp
fild dword ptr [esp + 038h]
mov dword ptr [esp + 038h], eax
mov edx, dword ptr [esp + 048h]
push offset unk_b6fa74
fmul dword ptr ds:[unk_858b8c]
mov dword ptr [esp + 020h], edx
lea edx, [esp + 018h]
fstp dword ptr [esp + 01Ch]
fild dword ptr [esp + 044h]
fmul dword ptr ds:[unk_858b8c]
fild dword ptr [esp + 03Ch]
fmul dword ptr ds:[unk_858b8c]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fsqrt
fstp st(2)
fstp st(0)
fstp dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 03Ch]
push ecx
push edx
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
jne short loc_6eb8dc
mov al, byte ptr ds:[unk_b6f998]
test al, al
je near ptr loc_6ebeb3
mov eax, dword ptr [esp + 038h]
push offset unk_b6fabc
push eax
lea ecx, [esp + 01Ch]
push ecx
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
test al, al
je near ptr loc_6ebeb3
loc_6eb8dc:
cmp esi, ebp
jge short loc_6eb8e8
mov ecx, esi
mov dword ptr [esp + 03Ch], ebp
jmp short loc_6eb8ee
loc_6eb8e8:
mov ecx, ebp
mov dword ptr [esp + 03Ch], esi
loc_6eb8ee:
mov eax, dword ptr [esp + 040h]
cdq
sub eax, edx
sar eax, 1
mov dword ptr [esp + 038h], eax
mov eax, dword ptr [esp + 03Ch]
sub eax, ecx
cdq
sub eax, edx
mov edx, dword ptr [esp + 038h]
mov ebp, eax
sar ebp, 1
mov eax, ebp
imul eax, edx
shl eax, 1
mov dword ptr [esp + 040h], eax
inc edx
lea eax, [ebp + 1]
imul eax, edx
mov edx, dword ptr [esp + 040h]
lea edx, [edx + edx*2]
cmp edx, 01000h
mov dword ptr [esp + 010h], eax
jge near ptr loc_6ebb08
cmp eax, 0800h
jge near ptr loc_6ebb08
mov eax, dword ptr [esp + 03Ch]
push eax
push ebx
push ecx
push edi
call near ptr sub_6ea9f0
mov ecx, dword ptr [esp + 048h]
mov edx, dword ptr [esp + 020h]
mov eax, dword ptr [esp + 050h]
add esp, 010h
push ebp
push ecx
push edx
mov edx, dword ptr [esp + 084h]
push eax
mov eax, dword ptr [esp + 08Ch]
push 0
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 0A4h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 0A8h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 08Ch]
mov dword ptr [ecx + 0Ch], eax
mov eax, dword ptr [esp + 090h]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 0A4h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 0A8h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 08Ch]
mov dword ptr [ecx + 0Ch], eax
mov eax, dword ptr [esp + 090h]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 0A4h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 0A8h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 08Ch]
mov dword ptr [ecx + 0Ch], eax
mov eax, dword ptr [esp + 090h]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 0A4h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 0A8h]
mov dword ptr [ecx + 8], edx
mov dword ptr [ecx + 0Ch], eax
mov ecx, dword ptr [esp + 098h]
push ecx
push esi
push ebx
push edi
call near ptr sub_6e91d0
mov edx, dword ptr [esp + 09Ch]
mov eax, dword ptr [esp + 074h]
mov ecx, dword ptr [esp + 0A4h]
add esp, 064h
push ebp
push edx
push eax
mov eax, dword ptr [esp + 084h]
push ecx
mov ecx, dword ptr [esp + 08Ch]
push 1
sub esp, 010h
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 0A4h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 0A8h]
mov dword ptr [edx + 8], eax
mov dword ptr [edx + 0Ch], ecx
sub esp, 010h
mov eax, dword ptr [esp + 09Ch]
mov ecx, dword ptr [esp + 0A0h]
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 0A4h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 0A8h]
mov dword ptr [edx + 8], eax
mov eax, dword ptr [esp + 08Ch]
mov dword ptr [edx + 0Ch], ecx
mov ecx, dword ptr [esp + 090h]
sub esp, 010h
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 0A4h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 0A8h]
mov dword ptr [edx + 8], eax
mov eax, dword ptr [esp + 08Ch]
mov dword ptr [edx + 0Ch], ecx
mov ecx, dword ptr [esp + 090h]
sub esp, 010h
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 0A4h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 0A8h]
mov dword ptr [edx + 8], eax
mov dword ptr [edx + 0Ch], ecx
mov edx, dword ptr [esp + 098h]
push edx
push esi
push ebx
push edi
call near ptr sub_6e91d0
add esp, 064h
pop edi
pop esi
pop ebp
pop ebx
add esp, 024h
ret
loc_6ebb08:
mov eax, dword ptr [esp + 038h]
cmp eax, ebp
jle near ptr loc_6ebbdc
mov edx, dword ptr [esp + 078h]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 08Ch]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 090h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 094h]
mov dword ptr [ecx + 0Ch], edx
mov edx, dword ptr [esp + 078h]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 08Ch]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 090h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 094h]
mov dword ptr [ecx + 0Ch], edx
mov edx, dword ptr [esp + 078h]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 08Ch]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 090h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 094h]
mov dword ptr [ecx + 0Ch], edx
mov edx, dword ptr [esp + 078h]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 08Ch]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 090h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 094h]
mov dword ptr [ecx + 0Ch], edx
mov ecx, dword ptr [esp + 084h]
push ecx
cdq
push esi
sub eax, edx
push ebx
sar eax, 1
lea edx, [edi + eax*2]
push edi
push edx
call near ptr sub_6e73a0
add esp, 054h
pop edi
pop esi
pop ebp
pop ebx
add esp, 024h
ret
loc_6ebbdc:
mov eax, ebp
cdq
sub eax, edx
sar eax, 1
lea eax, [ecx + eax*2]
mov dword ptr [esp + 03Ch], eax
sub eax, esi
mov dword ptr [esp + 038h], eax
mov eax, dword ptr [esp + 044h]
fild dword ptr [esp + 038h]
sub eax, esi
mov dword ptr [esp + 038h], eax
mov eax, dword ptr [esp + 078h]
fidiv dword ptr [esp + 038h]
fstp dword ptr [esp + 038h]
mov ecx, dword ptr [esp + 038h]
push ecx
mov ecx, dword ptr [esp + 080h]
sub esp, 010h
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 094h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 098h]
mov dword ptr [edx + 8], eax
mov eax, dword ptr [esp + 06Ch]
mov dword ptr [edx + 0Ch], ecx
mov ecx, dword ptr [esp + 070h]
sub esp, 010h
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 084h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 088h]
mov dword ptr [edx + 8], eax
mov dword ptr [edx + 0Ch], ecx
lea edx, [esp + 038h]
push edx
call near ptr sub_6e5280
mov edx, dword ptr [esp + 090h]
mov ebp, eax
mov eax, dword ptr [esp + 060h]
add esp, 028h
push eax
mov eax, dword ptr [esp + 070h]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 084h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 088h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 05Ch]
mov dword ptr [ecx + 0Ch], eax
mov eax, dword ptr [esp + 060h]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 074h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 078h]
mov dword ptr [ecx + 8], edx
mov dword ptr [ecx + 0Ch], eax
lea ecx, [esp + 048h]
push ecx
call near ptr sub_6e5280
mov ecx, dword ptr [ebp]
add esp, 018h
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [ebp + 4]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [ebp + 8]
mov dword ptr [edx + 8], ecx
mov ecx, dword ptr [ebp + 0Ch]
mov dword ptr [edx + 0Ch], ecx
mov ecx, dword ptr [eax]
sub esp, 010h
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov ebp, dword ptr [esp + 05Ch]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [eax + 8]
mov eax, dword ptr [eax + 0Ch]
mov dword ptr [edx + 8], ecx
mov dword ptr [edx + 0Ch], eax
mov edx, dword ptr [esp + 078h]
mov eax, dword ptr [esp + 07Ch]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 090h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 094h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 078h]
mov dword ptr [ecx + 0Ch], eax
mov eax, dword ptr [esp + 07Ch]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 090h]
push ebp
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 098h]
push esi
mov dword ptr [ecx + 8], edx
push ebx
push edi
mov dword ptr [ecx + 0Ch], eax
call near ptr _ZN11CWaterLevel20RenderWaterRectangleEiiii7CRenParS0_S0_S0_
mov ecx, dword ptr [esp + 088h]
mov eax, dword ptr [esp + 0C8h]
add esp, 050h
push ecx
mov ecx, dword ptr [esp + 080h]
sub esp, 010h
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 094h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 098h]
mov dword ptr [edx + 8], eax
mov eax, dword ptr [esp + 06Ch]
mov dword ptr [edx + 0Ch], ecx
mov ecx, dword ptr [esp + 070h]
sub esp, 010h
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 084h]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 088h]
mov dword ptr [edx + 8], eax
mov dword ptr [edx + 0Ch], ecx
lea edx, [esp + 048h]
push edx
call near ptr sub_6e5280
mov edx, dword ptr [esp + 090h]
mov esi, eax
mov eax, dword ptr [esp + 060h]
add esp, 028h
push eax
mov eax, dword ptr [esp + 070h]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 084h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 088h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 05Ch]
mov dword ptr [ecx + 0Ch], eax
mov eax, dword ptr [esp + 060h]
sub esp, 010h
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 074h]
mov dword ptr [ecx + 4], eax
mov eax, dword ptr [esp + 078h]
mov dword ptr [ecx + 8], edx
mov dword ptr [ecx + 0Ch], eax
lea ecx, [esp + 06Ch]
push ecx
call near ptr sub_6e5280
mov ecx, dword ptr [esp + 0A0h]
add esp, 018h
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [esp + 08Ch]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 090h]
mov dword ptr [edx + 8], ecx
mov ecx, dword ptr [esp + 094h]
mov dword ptr [edx + 0Ch], ecx
mov ecx, dword ptr [esp + 078h]
sub esp, 010h
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [esp + 08Ch]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esp + 090h]
mov dword ptr [edx + 8], ecx
mov ecx, dword ptr [esp + 094h]
mov dword ptr [edx + 0Ch], ecx
mov ecx, dword ptr [esi]
sub esp, 010h
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [esi + 4]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [esi + 8]
mov dword ptr [edx + 8], ecx
mov ecx, dword ptr [esi + 0Ch]
mov dword ptr [edx + 0Ch], ecx
mov ecx, dword ptr [eax]
sub esp, 010h
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov dword ptr [edx + 4], ecx
mov ecx, dword ptr [eax + 8]
mov eax, dword ptr [eax + 0Ch]
mov dword ptr [edx + 8], ecx
mov ecx, dword ptr [esp + 084h]
push ecx
push ebp
push ebx
push edi
mov dword ptr [edx + 0Ch], eax
call near ptr _ZN11CWaterLevel20RenderWaterRectangleEiiii7CRenParS0_S0_S0_
add esp, 050h
loc_6ebeb3:
pop edi
pop esi
pop ebp
pop ebx
add esp, 024h
ret
db 090h,090h,090h,090h,090h
.text ends
end
