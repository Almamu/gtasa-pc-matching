.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN19CAnimBlendClumpData12ForAllFramesEPFvP18AnimBlendFrameDataPvES2_:near
extern ClumpOffset:byte
extern sub_4d63e0:near
extern unk_b5f87c:byte
public sub_4d6400
.text segment byte public use32 'CODE'
sub_4d6400:
mov eax, dword ptr [esp + 8]
mov edx, dword ptr ds:[ClumpOffset]
mov ecx, dword ptr [esp + 4]
mov ecx, dword ptr [edx + ecx*1]
push eax
push offset sub_4d63e0
mov dword ptr ds:[unk_b5f87c], 0
call near ptr _ZN19CAnimBlendClumpData12ForAllFramesEPFvP18AnimBlendFrameDataPvES2_
mov eax, dword ptr ds:[unk_b5f87c]
ret
db 090h,090h,090h,090h
.text ends
end
