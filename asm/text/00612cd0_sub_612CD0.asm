.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix:near
extern CTaskComplexDie__ctor:near
extern TheCamera:byte
extern _Z13FindPlayerPedi:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN11CPopulation25PedCreationDistMultiplierEv:near
extern _ZN11CPopulation6AddPedE8ePedTypejRK7CVectorb:near
extern _ZN11CPopulation9RemovePedEP4CPed:near
extern _ZN18CVisibilityPlugins13SetClumpAlphaEP7RpClumpi:near
extern _ZN19CEventScriptCommandC2EiP5CTaskb:near
extern _ZN19CEventScriptCommandD2Ev:near
extern _ZN5CTasknwEj:near
extern _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity:near
extern _ZN6CWorld6RemoveEP7CEntity:near
extern _ZN7CEntity11GetColModelEv:near
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern _eh_handler_612cd0:near
extern fOne:byte
extern sub_4185c0:near
extern sub_616860:near
extern unk_86c850:byte
extern unk_a9b0e4:byte
extern unk_b6f998:byte
extern unk_b6fa74:byte
extern unk_b6fabc:byte
public _sub_612CD0
public loc_612d30
public loc_612d46
public loc_612d49
public loc_612d7d
public loc_612dbc
public loc_612dc6
public loc_612dc8
public loc_612de1
public loc_612e35
public loc_612e37
public loc_612ed0
public loc_612ee0
public loc_612ee6
public loc_612f2c
public loc_612f35
public loc_612f4d
public loc_612f70
.text segment byte public use32 'CODE'
_sub_612CD0:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_612cd0
push eax
mov dword ptr fs:[0], esp
sub esp, 05B8h
push ebx
push edi
mov edi, dword ptr [esp + 05D0h]
push offset unk_b6fa74
push 040000000h
push edi
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
xor ebx, ebx
test al, al
jne short loc_612d30
cmp byte ptr ds:[unk_b6f998], bl
je short loc_612d7d
push offset unk_b6fabc
push 040000000h
push edi
mov ecx, offset TheCamera
call near ptr _ZN7CCamera15IsSphereVisibleERK7CVectorfPK7CMatrix
db 03Ah,0C3h ; cmp al, bl
je short loc_612d7d
loc_612d30:
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
cmp ecx, ebx
je short loc_612d46
lea eax, [ecx + 030h]
jmp short loc_612d49
loc_612d46:
add eax, 4
loc_612d49:
fld dword ptr [edi + 4]
fsub dword ptr [eax + 4]
fld dword ptr [edi]
fsub dword ptr [eax]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fstp st(2)
fstp st(0)
fsqrt
fstp dword ptr [esp + 0Ch]
call near ptr _ZN11CPopulation25PedCreationDistMultiplierEv
fmul dword ptr ds:[unk_86c850]
fcomp dword ptr [esp + 0Ch]
fnstsw ax
test ah, 041h
je short loc_612dc8
loc_612d7d:
fld dword ptr [edi + 8]
mov edx, dword ptr [edi]
fadd dword ptr ds:[fOne]
push ebx
lea eax, [esp + 0Fh]
push eax
push ecx
mov ecx, dword ptr [edi + 4]
fstp dword ptr [esp]
push ecx
push edx
call near ptr _ZN6CWorld21FindGroundZFor3DCoordEfffPbPP7CEntity
fadd dword ptr ds:[fOne]
mov al, byte ptr [esp + 01Fh]
add esp, 014h
db 03Ah,0C3h ; cmp al, bl
je short loc_612dc6
fcom dword ptr [edi + 8]
fnstsw ax
test ah, 5
jp short loc_612dbc
fstp st(0)
fld dword ptr [edi + 8]
loc_612dbc:
mov eax, dword ptr ds:[unk_a9b0e4]
cmp dword ptr [eax + 01Ch], ebx
jne short loc_612de1
loc_612dc6:
fstp st(0)
loc_612dc8:
pop edi
xor eax, eax
pop ebx
mov ecx, dword ptr [esp + 05B8h]
mov dword ptr fs:[0], ecx
add esp, 05C4h
ret
loc_612de1:
fld dword ptr [edi + 4]
mov ecx, dword ptr [edi]
push ebp
fstp dword ptr [esp + 024h]
push esi
push ebx
fstp dword ptr [esp + 030h]
lea edx, [esp + 028h]
push edx
push 7
push 4
mov dword ptr [esp + 034h], ecx
call near ptr _ZN11CPopulation6AddPedE8ePedTypejRK7CVectorb
push 028h
mov esi, eax
call near ptr _ZN5CTasknwEj
add esp, 014h
mov dword ptr [esp + 014h], eax
cmp eax, ebx
mov dword ptr [esp + 05D0h], ebx
je short loc_612e35
push ebx
push ebx
push ebx
push ebx
push ebx
push 040800000h
push 0Fh
push ebx
push ebx
mov ecx, eax
call near ptr CTaskComplexDie__ctor
jmp short loc_612e37
loc_612e35:
xor eax, eax
loc_612e37:
push ebx
push eax
push 4
lea ecx, [esp + 03Ch]
mov dword ptr [esp + 05DCh], 0FFFFFFFFh
call near ptr _ZN19CEventScriptCommandC2EiP5CTaskb
mov eax, dword ptr [esi + 047Ch]
push ebx
lea ecx, [esp + 034h]
push ecx
lea ecx, [eax + 068h]
mov dword ptr [esp + 05D8h], 1
call near ptr _ZN11CEventGroup3AddER6CEventb
mov edx, dword ptr [esi + 0470h]
mov ebp, dword ptr [esp + 05DCh]
lea eax, [esi + 0590h]
or edx, 0400000h
push eax
mov ecx, ebp
mov word ptr [esi + 0756h], bx
mov dword ptr [esi + 0470h], edx
mov dword ptr [eax], ebp
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
push 1
push 1
push 1
lea edx, [esp + 024h]
push edx
push 3
push 040000000h
push edi
mov dword ptr [esp + 034h], ebx
mov dword ptr [esp + 038h], ebx
mov dword ptr [esp + 03Ch], ebx
call near ptr sub_616860
add esp, 01Ch
test al, al
jne short loc_612ee6
xor ecx, ecx
jmp short loc_612ed0
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_612ed0:
mov eax, dword ptr [esp + ecx*4 + 018h]
cmp eax, ebx
je short loc_612ee0
cmp eax, ebp
je short loc_612ee0
cmp eax, esi
jne short loc_612f2c
loc_612ee0:
inc ecx
cmp ecx, 3
jl short loc_612ed0
loc_612ee6:
movsx eax, word ptr [esi + 022h]
mov eax, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [eax + 014h]
mov ecx, dword ptr [esi + 014h]
mov edi, dword ptr [ebp + 014h]
push ebx
push ebx
push ebx
lea edx, [esp + 054h]
push edx
push eax
push ecx
mov ecx, ebp
call near ptr _ZN7CEntity11GetColModelEv
push eax
push edi
call near ptr sub_4185c0
add esp, 020h
test eax, eax
je short loc_612f4d
push esi
call near ptr _ZN6CWorld6RemoveEP7CEntity
mov eax, dword ptr [esi]
add esp, 4
push 1
mov ecx, esi
call dword ptr [eax]
jmp short loc_612f35
loc_612f2c:
push esi
call near ptr _ZN11CPopulation9RemovePedEP4CPed
add esp, 4
loc_612f35:
lea ecx, [esp + 030h]
mov dword ptr [esp + 05D0h], 0FFFFFFFFh
call near ptr _ZN19CEventScriptCommandD2Ev
xor eax, eax
jmp short loc_612f70
loc_612f4d:
mov eax, dword ptr [esi + 018h]
push ebx
push eax
call near ptr _ZN18CVisibilityPlugins13SetClumpAlphaEP7RpClumpi
add esp, 8
lea ecx, [esp + 030h]
mov dword ptr [esp + 05D0h], 0FFFFFFFFh
call near ptr _ZN19CEventScriptCommandD2Ev
mov eax, esi
loc_612f70:
mov ecx, dword ptr [esp + 05C8h]
pop esi
pop ebp
pop edi
pop ebx
mov dword ptr fs:[0], ecx
add esp, 05C4h
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
