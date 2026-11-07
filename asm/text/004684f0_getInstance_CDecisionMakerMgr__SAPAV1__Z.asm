.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CDecisionMakerMgr@@QAE@XZ:near
extern _ZN19CDecisionMakerTypes19m_pPedDecisionTypesE:byte
extern _Znwj:near
extern _eh_handler_4684f0:near
public ?getInstance@CDecisionMakerMgr@@SAPAV1@@Z
public _ZN19CDecisionMakerTypes21GetDecisionMakerTypesEv
public loc_468547
public loc_46854e
.text segment byte public use32 'CODE'
?getInstance@CDecisionMakerMgr@@SAPAV1@@Z:
_ZN19CDecisionMakerTypes21GetDecisionMakerTypesEv:
push -1
push offset _eh_handler_4684f0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
mov eax, dword ptr ds:[_ZN19CDecisionMakerTypes19m_pPedDecisionTypesE]
test eax, eax
jne short loc_46854e
push 0F1C0h
call near ptr _Znwj
add esp, 4
db 089h,044h,024h,00h ; mov dword ptr [esp], eax
test eax, eax
mov dword ptr [esp + 0Ch], 0
je short loc_468547
mov ecx, eax
call near ptr ??0CDecisionMakerMgr@@QAE@XZ
mov dword ptr ds:[_ZN19CDecisionMakerTypes19m_pPedDecisionTypesE], eax
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
add esp, 010h
ret
loc_468547:
xor eax, eax
mov dword ptr ds:[_ZN19CDecisionMakerTypes19m_pPedDecisionTypesE], eax
loc_46854e:
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
add esp, 010h
ret
db 090h,090h,090h
.text ends
end
