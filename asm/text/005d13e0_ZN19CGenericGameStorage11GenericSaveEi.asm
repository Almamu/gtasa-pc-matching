.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ThePaths:byte
extern _ZN10C3dMarkers17SaveUser3dMarkersEv:near
extern _ZN10CGameLogic4SaveEv:near
extern _ZN10CSetPieces4SaveEv:near
extern _ZN10CStreaming4SaveEv:near
extern _ZN11CPlayerInfo4SaveEv:near
extern _ZN11CTagManager4SaveEv:near
extern _ZN11CTheScripts4SaveEv:near
extern _ZN17CEntryExitManager4SaveEv:near
extern _ZN17CStuntJumpManager4SaveEv:near
extern _ZN17CTheCarGenerators4SaveEv:near
extern _ZN19CGenericGameStorage10ms_bFailedE:byte
extern _ZN19CGenericGameStorage11ms_CheckSumE:byte
extern _ZN19CGenericGameStorage13ms_FileHandleE:byte
extern _ZN19CGenericGameStorage13ms_WorkBufferE:byte
extern _ZN19CGenericGameStorage14SaveWorkBufferEb:near
extern _ZN19CGenericGameStorage15ms_BlockTagNameE:byte
extern _ZN19CGenericGameStorage16ms_ValidSaveNameE:byte
extern _ZN19CGenericGameStorage10ms_FilePosE:byte
extern _ZN19CGenericGameStorage16ms_WorkBufferPosE:byte
extern _ZN19CGenericGameStorage18OpenFileForWritingEv:near
extern _ZN19CGenericGameStorage20SaveDataToWorkBufferEPvi:near
extern _ZN20CAERadioTrackManager4SaveEv:near
extern _ZN29CSimpleVariablesSaveStructure9ConstructEv:near
extern _ZN4CPad16FixPadsAfterSaveEv:near
extern _ZN6CGangs4SaveEv:near
extern _ZN6CPools4SaveEv:near
extern _ZN6CRadar4SaveEv:near
extern _ZN6CStats4SaveEv:near
extern _ZN6CWorld13PlayerInFocusE:byte
extern _ZN6CWorld7PlayersE:byte
extern _ZN8CFileMgr9CloseFileEi:near
extern _ZN8CGarages4SaveEv:near
extern _ZN8CPedType4SaveEv:near
extern _ZN8CPickups4SaveEv:near
extern _ZN8CRestart4SaveEv:near
extern _ZN9CGangWars4SaveEv:near
extern _ZN9CIplStore4SaveEv:near
extern _ZN9CPathFind4SaveEv:near
extern _ZN9CShopping4SaveEv:near
extern _ZN9CTheZones4SaveEv:near
extern _ZdaPv:near
extern strncpy:near
extern unk_c16030:byte
public _ZN19CGenericGameStorage11GenericSaveEi
public loc_5d13fd
public loc_5d1410
public loc_5d146e
public loc_5d14aa
public loc_5d14d5
public loc_5d14df
public loc_5d14e9
public loc_5d14f3
public loc_5d14fd
public loc_5d150c
public loc_5d1516
public loc_5d1520
public loc_5d152a
public loc_5d1531
public loc_5d1538
public loc_5d153f
public loc_5d1559
public loc_5d1560
public loc_5d1567
public loc_5d156e
public loc_5d1575
public loc_5d157c
public loc_5d1583
public loc_5d158a
public loc_5d1591
public loc_5d1598
public loc_5d159f
public loc_5d15a6
public loc_5d15ab
public loc_5d15e0
public loc_5d1628
public loc_5d1644
public loc_5d164b
public loc_5d1653
public loc_5d1660
public loc_5d167c
public loc_5d1698
public loc_5d16a0
public loc_5d16ca
public loc_5d16d6
public loc_5d16ed
public loc_5d1734
.text segment byte public use32 'CODE'
_ZN19CGenericGameStorage11GenericSaveEi:
sub esp, 0138h
mov byte ptr ds:[_ZN19CGenericGameStorage10ms_bFailedE], 0
call near ptr _ZN19CGenericGameStorage18OpenFileForWritingEv
test al, al
jne short loc_5d13fd
add esp, 0138h
ret
loc_5d13fd:
push ebx
push ebp
push esi
xor ebx, ebx
push edi
mov dword ptr ds:[_ZN19CGenericGameStorage11ms_CheckSumE], ebx
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_5d1410:
mov al, byte ptr ds:[_ZN19CGenericGameStorage10ms_bFailedE]
test al, al
mov ebp, 5
mov esi, offset _ZN19CGenericGameStorage15ms_BlockTagNameE
db 0Fh,085h,01h,02h,00h,00h ; jne 0x5d1628
mov eax, dword ptr ds:[_ZN19CGenericGameStorage16ms_WorkBufferPosE]
lea ecx, [eax + 5]
cmp ecx, 0C800h
jbe short loc_5d146e
mov esi, 0C800h
sub esi, eax
push esi
push offset _ZN19CGenericGameStorage15ms_BlockTagNameE
call near ptr _ZN19CGenericGameStorage20SaveDataToWorkBufferEPvi
add esp, 8
test al, al
db 0Fh,084h,0D4h,01h,00h,00h ; je 0x5d1628
sub ebp, esi
push 0
lea esi, [esi + _ZN19CGenericGameStorage15ms_BlockTagNameE]
call near ptr _ZN19CGenericGameStorage14SaveWorkBufferEb
add esp, 4
test al, al
db 0Fh,084h,0BAh,01h,00h,00h ; je 0x5d1628
loc_5d146e:
mov edx, dword ptr ds:[_ZN19CGenericGameStorage13ms_WorkBufferE]
mov eax, dword ptr ds:[_ZN19CGenericGameStorage16ms_WorkBufferPosE]
mov ecx, ebp
lea edi, [edx + eax*1]
mov edx, ecx
shr ecx, 2
rep movsd
mov ecx, edx
and ecx, 3
rep movsb
mov ecx, dword ptr ds:[_ZN19CGenericGameStorage16ms_WorkBufferPosE]
add ecx, ebp
cmp ebx, 01Bh
mov dword ptr ds:[_ZN19CGenericGameStorage16ms_WorkBufferPosE], ecx
db 0Fh,087h,08h,01h,00h,00h ; ja 0x5d15ab
db 0FFh,024h,09Dh ; jmp dword ptr [ebx*4 + 0x5d1734]
dd offset loc_5d1734
loc_5d14aa:
lea ecx, [esp + 010h]
call near ptr _ZN29CSimpleVariablesSaveStructure9ConstructEv
lea eax, [esp + 010h]
push 0138h
push eax
call near ptr _ZN19CGenericGameStorage20SaveDataToWorkBufferEPvi
add esp, 8
neg al
sbb al, al
inc al
mov byte ptr ds:[_ZN19CGenericGameStorage10ms_bFailedE], al
jmp near ptr loc_5d15ab
loc_5d14d5:
call near ptr _ZN11CTheScripts4SaveEv
jmp near ptr loc_5d15ab
loc_5d14df:
call near ptr _ZN6CPools4SaveEv
jmp near ptr loc_5d15ab
loc_5d14e9:
call near ptr _ZN8CGarages4SaveEv
jmp near ptr loc_5d15ab
loc_5d14f3:
call near ptr _ZN10CGameLogic4SaveEv
jmp near ptr loc_5d15ab
loc_5d14fd:
mov ecx, offset ThePaths
call near ptr _ZN9CPathFind4SaveEv
jmp near ptr loc_5d15ab
loc_5d150c:
call near ptr _ZN8CPickups4SaveEv
jmp near ptr loc_5d15ab
loc_5d1516:
call near ptr _ZN8CRestart4SaveEv
jmp near ptr loc_5d15ab
loc_5d1520:
call near ptr _ZN6CRadar4SaveEv
jmp near ptr loc_5d15ab
loc_5d152a:
call near ptr _ZN9CTheZones4SaveEv
jmp short loc_5d15ab
loc_5d1531:
call near ptr _ZN6CGangs4SaveEv
jmp short loc_5d15ab
loc_5d1538:
call near ptr _ZN17CTheCarGenerators4SaveEv
jmp short loc_5d15ab
loc_5d153f:
movzx ecx, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
imul ecx, ecx, 0190h
add ecx, offset _ZN6CWorld7PlayersE
call near ptr _ZN11CPlayerInfo4SaveEv
jmp short loc_5d15ab
loc_5d1559:
call near ptr _ZN6CStats4SaveEv
jmp short loc_5d15ab
loc_5d1560:
call near ptr _ZN10CSetPieces4SaveEv
jmp short loc_5d15ab
loc_5d1567:
call near ptr _ZN10CStreaming4SaveEv
jmp short loc_5d15ab
loc_5d156e:
call near ptr _ZN8CPedType4SaveEv
jmp short loc_5d15ab
loc_5d1575:
call near ptr _ZN11CTagManager4SaveEv
jmp short loc_5d15ab
loc_5d157c:
call near ptr _ZN9CIplStore4SaveEv
jmp short loc_5d15ab
loc_5d1583:
call near ptr _ZN9CShopping4SaveEv
jmp short loc_5d15ab
loc_5d158a:
call near ptr _ZN9CGangWars4SaveEv
jmp short loc_5d15ab
loc_5d1591:
call near ptr _ZN17CStuntJumpManager4SaveEv
jmp short loc_5d15ab
loc_5d1598:
call near ptr _ZN17CEntryExitManager4SaveEv
jmp short loc_5d15ab
loc_5d159f:
call near ptr _ZN20CAERadioTrackManager4SaveEv
jmp short loc_5d15ab
loc_5d15a6:
call near ptr _ZN10C3dMarkers17SaveUser3dMarkersEv
loc_5d15ab:
mov al, byte ptr ds:[_ZN19CGenericGameStorage10ms_bFailedE]
test al, al
jne near ptr loc_5d1660
inc ebx
cmp ebx, 01Ch
db 0Fh,08Ch,04Eh,0FEh,0FFh,0FFh ; jl 0x5d1410
mov ecx, dword ptr ds:[_ZN19CGenericGameStorage10ms_FilePosE]
mov edx, dword ptr ds:[_ZN19CGenericGameStorage16ms_WorkBufferPosE]
lea eax, [edx + ecx*1]
cmp eax, 0317FCh
jae near ptr loc_5d16a0
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_5d15e0:
mov eax, 0317FCh
sub eax, edx
sub eax, ecx
lea ecx, [edx + eax*1]
cmp ecx, 0C800h
jb near ptr loc_5d1698
push 0
mov dword ptr ds:[_ZN19CGenericGameStorage16ms_WorkBufferPosE], 0C800h
call near ptr _ZN19CGenericGameStorage14SaveWorkBufferEb
add esp, 4
test al, al
je short loc_5d1628
mov edx, dword ptr ds:[_ZN19CGenericGameStorage16ms_WorkBufferPosE]
mov ecx, dword ptr ds:[_ZN19CGenericGameStorage10ms_FilePosE]
lea eax, [edx + ecx*1]
cmp eax, 0317FCh
jb short loc_5d15e0
jmp short loc_5d16a0
loc_5d1628:
mov eax, dword ptr ds:[_ZN19CGenericGameStorage13ms_WorkBufferE]
test eax, eax
je short loc_5d1644
push eax
call near ptr _ZdaPv
add esp, 4
mov dword ptr ds:[_ZN19CGenericGameStorage13ms_WorkBufferE], 0
loc_5d1644:
mov ecx, dword ptr ds:[_ZN19CGenericGameStorage13ms_FileHandleE]
push ecx
loc_5d164b:
call near ptr _ZN8CFileMgr9CloseFileEi
add esp, 4
loc_5d1653:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 0138h
ret
loc_5d1660:
mov eax, dword ptr ds:[_ZN19CGenericGameStorage13ms_WorkBufferE]
test eax, eax
je short loc_5d167c
push eax
call near ptr _ZdaPv
add esp, 4
mov dword ptr ds:[_ZN19CGenericGameStorage13ms_WorkBufferE], 0
loc_5d167c:
mov edx, dword ptr ds:[_ZN19CGenericGameStorage13ms_FileHandleE]
push edx
call near ptr _ZN8CFileMgr9CloseFileEi
add esp, 4
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 0138h
ret
loc_5d1698:
add edx, eax
mov dword ptr ds:[_ZN19CGenericGameStorage16ms_WorkBufferPosE], edx
loc_5d16a0:
push 1
call near ptr _ZN19CGenericGameStorage14SaveWorkBufferEb
add esp, 4
test al, al
mov eax, dword ptr ds:[_ZN19CGenericGameStorage13ms_WorkBufferE]
jne short loc_5d16d6
test eax, eax
je short loc_5d16ca
push eax
call near ptr _ZdaPv
add esp, 4
mov dword ptr ds:[_ZN19CGenericGameStorage13ms_WorkBufferE], 0
loc_5d16ca:
mov edx, dword ptr ds:[_ZN19CGenericGameStorage13ms_FileHandleE]
push edx
jmp near ptr loc_5d164b
loc_5d16d6:
test eax, eax
je short loc_5d16ed
push eax
call near ptr _ZdaPv
add esp, 4
mov dword ptr ds:[_ZN19CGenericGameStorage13ms_WorkBufferE], 0
loc_5d16ed:
mov eax, dword ptr ds:[_ZN19CGenericGameStorage13ms_FileHandleE]
push eax
call near ptr _ZN8CFileMgr9CloseFileEi
mov ebx, eax
push 0103h
neg ebx
sbb bl, bl
push offset _ZN19CGenericGameStorage16ms_ValidSaveNameE
push offset unk_c16030
inc bl
call near ptr strncpy
add esp, 010h
test bl, bl
je near ptr loc_5d1653
call near ptr _ZN4CPad16FixPadsAfterSaveEv
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 0138h
ret
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_5d1734:
dd offset loc_5d14aa
dd offset loc_5d14d5
dd offset loc_5d14df
dd offset loc_5d14e9
dd offset loc_5d14f3
dd offset loc_5d14fd
dd offset loc_5d150c
dd offset loc_5d15ab
dd offset loc_5d1516
dd offset loc_5d1520
dd offset loc_5d152a
dd offset loc_5d1531
dd offset loc_5d1538
dd offset loc_5d15ab
dd offset loc_5d15ab
dd offset loc_5d153f
dd offset loc_5d1559
dd offset loc_5d1560
dd offset loc_5d1567
dd offset loc_5d156e
dd offset loc_5d1575
dd offset loc_5d157c
dd offset loc_5d1583
dd offset loc_5d158a
dd offset loc_5d1591
dd offset loc_5d1598
dd offset loc_5d159f
dd offset loc_5d15a6
nop
nop
nop
nop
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
