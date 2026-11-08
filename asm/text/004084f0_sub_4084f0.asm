.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN5CGame8currAreaE:byte
extern _ZN6CWorld11ms_aSectorsE:byte
extern _ZN6CWorld17ms_aRepeatSectorsE:byte
extern __ftol2:near
extern _floor:near
extern unk_858a10:byte
extern unk_858a14:byte
extern unk_858b34:byte
extern unk_858b38:byte
public sub_4084f0
public loc_40850a
public loc_4085ac
public loc_4085b8
public loc_4085fe
public loc_408600
public loc_40864d
public loc_408651
public loc_408699
public loc_40869d
public loc_4086b0
public loc_4086d4
public loc_4086d8
public loc_4086ec
public loc_4086fa
public loc_408722
public loc_408739
public loc_408745
public loc_408749
public loc_408750
public loc_408769
public loc_408775
public loc_408779
public loc_408780
public loc_408799
public loc_4087a5
public loc_4087a9
public loc_4087be
public loc_4087d0
.text segment byte public use32 'CODE'
sub_4084f0:
mov eax, dword ptr ds:[_ZN5CGame8currAreaE]
fld dword ptr ds:[unk_858a14]
sub esp, 014h
test eax, eax
je short loc_40850a
fstp st(0)
fld dword ptr ds:[unk_858a10]
loc_40850a:
push ebp
push esi
mov esi, dword ptr [esp + 020h]
fld dword ptr [esi]
push edi
fsub st(0), st(1)
sub esp, 8
fstp dword ptr [esp + 02Ch]
fld st(0)
fadd dword ptr [esi]
fstp dword ptr [esp + 018h]
fld dword ptr [esi + 4]
fsub st(0), st(1)
fstp dword ptr [esp + 01Ch]
fadd dword ptr [esi + 4]
fstp dword ptr [esp + 020h]
fld dword ptr [esi]
fmul dword ptr ds:[unk_858b38]
fadd dword ptr ds:[unk_858b34]
fstp qword ptr [esp]
call near ptr _floor
fstp st(0)
fld dword ptr [esi + 4]
fmul dword ptr ds:[unk_858b38]
fadd dword ptr ds:[unk_858b34]
fstp qword ptr [esp]
call near ptr _floor
fstp st(0)
fld dword ptr [esp + 02Ch]
fmul dword ptr ds:[unk_858b38]
fadd dword ptr ds:[unk_858b34]
fst dword ptr [esp + 02Ch]
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
test eax, eax
jle short loc_4085ac
fld dword ptr [esp + 024h]
sub esp, 8
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
mov ebp, eax
mov dword ptr [esp + 0Ch], ebp
jmp short loc_4085b8
loc_4085ac:
mov dword ptr [esp + 0Ch], 0
mov ebp, dword ptr [esp + 0Ch]
loc_4085b8:
fld dword ptr [esp + 014h]
sub esp, 8
fmul dword ptr ds:[unk_858b38]
fadd dword ptr ds:[unk_858b34]
fst dword ptr [esp + 02Ch]
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
test eax, eax
jle short loc_4085fe
fld dword ptr [esp + 024h]
sub esp, 8
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
mov esi, eax
jmp short loc_408600
loc_4085fe:
xor esi, esi
loc_408600:
fld dword ptr [esp + 010h]
sub esp, 8
fmul dword ptr ds:[unk_858b38]
fadd dword ptr ds:[unk_858b34]
fst dword ptr [esp + 02Ch]
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
mov edi, 077h
cmp eax, edi
jge short loc_40864d
fld dword ptr [esp + 024h]
sub esp, 8
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
mov dword ptr [esp + 024h], eax
jmp short loc_408651
loc_40864d:
mov dword ptr [esp + 024h], edi
loc_408651:
fld dword ptr [esp + 018h]
sub esp, 8
fmul dword ptr ds:[unk_858b38]
fadd dword ptr ds:[unk_858b34]
fst dword ptr [esp + 018h]
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
cmp eax, edi
jge short loc_408699
fld dword ptr [esp + 010h]
sub esp, 8
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
call near ptr __ftol2
mov dword ptr [esp + 010h], eax
jmp short loc_40869d
loc_408699:
mov dword ptr [esp + 010h], edi
loc_40869d:
cmp esi, dword ptr [esp + 010h]
mov edx, esi
mov dword ptr [esp + 014h], edx
jg near ptr loc_4087d0
push ebx
mov edi, edi
loc_4086b0:
cmp ebp, dword ptr [esp + 028h]
jg near ptr loc_4087be
xor eax, eax
test edx, edx
setle al
dec eax
and eax, edx
and edx, 0Fh
shl edx, 4
mov dword ptr [esp + 020h], eax
mov dword ptr [esp + 01Ch], edx
jmp short loc_4086d8
loc_4086d4:
mov edx, dword ptr [esp + 01Ch]
loc_4086d8:
xor ecx, ecx
test ebp, ebp
setle cl
dec ecx
and ecx, ebp
cmp ecx, 077h
jl short loc_4086ec
mov ecx, 077h
loc_4086ec:
mov eax, dword ptr [esp + 020h]
cmp eax, 077h
jl short loc_4086fa
mov eax, 077h
loc_4086fa:
imul eax, eax, 078h
add eax, ecx
mov esi, dword ptr [eax*8 + _ZN6CWorld11ms_aSectorsE]
lea ebx, [eax*8 + _ZN6CWorld11ms_aSectorsE]
mov eax, ebp
and eax, 0Fh
add eax, edx
test esi, esi
lea edi, [eax + eax*2]
lea edi, [edi*4 + _ZN6CWorld17ms_aRepeatSectorsE]
je short loc_408749
loc_408722:
mov ecx, dword ptr [esi]
mov al, byte ptr [ecx + 02Fh]
mov esi, dword ptr [esi + 4]
movzx edx, al
cmp edx, dword ptr ds:[_ZN5CGame8currAreaE]
je short loc_408739
cmp al, 0Dh
jne short loc_408745
loc_408739:
mov eax, dword ptr [ecx + 018h]
test eax, eax
jne short loc_408745
mov eax, dword ptr [ecx]
call dword ptr [eax + 01Ch]
loc_408745:
test esi, esi
jne short loc_408722
loc_408749:
mov esi, dword ptr [edi + 8]
test esi, esi
je short loc_408779
loc_408750:
mov ecx, dword ptr [esi]
mov al, byte ptr [ecx + 02Fh]
mov edi, dword ptr ds:[_ZN5CGame8currAreaE]
mov esi, dword ptr [esi + 4]
movzx edx, al
cmp edx, edi
je short loc_408769
cmp al, 0Dh
jne short loc_408775
loc_408769:
mov eax, dword ptr [ecx + 018h]
test eax, eax
jne short loc_408775
mov eax, dword ptr [ecx]
call dword ptr [eax + 01Ch]
loc_408775:
test esi, esi
jne short loc_408750
loc_408779:
mov esi, dword ptr [ebx + 4]
test esi, esi
je short loc_4087a9
loc_408780:
mov ecx, dword ptr [esi]
mov al, byte ptr [ecx + 02Fh]
mov edi, dword ptr ds:[_ZN5CGame8currAreaE]
mov esi, dword ptr [esi + 4]
movzx edx, al
cmp edx, edi
je short loc_408799
cmp al, 0Dh
jne short loc_4087a5
loc_408799:
mov eax, dword ptr [ecx + 018h]
test eax, eax
jne short loc_4087a5
mov eax, dword ptr [ecx]
call dword ptr [eax + 01Ch]
loc_4087a5:
test esi, esi
jne short loc_408780
loc_4087a9:
mov eax, dword ptr [esp + 028h]
inc ebp
cmp ebp, eax
jle near ptr loc_4086d4
mov ebp, dword ptr [esp + 010h]
mov edx, dword ptr [esp + 018h]
loc_4087be:
mov eax, dword ptr [esp + 014h]
inc edx
cmp edx, eax
mov dword ptr [esp + 018h], edx
jle near ptr loc_4086b0
pop ebx
loc_4087d0:
pop edi
pop esi
pop ebp
add esp, 014h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
