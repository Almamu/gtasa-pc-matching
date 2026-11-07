.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern MI_BUOY:byte
extern MI_SAMSITE:byte
extern MI_SAMSITE2:byte
extern MI_TRAFFICLIGHTS_MIAMI:byte
extern MI_TRAFFICLIGHTS_VEGAS:byte
extern MI_TRAINCROSSING:byte
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN11CObjectData13SetObjectDataEiR7CObject:near
extern _ZN11CObjectData14ms_aObjectInfoE:byte
extern _ZN7CEntity11GetColModelEv:near
extern _ZN8CGarages17IsModelIndexADoorEi:near
extern _miDoublestreetlight1:byte
extern _miLamppost1:byte
extern _miLamppost2:byte
extern _miLamppost3:byte
extern _miMagnoCrane03:byte
extern _miMlamppost:byte
extern MI_TRAFFICLIGHTS_TWOVERTICAL:byte
extern _miQuarryCranearm:byte
extern _miTraincross1:byte
extern _miTwrCraneM02:byte
extern dummy_4107A0:near
extern dummy_4212C0:near
extern sub_59f400:near
extern unk_858cc4:byte
public _ZN7CObject4InitEv
public loc_59f8dc
public loc_59f906
public loc_59f923
public loc_59f930
public loc_59f947
public loc_59f9b3
public loc_59f9d0
public loc_59fa6a
public loc_59fa77
public loc_59fa82
public loc_59fb16
public loc_59fb1d
.text segment byte public use32 'CODE'
_ZN7CObject4InitEv:
push ebx
push esi
mov esi, ecx
mov al, byte ptr [esi + 036h]
mov edx, dword ptr [esi]
and al, 0FCh
push edi
mov ebx, 1
or al, 4
push ebx
mov byte ptr [esi + 036h], al
mov dword ptr [esi + 0160h], offset _ZN11CObjectData14ms_aObjectInfoE
mov byte ptr [esi + 0144h], 0
mov byte ptr [esi + 0145h], 0
mov byte ptr [esi + 013Ch], bl
call dword ptr [edx + 010h]
mov eax, dword ptr [esi + 0140h]
mov cx, word ptr [esi + 022h]
and eax, 0FC040000h
or eax, 040000h
cmp cx, -1
mov dword ptr [esi + 0140h], eax
je near ptr loc_59f923
movsx eax, cx
push esi
push eax
call near ptr _ZN11CObjectData13SetObjectDataEiR7CObject
movsx ecx, word ptr [esi + 022h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edi, dword ptr [edx + 014h]
mov al, byte ptr [edi + 029h]
add esp, 8
db 084h,0C3h ; test bl, al
je short loc_59f8dc
movzx eax, byte ptr [edi + 028h]
push eax
call near ptr dummy_4107A0
mov eax, dword ptr [esi + 0140h]
add esp, 4
or eax, 010000h
mov dword ptr [esi + 0140h], eax
loc_59f8dc:
movsx ecx, word ptr [esi + 022h]
mov ecx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx]
call dword ptr [edx + 4]
xor ebx, ebx
cmp eax, ebx
je short loc_59f930
mov ax, word ptr [eax + 012h]
and ax, 07800h
cmp ax, 0800h
je short loc_59f906
cmp ax, 01000h
jne short loc_59f930
loc_59f906:
test byte ptr [esi + 040h], 4
jne short loc_59f930
fld dword ptr [edi + 014h]
fsub dword ptr [edi + 8]
fmul dword ptr ds:[unk_858cc4]
fadd dword ptr [edi + 8]
fstp dword ptr [esi + 0ACh]
jmp short loc_59f930
loc_59f923:
and eax, 0FFFEFFFFh
mov dword ptr [esi + 0140h], eax
xor ebx, ebx
loc_59f930:
test byte ptr [esi + 040h], 020h
je short loc_59f947
mov ecx, esi
call near ptr _ZN7CEntity11GetColModelEv
mov eax, dword ptr [eax + 02Ch]
cmp eax, ebx
je short loc_59f947
mov word ptr [eax], bx
loc_59f947:
mov ax, word ptr [esi + 022h]
mov dword ptr [esi + 0154h], 0447A0000h
mov dword ptr [esi + 0158h], 0C47A4000h
mov dword ptr [esi + 0150h], ebx
mov byte ptr [esi + 013Dh], 0
mov word ptr [esi + 013Eh], bx
mov byte ptr [esi + 014Dh], 0
mov byte ptr [esi + 014Ch], 0
mov word ptr [esi + 014Ah], 0FFFFh
mov byte ptr [esi + 0147h], 0FFh
mov byte ptr [esi + 0148h], 0FFh
mov dword ptr [esi + 0164h], ebx
movzx edx, word ptr ds:[MI_BUOY]
movsx ecx, ax
cmp ecx, edx
jne short loc_59f9b3
or dword ptr [esi + 040h], 08000000h
loc_59f9b3:
db 066h,03Dh,0FFh,0FFh ; cmp ax, 0xffff
je short loc_59f9d0
mov ecx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [ecx]
call dword ptr [eax + 010h]
cmp al, 4
jne short loc_59f9d0
or dword ptr [esi + 01Ch], 010000000h
loc_59f9d0:
mov cx, word ptr [esi + 022h]
movzx edx, word ptr ds:[MI_TRAFFICLIGHTS_MIAMI]
movsx eax, cx
cmp eax, edx
je near ptr loc_59fa77
movzx edx, word ptr ds:[_miMlamppost]
cmp eax, edx
je near ptr loc_59fa77
movzx edx, word ptr ds:[_miLamppost1]
cmp eax, edx
je short loc_59fa77
movzx edx, word ptr ds:[_miLamppost2]
cmp eax, edx
je short loc_59fa77
movzx edx, word ptr ds:[_miLamppost3]
cmp eax, edx
je short loc_59fa77
movzx edx, word ptr ds:[_miDoublestreetlight1]
cmp eax, edx
je short loc_59fa77
movzx edx, word ptr ds:[MI_TRAFFICLIGHTS_TWOVERTICAL]
cmp eax, edx
je short loc_59fa77
movzx edx, word ptr ds:[MI_TRAFFICLIGHTS_VEGAS]
cmp eax, edx
je short loc_59fa77
cmp cx, -1
je short loc_59fa6a
mov eax, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [eax]
mov ecx, eax
call dword ptr [edx + 4]
test eax, eax
je short loc_59fa6a
movsx eax, word ptr [esi + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx]
call dword ptr [edx + 4]
mov ecx, eax
call near ptr dummy_4212C0
test eax, eax
jne short loc_59fa77
loc_59fa6a:
mov eax, dword ptr [esi + 0140h]
and eax, 0FFFFFEFFh
jmp short loc_59fa82
loc_59fa77:
mov eax, dword ptr [esi + 0140h]
or eax, 0100h
loc_59fa82:
mov edi, dword ptr [esi + 040h]
mov dword ptr [esi + 0140h], eax
and eax, 0FFFFFDFFh
and edi, 0FDFFFFFFh
mov dword ptr [esi + 0140h], eax
movsx eax, word ptr [esi + 022h]
mov byte ptr [esi + 02Fh], 0Dh
mov word ptr [esi + 016Ah], 0FFFFh
mov dword ptr [esi + 016Ch], ebx
mov dword ptr [esi + 040h], edi
mov dword ptr [esi + 0138h], ebx
movzx ecx, word ptr ds:[MI_SAMSITE]
cmp eax, ecx
je short loc_59fb16
movzx edx, word ptr ds:[MI_SAMSITE2]
cmp eax, edx
je short loc_59fb16
movzx ecx, word ptr ds:[MI_TRAINCROSSING]
cmp eax, ecx
je short loc_59fb16
movzx edx, word ptr ds:[_miTraincross1]
cmp eax, edx
je short loc_59fb16
movzx ecx, word ptr ds:[_miMagnoCrane03]
cmp eax, ecx
je short loc_59fb16
movzx edx, word ptr ds:[_miTwrCraneM02]
cmp eax, edx
je short loc_59fb16
movzx ecx, word ptr ds:[_miQuarryCranearm]
cmp eax, ecx
je short loc_59fb16
push eax
call near ptr _ZN8CGarages17IsModelIndexADoorEi
add esp, 4
test al, al
je short loc_59fb1d
loc_59fb16:
mov ecx, esi
call near ptr sub_59f400
loc_59fb1d:
pop edi
mov dword ptr [esi + 0174h], ebx
mov dword ptr [esi + 015Ch], 03F800000h
mov byte ptr [esi + 0149h], 048h
mov word ptr [esi + 0168h], 0FFFFh
pop esi
pop ebx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
