.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z16FindPlayerWantedi:near
extern _ZN10CStreaming11RemoveModelEi:near
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN10CStreaming15StreamCopModelsEi:near
extern _ZN10CStreaming15StreamOneNewCarEv:near
extern _ZN10CStreaming16ms_aInfoForModelE:byte
extern _ZN10CStreaming17ms_vehiclesLoadedE:byte
extern _ZN10CStreaming19SetModelIsDeletableEi:near
extern _ZN10CStreaming24desiredNumVehiclesLoadedE:byte
extern _ZN14CStreamingInfo9AddToListEPS_:near
extern _ZN15CLoadedCarGroup12CountMembersEv:near
extern _ZN7CWanted14AreFbiRequiredEv:near
extern _ZN7CWanted15AreArmyRequiredEv:near
extern _ZN7CWanted15AreSwatRequiredEv:near
extern _ZN7CWanted18NumOfHelisRequiredEv:near
extern _ZN8CWeather13WeatherRegionE:byte
extern _ZN9CPopCycle15m_pCurrZoneInfoE:byte
extern _ZN9CTheZones11m_CurrLevelE:byte
extern _miKmbDeadarm:byte
extern _miKmbDeadhead:byte
extern _miKmbDeadleg:byte
extern _miKmbDeadtorso:byte
extern unk_858b10:byte
extern unk_8d2690:byte
extern unk_8e4b9c:byte
extern unk_8e4b9d:byte
extern unk_8e4c60:byte
extern unk_8e4cc6:byte
extern unk_8e4cd0:byte
extern unk_8e6e2c:byte
extern unk_8e6e90:byte
extern unk_8e6ea4:byte
extern unk_8e7318:byte
extern unk_965530:byte
extern unk_b7cb8c:byte
extern unk_c0e978:byte
extern unk_c0ecc0:byte
extern unk_c0f358:byte
public _ZN10CStreaming21StreamVehiclesAndPedsEv
public loc_40b73d
public loc_40b760
public loc_40b792
public loc_40b7b5
public loc_40b7f3
public loc_40b829
public loc_40b877
public loc_40b886
public loc_40b89a
public loc_40b89d
public loc_40b8c6
public loc_40b8da
public loc_40b8e5
public loc_40b900
public loc_40b91e
public loc_40b966
public loc_40b974
public loc_40b98b
public loc_40b9c2
public loc_40b9c8
public loc_40ba1f
public loc_40ba66
.text segment byte public use32 'CODE'
_ZN10CStreaming21StreamVehiclesAndPedsEv:
mov eax, dword ptr ds:[_ZN9CTheZones11m_CurrLevelE]
push eax
call near ptr _ZN10CStreaming15StreamCopModelsEi
push -1
call near ptr _Z16FindPlayerWantedi
add esp, 8
mov ecx, eax
call near ptr _ZN7CWanted15AreSwatRequiredEv
test al, al
je short loc_40b73d
push 2
push 01ABh
call near ptr _ZN10CStreaming12RequestModelEii
push 2
push 011Dh
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 010h
jmp short loc_40b760
loc_40b73d:
push 01ABh
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
mov al, byte ptr ds:[unk_8e6e2c]
add esp, 4
cmp al, 1
je short loc_40b760
push 011Dh
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
add esp, 4
loc_40b760:
push -1
call near ptr _Z16FindPlayerWantedi
add esp, 4
mov ecx, eax
call near ptr _ZN7CWanted14AreFbiRequiredEv
test al, al
je short loc_40b792
push 2
push 01EAh
call near ptr _ZN10CStreaming12RequestModelEii
push 2
push 011Eh
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 010h
jmp short loc_40b7b5
loc_40b792:
push 01EAh
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
mov al, byte ptr ds:[unk_8e7318]
add esp, 4
cmp al, 1
je short loc_40b7b5
push 011Eh
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
add esp, 4
loc_40b7b5:
push -1
call near ptr _Z16FindPlayerWantedi
add esp, 4
mov ecx, eax
call near ptr _ZN7CWanted15AreArmyRequiredEv
test al, al
je short loc_40b7f3
push 2
push 01B0h
call near ptr _ZN10CStreaming12RequestModelEii
push 2
push 01B1h
call near ptr _ZN10CStreaming12RequestModelEii
push 2
push 011Fh
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 018h
jmp short loc_40b829
loc_40b7f3:
push 01B1h
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
push 01B0h
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
mov al, byte ptr ds:[unk_8e6ea4]
add esp, 8
cmp al, 1
je short loc_40b829
cmp byte ptr ds:[unk_8e6e90], 1
je short loc_40b829
push 011Fh
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
add esp, 4
loc_40b829:
push -1
call near ptr _Z16FindPlayerWantedi
add esp, 4
mov ecx, eax
call near ptr _ZN7CWanted18NumOfHelisRequiredEv
test eax, eax
jle short loc_40b886
push 2
push 01F1h
call near ptr _ZN10CStreaming12RequestModelEii
push -1
call near ptr _Z16FindPlayerWantedi
add esp, 0Ch
mov ecx, eax
call near ptr _ZN7CWanted18NumOfHelisRequiredEv
cmp eax, 1
jle short loc_40b877
mov al, byte ptr ds:[unk_b7cb8c]
test al, al
je short loc_40b877
push 2
push 01E8h
call near ptr _ZN10CStreaming12RequestModelEii
jmp short loc_40b89a
loc_40b877:
push 01E8h
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
add esp, 4
jmp short loc_40b89d
loc_40b886:
push 01E8h
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
push 01F1h
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
loc_40b89a:
add esp, 8
loc_40b89d:
fld dword ptr ds:[unk_c0e978]
push ebp
fcomp dword ptr ds:[unk_858b10]
or ebp, 0FFFFFFFFh
push edi
fnstsw ax
test ah, 041h
jne short loc_40b8e5
cmp word ptr ds:[_ZN8CWeather13WeatherRegionE], 2
jne short loc_40b8c6
mov ebp, 3
jmp short loc_40b8e5
loc_40b8c6:
mov eax, dword ptr ds:[_ZN9CPopCycle15m_pCurrZoneInfoE]
test eax, eax
je short loc_40b8e5
mov al, byte ptr [eax + 010h]
test al, 1
je short loc_40b8da
xor ebp, ebp
jmp short loc_40b8e5
loc_40b8da:
and al, 2
neg al
sbb eax, eax
add eax, 2
mov ebp, eax
loc_40b8e5:
mov eax, dword ptr ds:[unk_8d2690]
xor edi, edi
cmp word ptr [eax*2 + unk_c0ecc0], di
jle near ptr loc_40b98b
push esi
jmp short loc_40b900
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_40b900:
imul eax, eax, 015h
add eax, edi
cmp edi, ebp
jne short loc_40b91e
movzx ecx, word ptr [eax*2 + unk_c0f358]
push 2
push ecx
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 8
jmp short loc_40b974
loc_40b91e:
movzx esi, word ptr [eax*2 + unk_c0f358]
lea eax, [esi + esi*4]
shl eax, 2
mov dl, byte ptr [eax + unk_8e4cc6]
lea ecx, [eax + _ZN10CStreaming16ms_aInfoForModelE]
and dl, 0FDh
mov byte ptr [ecx + 6], dl
mov dl, byte ptr [eax + unk_8e4cc6]
test dl, 4
jne short loc_40b974
cmp byte ptr [eax + unk_8e4cd0], 1
jne short loc_40b966
cmp word ptr [ecx], -1
jne short loc_40b974
mov edx, dword ptr ds:[unk_8e4c60]
push edx
call near ptr _ZN14CStreamingInfo9AddToListEPS_
jmp short loc_40b974
loc_40b966:
test dl, 8
jne short loc_40b974
push esi
call near ptr _ZN10CStreaming11RemoveModelEi
add esp, 4
loc_40b974:
mov eax, dword ptr ds:[unk_8d2690]
movsx ecx, word ptr [eax*2 + unk_c0ecc0]
inc edi
cmp edi, ecx
jl near ptr loc_40b900
pop esi
loc_40b98b:
mov eax, dword ptr ds:[unk_965530]
test eax, eax
pop edi
pop ebp
jge short loc_40b9c2
mov ecx, offset _ZN10CStreaming17ms_vehiclesLoadedE
call near ptr _ZN15CLoadedCarGroup12CountMembersEv
cmp eax, dword ptr ds:[_ZN10CStreaming24desiredNumVehiclesLoadedE]
jg short loc_40b9c8
mov eax, dword ptr ds:[_ZN9CPopCycle15m_pCurrZoneInfoE]
test eax, eax
je short loc_40b9c8
call near ptr _ZN10CStreaming15StreamOneNewCarEv
mov dword ptr ds:[unk_965530], 015Eh
jmp short loc_40b9c8
loc_40b9c2:
dec dword ptr ds:[unk_965530]
loc_40b9c8:
mov al, byte ptr ds:[unk_8e4b9d]
test al, al
je short loc_40ba1f
movzx edx, word ptr ds:[_miKmbDeadarm]
push 2
push edx
call near ptr _ZN10CStreaming12RequestModelEii
movzx eax, word ptr ds:[_miKmbDeadleg]
push 2
push eax
call near ptr _ZN10CStreaming12RequestModelEii
movzx ecx, word ptr ds:[_miKmbDeadhead]
push 2
push ecx
call near ptr _ZN10CStreaming12RequestModelEii
movzx edx, word ptr ds:[_miKmbDeadtorso]
push 2
push edx
call near ptr _ZN10CStreaming12RequestModelEii
add esp, 020h
mov byte ptr ds:[unk_8e4b9c], 1
mov byte ptr ds:[unk_8e4b9d], 0
ret
loc_40ba1f:
mov al, byte ptr ds:[unk_8e4b9c]
test al, al
je short loc_40ba66
movzx eax, word ptr ds:[_miKmbDeadarm]
push eax
call near ptr _ZN10CStreaming11RemoveModelEi
movzx ecx, word ptr ds:[_miKmbDeadleg]
push ecx
call near ptr _ZN10CStreaming11RemoveModelEi
movzx edx, word ptr ds:[_miKmbDeadhead]
push edx
call near ptr _ZN10CStreaming11RemoveModelEi
movzx eax, word ptr ds:[_miKmbDeadtorso]
push eax
call near ptr _ZN10CStreaming11RemoveModelEi
add esp, 010h
mov byte ptr ds:[unk_8e4b9c], 0
loc_40ba66:
mov byte ptr ds:[unk_8e4b9d], 0
ret
db 090h,090h
.text ends
end
