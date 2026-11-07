.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN15ProcObjectMan_c22ProcessTriangleRemovedEP12CPlantLocTri:near
extern _ZN17CPlantSurfPropMgr17GetSurfPropertiesEt:near
extern g_procObjMan:byte
extern unk_c03984:byte
extern unk_c03988:byte
extern unk_c03994:byte
public _ZN12CPlantLocTri7ReleaseEv
public loc_5db6ed
public loc_5db712
public loc_5db71e
public loc_5db72a
public loc_5db746
public loc_5db754
public loc_5db783
public loc_5db78f
public loc_5db79b
public loc_5db7b6
.text segment byte public use32 'CODE'
_ZN12CPlantLocTri7ReleaseEv:
xor eax, eax
push esi
mov esi, ecx
mov dword ptr [esi + 040h], eax
mov word ptr [esi + 044h], ax
test byte ptr [esi + 048h], 4
je short loc_5db6ed
push esi
mov ecx, offset g_procObjMan
call near ptr _ZN15ProcObjectMan_c22ProcessTriangleRemovedEP12CPlantLocTri
loc_5db6ed:
mov al, byte ptr [esi + 048h]
test al, 2
je short loc_5db754
test al, 1
jne short loc_5db754
mov eax, dword ptr [esi + 050h]
xor edx, edx
cmp eax, edx
jne short loc_5db712
mov eax, dword ptr [esi + 04Ch]
cmp eax, edx
mov dword ptr ds:[unk_c03994], eax
je short loc_5db72a
mov dword ptr [eax + 050h], edx
jmp short loc_5db72a
loc_5db712:
mov ecx, dword ptr [esi + 04Ch]
cmp ecx, edx
jne short loc_5db71e
mov dword ptr [eax + 04Ch], edx
jmp short loc_5db72a
loc_5db71e:
mov dword ptr [ecx + 050h], eax
mov ecx, dword ptr [esi + 050h]
mov eax, dword ptr [esi + 04Ch]
mov dword ptr [ecx + 04Ch], eax
loc_5db72a:
mov ecx, dword ptr ds:[unk_c03984]
mov dword ptr [esi + 04Ch], ecx
mov dword ptr [esi + 050h], edx
mov dword ptr ds:[unk_c03984], esi
mov eax, dword ptr [esi + 04Ch]
cmp eax, edx
je short loc_5db746
mov dword ptr [eax + 050h], esi
loc_5db746:
mov al, byte ptr [esi + 048h]
and al, 0F8h
mov byte ptr [esi + 046h], 0FEh
mov byte ptr [esi + 048h], al
pop esi
ret
loc_5db754:
movzx dx, byte ptr [esi + 046h]
push edx
call near ptr _ZN17CPlantSurfPropMgr17GetSurfPropertiesEt
movzx ecx, word ptr [eax]
mov eax, dword ptr [esi + 050h]
xor edx, edx
add esp, 4
cmp eax, edx
lea ecx, [ecx*4 + unk_c03988]
jne short loc_5db783
mov eax, dword ptr [esi + 04Ch]
cmp eax, edx
mov dword ptr [ecx], eax
je short loc_5db79b
mov dword ptr [eax + 050h], edx
jmp short loc_5db79b
loc_5db783:
mov ecx, dword ptr [esi + 04Ch]
cmp ecx, edx
jne short loc_5db78f
mov dword ptr [eax + 04Ch], edx
jmp short loc_5db79b
loc_5db78f:
mov dword ptr [ecx + 050h], eax
mov eax, dword ptr [esi + 050h]
mov ecx, dword ptr [esi + 04Ch]
mov dword ptr [eax + 04Ch], ecx
loc_5db79b:
mov eax, dword ptr ds:[unk_c03984]
mov dword ptr [esi + 04Ch], eax
mov dword ptr [esi + 050h], edx
mov dword ptr ds:[unk_c03984], esi
mov eax, dword ptr [esi + 04Ch]
cmp eax, edx
je short loc_5db7b6
mov dword ptr [eax + 050h], esi
loc_5db7b6:
mov al, byte ptr [esi + 048h]
and al, 0F8h
mov byte ptr [esi + 046h], 0FFh
mov byte ptr [esi + 048h], al
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
