.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CEntity__isBreakable?:near
extern MI_BEACHBALL:byte
extern MI_BRIEFCASE:byte
extern MI_CARMINE:byte
extern MI_COLLECTABLE1:byte
extern MI_CRANE_HARNESS:byte
extern MI_CRANE_MAGNET:byte
extern MI_MINI_MAGNET:byte
extern MI_MONEY:byte
extern MI_NAUTICALMINE:byte
extern MI_WRECKING_BALL:byte
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN14CBaseModelInfo11Get2dEffectEi:near
extern _ZN14CTrafficLights16IsMITrafficLightEi:near
extern _miBonyrdwindsock:byte
extern _miDoublestreetlight1:byte
extern MI_FLARE:byte
extern _miLamppost1:byte
extern _miLamppost2:byte
extern _miLamppost3:byte
extern _miMagnocrane5SFS:byte
public _ZN7CEntity19HasPreRenderEffectsEv
public loc_532cc0
public loc_532d11
public loc_532d29
public loc_532d2e
.text segment byte public use32 'CODE'
_ZN7CEntity19HasPreRenderEffectsEv:
push esi
push edi
mov edi, ecx
mov si, word ptr [edi + 022h]
movsx eax, si
mov edx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov cx, word ptr [edx + 012h]
and cx, 07800h
cmp cx, 0800h
je near ptr loc_532d2e
cmp cx, 01000h
je near ptr loc_532d2e
xor ecx, ecx
mov cx, word ptr [edx + 012h]
and ecx, 07800h
cmp ecx, 04800h
je near ptr loc_532d2e
movzx edx, word ptr ds:[MI_COLLECTABLE1]
cmp eax, edx
je near ptr loc_532d2e
movzx ecx, word ptr ds:[MI_MONEY]
cmp eax, ecx
je near ptr loc_532d2e
movzx edx, word ptr ds:[MI_CARMINE]
cmp eax, edx
je near ptr loc_532d2e
movzx ecx, word ptr ds:[MI_NAUTICALMINE]
cmp eax, ecx
je near ptr loc_532d2e
movzx edx, word ptr ds:[MI_BRIEFCASE]
cmp eax, edx
je near ptr loc_532d2e
cmp si, 0159h
je near ptr loc_532d2e
cmp si, 0156h
je near ptr loc_532d2e
cmp si, 0158h
je near ptr loc_532d2e
movzx ecx, word ptr ds:[MI_BEACHBALL]
cmp eax, ecx
je near ptr loc_532d2e
movzx edx, word ptr ds:[_miMagnocrane5SFS]
cmp eax, edx
je near ptr loc_532d2e
movzx ecx, word ptr ds:[MI_WRECKING_BALL]
cmp eax, ecx
je near ptr loc_532d2e
movzx edx, word ptr ds:[MI_CRANE_MAGNET]
cmp eax, edx
je near ptr loc_532d2e
movzx ecx, word ptr ds:[MI_MINI_MAGNET]
cmp eax, ecx
je near ptr loc_532d2e
movzx edx, word ptr ds:[MI_CRANE_HARNESS]
cmp eax, edx
je near ptr loc_532d2e
movzx ecx, word ptr ds:[_miBonyrdwindsock]
cmp eax, ecx
je near ptr loc_532d2e
movzx edx, word ptr ds:[MI_FLARE]
cmp eax, edx
je near ptr loc_532d2e
push edi
call near ptr CEntity__isBreakable?
add esp, 4
test al, al
jne near ptr loc_532d2e
mov al, byte ptr [edi + 036h]
and al, 7
cmp al, 4
jne short loc_532cc0
test byte ptr [edi + 0140h], 1
jne short loc_532d2e
loc_532cc0:
movsx ecx, word ptr [edi + 022h]
push ecx
call near ptr _ZN14CTrafficLights16IsMITrafficLightEi
add esp, 4
test al, al
jne short loc_532d2e
movsx eax, word ptr [edi + 022h]
movzx edx, word ptr ds:[_miLamppost1]
cmp eax, edx
je short loc_532d2e
movzx ecx, word ptr ds:[_miLamppost2]
cmp eax, ecx
je short loc_532d2e
movzx edx, word ptr ds:[_miLamppost3]
cmp eax, edx
je short loc_532d2e
movzx ecx, word ptr ds:[_miDoublestreetlight1]
cmp eax, ecx
je short loc_532d2e
mov edi, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov al, byte ptr [edi + 0Dh]
xor esi, esi
test al, al
jbe short loc_532d29
loc_532d11:
push esi
mov ecx, edi
call near ptr _ZN14CBaseModelInfo11Get2dEffectEi
mov cl, byte ptr [eax + 0Ch]
test cl, cl
je short loc_532d2e
movzx edx, byte ptr [edi + 0Dh]
inc esi
cmp esi, edx
jl short loc_532d11
loc_532d29:
pop edi
xor al, al
pop esi
ret
loc_532d2e:
pop edi
mov al, 1
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
