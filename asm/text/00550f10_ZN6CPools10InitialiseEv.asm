.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern $CPool_CBuilding__constructor:near
extern $CPool_CColModel__constructor:near
extern $CPool_CDummy__constructor:near
extern $CPool_CEntryInfoNode__constructor:near
extern $CPool_CEvent__constructor:near
extern $CPool_CNodeRoute__constructor:near
extern $CPool_CObject__constructor:near
extern $CPool_CPatrolRoute__constructor:near
extern $CPool_CPedAttractor__constructor:near
extern $CPool_CPedIntelligence__constructor:near
extern $CPool_CPed__constructor:near
extern $CPool_CPointRoute__constructor:near
extern $CPool_CPtrNodeDouble__constructor:near
extern $CPool_CPtrNodeSingle__constructor:near
extern $CPool_CTaskAllocator__constructor:near
extern $CPool_CTask__constructor:near
extern $CPool_CVehicle__constructor:near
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
extern _Znwj:near
extern _eh_handler_550f10:near
extern aBuildings:byte
extern aColmodel:byte
extern aDummys:byte
extern aEntryinfonode:byte
extern aEvent:byte
extern aNoderoute:byte
extern aObjects:byte
extern aPatrolroute:byte
extern aPedattractors:byte
extern aPedintelligenc:byte
extern aPeds:byte
extern aPointroute:byte
extern aPtrnodeDouble:byte
extern aPtrnodeSingle:byte
extern aTask:byte
extern aTaskallocator:byte
extern text:byte
public _ZN6CPools10InitialiseEv
public loc_550f53
public loc_550f55
public loc_550f8f
public loc_550f91
public loc_550fc7
public loc_550fc9
public loc_550fff
public loc_551001
public loc_551034
public loc_551036
public loc_55106c
public loc_55106e
public loc_5510a4
public loc_5510a6
public loc_5510dc
public loc_5510de
public loc_551114
public loc_551116
public loc_55114c
public loc_55114e
public loc_551184
public loc_551186
public loc_5511b9
public loc_5511bb
public loc_5511ee
public loc_5511f0
public loc_551223
public loc_551225
public loc_551258
public loc_55125a
public loc_551290
public loc_551292
public loc_5512d8
.text segment byte public use32 'CODE'
_ZN6CPools10InitialiseEv:
push -1
push offset _eh_handler_550f10
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push 014h
call near ptr _Znwj
add esp, 4
db 089h,044h,024h,00h ; mov dword ptr [esp], eax
test eax, eax
mov dword ptr [esp + 0Ch], 0
je short loc_550f53
push offset aPtrnodeSingle
push 011170h
mov ecx, eax
call near ptr $CPool_CPtrNodeSingle__constructor
jmp short loc_550f55
loc_550f53:
xor eax, eax
loc_550f55:
push esi
or esi, 0FFFFFFFFh
push 014h
mov dword ptr [esp + 014h], esi
mov dword ptr ds:[_ZN6CPools25ms_pPtrNodeSingleLinkPoolE], eax
call near ptr _Znwj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 1
je short loc_550f8f
push offset aPtrnodeDouble
push 0C80h
mov ecx, eax
call near ptr $CPool_CPtrNodeDouble__constructor
jmp short loc_550f91
loc_550f8f:
xor eax, eax
loc_550f91:
push 014h
mov dword ptr [esp + 014h], esi
mov dword ptr ds:[_ZN6CPools25ms_pPtrNodeDoubleLinkPoolE], eax
call near ptr _Znwj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 2
je short loc_550fc7
push offset aEntryinfonode
push 01F4h
mov ecx, eax
call near ptr $CPool_CEntryInfoNode__constructor
jmp short loc_550fc9
loc_550fc7:
xor eax, eax
loc_550fc9:
push 014h
mov dword ptr [esp + 014h], esi
mov dword ptr ds:[_ZN6CPools21ms_pEntryInfoNodePoolE], eax
call near ptr _Znwj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 3
je short loc_550fff
push offset aPeds
push 08Ch
mov ecx, eax
call near ptr $CPool_CPed__constructor
jmp short loc_551001
loc_550fff:
xor eax, eax
loc_551001:
push 014h
mov dword ptr [esp + 014h], esi
mov dword ptr ds:[_ZN6CPools11ms_pPedPoolE], eax
call near ptr _Znwj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 4
je short loc_551034
push offset text
push 06Eh
mov ecx, eax
call near ptr $CPool_CVehicle__constructor
jmp short loc_551036
loc_551034:
xor eax, eax
loc_551036:
push 014h
mov dword ptr [esp + 014h], esi
mov dword ptr ds:[_ZN6CPools15ms_pVehiclePoolE], eax
call near ptr _Znwj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 5
je short loc_55106c
push offset aBuildings
push 032C8h
mov ecx, eax
call near ptr $CPool_CBuilding__constructor
jmp short loc_55106e
loc_55106c:
xor eax, eax
loc_55106e:
push 014h
mov dword ptr [esp + 014h], esi
mov dword ptr ds:[_ZN6CPools16ms_pBuildingPoolE], eax
call near ptr _Znwj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 6
je short loc_5510a4
push offset aObjects
push 015Eh
mov ecx, eax
call near ptr $CPool_CObject__constructor
jmp short loc_5510a6
loc_5510a4:
xor eax, eax
loc_5510a6:
push 014h
mov dword ptr [esp + 014h], esi
mov dword ptr ds:[_ZN6CPools14ms_pObjectPoolE], eax
call near ptr _Znwj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 7
je short loc_5510dc
push offset aDummys
push 09C4h
mov ecx, eax
call near ptr $CPool_CDummy__constructor
jmp short loc_5510de
loc_5510dc:
xor eax, eax
loc_5510de:
push 014h
mov dword ptr [esp + 014h], esi
mov dword ptr ds:[_ZN6CPools13ms_pDummyPoolE], eax
call near ptr _Znwj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 8
je short loc_551114
push offset aColmodel
push 027A6h
mov ecx, eax
call near ptr $CPool_CColModel__constructor
jmp short loc_551116
loc_551114:
xor eax, eax
loc_551116:
push 014h
mov dword ptr [esp + 014h], esi
mov dword ptr ds:[_ZN6CPools16ms_pColModelPoolE], eax
call near ptr _Znwj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 9
je short loc_55114c
push offset aTask
push 01F4h
mov ecx, eax
call near ptr $CPool_CTask__constructor
jmp short loc_55114e
loc_55114c:
xor eax, eax
loc_55114e:
push 014h
mov dword ptr [esp + 014h], esi
mov dword ptr ds:[_ZN6CPools12ms_pTaskPoolE], eax
call near ptr _Znwj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 0Ah
je short loc_551184
push offset aEvent
push 0C8h
mov ecx, eax
call near ptr $CPool_CEvent__constructor
jmp short loc_551186
loc_551184:
xor eax, eax
loc_551186:
push 014h
mov dword ptr [esp + 014h], esi
mov dword ptr ds:[_ZN6CPools13ms_pEventPoolE], eax
call near ptr _Znwj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 0Bh
je short loc_5511b9
push offset aPointroute
push 040h
mov ecx, eax
call near ptr $CPool_CPointRoute__constructor
jmp short loc_5511bb
loc_5511b9:
xor eax, eax
loc_5511bb:
push 014h
mov dword ptr [esp + 014h], esi
mov dword ptr ds:[_ZN6CPools18ms_pPointRoutePoolE], eax
call near ptr _Znwj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 0Ch
je short loc_5511ee
push offset aPatrolroute
push 020h
mov ecx, eax
call near ptr $CPool_CPatrolRoute__constructor
jmp short loc_5511f0
loc_5511ee:
xor eax, eax
loc_5511f0:
push 014h
mov dword ptr [esp + 014h], esi
mov dword ptr ds:[_ZN6CPools19ms_pPatrolRoutePoolE], eax
call near ptr _Znwj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 0Dh
je short loc_551223
push offset aNoderoute
push 040h
mov ecx, eax
call near ptr $CPool_CNodeRoute__constructor
jmp short loc_551225
loc_551223:
xor eax, eax
loc_551225:
push 014h
mov dword ptr [esp + 014h], esi
mov dword ptr ds:[_ZN6CPools17ms_pNodeRoutePoolE], eax
call near ptr _Znwj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 0Eh
je short loc_551258
push offset aTaskallocator
push 010h
mov ecx, eax
call near ptr $CPool_CTaskAllocator__constructor
jmp short loc_55125a
loc_551258:
xor eax, eax
loc_55125a:
push 014h
mov dword ptr [esp + 014h], esi
mov dword ptr ds:[_TaskAllocatorPool], eax
call near ptr _Znwj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 0Fh
je short loc_551290
push offset aPedintelligenc
push 08Ch
mov ecx, eax
call near ptr $CPool_CPedIntelligence__constructor
jmp short loc_551292
loc_551290:
xor eax, eax
loc_551292:
push 014h
mov dword ptr [esp + 014h], esi
mov dword ptr ds:[_ZN6CPools23ms_pPedIntelligencePoolE], eax
call near ptr _Znwj
add esp, 4
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 010h
pop esi
je short loc_5512d8
push offset aPedattractors
push 040h
mov ecx, eax
call near ptr $CPool_CPedAttractor__constructor
mov dword ptr ds:[_ZN6CPools20ms_pPedAttractorPoolE], eax
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
add esp, 010h
ret
loc_5512d8:
mov ecx, dword ptr [esp + 4]
xor eax, eax
mov dword ptr ds:[_ZN6CPools20ms_pPedAttractorPoolE], eax
mov dword ptr fs:[0], ecx
add esp, 010h
ret
db 090h,090h
.text ends
end
