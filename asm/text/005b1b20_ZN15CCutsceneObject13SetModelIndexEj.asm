.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z20RpAnimBlendClumpInitP7RpClump:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN7CEntity13SetModelIndexEj:near
extern ClumpOffset:byte
extern sub_5b1ab0:near
public _ZN15CCutsceneObject13SetModelIndexEj
public loc_5b1b7c
.text segment byte public use32 'CODE'
_ZN15CCutsceneObject13SetModelIndexEj:
push esi
push edi
mov edi, dword ptr [esp + 0Ch]
push edi
mov esi, ecx
call near ptr _ZN7CEntity13SetModelIndexEj
mov eax, dword ptr [esi + 018h]
cmp byte ptr [eax], 2
jne short loc_5b1b7c
push eax
call near ptr _Z20RpAnimBlendClumpInitP7RpClump
mov edx, dword ptr ds:[ClumpOffset]
mov ecx, dword ptr [esi + 018h]
mov ecx, dword ptr [edx + ecx*1]
lea eax, [esi + 044h]
mov dword ptr [ecx + 0Ch], eax
mov edx, dword ptr [esi + 018h]
mov eax, dword ptr ds:[ClumpOffset]
mov eax, dword ptr [eax + edx*1]
mov eax, dword ptr [eax + 010h]
or byte ptr [eax], 010h
mov ecx, dword ptr [esi + 018h]
push ecx
push edi
call near ptr sub_5b1ab0
mov edx, dword ptr [edi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
add esp, 0Ch
pop edi
mov byte ptr [edx + 0Ch], 0FFh
pop esi
ret 4
loc_5b1b7c:
mov eax, dword ptr [edi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
pop edi
mov byte ptr [eax + 0Ch], 0FFh
pop esi
ret 4
db 090h,090h,090h,090h
.text ends
end
