.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN6CPools21ms_pEntryInfoNodePoolE:byte
extern _ZN6CPools17ms_pNodeRoutePoolE:byte
extern _TaskAllocatorPool:byte
extern _ZN6CPools11ms_pPedPoolE:byte
extern _ZN6CPools12ms_pTaskPoolE:byte
extern _ZN6CPools13ms_pDummyPoolE:byte
extern _ZN6CPools13ms_pEventPoolE:byte
extern _ZN6CPools14ms_pObjectPoolE:byte
extern _ZN6CPools15ms_pVehiclePoolE:byte
extern _ZN6CPools16ms_pBuildingPoolE:byte
extern _ZN6CPools16ms_pColModelPoolE:byte
extern _ZN6CPools18ms_pPointRoutePoolE:byte
extern _ZN6CPools19ms_pPatrolRoutePoolE:byte
extern _ZN6CPools20ms_pPedAttractorPoolE:byte
extern _ZN6CPools23ms_pPedIntelligencePoolE:byte
extern _ZN6CPools25ms_pPtrNodeDoubleLinkPoolE:byte
extern _ZN6CPools25ms_pPtrNodeSingleLinkPoolE:byte
extern _ZdaPv:near
extern _ZdlPv:near
extern _printf:near
extern aShutdownPoolDo:byte
extern aShutdownPoolSt:byte
public _ZN6CPools8ShutDownEv
public loc_551a30
public loc_551a3a
public loc_551a43
public loc_551a71
public loc_551a7b
public loc_551a84
public loc_551ab2
public loc_551abc
public loc_551ac5
public loc_551af3
public loc_551afd
public loc_551b06
public loc_551b34
public loc_551b3e
public loc_551b47
public loc_551b75
public loc_551b7f
public loc_551b88
public loc_551bb6
public loc_551bc0
public loc_551bc9
public loc_551bf7
public loc_551c01
public loc_551c0a
public loc_551c38
public loc_551c42
public loc_551c4b
public loc_551c79
public loc_551c83
public loc_551c8c
public loc_551cba
public loc_551cc4
public loc_551ccd
public loc_551cfb
public loc_551d05
public loc_551d0e
public loc_551d3c
public loc_551d46
public loc_551d4f
public loc_551d7d
public loc_551d87
public loc_551d90
public loc_551dbe
public loc_551dc8
public loc_551dd1
public loc_551dff
public loc_551e09
public loc_551e12
public loc_551e40
public loc_551e4a
public loc_551e53
.text segment byte public use32 'CODE'
_ZN6CPools8ShutDownEv:
push ebx
push esi
push edi
push offset aShutdownPoolSt
call near ptr _printf
mov eax, dword ptr ds:[_ZN6CPools25ms_pPtrNodeSingleLinkPoolE]
xor ebx, ebx
add esp, 4
cmp eax, ebx
mov esi, eax
je short loc_551a43
mov ecx, dword ptr [eax + 8]
cmp ecx, ebx
lea edi, [eax + 8]
jle short loc_551a3a
cmp byte ptr [eax + 010h], bl
je short loc_551a30
mov eax, dword ptr [eax]
push eax
call near ptr _ZdaPv
mov ecx, dword ptr [esi + 4]
push ecx
call near ptr _ZdaPv
add esp, 8
loc_551a30:
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov dword ptr [edi], ebx
mov dword ptr [esi + 0Ch], ebx
loc_551a3a:
push esi
call near ptr _ZdlPv
add esp, 4
loc_551a43:
mov eax, dword ptr ds:[_ZN6CPools25ms_pPtrNodeDoubleLinkPoolE]
cmp eax, ebx
mov esi, eax
je short loc_551a84
mov ecx, dword ptr [eax + 8]
cmp ecx, ebx
lea edi, [eax + 8]
jle short loc_551a7b
cmp byte ptr [eax + 010h], bl
je short loc_551a71
mov edx, dword ptr [eax]
push edx
call near ptr _ZdaPv
mov eax, dword ptr [esi + 4]
push eax
call near ptr _ZdaPv
add esp, 8
loc_551a71:
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov dword ptr [edi], ebx
mov dword ptr [esi + 0Ch], ebx
loc_551a7b:
push esi
call near ptr _ZdlPv
add esp, 4
loc_551a84:
mov eax, dword ptr ds:[_ZN6CPools21ms_pEntryInfoNodePoolE]
cmp eax, ebx
mov esi, eax
je short loc_551ac5
mov ecx, dword ptr [eax + 8]
cmp ecx, ebx
lea edi, [eax + 8]
jle short loc_551abc
cmp byte ptr [eax + 010h], bl
je short loc_551ab2
mov ecx, dword ptr [eax]
push ecx
call near ptr _ZdaPv
mov edx, dword ptr [esi + 4]
push edx
call near ptr _ZdaPv
add esp, 8
loc_551ab2:
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov dword ptr [edi], ebx
mov dword ptr [esi + 0Ch], ebx
loc_551abc:
push esi
call near ptr _ZdlPv
add esp, 4
loc_551ac5:
mov eax, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
cmp eax, ebx
mov esi, eax
je short loc_551b06
mov ecx, dword ptr [eax + 8]
cmp ecx, ebx
lea edi, [eax + 8]
jle short loc_551afd
cmp byte ptr [eax + 010h], bl
je short loc_551af3
mov eax, dword ptr [eax]
push eax
call near ptr _ZdaPv
mov ecx, dword ptr [esi + 4]
push ecx
call near ptr _ZdaPv
add esp, 8
loc_551af3:
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov dword ptr [edi], ebx
mov dword ptr [esi + 0Ch], ebx
loc_551afd:
push esi
call near ptr _ZdlPv
add esp, 4
loc_551b06:
mov eax, dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE]
cmp eax, ebx
mov esi, eax
je short loc_551b47
mov ecx, dword ptr [eax + 8]
cmp ecx, ebx
lea edi, [eax + 8]
jle short loc_551b3e
cmp byte ptr [eax + 010h], bl
je short loc_551b34
mov edx, dword ptr [eax]
push edx
call near ptr _ZdaPv
mov eax, dword ptr [esi + 4]
push eax
call near ptr _ZdaPv
add esp, 8
loc_551b34:
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov dword ptr [edi], ebx
mov dword ptr [esi + 0Ch], ebx
loc_551b3e:
push esi
call near ptr _ZdlPv
add esp, 4
loc_551b47:
mov eax, dword ptr ds:[_ZN6CPools16ms_pBuildingPoolE]
cmp eax, ebx
mov esi, eax
je short loc_551b88
mov ecx, dword ptr [eax + 8]
cmp ecx, ebx
lea edi, [eax + 8]
jle short loc_551b7f
cmp byte ptr [eax + 010h], bl
je short loc_551b75
mov ecx, dword ptr [eax]
push ecx
call near ptr _ZdaPv
mov edx, dword ptr [esi + 4]
push edx
call near ptr _ZdaPv
add esp, 8
loc_551b75:
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov dword ptr [edi], ebx
mov dword ptr [esi + 0Ch], ebx
loc_551b7f:
push esi
call near ptr _ZdlPv
add esp, 4
loc_551b88:
mov eax, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
cmp eax, ebx
mov esi, eax
je short loc_551bc9
mov ecx, dword ptr [eax + 8]
cmp ecx, ebx
lea edi, [eax + 8]
jle short loc_551bc0
cmp byte ptr [eax + 010h], bl
je short loc_551bb6
mov eax, dword ptr [eax]
push eax
call near ptr _ZdaPv
mov ecx, dword ptr [esi + 4]
push ecx
call near ptr _ZdaPv
add esp, 8
loc_551bb6:
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov dword ptr [edi], ebx
mov dword ptr [esi + 0Ch], ebx
loc_551bc0:
push esi
call near ptr _ZdlPv
add esp, 4
loc_551bc9:
mov eax, dword ptr ds:[_ZN6CPools13ms_pDummyPoolE]
cmp eax, ebx
mov esi, eax
je short loc_551c0a
mov ecx, dword ptr [eax + 8]
cmp ecx, ebx
lea edi, [eax + 8]
jle short loc_551c01
cmp byte ptr [eax + 010h], bl
je short loc_551bf7
mov edx, dword ptr [eax]
push edx
call near ptr _ZdaPv
mov eax, dword ptr [esi + 4]
push eax
call near ptr _ZdaPv
add esp, 8
loc_551bf7:
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov dword ptr [edi], ebx
mov dword ptr [esi + 0Ch], ebx
loc_551c01:
push esi
call near ptr _ZdlPv
add esp, 4
loc_551c0a:
mov eax, dword ptr ds:[_ZN6CPools16ms_pColModelPoolE]
cmp eax, ebx
mov esi, eax
je short loc_551c4b
mov ecx, dword ptr [eax + 8]
cmp ecx, ebx
lea edi, [eax + 8]
jle short loc_551c42
cmp byte ptr [eax + 010h], bl
je short loc_551c38
mov ecx, dword ptr [eax]
push ecx
call near ptr _ZdaPv
mov edx, dword ptr [esi + 4]
push edx
call near ptr _ZdaPv
add esp, 8
loc_551c38:
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov dword ptr [edi], ebx
mov dword ptr [esi + 0Ch], ebx
loc_551c42:
push esi
call near ptr _ZdlPv
add esp, 4
loc_551c4b:
mov eax, dword ptr ds:[_ZN6CPools12ms_pTaskPoolE]
cmp eax, ebx
mov esi, eax
je short loc_551c8c
mov ecx, dword ptr [eax + 8]
cmp ecx, ebx
lea edi, [eax + 8]
jle short loc_551c83
cmp byte ptr [eax + 010h], bl
je short loc_551c79
mov eax, dword ptr [eax]
push eax
call near ptr _ZdaPv
mov ecx, dword ptr [esi + 4]
push ecx
call near ptr _ZdaPv
add esp, 8
loc_551c79:
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov dword ptr [edi], ebx
mov dword ptr [esi + 0Ch], ebx
loc_551c83:
push esi
call near ptr _ZdlPv
add esp, 4
loc_551c8c:
mov eax, dword ptr ds:[_ZN6CPools13ms_pEventPoolE]
cmp eax, ebx
mov esi, eax
je short loc_551ccd
mov ecx, dword ptr [eax + 8]
cmp ecx, ebx
lea edi, [eax + 8]
jle short loc_551cc4
cmp byte ptr [eax + 010h], bl
je short loc_551cba
mov edx, dword ptr [eax]
push edx
call near ptr _ZdaPv
mov eax, dword ptr [esi + 4]
push eax
call near ptr _ZdaPv
add esp, 8
loc_551cba:
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov dword ptr [edi], ebx
mov dword ptr [esi + 0Ch], ebx
loc_551cc4:
push esi
call near ptr _ZdlPv
add esp, 4
loc_551ccd:
mov eax, dword ptr ds:[_ZN6CPools18ms_pPointRoutePoolE]
cmp eax, ebx
mov esi, eax
je short loc_551d0e
mov ecx, dword ptr [eax + 8]
cmp ecx, ebx
lea edi, [eax + 8]
jle short loc_551d05
cmp byte ptr [eax + 010h], bl
je short loc_551cfb
mov ecx, dword ptr [eax]
push ecx
call near ptr _ZdaPv
mov edx, dword ptr [esi + 4]
push edx
call near ptr _ZdaPv
add esp, 8
loc_551cfb:
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov dword ptr [edi], ebx
mov dword ptr [esi + 0Ch], ebx
loc_551d05:
push esi
call near ptr _ZdlPv
add esp, 4
loc_551d0e:
mov eax, dword ptr ds:[_ZN6CPools19ms_pPatrolRoutePoolE]
cmp eax, ebx
mov esi, eax
je short loc_551d4f
mov ecx, dword ptr [eax + 8]
cmp ecx, ebx
lea edi, [eax + 8]
jle short loc_551d46
cmp byte ptr [eax + 010h], bl
je short loc_551d3c
mov eax, dword ptr [eax]
push eax
call near ptr _ZdaPv
mov ecx, dword ptr [esi + 4]
push ecx
call near ptr _ZdaPv
add esp, 8
loc_551d3c:
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov dword ptr [edi], ebx
mov dword ptr [esi + 0Ch], ebx
loc_551d46:
push esi
call near ptr _ZdlPv
add esp, 4
loc_551d4f:
mov eax, dword ptr ds:[_ZN6CPools17ms_pNodeRoutePoolE]
cmp eax, ebx
mov esi, eax
je short loc_551d90
mov ecx, dword ptr [eax + 8]
cmp ecx, ebx
lea edi, [eax + 8]
jle short loc_551d87
cmp byte ptr [eax + 010h], bl
je short loc_551d7d
mov edx, dword ptr [eax]
push edx
call near ptr _ZdaPv
mov eax, dword ptr [esi + 4]
push eax
call near ptr _ZdaPv
add esp, 8
loc_551d7d:
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov dword ptr [edi], ebx
mov dword ptr [esi + 0Ch], ebx
loc_551d87:
push esi
call near ptr _ZdlPv
add esp, 4
loc_551d90:
mov eax, dword ptr ds:[_TaskAllocatorPool]
cmp eax, ebx
mov esi, eax
je short loc_551dd1
mov ecx, dword ptr [eax + 8]
cmp ecx, ebx
lea edi, [eax + 8]
jle short loc_551dc8
cmp byte ptr [eax + 010h], bl
je short loc_551dbe
mov ecx, dword ptr [eax]
push ecx
call near ptr _ZdaPv
mov edx, dword ptr [esi + 4]
push edx
call near ptr _ZdaPv
add esp, 8
loc_551dbe:
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov dword ptr [edi], ebx
mov dword ptr [esi + 0Ch], ebx
loc_551dc8:
push esi
call near ptr _ZdlPv
add esp, 4
loc_551dd1:
mov eax, dword ptr ds:[_ZN6CPools23ms_pPedIntelligencePoolE]
cmp eax, ebx
mov esi, eax
je short loc_551e12
mov ecx, dword ptr [eax + 8]
cmp ecx, ebx
lea edi, [eax + 8]
jle short loc_551e09
cmp byte ptr [eax + 010h], bl
je short loc_551dff
mov eax, dword ptr [eax]
push eax
call near ptr _ZdaPv
mov ecx, dword ptr [esi + 4]
push ecx
call near ptr _ZdaPv
add esp, 8
loc_551dff:
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov dword ptr [edi], ebx
mov dword ptr [esi + 0Ch], ebx
loc_551e09:
push esi
call near ptr _ZdlPv
add esp, 4
loc_551e12:
mov eax, dword ptr ds:[_ZN6CPools20ms_pPedAttractorPoolE]
cmp eax, ebx
mov esi, eax
je short loc_551e53
mov ecx, dword ptr [eax + 8]
cmp ecx, ebx
lea edi, [eax + 8]
jle short loc_551e4a
cmp byte ptr [eax + 010h], bl
je short loc_551e40
mov edx, dword ptr [eax]
push edx
call near ptr _ZdaPv
mov eax, dword ptr [esi + 4]
push eax
call near ptr _ZdaPv
add esp, 8
loc_551e40:
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov dword ptr [edi], ebx
mov dword ptr [esi + 0Ch], ebx
loc_551e4a:
push esi
call near ptr _ZdlPv
add esp, 4
loc_551e53:
push offset aShutdownPoolDo
call near ptr _printf
add esp, 4
pop edi
pop esi
pop ebx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
