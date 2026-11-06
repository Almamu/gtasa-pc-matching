.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN16FurnitureGroup_c4InitEv:near
extern _ZN17InteriorManager_c20ReturnInteriorToPoolEP10Interior_c:near
extern _ZN18FurnitureManager_c13LoadFurnitureEv:near
extern _ZN6List_c7AddItemEP10ListItem_c:near
extern g_currFurnitureId:byte
extern g_currSubGroupId:byte
extern g_interiorMan:byte
extern g_furnitureMan:byte
extern unk_bab3ec:byte
extern unk_bad3ec:byte
public _ZN17InteriorManager_c4InitEv
public loc_5c0522
public loc_5c0544
public loc_5c0570
public loc_5c0590
.text segment byte public use32 'CODE'
_ZN17InteriorManager_c4InitEv:
push ebx
push ebp
push esi
mov esi, ecx
push edi
mov byte ptr [esi + 04750h], 0
mov byte ptr [esi + 04751h], 1
mov byte ptr [esi + 04752h], 1
mov edi, esi
mov ebx, 8
loc_5c0522:
push edi
mov ecx, offset g_interiorMan
call near ptr _ZN17InteriorManager_c20ReturnInteriorToPoolEP10Interior_c
add edi, 0794h
dec ebx
jne short loc_5c0522
xor ebx, ebx
lea ebp, [esi + 04298h]
lea edi, [esi + 03CACh]
loc_5c0544:
push edi
mov ecx, ebp
mov byte ptr [edi + 0Ch], bl
call near ptr _ZN6List_c7AddItemEP10ListItem_c
inc ebx
add edi, 0BCh
cmp ebx, 8
jl short loc_5c0544
xor ebp, ebp
mov word ptr ds:[g_currSubGroupId], bp
mov word ptr ds:[g_currFurnitureId], bp
mov edi, offset unk_bab3ec
loc_5c0570:
push edi
mov ecx, offset unk_bad3ec
call near ptr _ZN6List_c7AddItemEP10ListItem_c
add edi, 010h
cmp edi, offset unk_bad3ec
jl short loc_5c0570
mov edi, offset g_furnitureMan
mov ebx, 9
loc_5c0590:
mov ecx, edi
call near ptr _ZN16FurnitureGroup_c4InitEv
add edi, 0Ch
dec ebx
jne short loc_5c0590
mov ecx, offset g_furnitureMan
call near ptr _ZN18FurnitureManager_c13LoadFurnitureEv
mov dword ptr [esi + 0473Ch], ebp
mov dword ptr [esi + 042A4h], ebp
mov dword ptr [esi + 043A8h], ebp
mov eax, 01010101h
mov dword ptr [esi + 0472Ch], eax
mov dword ptr [esi + 04730h], eax
mov dword ptr [esi + 04734h], eax
mov dword ptr [esi + 04738h], eax
pop edi
mov dword ptr [esi + 04754h], 0FFFD40E0h
pop esi
pop ebp
mov al, 1
pop ebx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
