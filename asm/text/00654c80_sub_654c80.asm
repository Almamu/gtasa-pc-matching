.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskSimpleLookAbout@@QAE@H@Z:near
extern ??0CTaskSimpleScratchHead@@QAE@XZ:near
extern _ZN28CTaskComplexFollowPointRouteC2EiRK11CPointRouteiffbbb:near
extern CTaskSimpleHitWall__ctor:near
extern CTaskSimpleMoveAchieveHeading__ctor:near
extern _ZN20CTaskSimpleGoToPointC2EiRK7CVectorfbb:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN5CTasknwEj:near
extern _ZN7CVector9NormaliseEv:near
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZN8CGeneral27GetRadianAngleBetweenPointsEffff:near
extern _eh_handler_654c80:near
extern unk_86fc78:byte
extern unk_86fc98:byte
public sub_654c80
public loc_654cd3
public loc_654d0a
public loc_654d41
public loc_654d7d
public loc_654dc2
public loc_654e09
public loc_654e1e
public def_654CCC
public loc_654e32
public loc_654e7e
public loc_654e8e
public loc_654e91
public jpt_654CCC
public loc_654f3c
.text segment byte public use32 'CODE'
sub_654c80:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_654c80
push eax
mov dword ptr fs:[0], esp
sub esp, 0Ch
push esi
mov esi, ecx
mov ecx, dword ptr [esp + 020h]
xor eax, eax
cmp ecx, 0384h
db 0Fh,08Fh,05Ch,01h,00h,00h ; jg 0x654e09
db 0Fh,084h,0Fh,01h,00h,00h ; je 0x654dc2
add ecx, 0FFFFFF35h
cmp ecx, 0DBh
db 0Fh,087h,05Bh,01h,00h,00h ; ja 0x654e20
db 0Fh,0B6h,089h ; movzx ecx, byte ptr [ecx + 0x654f3c]
dd offset loc_654f3c
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x654f28]
dd offset jpt_654CCC
loc_654cd3:
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 018h], 1
je near ptr loc_654e1e
mov ecx, eax
call near ptr ??0CTaskSimpleScratchHead@@QAE@XZ
pop esi
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
add esp, 018h
ret 8
loc_654d0a:
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 018h], 2
je near ptr loc_654e1e
mov ecx, eax
call near ptr CTaskSimpleHitWall__ctor
pop esi
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
add esp, 018h
ret 8
loc_654d41:
push 034h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 018h], 4
je near ptr loc_654e1e
push 03E8h
mov ecx, eax
call near ptr ??0CTaskSimpleLookAbout@@QAE@H@Z
pop esi
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
add esp, 018h
ret 8
loc_654d7d:
push 020h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 018h], 6
je near ptr loc_654e1e
push 041000000h
push 0
push 0
push 03E8h
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
pop esi
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
add esp, 018h
ret 8
loc_654dc2:
push 030h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 018h], 3
je short loc_654e1e
mov edx, dword ptr ds:[unk_86fc78]
push 0
push 0
push edx
movsx edx, byte ptr [esi + 048h]
lea ecx, [esi + 014h]
push ecx
push edx
mov ecx, eax
call near ptr _ZN20CTaskSimpleGoToPointC2EiRK7CVectorfbb
pop esi
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
add esp, 018h
ret 8
loc_654e09:
sub ecx, 0386h
je short loc_654e7e
sub ecx, 3
je short loc_654e32
sub ecx, 018Dh
jne short def_654CCC
loc_654e1e:
xor eax, eax
def_654CCC:
pop esi
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
add esp, 018h
ret 8
loc_654e32:
push 03Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 018h], 0
je short loc_654e1e
mov edx, dword ptr ds:[unk_86fc98]
mov ecx, dword ptr [esi + 0Ch]
push 1
push 0
push 0
push edx
push edx
movsx edx, byte ptr [esi + 048h]
push 0
push ecx
push edx
mov ecx, eax
call near ptr _ZN28CTaskComplexFollowPointRouteC2EiRK11CPointRouteiffbbb
pop esi
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr fs:[0], ecx
add esp, 018h
ret 8
loc_654e7e:
mov ecx, dword ptr [esp + 024h]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_654e8e
lea ecx, [eax + 030h]
jmp short loc_654e91
loc_654e8e:
add ecx, 4
loc_654e91:
mov eax, dword ptr [esi + 0Ch]
fld dword ptr [eax + 4]
add eax, 4
fsub dword ptr [ecx]
fstp dword ptr [esp + 4]
fld dword ptr [eax + 4]
fsub dword ptr [ecx + 4]
fstp dword ptr [esp + 8]
fld dword ptr [eax + 8]
fsub dword ptr [ecx + 8]
lea ecx, [esp + 4]
fstp dword ptr [esp + 0Ch]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esp + 8]
mov ecx, dword ptr [esp + 4]
push 0
push 0
push eax
push ecx
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 030h]
mov edx, dword ptr [esp + 030h]
push edx
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fstp dword ptr [esp + 034h]
push 018h
call near ptr _ZN5CTasknwEj
add esp, 018h
mov dword ptr [esp + 024h], eax
test eax, eax
mov dword ptr [esp + 018h], 5
je near ptr loc_654e1e
mov ecx, dword ptr [esp + 020h]
push 03DCCCCCDh
push 03F800000h
push ecx
mov ecx, eax
call near ptr CTaskSimpleMoveAchieveHeading__ctor
mov ecx, dword ptr [esp + 010h]
pop esi
mov dword ptr fs:[0], ecx
add esp, 018h
ret 8
jpt_654CCC:
dd offset loc_654d7d
dd offset loc_654d0a
dd offset loc_654cd3
dd offset loc_654d41
dd offset def_654CCC
loc_654f3c:
db 00h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h
db 04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h
db 04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h
db 04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h
db 04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h
db 04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h
db 04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h
db 04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h
db 04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h
db 04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h
db 04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h
db 04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h
db 04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h,04h
db 01h,04h,04h,04h,04h,04h,04h,04h,04h,04h,02h,03h,090h,090h,090h,090h
db 090h,090h,090h,090h
.text ends
end
