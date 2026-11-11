.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _RwEngineInstance:byte
extern _RwFreeListCreateAndPreallocateSpace:near
extern __rpWorldPipelineOpen:near
extern unk_c92528:byte
extern unk_c9254c:byte
extern unk_c92550:byte
public _WorldOpen
public loc_74fef3
public loc_74ff30
.text segment byte public use32 'CODE'
_WorldOpen:
mov eax, dword ptr [esp + 8]
mov dword ptr ds:[unk_c9254c], eax
call near ptr __rpWorldPipelineOpen
test eax, eax
jne short loc_74fef3
ret
loc_74fef3:
push 04000Bh
push offset unk_c92528
push 1
push 4
push 8
push 010h
call near ptr _RwFreeListCreateAndPreallocateSpace
mov ecx, dword ptr ds:[_RwEngineInstance]
mov edx, dword ptr ds:[unk_c9254c]
add esp, 018h
mov dword ptr [ecx + edx*1], eax
mov eax, dword ptr ds:[_RwEngineInstance]
mov ecx, dword ptr ds:[unk_c9254c]
cmp dword ptr [eax + ecx*1], 0
jne short loc_74ff30
xor eax, eax
ret
loc_74ff30:
lea eax, [eax + ecx*1 + 4]
mov dword ptr [eax], eax
mov eax, dword ptr ds:[_RwEngineInstance]
mov ecx, dword ptr ds:[unk_c9254c]
lea edx, [eax + ecx*1 + 4]
mov dword ptr [eax + ecx*1 + 8], edx
mov eax, dword ptr ds:[unk_c92550]
inc eax
mov dword ptr ds:[unk_c92550], eax
mov eax, dword ptr [esp + 4]
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
