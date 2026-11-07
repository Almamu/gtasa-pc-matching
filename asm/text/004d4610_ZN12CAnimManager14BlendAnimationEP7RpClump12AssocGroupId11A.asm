.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN12CAnimManager19ms_aAnimAssocGroupsE:byte
extern dummy_4CEB70:near
extern ClumpOffset:byte
extern fOne:byte
extern fZero:byte
extern sub_4ce090:near
extern sub_4d3b30:near
extern sub_4d41c0:near
extern unk_85901c:byte
public _ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf
public loc_4d4695
public loc_4d46ae
public loc_4d46c9
public loc_4d46ed
public loc_4d46f1
public loc_4d4718
public loc_4d472f
public loc_4d4734
public loc_4d473d
public loc_4d473f
public loc_4d4752
public loc_4d4764
public loc_4d479b
public loc_4d47af
public loc_4d47da
.text segment byte public use32 'CODE'
_ZN12CAnimManager14BlendAnimationEP7RpClump12AssocGroupId11AnimationIdf:
sub esp, 014h
mov ecx, dword ptr [esp + 018h]
mov edx, dword ptr ds:[_ZN12CAnimManager19ms_aAnimAssocGroupsE]
push ebx
push ebp
mov ebp, dword ptr [esp + 028h]
push esi
mov esi, dword ptr [esp + 028h]
xor eax, eax
mov dword ptr [esp + 01Ch], eax
mov dword ptr [esp + 010h], eax
mov dword ptr [esp + 018h], eax
mov eax, dword ptr ds:[ClumpOffset]
push edi
mov edi, dword ptr [eax + ecx*1]
lea esi, [esi + esi*4]
shl esi, 2
push ebp
lea ecx, [esi + edx*1]
call near ptr sub_4ce090
mov al, byte ptr [eax + 0Ah]
shr al, 5
and al, 1
mov byte ptr [esp + 013h], al
mov eax, dword ptr ds:[_ZN12CAnimManager19ms_aAnimAssocGroupsE]
push ebp
lea ecx, [esi + eax*1]
call near ptr sub_4ce090
mov bl, byte ptr [eax + 0Ah]
mov ecx, dword ptr ds:[_ZN12CAnimManager19ms_aAnimAssocGroupsE]
shr bl, 4
push ebp
add ecx, esi
and bl, 1
call near ptr sub_4ce090
mov edi, dword ptr [edi]
xor edx, edx
mov dx, word ptr [eax + 0Ah]
shr edx, 0Fh
and dl, 1
test edi, edi
je near ptr loc_4d4764
loc_4d4695:
mov al, byte ptr [esp + 013h]
test al, al
lea ecx, [edi - 4]
je short loc_4d46ae
mov al, byte ptr [ecx + 02Eh]
shr al, 5
test al, 1
je short loc_4d46ae
mov dword ptr [esp + 01Ch], ecx
loc_4d46ae:
movsx eax, word ptr [ecx + 02Ch]
cmp eax, ebp
jne short loc_4d46c9
movsx eax, word ptr [ecx + 0Eh]
cmp eax, dword ptr [esp + 02Ch]
jne short loc_4d46c9
mov dword ptr [esp + 014h], ecx
jmp near ptr loc_4d4752
loc_4d46c9:
xor eax, eax
mov ax, word ptr [ecx + 02Eh]
mov dword ptr [esp + 018h], eax
shr al, 4
and al, 1
db 03Ah,0C3h ; cmp al, bl
jne short loc_4d4752
mov eax, dword ptr [esp + 018h]
shr eax, 0Fh
test dl, dl
je short loc_4d46ed
test al, 1
jne short loc_4d46f1
jmp short loc_4d4752
loc_4d46ed:
test al, 1
jne short loc_4d4752
loc_4d46f1:
fld dword ptr [ecx + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_4d4734
fld dword ptr [esp + 034h]
fmul dword ptr [ecx + 018h]
fchs
fcom dword ptr [ecx + 01Ch]
fnstsw ax
test ah, 5
jnp short loc_4d4718
test bl, bl
jne short loc_4d473d
loc_4d4718:
fld dword ptr ds:[unk_85901c]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_4d472f
fstp st(0)
fld dword ptr ds:[unk_85901c]
loc_4d472f:
fstp dword ptr [ecx + 01Ch]
jmp short loc_4d473f
loc_4d4734:
mov dword ptr [ecx + 01Ch], 0BF800000h
jmp short loc_4d473f
loc_4d473d:
fstp st(0)
loc_4d473f:
mov esi, dword ptr [esp + 018h]
or esi, 4
mov word ptr [ecx + 02Eh], si
mov dword ptr [esp + 020h], 1
loc_4d4752:
mov edi, dword ptr [edi]
test edi, edi
jne near ptr loc_4d4695
mov esi, dword ptr [esp + 014h]
test esi, esi
jne short loc_4d47af
loc_4d4764:
mov ecx, dword ptr [esp + 02Ch]
mov edx, dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 028h]
push ebp
push ecx
push edx
push eax
call near ptr sub_4d3b30
mov ecx, dword ptr [esp + 030h]
add esp, 010h
test ecx, ecx
mov dword ptr [esp + 014h], eax
jne short loc_4d479b
test bl, bl
jne short loc_4d479b
pop edi
pop esi
pop ebp
mov dword ptr [eax + 018h], 03F800000h
pop ebx
add esp, 014h
ret
loc_4d479b:
mov ecx, dword ptr [esp + 034h]
mov esi, dword ptr [esp + 014h]
mov dword ptr [eax + 018h], 0
mov dword ptr [eax + 01Ch], ecx
jmp short loc_4d47da
loc_4d47af:
fld dword ptr [esi + 018h]
mov edx, dword ptr [esi + 014h]
fsubr dword ptr ds:[fOne]
fmul dword ptr [esp + 034h]
fstp dword ptr [esi + 01Ch]
fld dword ptr [esi + 020h]
fld dword ptr [edx + 010h]
fcompp
fnstsw ax
test ah, 044h
jp short loc_4d47da
push 0
mov ecx, esi
call near ptr dummy_4CEB70
loc_4d47da:
mov eax, dword ptr [esi + 014h]
push eax
call near ptr sub_4d41c0
add esp, 4
pop edi
mov eax, esi
pop esi
pop ebp
pop ebx
add esp, 014h
ret
.text ends
end
