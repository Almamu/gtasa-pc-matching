.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPathNode__GetCoors:near
extern _ZNK10CPlaceable8GetRightEv:near
extern CVector__Sub:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN6CWorld25FindObjectsKindaCollidingERK7CVectorfbPssPP7CEntitybbbbb:near
extern _ZNK8CVehicle23IsLawEnforcementVehicleEv:near
extern dotProduct:near
extern fZero:byte
extern sub_42c250:near
extern unk_858b90:byte
extern unk_858ca0:byte
extern unk_858ce8:byte
extern unk_96f854:byte
public _ZN8CCarCtrl23IsThisAnAppropriateNodeEP8CVehicle12CNodeAddressS2_S2_bb
public loc_42dae4
public loc_42daed
public loc_42db3a
public loc_42db59
public loc_42db7d
public loc_42dbac
public loc_42dbaf
public loc_42dc17
public loc_42dc51
public loc_42dc7d
public loc_42dca1
public loc_42dcc5
public loc_42dcdc
public loc_42dcdf
public loc_42dd21
public loc_42dd58
public loc_42dd88
public loc_42ddd1
public loc_42ddde
public loc_42de07
public loc_42de27
public loc_42de31
public loc_42de3b
public loc_42de54
public loc_42de68
.text segment byte public use32 'CODE'
_ZN8CCarCtrl23IsThisAnAppropriateNodeEP8CVehicle12CNodeAddressS2_S2_bb:
mov ecx, dword ptr [esp + 010h]
movzx eax, cx
mov eax, dword ptr [eax*4 + unk_96f854]
sub esp, 088h
test eax, eax
je short loc_42dae4
cmp word ptr [esp + 090h], cx
mov cx, word ptr [esp + 09Ah]
jne short loc_42daed
cmp word ptr [esp + 092h], cx
jne short loc_42daed
loc_42dae4:
xor al, al
add esp, 088h
ret
loc_42daed:
movzx edx, word ptr [esp + 094h]
push ebx
push ebp
mov ebp, dword ptr [esp + 09Ch]
shr ebp, 010h
imul ebp, ebp, 01Ch
push esi
mov esi, dword ptr [edx*4 + unk_96f854]
mov bl, byte ptr [ebp + esi*1 + 018h]
add ebp, esi
movzx esi, cx
imul esi, esi, 01Ch
mov cl, byte ptr [esi + eax*1 + 018h]
add esi, eax
mov al, bl
xor al, cl
test al, al
push edi
mov edi, dword ptr [esp + 09Ch]
jns short loc_42db3a
cmp word ptr [edi + 022h], 021Bh
db 0Fh,085h,097h,02h,00h,00h ; jne 0x42ddd1
loc_42db3a:
movzx eax, byte ptr [esi + 01Ah]
shr eax, 4
dec eax
cmp eax, 9
db 0Fh,087h,0BCh,02h,00h,00h ; ja 0x42de07
db 0Fh,0B6h,090h ; movzx edx, byte ptr [eax + 0x42de68]
dd offset loc_42de68
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x42de54]
dd offset loc_42de54
loc_42db59:
cmp byte ptr [edi + 04A4h], 2
je near ptr loc_42ddd1
mov eax, dword ptr [edi + 0460h]
test eax, eax
je short loc_42db7d
cmp byte ptr [eax + 0484h], 2
je near ptr loc_42ddd1
loc_42db7d:
movsx eax, word ptr [edi + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov al, byte ptr [ecx + 04Dh]
mov bl, 5
db 03Ah,0C3h ; cmp al, bl
je near ptr loc_42ddd1
mov al, byte ptr [esp + 0ACh]
test al, al
jne short loc_42dc17
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_42dbac
add eax, 030h
jmp short loc_42dbaf
loc_42dbac:
lea eax, [edi + 4]
loc_42dbaf:
push eax
lea edx, [esp + 054h]
push edx
mov ecx, esi
call near ptr CPathNode__GetCoors
push eax
lea eax, [esp + 088h]
push eax
call near ptr CVector__Sub
add esp, 0Ch
push eax
lea ecx, [esp + 03Ch]
push ecx
mov ecx, ebp
call near ptr CPathNode__GetCoors
push eax
lea edx, [esp + 070h]
push edx
mov ecx, esi
call near ptr CPathNode__GetCoors
push eax
lea eax, [esp + 020h]
push eax
call near ptr CVector__Sub
add esp, 0Ch
push eax
lea ecx, [esp + 028h]
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
fld dword ptr [eax + 8]
fcomp dword ptr ds:[fZero]
add esp, 0Ch
fnstsw ax
test ah, 5
jnp near ptr loc_42ddd1
loc_42dc17:
mov ecx, edi
call near ptr _ZNK8CVehicle23IsLawEnforcementVehicleEv
test al, al
jne near ptr loc_42ddd1
movsx edx, word ptr [edi + 022h]
mov eax, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
cmp byte ptr [eax + 04Dh], bl
je near ptr loc_42ddd1
mov edi, dword ptr [edi + 0460h]
test edi, edi
je short loc_42dc51
cmp dword ptr [edi + 0598h], 014h
je near ptr loc_42ddd1
loc_42dc51:
call near ptr sub_42c250
test al, al
jne near ptr loc_42ddd1
push 0
push 0
push 0
push 1
push 0
push 0
push 2
lea ecx, [esp + 02Ch]
push ecx
push 1
push 040A00000h
lea edx, [esp + 054h]
push edx
loc_42dc7d:
mov ecx, esi
call near ptr CPathNode__GetCoors
push eax
call near ptr _ZN6CWorld25FindObjectsKindaCollidingERK7CVectorfbPssPP7CEntitybbbbb
add esp, 02Ch
cmp word ptr [esp + 010h], 0
pop edi
pop esi
pop ebp
sete al
pop ebx
add esp, 088h
ret
loc_42dca1:
cmp byte ptr [edi + 04A4h], 2
je near ptr loc_42ddd1
mov eax, dword ptr [edi + 0460h]
test eax, eax
je short loc_42dcc5
cmp byte ptr [eax + 0484h], 2
je near ptr loc_42ddd1
loc_42dcc5:
mov al, byte ptr [esp + 0ACh]
test al, al
jne short loc_42dd21
mov eax, dword ptr [edi + 014h]
test eax, eax
je short loc_42dcdc
add eax, 030h
jmp short loc_42dcdf
loc_42dcdc:
lea eax, [edi + 4]
loc_42dcdf:
push eax
lea eax, [esp + 048h]
push eax
mov ecx, esi
call near ptr CPathNode__GetCoors
push eax
lea ecx, [esp + 064h]
push ecx
call near ptr CVector__Sub
add esp, 0Ch
push eax
lea edx, [esp + 078h]
push edx
mov ecx, edi
call near ptr _ZNK10CPlaceable8GetRightEv
push eax
call near ptr dotProduct
fcomp dword ptr ds:[fZero]
add esp, 8
fnstsw ax
test ah, 5
jnp near ptr loc_42ddd1
loc_42dd21:
mov ecx, edi
call near ptr _ZNK8CVehicle23IsLawEnforcementVehicleEv
test al, al
jne near ptr loc_42ddd1
movsx eax, word ptr [edi + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
cmp byte ptr [ecx + 04Dh], 5
je near ptr loc_42ddd1
mov edi, dword ptr [edi + 0460h]
test edi, edi
je short loc_42dd58
cmp dword ptr [edi + 0598h], 014h
je short loc_42ddd1
loc_42dd58:
call near ptr sub_42c250
test al, al
jne short loc_42ddd1
push 0
push 0
push 0
push 1
push 0
push 0
push 2
lea edx, [esp + 02Ch]
push edx
push 1
push 040A00000h
lea eax, [esp + 0B4h]
push eax
jmp near ptr loc_42dc7d
loc_42dd88:
mov al, byte ptr [esp + 0ACh]
test al, al
jne short loc_42ddd1
movsx edx, word ptr [edi + 022h]
mov eax, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [eax + 014h]
fld dword ptr [edx + 014h]
fcomp dword ptr ds:[unk_858ce8]
fnstsw ax
test ah, 041h
je short loc_42ddd1
fld dword ptr [edx + 0Ch]
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 041h
je short loc_42ddd1
fld dword ptr [edx + 010h]
fcomp dword ptr ds:[unk_858b90]
fnstsw ax
test ah, 041h
jne short loc_42de07
loc_42ddd1:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 088h
ret
loc_42ddde:
mov al, byte ptr [esp + 0ACh]
test al, al
jne short loc_42ddd1
movsx edx, word ptr [edi + 022h]
mov eax, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [eax + 014h]
fld dword ptr [edx + 014h]
fcomp dword ptr ds:[unk_858ca0]
fnstsw ax
test ah, 5
jnp short loc_42ddd1
loc_42de07:
cmp byte ptr [edi + 04A4h], 2
jne short loc_42de27
cmp byte ptr [edi + 03BAh], 1
jne short loc_42de27
mov dl, byte ptr [esi + 019h]
mov al, 4
db 084h,0D0h ; test al, dl
je short loc_42de27
test byte ptr [ebp + 019h], al
je short loc_42ddd1
loc_42de27:
test cl, 010h
je short loc_42de31
test bl, 010h
je short loc_42ddd1
loc_42de31:
test cl, 020h
je short loc_42de3b
test bl, 020h
je short loc_42ddd1
loc_42de3b:
mov cl, byte ptr [esp + 0ACh]
pop edi
pop esi
xor eax, eax
test cl, cl
pop ebp
sete al
pop ebx
add esp, 088h
ret
loc_42de54:
dd offset loc_42db59
dd offset loc_42dca1
dd offset loc_42ddde
dd offset loc_42dd88
dd offset loc_42de07
loc_42de68:
db 00h,01h,04h,04h,02h,04h,04h,03h,03h,02h,090h,090h,090h,090h,090h,090h
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
