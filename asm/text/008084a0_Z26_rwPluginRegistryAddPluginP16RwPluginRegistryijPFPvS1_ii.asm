.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _PluginDefaultConstructor:near
extern _PluginDefaultCopy:near
extern _PluginDefaultDestructor:near
extern _RwEngineInstance:byte
extern _Z10RwErrorSetP7RwError:near
extern _Z8_rwerroriz:near
extern __rwFreeListAllocReal:near
extern __rwGetNumEngineInstances:near
extern unk_c9a6e4:byte
extern unk_c9a6e8:byte
extern unk_c9a6ec:byte
public _Z26_rwPluginRegistryAddPluginP16RwPluginRegistryijPFPvS1_iiES3_PFS1_S1_PKviiE
public loc_8084dc
public loc_8084e7
public loc_808513
public loc_80851d
public loc_808552
public loc_80856a
public loc_80857f
public loc_808593
public loc_80859e
public loc_8085ae
public loc_8085cb
public loc_808617
public loc_808627
public loc_808637
public loc_80865d
public loc_80868a
.text segment byte public use32 'CODE'
_Z26_rwPluginRegistryAddPluginP16RwPluginRegistryijPFPvS1_iiES3_PFS1_S1_PKviiE:
mov eax, dword ptr ds:[unk_c9a6e4]
sub esp, 8
test eax, eax
push ebx
push ebp
push esi
push edi
je short loc_8084dc
call near ptr __rwGetNumEngineInstances
test eax, eax
je short loc_8084e7
push 080000017h
mov dword ptr [esp + 014h], 1
call near ptr _Z8_rwerroriz
mov dword ptr [esp + 018h], eax
lea eax, [esp + 014h]
push eax
call near ptr _Z10RwErrorSetP7RwError
add esp, 8
loc_8084dc:
pop edi
pop esi
pop ebp
or eax, 0FFFFFFFFh
pop ebx
add esp, 8
ret
loc_8084e7:
mov ecx, dword ptr ds:[_RwEngineInstance]
mov edi, dword ptr [esp + 01Ch]
cmp dword ptr [ecx + 0144h], offset __rwFreeListAllocReal
je near ptr loc_808593
mov ecx, dword ptr ds:[unk_c9a6ec]
xor eax, eax
test ecx, ecx
jbe short loc_80851d
mov edx, dword ptr ds:[unk_c9a6e8]
loc_808513:
cmp edi, dword ptr [edx + eax*4]
je short loc_80851d
inc eax
cmp eax, ecx
jb short loc_808513
loc_80851d:
cmp ecx, eax
jne short loc_808593
mov eax, dword ptr ds:[_RwEngineInstance]
lea edx, [ecx*4 + 4]
push 040000h
push edx
call dword ptr [eax + 0134h]
mov ebx, eax
mov eax, dword ptr ds:[unk_c9a6e8]
add esp, 8
xor esi, esi
test eax, eax
je short loc_80857f
mov eax, dword ptr ds:[unk_c9a6ec]
test eax, eax
jbe short loc_80856a
loc_808552:
mov ecx, dword ptr ds:[unk_c9a6e8]
inc esi
mov edx, dword ptr [ecx + esi*4 - 4]
mov dword ptr [ebx + esi*4 - 4], edx
mov eax, dword ptr ds:[unk_c9a6ec]
cmp esi, eax
jb short loc_808552
loc_80856a:
mov eax, dword ptr ds:[unk_c9a6e8]
mov ecx, dword ptr ds:[_RwEngineInstance]
push eax
call dword ptr [ecx + 0138h]
add esp, 4
loc_80857f:
mov dword ptr [ebx + esi*4], edi
mov eax, dword ptr ds:[unk_c9a6ec]
inc eax
mov dword ptr ds:[unk_c9a6e8], ebx
mov dword ptr ds:[unk_c9a6ec], eax
loc_808593:
mov esi, dword ptr [edi + 010h]
mov ebp, dword ptr [esp + 024h]
test esi, esi
je short loc_8085ae
loc_80859e:
cmp dword ptr [esi + 8], ebp
je near ptr loc_80865d
mov esi, dword ptr [esi + 030h]
test esi, esi
jne short loc_80859e
loc_8085ae:
mov ebx, dword ptr [esp + 020h]
mov edx, dword ptr [edi]
mov eax, dword ptr [edi + 8]
lea esi, [ebx + 3]
and esi, 0FFFFFFFCh
add esi, edx
test eax, eax
je short loc_8085cb
cmp esi, eax
jg near ptr loc_8084dc
loc_8085cb:
mov eax, dword ptr ds:[unk_c9a6e4]
mov ecx, dword ptr ds:[_RwEngineInstance]
push 040000h
push eax
call dword ptr [ecx + 0144h]
xor edx, edx
add esp, 8
cmp eax, edx
je near ptr loc_8084dc
mov ecx, dword ptr [edi]
mov dword ptr [eax], ecx
mov ecx, dword ptr [esp + 028h]
mov dword ptr [edi], esi
cmp ecx, edx
mov dword ptr [eax + 4], ebx
mov dword ptr [eax + 8], ebp
mov dword ptr [eax + 0Ch], edx
mov dword ptr [eax + 010h], edx
mov dword ptr [eax + 014h], edx
mov dword ptr [eax + 018h], edx
mov dword ptr [eax + 01Ch], edx
jne short loc_808617
mov ecx, offset _PluginDefaultConstructor
loc_808617:
mov dword ptr [eax + 020h], ecx
mov ecx, dword ptr [esp + 02Ch]
cmp ecx, edx
jne short loc_808627
mov ecx, offset _PluginDefaultDestructor
loc_808627:
mov dword ptr [eax + 024h], ecx
mov ecx, dword ptr [esp + 030h]
cmp ecx, edx
jne short loc_808637
mov ecx, offset _PluginDefaultCopy
loc_808637:
mov dword ptr [eax + 028h], ecx
mov dword ptr [eax + 02Ch], edx
mov dword ptr [eax + 030h], edx
mov dword ptr [eax + 034h], edx
mov dword ptr [eax + 038h], edi
mov ecx, dword ptr [edi + 010h]
cmp ecx, edx
jne short loc_80868a
mov dword ptr [edi + 010h], eax
mov dword ptr [edi + 014h], eax
mov eax, dword ptr [eax]
pop edi
pop esi
pop ebp
pop ebx
add esp, 8
ret
loc_80865d:
push 080000017h
mov dword ptr [esp + 014h], 1
call near ptr _Z8_rwerroriz
lea edx, [esp + 014h]
mov dword ptr [esp + 018h], eax
push edx
call near ptr _Z10RwErrorSetP7RwError
mov eax, dword ptr [esi]
add esp, 8
pop edi
pop esi
pop ebp
pop ebx
add esp, 8
ret
loc_80868a:
mov edx, dword ptr [edi + 014h]
mov dword ptr [edx + 030h], eax
mov ecx, dword ptr [edi + 014h]
mov dword ptr [eax + 034h], ecx
mov dword ptr [edi + 014h], eax
mov eax, dword ptr [eax]
pop edi
pop esi
pop ebp
pop ebx
add esp, 8
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
