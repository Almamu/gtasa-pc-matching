.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN14CBaseModelInfo11SetColModelEP9CColModelb:near
extern _ZN14CBaseModelInfo16SetTexDictionaryEPKc:near
extern _d2fxModels:byte
extern aGeneric:byte
extern atomicModels:byte
extern clumpModels:byte
extern _ZN14CTempColModels16ms_colModelDoor1E:byte
extern damageAtomicModels:byte
extern lodAtomicModels:byte
extern lodTimeModels:byte
extern pedModels:byte
extern timeModels:byte
extern unk_968e80:byte
extern unk_968eb0:byte
extern unk_968ee0:byte
extern unk_968f10:byte
extern unk_968f40:byte
extern unk_968f70:byte
extern unk_968fa0:byte
extern unk_a9b6a0:byte
extern unk_a9b6a4:byte
extern unk_a9b6a8:byte
extern unk_a9b6ac:byte
extern unk_a9b6b0:byte
extern unk_a9b6b4:byte
extern unk_a9b6b8:byte
extern unk_a9b6bc:byte
extern unk_aae954:byte
extern unk_aae96c:byte
extern vehicleModels:byte
extern weaponModels:byte
public _ZN10CModelInfo10InitialiseEv
.text segment byte public use32 'CODE'
_ZN10CModelInfo10InitialiseEv:
push ebx
push esi
push edi
xor eax, eax
mov ecx, 04E20h
mov edi, offset _ZN10CModelInfo16ms_modelInfoPtrsE
rep stosd
mov eax, dword ptr ds:[unk_aae954]
xor edi, edi
mov ecx, offset unk_aae954
mov dword ptr ds:[damageAtomicModels], edi
mov dword ptr ds:[lodAtomicModels], edi
mov dword ptr ds:[timeModels], edi
mov dword ptr ds:[lodTimeModels], edi
mov dword ptr ds:[weaponModels], edi
mov dword ptr ds:[clumpModels], edi
mov dword ptr ds:[vehicleModels], edi
mov dword ptr ds:[pedModels], edi
mov dword ptr ds:[_d2fxModels], edi
mov dword ptr ds:[atomicModels], 1
call dword ptr [eax + 018h]
push edi
push offset _ZN14CTempColModels16ms_colModelDoor1E
mov ecx, offset unk_aae954
mov dword ptr ds:[unk_a9b6a0], offset unk_aae954
call near ptr _ZN14CBaseModelInfo11SetColModelEP9CColModelb
push offset aGeneric
mov ecx, offset unk_aae954
call near ptr _ZN14CBaseModelInfo16SetTexDictionaryEPKc
mov eax, dword ptr ds:[atomicModels]
mov esi, eax
shl esi, 5
add esi, offset unk_aae954
inc eax
mov dword ptr ds:[unk_aae96c], 042A00000h
mov dword ptr ds:[atomicModels], eax
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 018h]
push edi
push offset unk_968e80
mov ecx, esi
mov dword ptr ds:[unk_a9b6a4], esi
call near ptr _ZN14CBaseModelInfo11SetColModelEP9CColModelb
push offset aGeneric
mov ecx, esi
call near ptr _ZN14CBaseModelInfo16SetTexDictionaryEPKc
mov ebx, 042A00000h
mov dword ptr [esi + 018h], ebx
mov eax, dword ptr ds:[atomicModels]
mov esi, eax
shl esi, 5
add esi, offset unk_aae954
inc eax
mov dword ptr ds:[atomicModels], eax
mov eax, dword ptr [esi]
mov ecx, esi
call dword ptr [eax + 018h]
push edi
push offset unk_968eb0
mov ecx, esi
mov dword ptr ds:[unk_a9b6a8], esi
call near ptr _ZN14CBaseModelInfo11SetColModelEP9CColModelb
push offset aGeneric
mov ecx, esi
call near ptr _ZN14CBaseModelInfo16SetTexDictionaryEPKc
mov dword ptr [esi + 018h], ebx
mov eax, dword ptr ds:[atomicModels]
mov esi, eax
shl esi, 5
add esi, offset unk_aae954
inc eax
mov dword ptr ds:[atomicModels], eax
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 018h]
push edi
push offset unk_968ee0
mov ecx, esi
mov dword ptr ds:[unk_a9b6ac], esi
call near ptr _ZN14CBaseModelInfo11SetColModelEP9CColModelb
push offset aGeneric
mov ecx, esi
call near ptr _ZN14CBaseModelInfo16SetTexDictionaryEPKc
mov dword ptr [esi + 018h], ebx
mov eax, dword ptr ds:[atomicModels]
mov esi, eax
shl esi, 5
add esi, offset unk_aae954
inc eax
mov dword ptr ds:[atomicModels], eax
mov eax, dword ptr [esi]
mov ecx, esi
call dword ptr [eax + 018h]
push edi
push offset unk_968f10
mov ecx, esi
mov dword ptr ds:[unk_a9b6b0], esi
call near ptr _ZN14CBaseModelInfo11SetColModelEP9CColModelb
push offset aGeneric
mov ecx, esi
call near ptr _ZN14CBaseModelInfo16SetTexDictionaryEPKc
mov dword ptr [esi + 018h], ebx
mov eax, dword ptr ds:[atomicModels]
mov esi, eax
shl esi, 5
add esi, offset unk_aae954
inc eax
mov dword ptr ds:[atomicModels], eax
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 018h]
push edi
push offset unk_968f40
mov ecx, esi
mov dword ptr ds:[unk_a9b6b4], esi
call near ptr _ZN14CBaseModelInfo11SetColModelEP9CColModelb
push offset aGeneric
mov ecx, esi
call near ptr _ZN14CBaseModelInfo16SetTexDictionaryEPKc
mov dword ptr [esi + 018h], ebx
mov eax, dword ptr ds:[atomicModels]
mov esi, eax
shl esi, 5
add esi, offset unk_aae954
inc eax
mov dword ptr ds:[atomicModels], eax
mov eax, dword ptr [esi]
mov ecx, esi
call dword ptr [eax + 018h]
push edi
push offset unk_968f70
mov ecx, esi
mov dword ptr ds:[unk_a9b6b8], esi
call near ptr _ZN14CBaseModelInfo11SetColModelEP9CColModelb
push offset aGeneric
mov ecx, esi
call near ptr _ZN14CBaseModelInfo16SetTexDictionaryEPKc
mov dword ptr [esi + 018h], ebx
mov eax, dword ptr ds:[atomicModels]
mov esi, eax
shl esi, 5
add esi, offset unk_aae954
inc eax
mov dword ptr ds:[atomicModels], eax
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 018h]
push edi
push offset unk_968fa0
mov ecx, esi
mov dword ptr ds:[unk_a9b6bc], esi
call near ptr _ZN14CBaseModelInfo11SetColModelEP9CColModelb
push offset aGeneric
mov ecx, esi
call near ptr _ZN14CBaseModelInfo16SetTexDictionaryEPKc
pop edi
mov dword ptr [esi + 018h], ebx
pop esi
pop ebx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
