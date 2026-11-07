.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN9CTheZones27FindSmallestZoneForPositionEPK7CVectorb:near
extern _ZN17CEntryExitManager33GetPositionRelativeToOutsideWorldER7CVector:near
extern _ZN4CHud11SetZoneNameEPth:near
extern _ZN5CGame8currAreaE:byte
extern _ZN5CZone17GetTranslatedNameEv:near
extern _ZN6CWorld13PlayerInFocusE:byte
extern _ZN6CWorld7PlayersE:byte
public _ZN10CPlaceName7ProcessEv
public loc_571f56
public loc_571f59
public loc_571f6f
public loc_571f7b
public loc_571f7e
public loc_571f9f
public loc_571fb8
public loc_571fc8
public loc_571fcc
public loc_571fe4
public loc_571fee
public loc_571ffe
public loc_572016
.text segment byte public use32 'CODE'
_ZN10CPlaceName7ProcessEv:
movzx eax, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
imul eax, eax, 0190h
mov eax, dword ptr [eax + _ZN6CWorld7PlayersE]
sub esp, 010h
push esi
mov esi, ecx
mov ecx, dword ptr [eax + 046Ch]
test ch, 1
je short loc_571f6f
mov eax, dword ptr [eax + 058Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_571f56
lea eax, [ecx + 030h]
jmp short loc_571f59
loc_571f56:
add eax, 4
loc_571f59:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 8], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 0Ch], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 010h], eax
jmp short loc_571f9f
loc_571f6f:
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_571f7b
lea eax, [ecx + 030h]
jmp short loc_571f7e
loc_571f7b:
add eax, 4
loc_571f7e:
mov ecx, dword ptr [eax]
mov dword ptr [esp + 8], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 0Ch], edx
mov eax, dword ptr [eax + 8]
lea ecx, [esp + 8]
push ecx
mov dword ptr [esp + 014h], eax
call near ptr _ZN17CEntryExitManager33GetPositionRelativeToOutsideWorldER7CVector
add esp, 4
loc_571f9f:
lea edx, [esp + 8]
push 0
push edx
call near ptr _ZN9CTheZones27FindSmallestZoneForPositionEPK7CVectorb
add esp, 8
test eax, eax
jne short loc_571fb8
mov dword ptr [esi], eax
mov word ptr [esi + 4], ax
loc_571fb8:
mov ecx, dword ptr [esi]
cmp eax, ecx
je short loc_571fc8
mov edx, dword ptr ds:[_ZN5CGame8currAreaE]
test edx, edx
je short loc_571fcc
loc_571fc8:
test ecx, ecx
jne short loc_571fee
loc_571fcc:
test eax, eax
je short loc_571fe4
test ecx, ecx
je short loc_571fe4
mov edx, dword ptr [eax + 8]
cmp edx, dword ptr [ecx + 8]
jne short loc_571fe4
mov edx, dword ptr [eax + 0Ch]
cmp edx, dword ptr [ecx + 0Ch]
je short loc_571fee
loc_571fe4:
mov dword ptr [esi], eax
mov word ptr [esi + 4], 0FAh
jmp short loc_571ffe
loc_571fee:
xor eax, eax
mov ax, word ptr [esi + 4]
test ax, ax
jbe short loc_571ffe
dec eax
mov word ptr [esi + 4], ax
loc_571ffe:
mov ecx, dword ptr [esi]
test ecx, ecx
pop esi
je short loc_572016
call near ptr _ZN5CZone17GetTranslatedNameEv
push 0
push eax
call near ptr _ZN4CHud11SetZoneNameEPth
add esp, 018h
ret
loc_572016:
db 08Bh,044h,024h,00h ; mov eax, dword ptr [esp]
push 0
push eax
call near ptr _ZN4CHud11SetZoneNameEPth
add esp, 018h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
