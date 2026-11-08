.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CWorld14ClearScanCodesEv:near
extern _ZN6CWorld15ms_aLodPtrListsE:byte
extern _ZN6CWorld19ms_nCurrentScanCodeE:byte
extern _ZN9CRenderer16ms_fFarClipPlaneE:byte
extern __ftol2:near
extern sub_40c270:near
extern unk_858b48:byte
extern unk_858b4c:byte
public _ZN10CStreaming20AddLodsToRequestListERK7CVectorj
public loc_40c5c8
public loc_40c5e3
public loc_40c5f7
public loc_40c605
public loc_40c630
public loc_40c650
public loc_40c684
public loc_40c69a
.text segment byte public use32 'CODE'
_ZN10CStreaming20AddLodsToRequestListERK7CVectorj:
sub esp, 020h
mov eax, dword ptr ds:[_ZN9CRenderer16ms_fFarClipPlaneE]
push ebx
push ebp
push esi
mov dword ptr [esp + 0Ch], eax
push edi
mov edi, dword ptr [esp + 034h]
fld dword ptr [edi]
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 010h]
fadd dword ptr [edi]
fstp dword ptr [esp + 01Ch]
fld dword ptr [edi + 4]
fsub dword ptr [esp + 010h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 010h]
fadd dword ptr [edi + 4]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 024h]
fmul dword ptr ds:[unk_858b4c]
fadd dword ptr ds:[unk_858b48]
call near ptr __ftol2
fld dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858b4c]
xor ebx, ebx
test eax, eax
setle bl
fadd dword ptr ds:[unk_858b48]
dec ebx
and ebx, eax
mov dword ptr [esp + 028h], ebx
call near ptr __ftol2
fld dword ptr [esp + 01Ch]
fmul dword ptr ds:[unk_858b4c]
xor ecx, ecx
test eax, eax
setle cl
fadd dword ptr ds:[unk_858b48]
dec ecx
and ecx, eax
mov ebp, ecx
call near ptr __ftol2
mov esi, 01Dh
cmp eax, esi
mov dword ptr [esp + 014h], eax
jl short loc_40c5c8
mov dword ptr [esp + 014h], esi
loc_40c5c8:
fld dword ptr [esp + 018h]
fmul dword ptr ds:[unk_858b4c]
fadd dword ptr ds:[unk_858b48]
call near ptr __ftol2
cmp eax, esi
jge short loc_40c5e3
mov esi, eax
loc_40c5e3:
db 066h,081h,03Dh ; cmp word ptr [0xb7cd78], 0xffff
dd offset _ZN6CWorld19ms_nCurrentScanCodeE
db 0FFh,0FFh
jae short loc_40c5f7
inc word ptr ds:[_ZN6CWorld19ms_nCurrentScanCodeE]
jmp short loc_40c605
loc_40c5f7:
call near ptr _ZN6CWorld14ClearScanCodesEv
mov word ptr ds:[_ZN6CWorld19ms_nCurrentScanCodeE], 1
loc_40c605:
cmp ebp, esi
jg near ptr loc_40c69a
mov edx, ebp
imul edx, edx, 01Eh
add edx, ebx
sub esi, ebp
mov ebp, dword ptr [esp + 038h]
lea eax, [edx*4 + _ZN6CWorld15ms_aLodPtrListsE]
inc esi
mov dword ptr [esp + 034h], eax
mov dword ptr [esp + 02Ch], esi
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_40c630:
mov eax, dword ptr [esp + 014h]
cmp ebx, eax
jg short loc_40c684
mov ecx, dword ptr [esp + 028h]
mov esi, dword ptr [esp + 034h]
mov ebx, eax
sub ebx, ecx
inc ebx
jmp short loc_40c650
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
mov edi, edi
loc_40c650:
mov ecx, dword ptr [esp + 010h]
mov edx, dword ptr [esp + 018h]
mov eax, dword ptr [esp + 01Ch]
push ebp
push ecx
mov ecx, dword ptr [esp + 028h]
push edx
mov edx, dword ptr [esp + 030h]
push eax
mov eax, dword ptr [edi + 4]
push ecx
mov ecx, dword ptr [edi]
push edx
push eax
push ecx
push esi
call near ptr sub_40c270
add esp, 024h
add esi, 4
dec ebx
jne short loc_40c650
mov ebx, dword ptr [esp + 028h]
loc_40c684:
mov ecx, dword ptr [esp + 034h]
mov eax, dword ptr [esp + 02Ch]
add ecx, 078h
dec eax
mov dword ptr [esp + 034h], ecx
mov dword ptr [esp + 02Ch], eax
jne short loc_40c630
loc_40c69a:
pop edi
pop esi
pop ebp
pop ebx
add esp, 020h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
