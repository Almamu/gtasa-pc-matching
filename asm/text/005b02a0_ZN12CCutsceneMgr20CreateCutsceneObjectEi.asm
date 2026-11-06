.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z31UpdateCutsceneObjectBoundingBoxP7RpClumpi:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CStreaming24IHaveUsedStreamingMemoryEv:near
extern _ZN10CStreaming25ImGonnaUseStreamingMemoryEv:near
extern _ZN12CCutsceneMgr18ms_numCutsceneObjsE:byte
extern _ZN12CCutsceneMgr19ms_pCutsceneObjectsE:byte
extern _ZN14CBaseModelInfo11SetColModelEP9CColModelb:near
extern _ZN15CCutsceneObjectC2Ev:near
extern _ZN7CObjectnwEj:near
extern _ZN14CTempColModels17ms_colModelCutObjE:byte
extern _eh_handler_5b02a0:near
extern unk_968a54:byte
public _ZN12CCutsceneMgr20CreateCutsceneObjectEi
public loc_5b030d
public loc_5b0335
public loc_5b0337
.text segment byte public use32 'CODE'
_ZN12CCutsceneMgr20CreateCutsceneObjectEi:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_5b02a0
push eax
mov dword ptr fs:[0], esp
push esi
push edi
call near ptr _ZN10CStreaming25ImGonnaUseStreamingMemoryEv
mov esi, dword ptr [esp + 018h]
cmp esi, 012Ch
jl short loc_5b030d
cmp esi, 013Fh
jg short loc_5b030d
mov ecx, dword ptr [esi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
lea edi, [esi + esi*2 - 0384h]
shl edi, 4
push 0
lea eax, [edi + _ZN14CTempColModels17ms_colModelCutObjE]
push eax
call near ptr _ZN14CBaseModelInfo11SetColModelEP9CColModelb
mov eax, dword ptr [esi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [eax + 01Ch]
push esi
push eax
mov dword ptr [edi + unk_968a54], 0
call near ptr _Z31UpdateCutsceneObjectBoundingBoxP7RpClumpi
add esp, 8
loc_5b030d:
push 019Ch
call near ptr _ZN7CObjectnwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 010h], 0
je short loc_5b0335
mov ecx, eax
call near ptr _ZN15CCutsceneObjectC2Ev
mov edi, eax
jmp short loc_5b0337
loc_5b0335:
xor edi, edi
loc_5b0337:
mov edx, dword ptr [edi]
push esi
mov ecx, edi
mov dword ptr [esp + 014h], 0FFFFFFFFh
call dword ptr [edx + 014h]
mov eax, dword ptr ds:[_ZN12CCutsceneMgr18ms_numCutsceneObjsE]
mov dword ptr [eax*4 + _ZN12CCutsceneMgr19ms_pCutsceneObjectsE], edi
inc eax
mov dword ptr ds:[_ZN12CCutsceneMgr18ms_numCutsceneObjsE], eax
call near ptr _ZN10CStreaming24IHaveUsedStreamingMemoryEv
mov ecx, dword ptr [esp + 8]
mov eax, edi
pop edi
mov dword ptr fs:[0], ecx
pop esi
add esp, 0Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
