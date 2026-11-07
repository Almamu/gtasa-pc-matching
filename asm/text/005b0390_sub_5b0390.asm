.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CStreaming24IHaveUsedStreamingMemoryEv:near
extern _ZN10CStreaming25ImGonnaUseStreamingMemoryEv:near
extern _ZN21CAnimBlendAssociation14SetCurrentTimeEf:near
extern ClumpOffset:byte
extern sub_4ce040:near
extern sub_4ce0b0:near
extern unk_bc4020:byte
public sub_5b0390
public loc_5b03ba
public loc_5b0402
public loc_5b041b
.text segment byte public use32 'CODE'
sub_5b0390:
mov eax, dword ptr [esp + 8]
push esi
mov esi, dword ptr [esp + 8]
push edi
mov edi, dword ptr [eax + 018h]
push esi
mov ecx, offset unk_bc4020
call near ptr sub_4ce040
test eax, eax
je short loc_5b041b
mov eax, dword ptr [eax + 010h]
mov cl, byte ptr [eax + 0Ah]
test cl, cl
je short loc_5b03ba
mov byte ptr [eax + 0Bh], 1
loc_5b03ba:
call near ptr _ZN10CStreaming25ImGonnaUseStreamingMemoryEv
push esi
mov ecx, offset unk_bc4020
call near ptr sub_4ce0b0
mov esi, eax
call near ptr _ZN10CStreaming24IHaveUsedStreamingMemoryEv
push 0
mov ecx, esi
call near ptr _ZN21CAnimBlendAssociation14SetCurrentTimeEf
xor ecx, ecx
mov cx, word ptr [esi + 02Eh]
and ecx, 0FFFEh
or ecx, 040h
mov word ptr [esi + 02Eh], cx
mov edx, dword ptr ds:[ClumpOffset]
mov eax, dword ptr [edx + edi*1]
mov edx, dword ptr [eax]
test edx, edx
lea ecx, [esi + 4]
je short loc_5b0402
mov dword ptr [edx + 4], ecx
loc_5b0402:
mov edx, dword ptr [eax]
mov dword ptr [ecx], edx
mov dword ptr [ecx + 4], eax
mov dword ptr [eax], ecx
mov ecx, dword ptr [esi + 014h]
mov dl, byte ptr [ecx + 0Bh]
test dl, dl
je short loc_5b041b
mov eax, dword ptr [eax + 010h]
or byte ptr [eax], 040h
loc_5b041b:
pop edi
pop esi
ret
db 090h,090h
.text ends
end
