.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN9CGangWars10DifficultyE:byte
extern _ZN9CGangWars10FightTimerE:byte
extern _ZN9CGangWars11TimeStartedE:byte
extern _ZN9CGangWars11WarFerocityE:byte
extern _ZN9CGangWars13PointOfAttackE:byte
extern _ZN9CGangWars14LastTimeInAreaE:byte
extern _ZN9CGangWars15bGangWarsActiveE:byte
extern _ZN9CGangWars16bPlayerIsClosebyE:byte
extern _ZN9CGangWars16pZoneToFightOverE:byte
extern _ZN9CGangWars18TimeTillNextAttackE:byte
extern _ZN9CGangWars20pZoneInfoToFightOverE:byte
extern _ZN9CGangWars25CoorsOfPlayerAtStartOfWarE:byte
extern _ZN9CGangWars31TerritoryUnderControlPercentageE:byte
extern _ZN9CGangWars5Gang1E:byte
extern _ZN9CGangWars5Gang2E:byte
extern _ZN9CGangWars5StateE:byte
extern _ZN9CGangWars6State2E:byte
extern _ZN9CGangWars9RadarBlipE:byte
extern _ZN9CTheZones13ZoneInfoArrayE:byte
extern _ZN9CTheZones19NavigationZoneArrayE:byte
extern _ZN9CTheZones22TotalNumberOfZoneInfosE:byte
extern _ZN9CTheZones28TotalNumberOfNavigationZonesE:byte
extern unk_96abc0:byte
extern unk_96abc4:byte
extern unk_96abcc:byte
extern unk_96abd0:byte
public _ZN22CGangWarsSaveStructure9ConstructEv
public loc_5d2660
public loc_5d266e
public loc_5d2671
public loc_5d2694
public loc_5d26a2
public loc_5d26a5
.text segment byte public use32 'CODE'
_ZN22CGangWarsSaveStructure9ConstructEv:
mov al, byte ptr ds:[_ZN9CGangWars15bGangWarsActiveE]
mov byte ptr [ecx], al
mov edx, dword ptr ds:[_ZN9CGangWars5StateE]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr ds:[_ZN9CGangWars11TimeStartedE]
push esi
push edi
mov dword ptr [ecx + 8], eax
mov dword ptr [ecx + 0Ch], 0FFFFFFFFh
mov edi, dword ptr ds:[_ZN9CGangWars20pZoneInfoToFightOverE]
test edi, edi
je short loc_5d2671
movzx esi, word ptr ds:[_ZN9CTheZones22TotalNumberOfZoneInfosE]
xor eax, eax
test esi, esi
jle short loc_5d2671
mov edx, offset _ZN9CTheZones13ZoneInfoArrayE
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5d2660:
cmp edi, edx
je short loc_5d266e
inc eax
add edx, 011h
cmp eax, esi
jl short loc_5d2660
jmp short loc_5d2671
loc_5d266e:
mov dword ptr [ecx + 0Ch], eax
loc_5d2671:
mov dword ptr [ecx + 010h], 0FFFFFFFFh
mov edi, dword ptr ds:[_ZN9CGangWars16pZoneToFightOverE]
test edi, edi
je short loc_5d26a5
movzx esi, word ptr ds:[_ZN9CTheZones28TotalNumberOfNavigationZonesE]
xor eax, eax
test esi, esi
jle short loc_5d26a5
mov edx, offset _ZN9CTheZones19NavigationZoneArrayE
loc_5d2694:
cmp edi, edx
je short loc_5d26a2
inc eax
add edx, 020h
cmp eax, esi
jl short loc_5d2694
jmp short loc_5d26a5
loc_5d26a2:
mov dword ptr [ecx + 010h], eax
loc_5d26a5:
mov eax, dword ptr ds:[_ZN9CGangWars25CoorsOfPlayerAtStartOfWarE]
lea edx, [ecx + 014h]
mov dword ptr [edx], eax
mov eax, dword ptr ds:[unk_96abc0]
mov dword ptr [edx + 4], eax
mov eax, dword ptr ds:[unk_96abc4]
mov dword ptr [edx + 8], eax
mov edx, dword ptr ds:[_ZN9CGangWars5Gang1E]
mov dword ptr [ecx + 020h], edx
mov eax, dword ptr ds:[_ZN9CGangWars5Gang2E]
mov dword ptr [ecx + 024h], eax
mov edx, dword ptr ds:[_ZN9CGangWars11WarFerocityE]
mov dword ptr [ecx + 028h], edx
mov eax, dword ptr ds:[_ZN9CGangWars14LastTimeInAreaE]
mov dword ptr [ecx + 02Ch], eax
mov edx, dword ptr ds:[_ZN9CGangWars6State2E]
mov dword ptr [ecx + 030h], edx
mov eax, dword ptr ds:[_ZN9CGangWars18TimeTillNextAttackE]
mov dword ptr [ecx + 034h], eax
mov eax, dword ptr ds:[_ZN9CGangWars13PointOfAttackE]
lea edx, [ecx + 038h]
mov dword ptr [edx], eax
mov eax, dword ptr ds:[unk_96abcc]
mov dword ptr [edx + 4], eax
mov eax, dword ptr ds:[unk_96abd0]
mov dword ptr [edx + 8], eax
mov edx, dword ptr ds:[_ZN9CGangWars10FightTimerE]
mov dword ptr [ecx + 044h], edx
mov eax, dword ptr ds:[_ZN9CGangWars9RadarBlipE]
mov dword ptr [ecx + 048h], eax
mov dl, byte ptr ds:[_ZN9CGangWars16bPlayerIsClosebyE]
mov byte ptr [ecx + 04Ch], dl
mov eax, dword ptr ds:[_ZN9CGangWars31TerritoryUnderControlPercentageE]
mov dword ptr [ecx + 050h], eax
mov edx, dword ptr ds:[_ZN9CGangWars10DifficultyE]
pop edi
mov dword ptr [ecx + 054h], edx
pop esi
ret
db 090h,090h,090h,090h,090h,090h
.text ends
end
