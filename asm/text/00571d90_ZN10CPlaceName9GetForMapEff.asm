.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN9CTheZones27FindSmallestZoneForPositionEPK7CVectorb:near
extern _ZN17CEntryExitManager33GetPositionRelativeToOutsideWorldER7CVector:near
extern _ZN5CZone17GetTranslatedNameEv:near
extern _ZN6CWorld13PlayerInFocusE:byte
extern _ZN6CWorld7PlayersE:byte
public _ZN10CPlaceName9GetForMapEff
public loc_571dc3
public loc_571dc6
public loc_571ddc
public loc_571de8
public loc_571deb
public loc_571e0c
.text segment byte public use32 'CODE'
_ZN10CPlaceName9GetForMapEff:
movzx eax, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
imul eax, eax, 0190h
mov eax, dword ptr [eax + _ZN6CWorld7PlayersE]
mov ecx, dword ptr [eax + 046Ch]
sub esp, 018h
test ch, 1
je short loc_571ddc
mov eax, dword ptr [eax + 058Ch]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_571dc3
lea eax, [ecx + 030h]
jmp short loc_571dc6
loc_571dc3:
add eax, 4
loc_571dc6:
mov ecx, dword ptr [eax]
db 089h,04Ch,024h,00h ; mov dword ptr [esp], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 8], eax
jmp short loc_571e0c
loc_571ddc:
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_571de8
lea eax, [ecx + 030h]
jmp short loc_571deb
loc_571de8:
add eax, 4
loc_571deb:
mov ecx, dword ptr [eax]
db 089h,04Ch,024h,00h ; mov dword ptr [esp], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 4], edx
mov eax, dword ptr [eax + 8]
db 08Dh,04Ch,024h,00h ; lea ecx, [esp]
push ecx
mov dword ptr [esp + 0Ch], eax
call near ptr _ZN17CEntryExitManager33GetPositionRelativeToOutsideWorldER7CVector
add esp, 4
loc_571e0c:
mov edx, dword ptr [esp + 01Ch]
mov eax, dword ptr [esp + 020h]
mov ecx, dword ptr [esp + 8]
mov dword ptr [esp + 0Ch], edx
lea edx, [esp + 0Ch]
push 0
push edx
mov dword ptr [esp + 018h], eax
mov dword ptr [esp + 01Ch], ecx
call near ptr _ZN9CTheZones27FindSmallestZoneForPositionEPK7CVectorb
add esp, 8
mov ecx, eax
call near ptr _ZN5CZone17GetTranslatedNameEv
add esp, 018h
ret 8
.text ends
end
