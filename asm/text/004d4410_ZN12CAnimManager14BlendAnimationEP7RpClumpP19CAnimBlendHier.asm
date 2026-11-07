.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Znwj:near
extern _eh_handler_4d4410:near
extern dummy_4CEB70:near
extern ClumpOffset:byte
extern fOne:byte
extern fZero:byte
extern sub_4cea50:near
extern sub_4cefc0:near
extern sub_4d41c0:near
extern unk_85901c:byte
public _ZN12CAnimManager14BlendAnimationEP7RpClumpP19CAnimBlendHierarchyif
public loc_4d4460
public loc_4d4479
public loc_4d44cb
public loc_4d44eb
public loc_4d44f0
public loc_4d44f9
public loc_4d44fd
public loc_4d450c
public loc_4d4524
public loc_4d454f
public loc_4d4551
public loc_4d4587
public loc_4d45ad
public loc_4d45bd
public loc_4d45e8
public loc_4d45f4
.text segment byte public use32 'CODE'
_ZN12CAnimManager14BlendAnimationEP7RpClumpP19CAnimBlendHierarchyif:
push -1
push offset _eh_handler_4d4410
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 0Ch
mov eax, dword ptr ds:[ClumpOffset]
mov ecx, dword ptr [esp + 01Ch]
push ebx
mov ebx, dword ptr [esp + 028h]
push ebp
mov ebp, dword ptr [eax + ecx*1]
push esi
mov esi, dword ptr [ebp]
shr ebx, 4
push edi
xor edi, edi
and bl, 1
cmp esi, edi
mov dword ptr [esp + 018h], edi
mov dword ptr [esp + 010h], edi
mov dword ptr [esp + 014h], ebp
je near ptr loc_4d4524
jmp short loc_4d4460
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_4d4460:
mov edi, dword ptr [esi + 010h]
test edi, edi
lea ecx, [esi - 4]
je short loc_4d4479
cmp edi, dword ptr [esp + 030h]
jne short loc_4d4479
mov dword ptr [esp + 010h], ecx
jmp near ptr loc_4d450c
loc_4d4479:
mov dx, word ptr [ecx + 02Eh]
mov al, dl
shr al, 4
and al, 1
db 03Ah,0C3h ; cmp al, bl
jne near ptr loc_4d450c
fld dword ptr [ecx + 018h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jne short loc_4d44f0
fld dword ptr [ecx + 01Ch]
fld dword ptr [ecx + 018h]
fmul dword ptr [esp + 038h]
fchs
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 5
jnp short loc_4d44cb
test bl, bl
je short loc_4d44cb
mov eax, dword ptr [edi + 0Ch]
mov ebp, dword ptr [esp + 030h]
cmp eax, dword ptr [ebp + 0Ch]
jne short loc_4d44f9
test eax, eax
je short loc_4d44f9
mov ebp, dword ptr [esp + 014h]
loc_4d44cb:
fld dword ptr [ecx + 018h]
fmul dword ptr [esp + 038h]
fchs
fld dword ptr ds:[unk_85901c]
fcomp st(1)
fnstsw ax
test ah, 5
jp short loc_4d44eb
fstp st(0)
fld dword ptr ds:[unk_85901c]
loc_4d44eb:
fstp dword ptr [ecx + 01Ch]
jmp short loc_4d44fd
loc_4d44f0:
mov dword ptr [ecx + 01Ch], 0BF800000h
jmp short loc_4d44fd
loc_4d44f9:
mov ebp, dword ptr [esp + 014h]
loc_4d44fd:
or edx, 4
mov word ptr [ecx + 02Eh], dx
mov dword ptr [esp + 018h], 1
loc_4d450c:
mov esi, dword ptr [esi]
test esi, esi
jne near ptr loc_4d4460
mov esi, dword ptr [esp + 010h]
test esi, esi
jne near ptr loc_4d45bd
xor edi, edi
loc_4d4524:
push 03Ch
call near ptr _Znwj
add esp, 4
mov dword ptr [esp + 014h], eax
cmp eax, edi
mov dword ptr [esp + 024h], edi
je short loc_4d454f
mov ecx, dword ptr [esp + 030h]
mov edx, dword ptr [esp + 02Ch]
push ecx
push edx
mov ecx, eax
call near ptr sub_4cefc0
mov esi, eax
jmp short loc_4d4551
loc_4d454f:
xor esi, esi
loc_4d4551:
mov ax, word ptr [esp + 034h]
mov ecx, esi
mov dword ptr [esp + 024h], 0FFFFFFFFh
mov dword ptr [esp + 010h], esi
mov word ptr [esi + 02Eh], ax
call near ptr sub_4cea50
mov ecx, dword ptr [esp + 030h]
push ecx
call near ptr sub_4d41c0
mov ecx, dword ptr [ebp]
add esp, 4
cmp ecx, edi
lea eax, [esi + 4]
je short loc_4d4587
mov dword ptr [ecx + 4], eax
loc_4d4587:
mov edx, dword ptr [ebp]
mov dword ptr [eax], edx
mov dword ptr [eax + 4], ebp
push edi
mov ecx, esi
mov dword ptr [ebp], eax
call near ptr dummy_4CEB70
cmp dword ptr [esp + 018h], edi
jne short loc_4d45ad
test bl, bl
jne short loc_4d45ad
mov dword ptr [esi + 018h], 03F800000h
jmp short loc_4d45f4
loc_4d45ad:
mov eax, dword ptr [esp + 038h]
mov dword ptr [esi + 018h], edi
mov dword ptr [esi + 01Ch], eax
mov esi, dword ptr [esp + 010h]
jmp short loc_4d45e8
loc_4d45bd:
fld dword ptr [esi + 018h]
mov ecx, dword ptr [esi + 014h]
fsubr dword ptr ds:[fOne]
fmul dword ptr [esp + 038h]
fstp dword ptr [esi + 01Ch]
fld dword ptr [esi + 020h]
fld dword ptr [ecx + 010h]
fcompp
fnstsw ax
test ah, 044h
jp short loc_4d45e8
push 0
mov ecx, esi
call near ptr dummy_4CEB70
loc_4d45e8:
mov edx, dword ptr [esi + 014h]
push edx
call near ptr sub_4d41c0
add esp, 4
loc_4d45f4:
mov ecx, dword ptr [esp + 01Ch]
pop edi
mov eax, esi
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 018h
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
