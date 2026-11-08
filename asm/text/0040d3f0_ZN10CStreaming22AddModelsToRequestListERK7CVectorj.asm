.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN5CGame8currAreaE:byte
extern _ZN6CWorld11ms_aSectorsE:byte
extern _ZN6CWorld14ClearScanCodesEv:near
extern _ZN6CWorld17ms_aRepeatSectorsE:byte
extern _ZN6CWorld19ms_nCurrentScanCodeE:byte
extern __ftol2:near
extern _floor:near
extern sub_40c270:near
extern sub_40c450:near
extern unk_858b34:byte
extern unk_858b38:byte
public _ZN10CStreaming22AddModelsToRequestListERK7CVectorj
public loc_40d412
public loc_40d4d8
public loc_40d4dc
public loc_40d520
public loc_40d56d
public loc_40d571
public loc_40d5b9
public loc_40d5bd
public loc_40d5d1
public loc_40d5df
public loc_40d610
public loc_40d655
public loc_40d661
public loc_40d675
public loc_40d683
public loc_40d6d6
public loc_40d76b
public loc_40d795
public loc_40d7ab
.text segment byte public use32 'CODE'
_ZN10CStreaming22AddModelsToRequestListERK7CVectorj:
sub esp, 044h
mov eax, dword ptr ds:[_ZN5CGame8currAreaE]
push ebx
push ebp
xor ebx, ebx
cmp eax, ebx
push esi
push edi
mov dword ptr [esp + 010h], 042A00000h
je short loc_40d412
mov dword ptr [esp + 010h], 042200000h
loc_40d412:
mov esi, dword ptr [esp + 058h]
fld dword ptr [esi]
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 010h]
fadd dword ptr [esi]
fstp dword ptr [esp + 018h]
fld dword ptr [esi + 4]
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 010h]
fadd dword ptr [esi + 4]
fstp dword ptr [esp + 014h]
fld dword ptr [esp + 010h]
fmul dword ptr ds:[unk_858b38]
call near ptr __ftol2
fld dword ptr [esi]
fmul dword ptr ds:[unk_858b38]
sub esp, 8
mov dword ptr [esp + 03Ch], eax
fadd dword ptr ds:[unk_858b34]
fstp qword ptr [esp]
call near ptr _floor
call near ptr __ftol2
fld dword ptr [esi + 4]
fmul dword ptr ds:[unk_858b38]
mov dword ptr [esp + 030h], eax
fadd dword ptr ds:[unk_858b34]
fstp qword ptr [esp]
call near ptr _floor
call near ptr __ftol2
fld dword ptr [esp + 028h]
fmul dword ptr ds:[unk_858b38]
mov edi, eax
fadd dword ptr ds:[unk_858b34]
fst dword ptr [esp + 060h]
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
test eax, eax
jle short loc_40d4d8
fld dword ptr [esp + 058h]
sub esp, 8
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
mov dword ptr [esp + 058h], eax
jmp short loc_40d4dc
loc_40d4d8:
mov dword ptr [esp + 058h], ebx
loc_40d4dc:
fld dword ptr [esp + 01Ch]
sub esp, 8
fmul dword ptr ds:[unk_858b38]
fadd dword ptr ds:[unk_858b34]
fst dword ptr [esp + 038h]
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
test eax, eax
jle short loc_40d520
fld dword ptr [esp + 030h]
sub esp, 8
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
mov ebx, eax
loc_40d520:
fld dword ptr [esp + 018h]
sub esp, 8
fmul dword ptr ds:[unk_858b38]
fadd dword ptr ds:[unk_858b34]
fst dword ptr [esp + 038h]
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
mov ebp, 077h
cmp eax, ebp
jge short loc_40d56d
fld dword ptr [esp + 030h]
sub esp, 8
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
mov dword ptr [esp + 02Ch], eax
jmp short loc_40d571
loc_40d56d:
mov dword ptr [esp + 02Ch], ebp
loc_40d571:
fld dword ptr [esp + 014h]
sub esp, 8
fmul dword ptr ds:[unk_858b38]
fadd dword ptr ds:[unk_858b34]
fst dword ptr [esp + 038h]
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
cmp eax, ebp
jge short loc_40d5b9
fld dword ptr [esp + 030h]
sub esp, 8
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
mov dword ptr [esp + 030h], eax
jmp short loc_40d5bd
loc_40d5b9:
mov dword ptr [esp + 030h], ebp
loc_40d5bd:
db 066h,081h,03Dh ; cmp word ptr [0xb7cd78], 0xffff
dd offset _ZN6CWorld19ms_nCurrentScanCodeE
db 0FFh,0FFh
jae short loc_40d5d1
inc word ptr ds:[_ZN6CWorld19ms_nCurrentScanCodeE]
jmp short loc_40d5df
loc_40d5d1:
call near ptr _ZN6CWorld14ClearScanCodesEv
mov word ptr ds:[_ZN6CWorld19ms_nCurrentScanCodeE], 1
loc_40d5df:
mov ecx, dword ptr [esp + 030h]
mov eax, ebx
sub eax, edi
cmp ebx, ecx
mov dword ptr [esp + 038h], eax
mov dword ptr [esp + 03Ch], ebx
jg near ptr loc_40d7ab
mov ecx, dword ptr [esp + 058h]
mov edx, dword ptr [esp + 028h]
mov ebp, dword ptr [esp + 05Ch]
sub ecx, edx
mov dword ptr [esp + 050h], ecx
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_40d610:
mov edi, dword ptr [esp + 058h]
mov edx, dword ptr [esp + 02Ch]
cmp edi, edx
mov dword ptr [esp + 024h], ecx
mov dword ptr [esp + 028h], edi
jg near ptr loc_40d795
mov edx, dword ptr [esp + 034h]
xor ecx, ecx
test ebx, ebx
setle cl
dec ecx
and ecx, ebx
and ebx, 0Fh
shl ebx, 4
dec edx
imul edx, edx
imul eax, eax
mov dword ptr [esp + 048h], ecx
mov dword ptr [esp + 044h], ebx
mov dword ptr [esp + 040h], edx
mov dword ptr [esp + 04Ch], eax
jmp short loc_40d661
loc_40d655:
mov edx, dword ptr [esp + 040h]
mov ebx, dword ptr [esp + 044h]
mov edi, dword ptr [esp + 028h]
loc_40d661:
xor ecx, ecx
test edi, edi
setle cl
dec ecx
and ecx, edi
cmp ecx, 077h
jl short loc_40d675
mov ecx, 077h
loc_40d675:
mov eax, dword ptr [esp + 048h]
cmp eax, 077h
jl short loc_40d683
mov eax, 077h
loc_40d683:
imul eax, eax, 078h
add eax, ecx
mov ecx, dword ptr [esp + 04Ch]
lea edi, [eax*8 + _ZN6CWorld11ms_aSectorsE]
mov eax, dword ptr [esp + 028h]
and eax, 0Fh
add eax, ebx
lea ebx, [eax + eax*2]
mov eax, dword ptr [esp + 024h]
imul eax, eax
add eax, ecx
cmp eax, edx
lea ebx, [ebx*4 + _ZN6CWorld17ms_aRepeatSectorsE]
jg short loc_40d6d6
push ebp
push edi
call near ptr sub_40c450
push ebp
add ebx, 8
push ebx
call near ptr sub_40c450
push ebp
add edi, 4
push edi
call near ptr sub_40c450
add esp, 018h
jmp near ptr loc_40d76b
loc_40d6d6:
mov ecx, dword ptr [esp + 034h]
add ecx, 2
mov edx, ecx
imul edx, ecx
cmp eax, edx
jg near ptr loc_40d76b
mov eax, dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [esp + 018h]
push ebp
push eax
mov eax, dword ptr [esp + 024h]
push ecx
mov ecx, dword ptr [esp + 02Ch]
push edx
mov edx, dword ptr [esi + 4]
push eax
mov eax, dword ptr [esi]
push ecx
push edx
push eax
push edi
call near ptr sub_40c270
mov ecx, dword ptr [esp + 034h]
mov edx, dword ptr [esp + 038h]
mov eax, dword ptr [esp + 03Ch]
push ebp
push ecx
mov ecx, dword ptr [esp + 048h]
push edx
mov edx, dword ptr [esp + 050h]
push eax
mov eax, dword ptr [esi + 4]
push ecx
mov ecx, dword ptr [esi]
push edx
push eax
push ecx
add ebx, 8
push ebx
call near ptr sub_40c270
mov edx, dword ptr [esp + 058h]
mov eax, dword ptr [esp + 05Ch]
mov ecx, dword ptr [esp + 060h]
add esp, 048h
push ebp
push edx
mov edx, dword ptr [esp + 024h]
push eax
mov eax, dword ptr [esp + 02Ch]
push ecx
mov ecx, dword ptr [esi + 4]
push edx
mov edx, dword ptr [esi]
push eax
push ecx
push edx
add edi, 4
push edi
call near ptr sub_40c270
add esp, 024h
loc_40d76b:
mov edi, dword ptr [esp + 024h]
mov eax, dword ptr [esp + 028h]
mov ecx, dword ptr [esp + 02Ch]
inc edi
inc eax
cmp eax, ecx
mov dword ptr [esp + 024h], edi
mov dword ptr [esp + 028h], eax
jle near ptr loc_40d655
mov ecx, dword ptr [esp + 050h]
mov ebx, dword ptr [esp + 03Ch]
mov eax, dword ptr [esp + 038h]
loc_40d795:
mov edx, dword ptr [esp + 030h]
inc eax
inc ebx
cmp ebx, edx
mov dword ptr [esp + 038h], eax
mov dword ptr [esp + 03Ch], ebx
jle near ptr loc_40d610
loc_40d7ab:
pop edi
pop esi
pop ebp
pop ebx
add esp, 044h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
