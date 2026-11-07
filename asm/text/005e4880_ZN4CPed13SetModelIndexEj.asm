.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ?RpAnimBlendClumpFillFrameArray:near
extern CAnimManager__AddAnimation:near
extern _Z20RpAnimBlendClumpInitP7RpClump:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN13CPedModelInfo24CreateHitColModelSkinnedEP7RpClump:near
extern _ZN16CPedIntelligence23SetPedDecisionMakerTypeEi:near
extern _ZN7CEntity13SetModelIndexEj:near
extern _ZN7CEntity13UpdateRpHAnimEv:near
extern _ZN9CPedStats13ms_apPedStatsE:byte
extern __ftol2:near
extern _rand:near
extern ClumpOffset:byte
extern sub_610210:near
extern unk_858628:byte
extern unk_858b14:byte
public _ZN4CPed13SetModelIndexEj
public loc_5e48e7
public loc_5e48eb
public loc_5e4901
public loc_5e4903
public loc_5e4943
public loc_5e4953
public loc_5e498b
public loc_5e49bf
public loc_5e49c6
public loc_5e49ed
.text segment byte public use32 'CODE'
_ZN4CPed13SetModelIndexEj:
push esi
mov esi, ecx
or dword ptr [esi + 01Ch], 080h
mov eax, dword ptr [esp + 8]
push edi
push eax
call near ptr _ZN7CEntity13SetModelIndexEj
mov ecx, dword ptr [esi + 018h]
push ecx
call near ptr _Z20RpAnimBlendClumpInitP7RpClump
mov eax, dword ptr [esi + 018h]
lea edx, [esi + 0488h]
push edx
push eax
call near ptr ?RpAnimBlendClumpFillFrameArray
movsx ecx, word ptr [esi + 022h]
mov edi, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [edi + 02Ch]
mov eax, dword ptr ds:[_ZN9CPedStats13ms_apPedStatsE]
imul edx, edx, 034h
add eax, edx
mov dword ptr [esi + 059Ch], eax
mov ecx, dword ptr [eax + 020h]
mov eax, dword ptr [esi + 0598h]
add esp, 0Ch
test eax, eax
mov dword ptr [esi + 0560h], ecx
je short loc_5e48e7
cmp eax, 1
jne short loc_5e48eb
loc_5e48e7:
push -2
jmp short loc_5e4903
loc_5e48eb:
cmp byte ptr [esi + 0484h], 2
je short loc_5e4901
mov edx, dword ptr [esi + 059Ch]
movsx eax, byte ptr [edx + 032h]
push eax
jmp short loc_5e4903
loc_5e4901:
push -1
loc_5e4903:
mov ecx, dword ptr [esi + 047Ch]
call near ptr _ZN16CPedIntelligence23SetPedDecisionMakerTypeEi
movsx ecx, word ptr [esi + 022h]
push 1
push ecx
call near ptr sub_610210
add esp, 8
test al, al
jne short loc_5e4943
movsx edx, word ptr [esi + 022h]
push 6
push edx
call near ptr sub_610210
add esp, 8
test al, al
jne short loc_5e4943
call near ptr _rand
cdq
mov ecx, 019h
idiv ecx
jmp short loc_5e4953
loc_5e4943:
call near ptr _rand
cdq
mov ecx, 032h
idiv ecx
add edx, 014h
loc_5e4953:
mov word ptr [esi + 0756h], dx
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 0Ch], eax
fild dword ptr [esp + 0Ch]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_858628]
call near ptr __ftol2
cmp eax, 3
jge short loc_5e498b
mov word ptr [esi + 0756h], 0190h
loc_5e498b:
mov eax, dword ptr [edi + 024h]
mov edx, dword ptr [esi + 018h]
push 3
push eax
push edx
mov dword ptr [esi + 04D4h], eax
call near ptr CAnimManager__AddAnimation
mov eax, dword ptr [esi + 0530h]
add esp, 0Ch
cmp eax, 032h
je short loc_5e49bf
cmp eax, 03Ah
je short loc_5e49bf
test dword ptr [esi + 046Ch], 04000000h
je short loc_5e49c6
loc_5e49bf:
or dword ptr [esi + 0528h], 2
loc_5e49c6:
mov ecx, dword ptr [esi + 018h]
mov edx, dword ptr ds:[ClumpOffset]
mov ecx, dword ptr [edx + ecx*1]
lea eax, [esi + 04D8h]
mov dword ptr [ecx + 0Ch], eax
mov eax, dword ptr [edi + 034h]
test eax, eax
jne short loc_5e49ed
mov edx, dword ptr [esi + 018h]
push edx
mov ecx, edi
call near ptr _ZN13CPedModelInfo24CreateHitColModelSkinnedEP7RpClump
loc_5e49ed:
mov ecx, esi
call near ptr _ZN7CEntity13UpdateRpHAnimEv
pop edi
pop esi
ret 4
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
