.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN10CStreaming19SetModelIsDeletableEi:near
extern _ZN9CTheZones11m_CurrLevelE:byte
extern _firemanModelsByTown:byte
extern _firetruckModelsByTown:byte
extern unk_8a5ad8:byte
extern unk_8a5adc:byte
extern unk_8a5ae0:byte
extern unk_8a5ae8:byte
extern unk_8a5aec:byte
extern unk_8a5af0:byte
extern unk_8e4cd0:byte
public _ZN10CStreaming26StreamFireEngineAndFiremanEb
public loc_40a557
public loc_40a559
.text segment byte public use32 'CODE'
_ZN10CStreaming26StreamFireEngineAndFiremanEb:
mov eax, dword ptr ds:[unk_8a5ae8]
push edi
mov edi, dword ptr ds:[_ZN9CTheZones11m_CurrLevelE]
push eax
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
mov ecx, dword ptr ds:[unk_8a5ae8]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movsx eax, word ptr [edx + 0Ah]
add eax, 04E20h
push eax
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
mov ecx, dword ptr ds:[unk_8a5aec]
push ecx
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
mov edx, dword ptr ds:[unk_8a5aec]
mov eax, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movsx ecx, word ptr [eax + 0Ah]
add ecx, 04E20h
push ecx
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
mov edx, dword ptr ds:[unk_8a5af0]
push edx
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
mov eax, dword ptr ds:[unk_8a5af0]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movsx edx, word ptr [ecx + 0Ah]
add edx, 04E20h
push edx
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
mov eax, dword ptr ds:[unk_8a5ad8]
push eax
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
mov ecx, dword ptr ds:[unk_8a5ad8]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movsx eax, word ptr [edx + 0Ah]
add eax, 04E20h
push eax
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
mov ecx, dword ptr ds:[unk_8a5adc]
push ecx
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
mov edx, dword ptr ds:[unk_8a5adc]
mov eax, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movsx ecx, word ptr [eax + 0Ah]
add ecx, 04E20h
push ecx
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
mov edx, dword ptr ds:[unk_8a5ae0]
push edx
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
mov eax, dword ptr ds:[unk_8a5ae0]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movsx edx, word ptr [ecx + 0Ah]
add edx, 04E20h
push edx
call near ptr _ZN10CStreaming19SetModelIsDeletableEi
add esp, 030h
test edi, edi
je short loc_40a557
mov al, byte ptr [esp + 8]
test al, al
je short loc_40a557
mov eax, dword ptr [edi*4 + _firemanModelsByTown]
push esi
lea esi, [edi*4 + _firemanModelsByTown]
push 8
push eax
call near ptr _ZN10CStreaming12RequestModelEii
mov ecx, dword ptr [edi*4 + _firetruckModelsByTown]
lea edi, [edi*4 + _firetruckModelsByTown]
push 8
push ecx
call near ptr _ZN10CStreaming12RequestModelEii
mov esi, dword ptr [esi]
lea edx, [esi + esi*4]
mov cl, byte ptr [edx*4 + unk_8e4cd0]
add esp, 010h
mov al, 1
cmp cl, al
pop esi
jne short loc_40a557
mov edi, dword ptr [edi]
lea ecx, [edi + edi*4]
cmp byte ptr [ecx*4 + unk_8e4cd0], al
je short loc_40a559
loc_40a557:
xor al, al
loc_40a559:
pop edi
ret
db 090h,090h,090h,090h,090h
.text ends
end
