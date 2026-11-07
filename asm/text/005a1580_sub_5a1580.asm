.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AudioEngine:byte
extern MI_GRASSHOUSE:byte
extern _Z13FindPlayerPedi:near
extern _Z17FindPlayerVehicleib:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN8CShadows18AddPermanentShadowEhP9RwTextureP7CVectorffffshhhfjf:near
extern _ZN9CPhysical20RemoveFromMovingListEv:near
extern _miGrassplant:byte
extern gpShadowHeliTex:byte
extern fOne:byte
extern fZero:byte
extern g_breakMan:byte
extern sub_506ed0:near
extern sub_59e9b0:near
extern unk_859978:byte
public sub_5a1580
public loc_5a15a4
public loc_5a15cb
public loc_5a1605
public loc_5a163e
public loc_5a1679
public loc_5a1693
public loc_5a16e4
public loc_5a1729
public loc_5a174c
public loc_5a174f
public loc_5a179c
public loc_5a179e
.text segment byte public use32 'CODE'
sub_5a1580:
sub esp, 0Ch
push esi
mov esi, ecx
movsx eax, word ptr [esi + 022h]
movzx ecx, word ptr ds:[_miGrassplant]
cmp eax, ecx
je short loc_5a15a4
movzx edx, word ptr ds:[MI_GRASSHOUSE]
cmp eax, edx
jne near ptr loc_5a179e
loc_5a15a4:
fld dword ptr [esi + 0154h]
push ebx
fsub dword ptr [esp + 018h]
xor ebx, ebx
push edi
fst dword ptr [esi + 0154h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 5
jp short loc_5a15cb
mov dword ptr [esi + 0154h], ebx
loc_5a15cb:
cmp byte ptr [esi + 0144h], bl
je near ptr loc_5a179c
test dword ptr [esi + 040h], 0400000h
je short loc_5a1605
push -1
call near ptr _Z13FindPlayerPedi
mov edi, dword ptr [esp + 024h]
add esp, 4
cmp edi, eax
je short loc_5a1605
push ebx
push -1
call near ptr _Z17FindPlayerVehicleib
add esp, 8
cmp edi, eax
jne near ptr loc_5a179c
loc_5a1605:
movzx eax, word ptr ds:[_miGrassplant]
movsx ecx, word ptr [esi + 022h]
cmp ecx, eax
jne short loc_5a163e
fld dword ptr [esi + 0154h]
mov edx, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
fmul dword ptr ds:[unk_859978]
add edx, 0BB8h
mov dword ptr [esi + 0174h], edx
fsubr dword ptr ds:[fOne]
fstp dword ptr [esi + 0178h]
loc_5a163e:
fld dword ptr [esi + 0154h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp near ptr loc_5a179c
movzx eax, byte ptr [esi + 0144h]
dec eax
mov dword ptr [esi + 0174h], ebx
je near ptr loc_5a1729
sub eax, 0C7h
je short loc_5a1679
sub eax, 2
jne near ptr loc_5a179c
loc_5a1679:
mov eax, dword ptr [esi + 0140h]
mov edi, 0400h
db 085h,0C7h ; test edi, eax
jne short loc_5a1693
push esi
mov ecx, offset AudioEngine
call near ptr sub_506ed0
loc_5a1693:
mov eax, dword ptr [esi + 0160h]
mov ecx, dword ptr [eax + 038h]
mov dword ptr [esp + 0Ch], ecx
mov edx, dword ptr [eax + 03Ch]
mov dword ptr [esp + 010h], edx
mov ecx, dword ptr [eax + 040h]
mov dword ptr [esp + 014h], ecx
mov edx, dword ptr [eax + 044h]
push 1
push edx
lea eax, [esp + 014h]
push eax
push esi
mov ecx, offset g_breakMan
call near ptr sub_59e9b0
mov edx, dword ptr [esi + 01Ch]
and edx, 0FFFFFF7Eh
mov eax, edx
test al, 4
mov dword ptr [esi + 01Ch], edx
jne short loc_5a16e4
test eax, 040000h
jne short loc_5a16e4
mov ecx, esi
call near ptr _ZN9CPhysical20RemoveFromMovingListEv
loc_5a16e4:
mov edx, dword ptr [esi + 01Ch]
mov ecx, dword ptr [esi + 040h]
mov eax, dword ptr [esi + 0140h]
or edx, 4
or ecx, 0800000h
mov dword ptr [esi + 01Ch], edx
mov edx, dword ptr [esi]
mov dword ptr [esi + 040h], ecx
or eax, edi
mov ecx, esi
mov dword ptr [esi + 044h], ebx
mov dword ptr [esi + 048h], ebx
mov dword ptr [esi + 04Ch], ebx
mov dword ptr [esi + 050h], ebx
mov dword ptr [esi + 054h], ebx
mov dword ptr [esi + 058h], ebx
mov dword ptr [esi + 0140h], eax
call dword ptr [edx + 020h]
pop edi
pop ebx
pop esi
add esp, 0Ch
ret 8
loc_5a1729:
mov eax, dword ptr [esi + 01Ch]
test ah, 2
jne short loc_5a179c
or eax, 0200h
mov dword ptr [esi + 01Ch], eax
mov eax, dword ptr [esi]
mov ecx, esi
call dword ptr [eax + 020h]
mov eax, dword ptr [esi + 014h]
cmp eax, ebx
je short loc_5a174c
add eax, 030h
jmp short loc_5a174f
loc_5a174c:
lea eax, [esi + 4]
loc_5a174f:
mov ecx, dword ptr [eax]
push 03F800000h
push 07530h
push 041200000h
push ebx
push ebx
push ebx
push 0C8h
push 0C0400000h
push ebx
mov dword ptr [esp + 030h], ecx
mov edx, dword ptr [eax + 4]
push ebx
push 040400000h
mov dword ptr [esp + 03Ch], edx
mov edx, dword ptr ds:[gpShadowHeliTex]
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 038h]
push ecx
push edx
push 1
mov dword ptr [esp + 04Ch], eax
call near ptr _ZN8CShadows18AddPermanentShadowEhP9RwTextureP7CVectorffffshhhfjf
add esp, 038h
loc_5a179c:
pop edi
pop ebx
loc_5a179e:
pop esi
add esp, 0Ch
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
