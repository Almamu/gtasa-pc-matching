.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z21RwFrameForAllChildrenP7RwFramePFS0_S0_PvES1_:near
extern _ZN19CAnimBlendClumpData12ForAllFramesEPFvP18AnimBlendFrameDataPvES2_:near
extern ClumpOffset:byte
extern sub_4cf140:near
extern sub_4d5f50:near
extern sub_4d6610:near
extern sub_4d6640:near
extern sub_4d6670:near
public sub_4d66a0
.text segment byte public use32 'CODE'
sub_4d66a0:
sub esp, 8
push esi
push edi
mov edi, eax
push edi
mov dword ptr [esp + 0Ch], 0
call near ptr sub_4d5f50
mov eax, dword ptr ds:[ClumpOffset]
mov esi, dword ptr [eax + edi*1]
mov edi, dword ptr [edi + 4]
lea ecx, [esp + 0Ch]
push ecx
push offset sub_4d6610
push edi
call near ptr _Z21RwFrameForAllChildrenP7RwFramePFS0_S0_PvES1_
mov edx, dword ptr [esp + 018h]
add esp, 010h
push edx
mov ecx, esi
call near ptr sub_4cf140
mov eax, dword ptr [esi + 010h]
lea ecx, [esp + 0Ch]
push ecx
push offset sub_4d6670
push edi
mov dword ptr [esp + 018h], eax
call near ptr _Z21RwFrameForAllChildrenP7RwFramePFS0_S0_PvES1_
add esp, 0Ch
push 0
push offset sub_4d6640
mov ecx, esi
call near ptr _ZN19CAnimBlendClumpData12ForAllFramesEPFvP18AnimBlendFrameDataPvES2_
mov esi, dword ptr [esi + 010h]
mov al, byte ptr [esi]
or al, 8
pop edi
mov byte ptr [esi], al
pop esi
add esp, 8
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
