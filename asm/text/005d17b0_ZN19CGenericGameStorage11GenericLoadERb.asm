.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ThePaths:byte
extern _ZN10C3dMarkers17LoadUser3dMarkersEv:near
extern _ZN10CGameLogic4LoadEv:near
extern _ZN10CSetPieces4LoadEv:near
extern _ZN10CStreaming4LoadEv:near
extern _ZN11CPlayerInfo4LoadEv:near
extern _ZN11CTagManager4LoadEv:near
extern _ZN11CTheScripts33DoScriptSetupAfterPoolsHaveLoadedEv:near
extern _ZN11CTheScripts4LoadEv:near
extern _ZN17CEntryExitManager4LoadEv:near
extern _ZN17CStuntJumpManager4LoadEv:near
extern _ZN17CTheCarGenerators4LoadEv:near
extern _ZN19CGenericGameStorage17ms_WorkBufferSizeE:byte
extern _ZN19CGenericGameStorage10ms_bFailedE:byte
extern _ZN19CGenericGameStorage11ReportErrorENS_7eBlocksENS_14eSaveLoadErrorE:near
extern _ZN19CGenericGameStorage11ms_CheckSumE:byte
extern _ZN19CGenericGameStorage11ms_bLoadingE:byte
extern _ZN19CGenericGameStorage13ms_FileHandleE:byte
extern _ZN19CGenericGameStorage13ms_WorkBufferE:byte
extern _ZN19CGenericGameStorage14LoadWorkBufferEv:near
extern _ZN19CGenericGameStorage15ms_BlockTagNameE:byte
extern _ZN19CGenericGameStorage16ms_WorkBufferPosE:byte
extern _ZN19CGenericGameStorage18OpenFileForReadingEPcj:near
extern _ZN19CGenericGameStorage23GetCurrentVersionNumberEv:near
extern _ZN19CGenericGameStorage23_LoadDataFromWorkBufferEPvi:near
extern _ZN19CGenericGameStorage34DoGameSpecificStuffAfterSucessLoadEv:near
extern _ZN20CAERadioTrackManager4LoadEv:near
extern _ZN29CSimpleVariablesSaveStructure7ExtractERj:near
extern _ZN29CSimpleVariablesSaveStructure9ConstructEv:near
extern _ZN6CCheat11ResetCheatsEv:near
extern _ZN6CGangs4LoadEv:near
extern _ZN6CPools4LoadEv:near
extern _ZN6CRadar4LoadEv:near
extern _ZN6CStats4LoadEv:near
extern _ZN6CWorld13PlayerInFocusE:byte
extern _ZN6CWorld7PlayersE:byte
extern _ZN8CFileMgr9CloseFileEi:near
extern _ZN8CGarages4LoadEv:near
extern _ZN8CPedType4LoadEv:near
extern _ZN8CPickups4LoadEv:near
extern _ZN8CRestart4LoadEv:near
extern _ZN9CGangWars4LoadEv:near
extern _ZN9CIplStore4LoadEv:near
extern _ZN9CPathFind4LoadEv:near
extern _ZN9CShopping4LoadEv:near
extern _ZN9CTheZones4LoadEv:near
extern _ZdaPv:near
extern strncmp:near
public _ZN19CGenericGameStorage11GenericLoadERb
public loc_5d17e8
public loc_5d1800
public loc_5d1858
public loc_5d18a9
public loc_5d18f0
public loc_5d18fa
public loc_5d1911
public loc_5d191b
public loc_5d1925
public loc_5d1934
public loc_5d193e
public loc_5d1948
public loc_5d1952
public loc_5d1959
public loc_5d1960
public loc_5d1967
public loc_5d1981
public loc_5d1988
public loc_5d198f
public loc_5d1996
public loc_5d199d
public loc_5d19a4
public loc_5d19ab
public loc_5d19b2
public loc_5d19b9
public loc_5d19c0
public loc_5d19c7
public loc_5d19ce
public loc_5d19d3
public loc_5d1a0b
public loc_5d1a2f
public loc_5d1a4b
public loc_5d1a5a
public loc_5d1a67
public loc_5d1a79
public loc_5d1a8f
public loc_5d1aab
public loc_5d1ab2
public loc_5d1ace
public loc_5d1af5
public loc_5d1b00
.text segment byte public use32 'CODE'
_ZN19CGenericGameStorage11GenericLoadERb:
mov eax, dword ptr [esp + 4]
sub esp, 027Ch
push ebx
mov byte ptr [eax], 0
xor ebx, ebx
mov byte ptr ds:[_ZN19CGenericGameStorage10ms_bFailedE], 0
mov dword ptr ds:[_ZN19CGenericGameStorage11ms_CheckSumE], ebx
call near ptr _ZN6CCheat11ResetCheatsEv
push ebx
push ebx
call near ptr _ZN19CGenericGameStorage18OpenFileForReadingEPcj
add esp, 8
test al, al
jne short loc_5d17e8
pop ebx
add esp, 027Ch
ret
loc_5d17e8:
mov al, byte ptr ds:[_ZN19CGenericGameStorage10ms_bFailedE]
push ebp
push esi
mov byte ptr ds:[_ZN19CGenericGameStorage11ms_bLoadingE], 1
push edi
jmp short loc_5d1800
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_5d1800:
test al, al
mov ebp, 5
lea edi, [esp + 010h]
db 0Fh,085h,01Eh,02h,00h,00h ; jne 0x5d1a2f
mov eax, dword ptr ds:[_ZN19CGenericGameStorage16ms_WorkBufferPosE]
mov edx, dword ptr ds:[_ZN19CGenericGameStorage17ms_WorkBufferSizeE]
lea ecx, [eax + 5]
cmp ecx, edx
jbe short loc_5d1858
mov esi, 0C800h
sub esi, eax
lea edx, [esp + 010h]
push esi
push edx
call near ptr _ZN19CGenericGameStorage23_LoadDataFromWorkBufferEPvi
add esp, 8
test al, al
db 0Fh,084h,0EFh,01h,00h,00h ; je 0x5d1a2f
sub ebp, esi
lea edi, [esp + esi*1 + 010h]
call near ptr _ZN19CGenericGameStorage14LoadWorkBufferEv
test al, al
db 0Fh,084h,0DCh,01h,00h,00h ; je 0x5d1a2f
mov eax, dword ptr ds:[_ZN19CGenericGameStorage16ms_WorkBufferPosE]
loc_5d1858:
mov edx, dword ptr ds:[_ZN19CGenericGameStorage13ms_WorkBufferE]
lea esi, [edx + eax*1]
mov ecx, ebp
mov eax, ecx
shr ecx, 2
rep movsd
mov ecx, eax
and ecx, 3
rep movsb
mov eax, dword ptr ds:[_ZN19CGenericGameStorage16ms_WorkBufferPosE]
push 5
lea ecx, [esp + 014h]
add eax, ebp
push offset _ZN19CGenericGameStorage15ms_BlockTagNameE
push ecx
mov dword ptr ds:[_ZN19CGenericGameStorage16ms_WorkBufferPosE], eax
call near ptr strncmp
add esp, 0Ch
test eax, eax
db 0Fh,085h,0CEh,01h,00h,00h ; jne 0x5d1a67
cmp ebx, 01Bh
db 0Fh,087h,031h,01h,00h,00h ; ja 0x5d19d3
db 0FFh,024h,09Dh ; jmp dword ptr [ebx*4 + 0x5d1b00]
dd offset loc_5d1b00
loc_5d18a9:
lea ecx, [esp + 0154h]
call near ptr _ZN29CSimpleVariablesSaveStructure9ConstructEv
lea edx, [esp + 01Ch]
push 0138h
push edx
call near ptr _ZN19CGenericGameStorage23_LoadDataFromWorkBufferEPvi
add esp, 8
neg al
sbb al, al
inc al
mov byte ptr ds:[_ZN19CGenericGameStorage10ms_bFailedE], al
jne near ptr loc_5d1ace
lea eax, [esp + 018h]
push eax
lea ecx, [esp + 020h]
call near ptr _ZN29CSimpleVariablesSaveStructure7ExtractERj
call near ptr _ZN19CGenericGameStorage23GetCurrentVersionNumberEv
jmp near ptr loc_5d19d3
loc_5d18f0:
call near ptr _ZN11CTheScripts4LoadEv
jmp near ptr loc_5d19d3
loc_5d18fa:
call near ptr _ZN6CPools4LoadEv
test al, al
je near ptr loc_5d19d3
call near ptr _ZN11CTheScripts33DoScriptSetupAfterPoolsHaveLoadedEv
jmp near ptr loc_5d19d3
loc_5d1911:
call near ptr _ZN8CGarages4LoadEv
jmp near ptr loc_5d19d3
loc_5d191b:
call near ptr _ZN10CGameLogic4LoadEv
jmp near ptr loc_5d19d3
loc_5d1925:
mov ecx, offset ThePaths
call near ptr _ZN9CPathFind4LoadEv
jmp near ptr loc_5d19d3
loc_5d1934:
call near ptr _ZN8CPickups4LoadEv
jmp near ptr loc_5d19d3
loc_5d193e:
call near ptr _ZN8CRestart4LoadEv
jmp near ptr loc_5d19d3
loc_5d1948:
call near ptr _ZN6CRadar4LoadEv
jmp near ptr loc_5d19d3
loc_5d1952:
call near ptr _ZN9CTheZones4LoadEv
jmp short loc_5d19d3
loc_5d1959:
call near ptr _ZN6CGangs4LoadEv
jmp short loc_5d19d3
loc_5d1960:
call near ptr _ZN17CTheCarGenerators4LoadEv
jmp short loc_5d19d3
loc_5d1967:
movzx ecx, byte ptr ds:[_ZN6CWorld13PlayerInFocusE]
imul ecx, ecx, 0190h
add ecx, offset _ZN6CWorld7PlayersE
call near ptr _ZN11CPlayerInfo4LoadEv
jmp short loc_5d19d3
loc_5d1981:
call near ptr _ZN6CStats4LoadEv
jmp short loc_5d19d3
loc_5d1988:
call near ptr _ZN10CSetPieces4LoadEv
jmp short loc_5d19d3
loc_5d198f:
call near ptr _ZN10CStreaming4LoadEv
jmp short loc_5d19d3
loc_5d1996:
call near ptr _ZN8CPedType4LoadEv
jmp short loc_5d19d3
loc_5d199d:
call near ptr _ZN11CTagManager4LoadEv
jmp short loc_5d19d3
loc_5d19a4:
call near ptr _ZN9CIplStore4LoadEv
jmp short loc_5d19d3
loc_5d19ab:
call near ptr _ZN9CShopping4LoadEv
jmp short loc_5d19d3
loc_5d19b2:
call near ptr _ZN9CGangWars4LoadEv
jmp short loc_5d19d3
loc_5d19b9:
call near ptr _ZN17CStuntJumpManager4LoadEv
jmp short loc_5d19d3
loc_5d19c0:
call near ptr _ZN17CEntryExitManager4LoadEv
jmp short loc_5d19d3
loc_5d19c7:
call near ptr _ZN20CAERadioTrackManager4LoadEv
jmp short loc_5d19d3
loc_5d19ce:
call near ptr _ZN10C3dMarkers17LoadUser3dMarkersEv
loc_5d19d3:
mov al, byte ptr ds:[_ZN19CGenericGameStorage10ms_bFailedE]
test al, al
jne near ptr loc_5d1ace
inc ebx
cmp ebx, 01Ch
db 0Fh,08Ch,016h,0FEh,0FFh,0FFh ; jl 0x5d1800
mov byte ptr ds:[_ZN19CGenericGameStorage11ms_bLoadingE], al
mov eax, dword ptr ds:[_ZN19CGenericGameStorage13ms_WorkBufferE]
test eax, eax
je short loc_5d1a0b
push eax
call near ptr _ZdaPv
add esp, 4
mov dword ptr ds:[_ZN19CGenericGameStorage13ms_WorkBufferE], 0
loc_5d1a0b:
mov eax, dword ptr ds:[_ZN19CGenericGameStorage13ms_FileHandleE]
push eax
call near ptr _ZN8CFileMgr9CloseFileEi
add esp, 4
test eax, eax
jne short loc_5d1a5a
call near ptr _ZN19CGenericGameStorage34DoGameSpecificStuffAfterSucessLoadEv
pop edi
pop esi
pop ebp
mov al, 1
pop ebx
add esp, 027Ch
ret
loc_5d1a2f:
mov eax, dword ptr ds:[_ZN19CGenericGameStorage13ms_WorkBufferE]
test eax, eax
je short loc_5d1a4b
push eax
call near ptr _ZdaPv
add esp, 4
mov dword ptr ds:[_ZN19CGenericGameStorage13ms_WorkBufferE], 0
loc_5d1a4b:
mov ecx, dword ptr ds:[_ZN19CGenericGameStorage13ms_FileHandleE]
push ecx
call near ptr _ZN8CFileMgr9CloseFileEi
add esp, 4
loc_5d1a5a:
pop edi
pop esi
pop ebp
xor al, al
pop ebx
add esp, 027Ch
ret
loc_5d1a67:
test ebx, ebx
jle short loc_5d1a79
lea edx, [ebx - 1]
push 2
push edx
call near ptr _ZN19CGenericGameStorage11ReportErrorENS_7eBlocksENS_14eSaveLoadErrorE
add esp, 8
loc_5d1a79:
cmp ebx, 1
jne short loc_5d1a8f
lea eax, [esp + 018h]
push eax
lea ecx, [esp + 0158h]
call near ptr _ZN29CSimpleVariablesSaveStructure7ExtractERj
loc_5d1a8f:
mov eax, dword ptr ds:[_ZN19CGenericGameStorage13ms_WorkBufferE]
test eax, eax
je short loc_5d1aab
push eax
call near ptr _ZdaPv
add esp, 4
mov dword ptr ds:[_ZN19CGenericGameStorage13ms_WorkBufferE], 0
loc_5d1aab:
mov ecx, dword ptr ds:[_ZN19CGenericGameStorage13ms_FileHandleE]
push ecx
loc_5d1ab2:
call near ptr _ZN8CFileMgr9CloseFileEi
add esp, 4
pop edi
pop esi
pop ebp
mov byte ptr ds:[_ZN19CGenericGameStorage11ms_bLoadingE], 0
xor al, al
pop ebx
add esp, 027Ch
ret
loc_5d1ace:
push 1
push ebx
call near ptr _ZN19CGenericGameStorage11ReportErrorENS_7eBlocksENS_14eSaveLoadErrorE
mov eax, dword ptr ds:[_ZN19CGenericGameStorage13ms_WorkBufferE]
add esp, 8
test eax, eax
je short loc_5d1af5
push eax
call near ptr _ZdaPv
add esp, 4
mov dword ptr ds:[_ZN19CGenericGameStorage13ms_WorkBufferE], 0
loc_5d1af5:
mov edx, dword ptr ds:[_ZN19CGenericGameStorage13ms_FileHandleE]
push edx
jmp short loc_5d1ab2
mov edi, edi
loc_5d1b00:
dd offset loc_5d18a9
dd offset loc_5d18f0
dd offset loc_5d18fa
dd offset loc_5d1911
dd offset loc_5d191b
dd offset loc_5d1925
dd offset loc_5d1934
dd offset loc_5d19d3
dd offset loc_5d193e
dd offset loc_5d1948
dd offset loc_5d1952
dd offset loc_5d1959
dd offset loc_5d1960
dd offset loc_5d19d3
dd offset loc_5d19d3
dd offset loc_5d1967
dd offset loc_5d1981
dd offset loc_5d1988
dd offset loc_5d198f
dd offset loc_5d1996
dd offset loc_5d199d
dd offset loc_5d19a4
dd offset loc_5d19ab
dd offset loc_5d19b2
dd offset loc_5d19b9
dd offset loc_5d19c0
dd offset loc_5d19c7
dd offset loc_5d19ce
.text ends
end
