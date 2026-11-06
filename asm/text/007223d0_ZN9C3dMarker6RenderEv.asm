.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwEngineInstance:byte
extern _Z12CrossProductRK7CVectorS1_:near
extern _Z20RwFrameUpdateObjectsP7RwFrame:near
extern _Z22SetBrightMarkerColoursf:near
extern _Z33ReSetAmbientAndDirectionalColoursv:near
extern _ZN7CMatrix6AttachEP11RwMatrixTagb:near
extern _ZN7CMatrix8SetUnityEv:near
extern _ZN7CMatrixD2Ev:near
extern _ZN7CVector9NormaliseEv:near
extern _ZNK7CMatrix8UpdateRWEv:near
extern _eh_handler_7223d0:near
extern fZero:byte
extern sub_411a80:near
extern sub_459350:near
extern sub_5a2e60:near
extern unk_8d5e44:byte
public _ZN9C3dMarker6RenderEv
public loc_722411
public loc_72241e
public loc_722462
public loc_7224af
public loc_722571
public loc_722593
public loc_7225c5
public loc_7225f5
public loc_7225f9
public loc_72260c
public loc_72260e
public loc_722611
public loc_722651
public loc_722684
.text segment byte public use32 'CODE'
_ZN9C3dMarker6RenderEv:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_7223d0
push eax
mov dword ptr fs:[0], esp
sub esp, 0C0h
push ebx
push esi
mov esi, ecx
mov eax, dword ptr [esi + 048h]
xor ebx, ebx
cmp eax, ebx
je near ptr loc_722684
cmp word ptr [esi + 050h], 1
jne short loc_722411
mov eax, dword ptr ds:[_RwEngineInstance]
push 1
push 014h
call dword ptr [eax + 020h]
jmp short loc_72241e
loc_722411:
mov ecx, dword ptr ds:[_RwEngineInstance]
push 2
push 014h
call dword ptr [ecx + 020h]
loc_72241e:
add esp, 8
mov ecx, esi
call near ptr _ZNK7CMatrix8UpdateRWEv
mov dword ptr [esp + 0C0h], ebx
mov dword ptr [esp + 0C4h], ebx
mov edx, dword ptr [esi + 040h]
push ebx
push edx
lea ecx, [esp + 088h]
mov dword ptr [esp + 0D8h], ebx
call near ptr _ZN7CMatrix6AttachEP11RwMatrixTagb
mov ax, word ptr [esi + 050h]
db 066h,03Dh,04h,00h ; cmp ax, 4
je short loc_722462
db 066h,03Dh,03h,00h ; cmp ax, 3
jne near ptr loc_722593
loc_722462:
push edi
mov dword ptr [esp + 070h], ebx
mov dword ptr [esp + 074h], ebx
lea ecx, [esp + 030h]
mov byte ptr [esp + 0D4h], 1
call near ptr _ZN7CMatrix8SetUnityEv
fld dword ptr [esi + 078h]
fcomp dword ptr ds:[fZero]
lea edi, [esi + 078h]
fnstsw ax
test ah, 044h
jp short loc_7224af
fld dword ptr [esi + 07Ch]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_7224af
cmp dword ptr [esi + 080h], 03F800000h
je near ptr loc_722571
loc_7224af:
push edi
lea eax, [esp + 028h]
push eax
lea ecx, [esp + 080h]
push ecx
mov dword ptr [esp + 030h], 0
mov dword ptr [esp + 034h], 0
mov dword ptr [esp + 038h], 03F800000h
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov dword ptr [esp + 018h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], ecx
mov edx, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 0Ch]
mov dword ptr [esp + 014h], edx
call near ptr _ZN7CVector9NormaliseEv
lea eax, [esp + 0Ch]
push eax
lea ecx, [esp + 07Ch]
push edi
push ecx
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov dword ptr [esp + 024h], edx
mov ecx, dword ptr [eax + 4]
mov dword ptr [esp + 028h], ecx
mov edx, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 018h]
mov dword ptr [esp + 020h], edx
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esp + 0Ch]
mov ecx, dword ptr [esp + 018h]
mov edx, dword ptr [edi]
mov dword ptr [esp + 030h], eax
mov eax, dword ptr [esp + 010h]
mov dword ptr [esp + 040h], ecx
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [esp + 050h], edx
mov edx, dword ptr [esi + 07Ch]
mov dword ptr [esp + 034h], eax
mov eax, dword ptr [esp + 014h]
mov dword ptr [esp + 044h], ecx
mov ecx, dword ptr [esp + 020h]
mov dword ptr [esp + 054h], edx
mov edx, dword ptr [esi + 080h]
mov dword ptr [esp + 038h], eax
mov dword ptr [esp + 048h], ecx
mov dword ptr [esp + 058h], edx
loc_722571:
lea eax, [esp + 030h]
push eax
lea ecx, [esp + 088h]
call near ptr sub_411a80
lea ecx, [esp + 030h]
mov byte ptr [esp + 0D4h], bl
call near ptr _ZN7CMatrixD2Ev
pop edi
loc_722593:
mov ecx, dword ptr [esi + 06Ch]
push ecx
lea ecx, [esp + 084h]
call near ptr sub_459350
cmp word ptr [esi + 050h], 2
jne short loc_7225c5
push 041A00000h
push 03F800000h
push 03F800000h
lea ecx, [esp + 08Ch]
call near ptr sub_5a2e60
loc_7225c5:
lea ecx, [esp + 080h]
call near ptr _ZNK7CMatrix8UpdateRWEv
mov edx, dword ptr [esi + 048h]
mov eax, dword ptr [edx + 4]
push eax
call near ptr _Z20RwFrameUpdateObjectsP7RwFrame
mov ax, word ptr [esi + 050h]
add esp, 4
cmp ax, bx
je short loc_7225f5
db 066h,03Dh,05h,00h ; cmp ax, 5
je short loc_7225f5
db 066h,03Dh,06h,00h ; cmp ax, 6
jne short loc_7225f9
loc_7225f5:
mov byte ptr [esi + 05Bh], 0FFh
loc_7225f9:
mov al, byte ptr [esi + 05Bh]
cmp al, byte ptr ds:[unk_8d5e44]
jne short loc_722611
cmp al, 07Fh
jbe short loc_72260c
dec al
jmp short loc_72260e
loc_72260c:
inc al
loc_72260e:
mov byte ptr [esi + 05Bh], al
loc_722611:
mov cl, byte ptr [esi + 05Bh]
mov edx, dword ptr [esi + 04Ch]
mov eax, dword ptr [esi + 058h]
mov byte ptr ds:[unk_8d5e44], cl
mov dword ptr [edx + 4], eax
mov ecx, dword ptr [esi + 070h]
push ecx
call near ptr _Z22SetBrightMarkerColoursf
mov edx, dword ptr ds:[_RwEngineInstance]
push ebx
push 8
call dword ptr [edx + 020h]
add esp, 0Ch
cmp word ptr [esi + 050h], 3
jne short loc_722651
mov eax, dword ptr ds:[_RwEngineInstance]
push 1
push 014h
call dword ptr [eax + 020h]
add esp, 8
loc_722651:
mov esi, dword ptr [esi + 048h]
push esi
call dword ptr [esi + 048h]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 1
push 8
call dword ptr [ecx + 020h]
add esp, 0Ch
call near ptr _Z33ReSetAmbientAndDirectionalColoursv
lea ecx, [esp + 080h]
mov dword ptr [esp + 0D0h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
loc_722684:
mov ecx, dword ptr [esp + 0C8h]
pop esi
pop ebx
mov dword ptr fs:[0], ecx
add esp, 0CCh
ret
db 090h,090h,090h,090h,090h
.text ends
end
