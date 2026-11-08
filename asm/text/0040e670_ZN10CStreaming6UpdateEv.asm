.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern TheCamera:byte
extern ThePaths:byte
extern _Z15FindPlayerCoorsi:near
extern _ZN10CStreaming10IsVeryBusyEv:near
extern _ZN10CStreaming16PurgeRequestListEv:near
extern _ZN10CStreaming16StreamZoneModelsERK7CVector:near
extern _ZN10CStreaming19LoadRequestedModelsEv:near
extern _ZN10CStreaming19ms_disableStreamingE:byte
extern _ZN10CStreaming20AddLodsToRequestListERK7CVectorj:near
extern _ZN10CStreaming21StreamVehiclesAndPedsEv:near
extern _ZN10CStreaming21ms_numModelsRequestedE:byte
extern _ZN10CStreaming22AddModelsToRequestListERK7CVectorj:near
extern _ZN10CStreaming26ms_bEnableRequestListPurgeE:byte
extern _ZN10CStreaming28StreamVehiclesAndPeds_AlwaysERK7CVector:near
extern _ZN12CCutsceneMgr21ms_cutsceneProcessingE:byte
extern _ZN5CGame8currAreaE:byte
extern _ZN6CTimer11m_CodePauseE:byte
extern _ZN6CTimer11m_UserPauseE:byte
extern _ZN6CTimer14m_FrameCounterE:byte
extern _ZN7CCamera21CalculateGroundHeightEj:near
extern _ZN7CReplay4ModeE:byte
extern _ZN9CColStore13LoadCollisionE7CVectorb:near
extern _ZN9CColStore24AddCollisionNeededAtPosnERK7CVector:near
extern _ZN9CColStore25EnsureCollisionIsInMemoryERK7CVector:near
extern _ZN9CIplStore19AddIplsNeededAtPosnERK7CVector:near
extern _ZN9CIplStore21EnsureIplsAreInMemoryERK7CVector:near
extern _ZN9CIplStore8LoadIplsE7CVectorb:near
extern _ZN9CPathFind17IsWaterNodeNearbyE7CVectorf:near
extern _ZN9CRenderer17m_loadingPriorityE:byte
extern _ZN9CRenderer24ms_bRenderOutsideTunnelsE:byte
extern unk_858b40:byte
extern unk_858b58:byte
extern unk_9654bc:byte
extern unk_b6f02c:byte
extern unk_b6f03c:byte
extern unk_b729bc:byte
extern unk_b7ce48:byte
public _ZN10CStreaming6UpdateEv
public loc_40e6b5
public loc_40e6f8
public loc_40e702
public loc_40e717
public loc_40e71f
public loc_40e728
public loc_40e749
public loc_40e765
public loc_40e78e
public loc_40e7fb
public loc_40e83b
public loc_40e83e
public loc_40e86f
public loc_40e872
public loc_40e897
public loc_40e89a
public loc_40e8d4
public loc_40e8e2
public loc_40e93c
public loc_40e94d
.text segment byte public use32 'CODE'
_ZN10CStreaming6UpdateEv:
mov eax, dword ptr ds:[_ZN10CStreaming21ms_numModelsRequestedE]
mov dword ptr ds:[unk_b729bc], eax
mov al, byte ptr ds:[_ZN6CTimer11m_UserPauseE]
sub esp, 01Ch
test al, al
jne near ptr loc_40e94d
mov al, byte ptr ds:[_ZN6CTimer11m_CodePauseE]
test al, al
jne near ptr loc_40e94d
push 0
mov ecx, offset TheCamera
call near ptr _ZN7CCamera21CalculateGroundHeightEj
mov ecx, dword ptr ds:[unk_b6f03c]
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_40e6b5
mov eax, offset unk_b6f02c
loc_40e6b5:
fld dword ptr [eax + 8]
mov al, byte ptr ds:[_ZN10CStreaming19ms_disableStreamingE]
test al, al
fsub st(0), st(1)
db 0D9h,05Ch,024h,00h ; fstp dword ptr [esp]
fstp st(0)
jne short loc_40e728
mov al, byte ptr ds:[_ZN9CRenderer17m_loadingPriorityE]
test al, al
jne short loc_40e728
db 0D9h,044h,024h,00h ; fld dword ptr [esp]
fcomp dword ptr ds:[unk_858b40]
fnstsw ax
test ah, 5
jp short loc_40e702
mov al, byte ptr ds:[_ZN9CRenderer24ms_bRenderOutsideTunnelsE]
test al, al
je short loc_40e728
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_40e6f8
mov eax, offset unk_b6f02c
loc_40e6f8:
push 0
push eax
call near ptr _ZN10CStreaming22AddModelsToRequestListERK7CVectorj
jmp short loc_40e71f
loc_40e702:
mov eax, dword ptr ds:[_ZN5CGame8currAreaE]
test eax, eax
jne short loc_40e728
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_40e717
mov eax, offset unk_b6f02c
loc_40e717:
push 0
push eax
call near ptr _ZN10CStreaming20AddLodsToRequestListERK7CVectorj
loc_40e71f:
mov ecx, dword ptr ds:[unk_b6f03c]
add esp, 8
loc_40e728:
mov edx, dword ptr ds:[_ZN6CTimer14m_FrameCounterE]
and edx, 07Fh
cmp dl, 06Ah
jne short loc_40e78e
test ecx, ecx
mov byte ptr ds:[unk_9654bc], 0
lea eax, [ecx + 030h]
jne short loc_40e749
mov eax, offset unk_b6f02c
loc_40e749:
fld dword ptr [eax + 8]
fcomp dword ptr ds:[unk_858b58]
fnstsw ax
test ah, 5
jp short loc_40e78e
test ecx, ecx
lea eax, [ecx + 030h]
jne short loc_40e765
mov eax, offset unk_b6f02c
loc_40e765:
mov edx, dword ptr [eax]
push 042A00000h
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
mov ecx, offset ThePaths
call near ptr _ZN9CPathFind17IsWaterNodeNearbyE7CVectorf
mov byte ptr ds:[unk_9654bc], al
loc_40e78e:
mov al, byte ptr ds:[_ZN10CStreaming19ms_disableStreamingE]
test al, al
jne short loc_40e7fb
mov al, byte ptr ds:[_ZN12CCutsceneMgr21ms_cutsceneProcessingE]
test al, al
jne short loc_40e7fb
mov eax, dword ptr ds:[_ZN5CGame8currAreaE]
test eax, eax
jne short loc_40e7fb
cmp byte ptr ds:[_ZN7CReplay4ModeE], 1
je short loc_40e7fb
db 0D9h,044h,024h,00h ; fld dword ptr [esp]
fcomp dword ptr ds:[unk_858b40]
fnstsw ax
test ah, 5
jp short loc_40e7fb
lea ecx, [esp + 010h]
push -1
push ecx
call near ptr _Z15FindPlayerCoorsi
push eax
call near ptr _ZN10CStreaming28StreamVehiclesAndPeds_AlwaysERK7CVector
add esp, 0Ch
call near ptr _ZN10CStreaming10IsVeryBusyEv
test al, al
jne short loc_40e7fb
call near ptr _ZN10CStreaming21StreamVehiclesAndPedsEv
lea edx, [esp + 010h]
push -1
push edx
call near ptr _Z15FindPlayerCoorsi
push eax
call near ptr _ZN10CStreaming16StreamZoneModelsERK7CVector
add esp, 0Ch
loc_40e7fb:
call near ptr _ZN10CStreaming19LoadRequestedModelsEv
lea eax, [esp + 4]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
mov eax, dword ptr ds:[unk_b7ce48]
add esp, 8
test eax, eax
je near ptr loc_40e8e2
lea ecx, [esp + 4]
push ecx
call near ptr _ZN9CColStore24AddCollisionNeededAtPosnERK7CVector
mov ecx, dword ptr ds:[unk_b7ce48]
mov eax, dword ptr [ecx + 014h]
add esp, 4
test eax, eax
je short loc_40e83b
add eax, 030h
jmp short loc_40e83e
loc_40e83b:
lea eax, [ecx + 4]
loc_40e83e:
mov ecx, dword ptr [eax]
push 0
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
call near ptr _ZN9CColStore13LoadCollisionE7CVectorb
mov ecx, dword ptr ds:[unk_b7ce48]
mov eax, dword ptr [ecx + 014h]
add esp, 010h
test eax, eax
je short loc_40e86f
add eax, 030h
jmp short loc_40e872
loc_40e86f:
lea eax, [ecx + 4]
loc_40e872:
push eax
call near ptr _ZN9CColStore25EnsureCollisionIsInMemoryERK7CVector
lea ecx, [esp + 8]
push ecx
call near ptr _ZN9CIplStore19AddIplsNeededAtPosnERK7CVector
mov ecx, dword ptr ds:[unk_b7ce48]
mov eax, dword ptr [ecx + 014h]
add esp, 8
test eax, eax
je short loc_40e897
add eax, 030h
jmp short loc_40e89a
loc_40e897:
lea eax, [ecx + 4]
loc_40e89a:
mov ecx, dword ptr [eax]
push 0
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
mov dword ptr [edx + 8], eax
call near ptr _ZN9CIplStore8LoadIplsE7CVectorb
mov ecx, dword ptr ds:[unk_b7ce48]
mov eax, dword ptr [ecx + 014h]
add esp, 010h
test eax, eax
je short loc_40e8d4
add eax, 030h
push eax
call near ptr _ZN9CIplStore21EnsureIplsAreInMemoryERK7CVector
add esp, 4
jmp short loc_40e93c
loc_40e8d4:
lea eax, [ecx + 4]
push eax
call near ptr _ZN9CIplStore21EnsureIplsAreInMemoryERK7CVector
add esp, 4
jmp short loc_40e93c
loc_40e8e2:
mov edx, dword ptr [esp + 4]
mov eax, dword ptr [esp + 8]
push 0
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
call near ptr _ZN9CColStore13LoadCollisionE7CVectorb
lea eax, [esp + 014h]
push eax
call near ptr _ZN9CColStore25EnsureCollisionIsInMemoryERK7CVector
mov edx, dword ptr [esp + 018h]
mov eax, dword ptr [esp + 01Ch]
add esp, 014h
push 0
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 01Ch]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
call near ptr _ZN9CIplStore8LoadIplsE7CVectorb
lea eax, [esp + 014h]
push eax
call near ptr _ZN9CIplStore21EnsureIplsAreInMemoryERK7CVector
add esp, 014h
loc_40e93c:
mov al, byte ptr ds:[_ZN10CStreaming26ms_bEnableRequestListPurgeE]
test al, al
je short loc_40e94d
add esp, 01Ch
jmp near ptr _ZN10CStreaming16PurgeRequestListEv
loc_40e94d:
add esp, 01Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
