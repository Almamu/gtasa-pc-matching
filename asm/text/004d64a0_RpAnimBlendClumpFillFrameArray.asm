.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern RpSkinGeometryGetSkin:near
extern _Z14GetFirstAtomicP7RpClump:near
extern _ZN19CAnimBlendClumpData12ForAllFramesEPFvP18AnimBlendFrameDataPvES2_:near
extern ClumpOffset:byte
extern sub_4d6430:near
extern sub_4d6450:near
public ?RpAnimBlendClumpFillFrameArray
public loc_4d64e2
.text segment byte public use32 'CODE'
?RpAnimBlendClumpFillFrameArray:
mov eax, dword ptr ds:[ClumpOffset]
push esi
mov esi, dword ptr [esp + 8]
push edi
mov edi, dword ptr [eax + esi*1]
push esi
call near ptr _Z14GetFirstAtomicP7RpClump
add esp, 4
test eax, eax
je short loc_4d64e2
mov ecx, dword ptr [eax + 018h]
push ecx
call near ptr RpSkinGeometryGetSkin
add esp, 4
test eax, eax
setne al
test al, al
je short loc_4d64e2
mov edx, dword ptr [esp + 010h]
push edx
mov eax, esi
call near ptr sub_4d6450
add esp, 4
pop edi
pop esi
ret
loc_4d64e2:
mov eax, dword ptr [esp + 010h]
push eax
push offset sub_4d6430
mov ecx, edi
call near ptr _ZN19CAnimBlendClumpData12ForAllFramesEPFvP18AnimBlendFrameDataPvES2_
pop edi
pop esi
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
