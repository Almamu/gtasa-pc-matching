.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CWorld24CameraToIgnoreThisObjectEP7CEntity:near
extern _ZN10CPlaceable14AllocateMatrixEv:near
extern _ZN6CWorld13pIgnoreEntityE:byte
extern _ZN6CWorld19ms_nCurrentScanCodeE:byte
extern _ZN7CEntity11GetColModelEv:near
extern _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix:near
extern sub_417730:near
public sub_564970
public loc_564990
public loc_5649c3
public loc_5649dd
public loc_5649fd
public loc_564a03
public loc_564a07
public loc_564a0e
.text segment byte public use32 'CODE'
sub_564970:
mov eax, dword ptr [esp + 4]
push ebx
push ebp
mov ebp, dword ptr [eax]
test ebp, ebp
push esi
push edi
je near ptr loc_564a07
mov ebx, dword ptr [esp + 018h]
mov ax, word ptr ds:[_ZN6CWorld19ms_nCurrentScanCodeE]
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_564990:
mov esi, dword ptr [ebp]
cmp word ptr [esi + 02Ch], ax
mov ebp, dword ptr [ebp + 4]
je short loc_564a03
test byte ptr [esi + 01Ch], 1
je short loc_564a03
mov word ptr [esi + 02Ch], ax
cmp esi, dword ptr ds:[_ZN6CWorld13pIgnoreEntityE]
je short loc_5649fd
mov al, byte ptr [esp + 020h]
test al, al
je short loc_5649c3
push esi
call near ptr _ZN6CWorld24CameraToIgnoreThisObjectEP7CEntity
add esp, 4
test al, al
jne short loc_5649fd
loc_5649c3:
mov eax, dword ptr [esi + 014h]
test eax, eax
jne short loc_5649dd
mov ecx, esi
call near ptr _ZN10CPlaceable14AllocateMatrixEv
mov ecx, dword ptr [esi + 014h]
push ecx
lea ecx, [esi + 4]
call near ptr _ZNK16CSimpleTransform12UpdateMatrixEP7CMatrix
loc_5649dd:
mov edx, dword ptr [esp + 01Ch]
mov edi, dword ptr [esi + 014h]
push 0
push edx
mov ecx, esi
call near ptr _ZN7CEntity11GetColModelEv
push eax
push edi
push ebx
call near ptr sub_417730
add esp, 014h
test al, al
jne short loc_564a0e
loc_5649fd:
mov ax, word ptr ds:[_ZN6CWorld19ms_nCurrentScanCodeE]
loc_564a03:
test ebp, ebp
jne short loc_564990
loc_564a07:
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
ret
loc_564a0e:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
