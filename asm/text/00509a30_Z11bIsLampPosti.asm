.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern MI_TRAFFICLIGHTS_MIAMI:byte
extern _miBollardlight:byte
extern MI_TRAFFICLIGHTS_3:byte
extern MI_TRAFFICLIGHTS_4:byte
extern MI_TRAFFICLIGHTS_5:byte
extern MI_TRAFFICLIGHTS_GAY:byte
extern _miLamppost1:byte
extern _miLamppost2:byte
extern _miLamppost3:byte
extern _miMlamppost:byte
extern MI_TRAFFICLIGHTS_TWOVERTICAL:byte
extern _miStreetlamp1:byte
extern _miStreetlamp2:byte
extern _miTelgrphpole02:byte
public _Z11bIsLampPosti
public loc_509ad9
.text segment byte public use32 'CODE'
_Z11bIsLampPosti:
movzx ecx, word ptr ds:[_miLamppost1]
mov eax, dword ptr [esp + 4]
cmp eax, ecx
je near ptr loc_509ad9
movzx edx, word ptr ds:[_miLamppost2]
cmp eax, edx
je near ptr loc_509ad9
movzx ecx, word ptr ds:[_miLamppost3]
cmp eax, ecx
je short loc_509ad9
movzx edx, word ptr ds:[_miBollardlight]
cmp eax, edx
je short loc_509ad9
movzx ecx, word ptr ds:[_miMlamppost]
cmp eax, ecx
je short loc_509ad9
movzx edx, word ptr ds:[_miStreetlamp1]
cmp eax, edx
je short loc_509ad9
movzx ecx, word ptr ds:[_miStreetlamp2]
cmp eax, ecx
je short loc_509ad9
movzx edx, word ptr ds:[_miTelgrphpole02]
cmp eax, edx
je short loc_509ad9
movzx ecx, word ptr ds:[MI_TRAFFICLIGHTS_MIAMI]
cmp eax, ecx
je short loc_509ad9
movzx edx, word ptr ds:[MI_TRAFFICLIGHTS_TWOVERTICAL]
cmp eax, edx
je short loc_509ad9
movzx ecx, word ptr ds:[MI_TRAFFICLIGHTS_3]
cmp eax, ecx
je short loc_509ad9
movzx edx, word ptr ds:[MI_TRAFFICLIGHTS_4]
cmp eax, edx
je short loc_509ad9
movzx ecx, word ptr ds:[MI_TRAFFICLIGHTS_GAY]
cmp eax, ecx
je short loc_509ad9
movzx edx, word ptr ds:[MI_TRAFFICLIGHTS_5]
cmp eax, edx
je short loc_509ad9
xor eax, eax
ret
loc_509ad9:
mov eax, 1
ret
db 090h
.text ends
end
