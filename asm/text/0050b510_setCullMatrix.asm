.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z6InvertRK7CMatrix:near
extern _ZN7CMatrixD2Ev:near
extern _ZN7CMatrixaSERKS_:near
extern _eh_handler_50b510:near
extern sub_50b380:near
public _ZN7CCamera39DealWithMirrorBeforeConstructRenderListEb7CVectorfP7CMatrix
public loc_50b552
public loc_50b582
public loc_50b5b5
.text segment byte public use32 'CODE'
_ZN7CCamera39DealWithMirrorBeforeConstructRenderListEb7CVectorfP7CMatrix:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_50b510
push eax
mov al, byte ptr [esp + 010h]
mov dword ptr fs:[0], esp
sub esp, 048h
test al, al
push esi
mov esi, ecx
push edi
mov byte ptr [esi + 0970h], al
je short loc_50b5b5
mov eax, dword ptr [esp + 074h]
test eax, eax
lea edi, [esi + 0ADCh]
je short loc_50b552
push eax
mov ecx, edi
call near ptr _ZN7CMatrixaSERKS_
jmp short loc_50b582
loc_50b552:
mov ecx, dword ptr [esp + 070h]
push edi
lea eax, [esi + 0974h]
push eax
mov eax, dword ptr [esp + 06Ch]
push ecx
mov ecx, dword ptr [esp + 074h]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], eax
mov eax, dword ptr [esp + 084h]
mov dword ptr [edx + 4], ecx
mov ecx, esi
mov dword ptr [edx + 8], eax
call near ptr sub_50b380
loc_50b582:
lea ecx, [esp + 8]
push edi
push ecx
call near ptr _Z6InvertRK7CMatrix
add esp, 8
push eax
lea ecx, [esi + 0A94h]
mov dword ptr [esp + 05Ch], 0
call near ptr _ZN7CMatrixaSERKS_
lea ecx, [esp + 8]
mov dword ptr [esp + 058h], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
loc_50b5b5:
mov ecx, dword ptr [esp + 050h]
pop edi
mov dword ptr fs:[0], ecx
pop esi
add esp, 054h
ret 018h
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
