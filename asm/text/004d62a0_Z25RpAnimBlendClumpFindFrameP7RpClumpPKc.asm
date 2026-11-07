.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern RpSkinGeometryGetSkin:near
extern _Z14GetFirstAtomicP7RpClump:near
extern _ZN19CAnimBlendClumpData12ForAllFramesEPFvP18AnimBlendFrameDataPvES2_:near
extern ClumpOffset:byte
extern sub_4d6240:near
extern sub_4d6270:near
extern unk_b5f87c:byte
public _Z25RpAnimBlendClumpFindFrameP7RpClumpPKc
public loc_4d62f2
.text segment byte public use32 'CODE'
_Z25RpAnimBlendClumpFindFrameP7RpClumpPKc:
mov eax, dword ptr [esp + 4]
mov ecx, dword ptr ds:[ClumpOffset]
push esi
mov esi, dword ptr [ecx + eax*1]
push eax
mov dword ptr ds:[unk_b5f87c], 0
call near ptr _Z14GetFirstAtomicP7RpClump
add esp, 4
test eax, eax
je short loc_4d62f2
mov edx, dword ptr [eax + 018h]
push edx
call near ptr RpSkinGeometryGetSkin
add esp, 4
test eax, eax
setne al
test al, al
je short loc_4d62f2
mov eax, dword ptr [esp + 0Ch]
push eax
push offset sub_4d6240
mov ecx, esi
call near ptr _ZN19CAnimBlendClumpData12ForAllFramesEPFvP18AnimBlendFrameDataPvES2_
mov eax, dword ptr ds:[unk_b5f87c]
pop esi
ret
loc_4d62f2:
mov ecx, dword ptr [esp + 0Ch]
push ecx
push offset sub_4d6270
mov ecx, esi
call near ptr _ZN19CAnimBlendClumpData12ForAllFramesEPFvP18AnimBlendFrameDataPvES2_
mov eax, dword ptr ds:[unk_b5f87c]
pop esi
ret
db 090h,090h,090h,090h,090h,090h
.text ends
end
