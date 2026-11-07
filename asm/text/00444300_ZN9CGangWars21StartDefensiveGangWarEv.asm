.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern gaGangColoursB:byte
extern gaGangColoursG:byte
extern gaGangColoursR:byte
extern PctTerritoriesOwnedsBeforeWar:byte
extern TheText:byte
extern _Z15FindPlayerCoorsi:near
extern _ZN4CHud14SetHelpMessageEPcbbb:near
extern _ZN5CText3GetEPKc:near
extern _ZN6CRadar12SetCoordBlipE9eBlipType7CVectorj12eBlipDisplayPc:near
extern _ZN6CRadar13SetBlipSpriteEii:near
extern _ZN9CGangWars10FightTimerE:byte
extern _ZN9CGangWars13PointOfAttackE:byte
extern _ZN9CGangWars16PickZoneToAttackEv:near
extern _ZN9CGangWars16bPlayerIsClosebyE:byte
extern _ZN9CGangWars18TimeTillNextAttackE:byte
extern _ZN9CGangWars20pZoneInfoToFightOverE:byte
extern _ZN9CGangWars31TerritoryUnderControlPercentageE:byte
extern _ZN9CGangWars5Gang1E:byte
extern _ZN9CGangWars6State2E:byte
extern _ZN9CGangWars9RadarBlipE:byte
extern __ftol2:near
extern _rand:near
extern aCodegw1:byte
extern aGw_atk:byte
extern unk_858a48:byte
extern unk_858c20:byte
extern unk_858c54:byte
extern unk_858c7c:byte
extern unk_8598b4:byte
extern unk_8598b8:byte
extern unk_8598fc:byte
extern unk_96abcc:byte
extern unk_96abd0:byte
public _ZN9CGangWars21StartDefensiveGangWarEv
public loc_4443f4
public loc_4443f8
public loc_4443fc
public loc_444400
public loc_444402
public loc_44444e
public loc_44448a
public loc_444494
.text segment byte public use32 'CODE'
_ZN9CGangWars21StartDefensiveGangWarEv:
sub esp, 010h
call near ptr _ZN9CGangWars16PickZoneToAttackEv
test al, al
db 0Fh,084h,03Eh,01h,00h,00h ; je 0x44444e
mov eax, dword ptr ds:[_ZN9CGangWars31TerritoryUnderControlPercentageE]
push 1
push 0
push 1
push offset aGw_atk
mov ecx, offset TheText
mov dword ptr ds:[PctTerritoriesOwnedsBeforeWar], eax
call near ptr _ZN5CText3GetEPKc
push eax
call near ptr _ZN4CHud14SetHelpMessageEPcbbb
lea ecx, [esp + 014h]
push -1
push ecx
mov dword ptr ds:[_ZN9CGangWars6State2E], 1
call near ptr _Z15FindPlayerCoorsi
fld dword ptr [eax]
fsub dword ptr ds:[_ZN9CGangWars13PointOfAttackE]
add esp, 018h
fld dword ptr [eax + 4]
fsub dword ptr ds:[unk_96abcc]
fld st(1)
fmulp st(2), st(0)
fld st(0)
fmul st(0), st(1)
faddp st(2), st(0)
fxch st(1)
fsqrt
fstp st(1)
fmul dword ptr ds:[unk_858a48]
fadd dword ptr ds:[unk_8598fc]
call near ptr __ftol2
xor edx, edx
mov dword ptr ds:[_ZN9CGangWars10FightTimerE], eax
mov eax, dword ptr ds:[_ZN9CGangWars5Gang1E]
mov dh, byte ptr [eax + gaGangColoursR]
push offset aCodegw1
push 2
mov dl, byte ptr [eax + gaGangColoursG]
movzx eax, byte ptr [eax + gaGangColoursB]
shl edx, 8
or edx, eax
mov eax, dword ptr ds:[unk_96abcc]
shl edx, 8
or edx, 0FFh
push edx
mov edx, dword ptr ds:[_ZN9CGangWars13PointOfAttackE]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr ds:[unk_96abd0]
mov dword ptr [ecx + 4], eax
push 4
mov dword ptr [ecx + 8], edx
call near ptr _ZN6CRadar12SetCoordBlipE9eBlipType7CVectorj12eBlipDisplayPc
mov ecx, dword ptr ds:[_ZN9CGangWars5Gang1E]
add esp, 01Ch
cmp ecx, 4
mov dword ptr ds:[_ZN9CGangWars9RadarBlipE], eax
db 077h,013h ; ja 0x444400
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x444494]
dd offset loc_444494
loc_4443f4:
push 03Bh
jmp short loc_444402
loc_4443f8:
push 03Ah
jmp short loc_444402
loc_4443fc:
push 03Ch
jmp short loc_444402
loc_444400:
push 013h
loc_444402:
push eax
call near ptr _ZN6CRadar13SetBlipSpriteEii
mov eax, dword ptr ds:[_ZN9CGangWars20pZoneInfoToFightOverE]
mov byte ptr ds:[_ZN9CGangWars16bPlayerIsClosebyE], 0
mov cl, byte ptr [eax + 0Fh]
and cl, 0DFh
add esp, 8
or cl, 040h
mov byte ptr [eax + 0Fh], cl
mov edx, dword ptr ds:[_ZN9CGangWars20pZoneInfoToFightOverE]
mov byte ptr [edx + 0Bh], 0FFh
mov eax, dword ptr ds:[_ZN9CGangWars20pZoneInfoToFightOverE]
mov byte ptr [eax + 0Ch], 0
mov ecx, dword ptr ds:[_ZN9CGangWars20pZoneInfoToFightOverE]
mov byte ptr [ecx + 0Dh], 0
mov edx, dword ptr ds:[_ZN9CGangWars20pZoneInfoToFightOverE]
mov byte ptr [edx + 0Eh], 0A0h
add esp, 010h
ret
loc_44444e:
call near ptr _rand
db 089h,044h,024h,00h ; mov dword ptr [esp], eax
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
fmul dword ptr ds:[unk_858c7c]
fmul dword ptr ds:[unk_858c20]
fmul dword ptr ds:[unk_8598b8]
fadd dword ptr ds:[unk_8598b4]
call near ptr __ftol2
test eax, eax
db 089h,044h,024h,00h ; mov dword ptr [esp], eax
db 0DBh,044h,024h,00h ; fild dword ptr [esp]
jge short loc_44448a
fadd dword ptr ds:[unk_858c54]
loc_44448a:
fstp dword ptr ds:[_ZN9CGangWars18TimeTillNextAttackE]
add esp, 010h
ret
loc_444494:
dd offset loc_4443f4
dd offset loc_444400
dd offset loc_4443fc
dd offset loc_4443f8
dd offset loc_4443fc
nop
nop
nop
nop
nop
nop
nop
nop
.text ends
end
