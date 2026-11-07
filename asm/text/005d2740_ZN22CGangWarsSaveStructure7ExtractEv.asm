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
extern unk_96abc0:byte
extern unk_96abc4:byte
extern unk_96abcc:byte
extern unk_96abd0:byte
public _ZN22CGangWarsSaveStructure7ExtractEv
public loc_5d276a
public loc_5d2777
public loc_5d2787
public loc_5d2794
.text segment byte public use32 'CODE'
_ZN22CGangWarsSaveStructure7ExtractEv:
mov al, byte ptr [ecx]
mov byte ptr ds:[_ZN9CGangWars15bGangWarsActiveE], al
mov edx, dword ptr [ecx + 4]
mov dword ptr ds:[_ZN9CGangWars5StateE], edx
mov eax, dword ptr [ecx + 8]
mov dword ptr ds:[_ZN9CGangWars11TimeStartedE], eax
mov eax, dword ptr [ecx + 0Ch]
xor edx, edx
cmp eax, -1
jne short loc_5d276a
mov dword ptr ds:[_ZN9CGangWars20pZoneInfoToFightOverE], edx
jmp short loc_5d2777
loc_5d276a:
imul eax, eax, 011h
add eax, offset _ZN9CTheZones13ZoneInfoArrayE
mov dword ptr ds:[_ZN9CGangWars20pZoneInfoToFightOverE], eax
loc_5d2777:
mov eax, dword ptr [ecx + 010h]
cmp eax, -1
jne short loc_5d2787
mov dword ptr ds:[_ZN9CGangWars16pZoneToFightOverE], edx
jmp short loc_5d2794
loc_5d2787:
shl eax, 5
add eax, offset _ZN9CTheZones19NavigationZoneArrayE
mov dword ptr ds:[_ZN9CGangWars16pZoneToFightOverE], eax
loc_5d2794:
lea edx, [ecx + 014h]
mov eax, dword ptr [edx]
mov dword ptr ds:[_ZN9CGangWars25CoorsOfPlayerAtStartOfWarE], eax
mov eax, dword ptr [edx + 4]
mov dword ptr ds:[unk_96abc0], eax
mov edx, dword ptr [edx + 8]
mov dword ptr ds:[unk_96abc4], edx
mov eax, dword ptr [ecx + 020h]
mov dword ptr ds:[_ZN9CGangWars5Gang1E], eax
mov edx, dword ptr [ecx + 024h]
mov dword ptr ds:[_ZN9CGangWars5Gang2E], edx
mov eax, dword ptr [ecx + 028h]
mov dword ptr ds:[_ZN9CGangWars11WarFerocityE], eax
mov edx, dword ptr [ecx + 02Ch]
mov dword ptr ds:[_ZN9CGangWars14LastTimeInAreaE], edx
mov eax, dword ptr [ecx + 030h]
mov dword ptr ds:[_ZN9CGangWars6State2E], eax
mov edx, dword ptr [ecx + 034h]
mov dword ptr ds:[_ZN9CGangWars18TimeTillNextAttackE], edx
lea eax, [ecx + 038h]
mov edx, dword ptr [eax]
mov dword ptr ds:[_ZN9CGangWars13PointOfAttackE], edx
mov edx, dword ptr [eax + 4]
mov dword ptr ds:[unk_96abcc], edx
mov eax, dword ptr [eax + 8]
mov dword ptr ds:[unk_96abd0], eax
mov edx, dword ptr [ecx + 044h]
mov dword ptr ds:[_ZN9CGangWars10FightTimerE], edx
mov eax, dword ptr [ecx + 048h]
mov dword ptr ds:[_ZN9CGangWars9RadarBlipE], eax
mov dl, byte ptr [ecx + 04Ch]
mov byte ptr ds:[_ZN9CGangWars16bPlayerIsClosebyE], dl
mov eax, dword ptr [ecx + 050h]
mov dword ptr ds:[_ZN9CGangWars31TerritoryUnderControlPercentageE], eax
mov ecx, dword ptr [ecx + 054h]
mov dword ptr ds:[_ZN9CGangWars10DifficultyE], ecx
ret
db 090h,090h,090h,090h,090h,090h
.text ends
end
