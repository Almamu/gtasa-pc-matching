.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ThePaths:byte
extern _Z15FindPlayerCoorsi:near
extern _ZN10CStreaming11RemoveModelEi:near
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN10CStreaming15StreamCopModelsEi:near
extern _ZN10CStreaming16ms_aInfoForModelE:byte
extern _ZN10CStreaming18DeleteAllRwObjectsEv:near
extern _ZN10CStreaming19RequestBigBuildingsERK7CVector:near
extern _ZN10CStreaming20ms_pEndRequestedListE:byte
extern _ZN10CStreaming22AddModelsToRequestListERK7CVectorj:near
extern _ZN10CStreaming22LoadAllRequestedModelsEb:near
extern _ZN10CStreaming22ms_pStartRequestedListE:byte
extern _ZN11CPopulation19ManageAllPopulationEv:near
extern _ZN14CStreamingInfo13ms_pArrayBaseE:byte
extern _ZN5CGame8currAreaE:byte
extern _ZN6CRadar19StreamRadarSectionsERK7CVector:near
extern _ZN6CWorld7PlayersE:byte
extern _ZN8CCarCtrl20ChooseCarModelToLoadEi:near
extern _ZN9CIplStore8LoadIplsE7CVectorb:near
extern _ZN9CPathFind21LoadSceneForPathNodesE7CVector:near
extern _ZN9CPopCycle15m_pCurrZoneInfoE:byte
extern _ZN9CPopCycle27PickARandomGroupOfOtherPedsEv:near
extern _ZN9CRenderer17m_loadingPriorityE:byte
extern _ZN9CTheZones11GetZoneInfoEPK7CVectorPP5CZone:near
extern _ZN9CTheZones20GetLevelFromPositionEPK7CVector:near
extern sub_4084f0:near
extern unk_8a5a88:byte
extern unk_8e4cc6:byte
extern unk_9654b6:byte
extern unk_9654bd:byte
public _ZN10CStreaming9LoadSceneERK7CVector
public loc_40ebd2
public loc_40ebe6
public loc_40ebf4
public loc_40ec00
public loc_40ec27
public loc_40ec36
public loc_40ec45
public loc_40ec4f
public loc_40ecf0
public loc_40ed1e
public loc_40ed21
public loc_40ed2e
public loc_40ed43
public loc_40ed6b
.text segment byte public use32 'CODE'
_ZN10CStreaming9LoadSceneERK7CVector:
sub esp, 01Ch
push ebp
mov ebp, dword ptr [esp + 024h]
push esi
push edi
push ebp
call near ptr _ZN9CTheZones20GetLevelFromPositionEPK7CVector
mov dword ptr [esp + 010h], eax
mov eax, dword ptr ds:[_ZN6CWorld7PlayersE]
add esp, 4
test eax, eax
mov dword ptr [esp + 010h], 0
mov dword ptr [esp + 014h], 0
mov dword ptr [esp + 018h], 0
mov byte ptr ds:[unk_9654bd], 1
je short loc_40ebd2
lea eax, [esp + 01Ch]
push -1
push eax
call near ptr _Z15FindPlayerCoorsi
mov ecx, dword ptr [eax]
mov dword ptr [esp + 018h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 01Ch], edx
mov eax, dword ptr [eax + 8]
add esp, 8
mov dword ptr [esp + 018h], eax
loc_40ebd2:
mov ecx, dword ptr ds:[_ZN10CStreaming20ms_pEndRequestedListE]
mov ax, word ptr [ecx + 2]
db 066h,03Dh,0FFh,0FFh ; cmp ax, 0xffff
jne short loc_40ebe6
xor esi, esi
jmp short loc_40ebf4
loc_40ebe6:
movsx eax, ax
lea edx, [eax + eax*4]
mov eax, dword ptr ds:[_ZN14CStreamingInfo13ms_pArrayBaseE]
lea esi, [eax + edx*4]
loc_40ebf4:
cmp esi, dword ptr ds:[_ZN10CStreaming22ms_pStartRequestedListE]
je short loc_40ec4f
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_40ec00:
mov ecx, esi
sub ecx, offset _ZN10CStreaming16ms_aInfoForModelE
mov eax, 066666667h
imul ecx
mov ax, word ptr [esi + 2]
sar edx, 3
mov ecx, edx
shr ecx, 01Fh
add edx, ecx
db 066h,03Dh,0FFh,0FFh ; cmp ax, 0xffff
jne short loc_40ec27
xor edi, edi
jmp short loc_40ec36
loc_40ec27:
mov ecx, dword ptr ds:[_ZN14CStreamingInfo13ms_pArrayBaseE]
movsx eax, ax
lea eax, [eax + eax*4]
lea edi, [ecx + eax*4]
loc_40ec36:
test byte ptr [esi + 6], 03Eh
jne short loc_40ec45
push edx
call near ptr _ZN10CStreaming11RemoveModelEi
add esp, 4
loc_40ec45:
cmp edi, dword ptr ds:[_ZN10CStreaming22ms_pStartRequestedListE]
mov esi, edi
jne short loc_40ec00
loc_40ec4f:
mov byte ptr ds:[_ZN9CRenderer17m_loadingPriorityE], 0
call near ptr _ZN10CStreaming18DeleteAllRwObjectsEv
push ebp
call near ptr _ZN10CStreaming19RequestBigBuildingsERK7CVector
add esp, 4
push 1
sub esp, 0Ch
mov edx, ebp
mov ecx, dword ptr [edx]
mov eax, esp
mov dword ptr [eax], ecx
mov ecx, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [eax + 4], ecx
mov dword ptr [eax + 8], edx
call near ptr _ZN9CIplStore8LoadIplsE7CVectorb
push 0
call near ptr _ZN10CStreaming22LoadAllRequestedModelsEb
push 020h
push ebp
call near ptr _ZN10CStreaming22AddModelsToRequestListERK7CVectorj
push ebp
call near ptr _ZN6CRadar19StreamRadarSectionsERK7CVector
add esp, 014h
mov eax, ebp
mov edx, dword ptr [eax]
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
mov ecx, offset ThePaths
call near ptr _ZN9CPathFind21LoadSceneForPathNodesE7CVector
mov eax, dword ptr ds:[_ZN5CGame8currAreaE]
test eax, eax
jne short loc_40ed2e
mov al, byte ptr ds:[unk_8a5a88]
test al, al
je short loc_40ed21
push 0
push ebp
call near ptr _ZN9CTheZones11GetZoneInfoEPK7CVectorPP5CZone
lea ecx, [esp + 018h]
push 0
push ecx
mov esi, eax
call near ptr _ZN9CTheZones11GetZoneInfoEPK7CVectorPP5CZone
add esp, 010h
cmp esi, eax
je short loc_40ed21
mov esi, 5
db 08Dh,064h,024h,00h ; lea esp, [esp]
loc_40ecf0:
mov eax, dword ptr ds:[_ZN9CPopCycle15m_pCurrZoneInfoE]
test eax, eax
je short loc_40ed1e
push 0
push ebp
call near ptr _ZN9CTheZones11GetZoneInfoEPK7CVectorPP5CZone
call near ptr _ZN9CPopCycle27PickARandomGroupOfOtherPedsEv
push eax
call near ptr _ZN8CCarCtrl20ChooseCarModelToLoadEi
add esp, 0Ch
test eax, eax
jl short loc_40ed1e
push 8
push eax
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 8
loc_40ed1e:
dec esi
jne short loc_40ecf0
loc_40ed21:
mov edx, dword ptr [esp + 0Ch]
push edx
call near ptr _ZN10CStreaming15StreamCopModelsEi
add esp, 4
loc_40ed2e:
push 0
call near ptr _ZN10CStreaming22LoadAllRequestedModelsEb
push ebp
call near ptr sub_4084f0
add esp, 8
mov eax, offset unk_8e4cc6
loc_40ed43:
and byte ptr [eax], 0DFh
add eax, 014h
cmp eax, offset unk_9654b6
jl short loc_40ed43
mov eax, dword ptr ds:[_ZN6CWorld7PlayersE]
test eax, eax
mov byte ptr ds:[unk_9654bd], 0
je short loc_40ed6b
pop edi
pop esi
pop ebp
add esp, 01Ch
jmp near ptr _ZN11CPopulation19ManageAllPopulationEv
loc_40ed6b:
pop edi
pop esi
pop ebp
add esp, 01Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
