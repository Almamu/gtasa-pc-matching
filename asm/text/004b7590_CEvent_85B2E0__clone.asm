.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CPool_CEvent_New:near
extern _ZN6CPools13ms_pEventPoolE:byte
extern _eh_handler_4b7590:near
extern sub_4afcf0:near
public CEvent_85B2E0__clone
public _ZNK18CEventKnockOffBike5CloneEv
public loc_4b7618
.text segment byte public use32 'CODE'
CEvent_85B2E0__clone:
_ZNK18CEventKnockOffBike5CloneEv:
push -1
push offset _eh_handler_4b7590
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push esi
mov esi, ecx
mov ecx, dword ptr ds:[_ZN6CPools13ms_pEventPoolE]
call near ptr CPool_CEvent_New
mov dword ptr [esp + 4], eax
test eax, eax
mov dword ptr [esp + 010h], 0
je short loc_4b7618
xor edx, edx
mov dl, byte ptr [esi + 035h]
xor ecx, ecx
mov cl, dl
and cl, 2
shr cl, 1
and edx, 0FFFFFF01h
push ecx
mov ecx, dword ptr [esi + 02Ch]
push edx
mov edx, dword ptr [esi + 030h]
push edx
push ecx
movsx ecx, byte ptr [esi + 036h]
xor edx, edx
mov dl, byte ptr [esi + 034h]
push edx
mov edx, dword ptr [esi + 028h]
push ecx
mov ecx, dword ptr [esi + 024h]
push edx
push ecx
lea edx, [esi + 018h]
push edx
mov edx, dword ptr [esi + 038h]
lea ecx, [esi + 0Ch]
push ecx
push edx
mov ecx, eax
call near ptr sub_4afcf0
pop esi
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
add esp, 010h
ret
loc_4b7618:
mov ecx, dword ptr [esp + 8]
xor eax, eax
pop esi
mov dword ptr fs:[0], ecx
add esp, 010h
ret
db 090h,090h,090h,090h,090h,090h
.text ends
end
