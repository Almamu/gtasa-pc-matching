.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN13CQuadTreeNodeD2Ev:near
extern _ZN13CQuadTreeNodedlEPv:near
extern _ZN9CColStore11ms_pColPoolE:byte
extern _ZN9CColStore12ms_pQuadTreeE:byte
extern _ZdaPv:near
extern _ZdlPv:near
extern sub_411330:near
public _ZN9CColStore8ShutdownEv
public loc_4114e0
public loc_411501
public loc_411536
public loc_411540
public loc_411549
public loc_411569
.text segment byte public use32 'CODE'
_ZN9CColStore8ShutdownEv:
push ecx
mov eax, dword ptr ds:[_ZN9CColStore11ms_pColPoolE]
push ebx
push esi
push edi
xor ebx, ebx
xor esi, esi
xor edi, edi
nop
loc_4114e0:
mov ecx, dword ptr [eax + 4]
cmp byte ptr [esi + ecx*1], 0
js short loc_411501
mov edx, dword ptr [eax]
add edx, edi
mov dword ptr [esp + 0Ch], edx
je short loc_411501
push esi
call near ptr sub_411330
mov eax, dword ptr ds:[_ZN9CColStore11ms_pColPoolE]
add esp, 4
loc_411501:
add edi, 02Ch
inc esi
cmp edi, 02BD4h
jl short loc_4114e0
cmp eax, ebx
mov esi, eax
je short loc_411549
mov ecx, dword ptr [eax + 8]
cmp ecx, ebx
lea edi, [eax + 8]
jle short loc_411540
cmp byte ptr [eax + 010h], bl
je short loc_411536
mov eax, dword ptr [eax]
push eax
call near ptr _ZdaPv
mov ecx, dword ptr [esi + 4]
push ecx
call near ptr _ZdaPv
add esp, 8
loc_411536:
mov dword ptr [esi], ebx
mov dword ptr [esi + 4], ebx
mov dword ptr [edi], ebx
mov dword ptr [esi + 0Ch], ebx
loc_411540:
push esi
call near ptr _ZdlPv
add esp, 4
loc_411549:
mov ecx, dword ptr ds:[_ZN9CColStore12ms_pQuadTreeE]
cmp ecx, ebx
mov dword ptr ds:[_ZN9CColStore11ms_pColPoolE], ebx
mov esi, ecx
je short loc_411569
call near ptr _ZN13CQuadTreeNodeD2Ev
push esi
call near ptr _ZN13CQuadTreeNodedlEPv
add esp, 4
loc_411569:
pop edi
pop esi
mov dword ptr ds:[_ZN9CColStore12ms_pQuadTreeE], ebx
pop ebx
pop ecx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
