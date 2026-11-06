.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN4CPed16DisablePedSpeechEs:near
extern _ZN16CTaskSimpleBeHit9StartAnimEP4CPed:near
extern _ZN4CPed15EnablePedSpeechEv:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZNK4CPed8IsPlayerEv:near
public CTaskSimpleBeHit__m1C
public loc_620a30
public loc_620a5b
public loc_620a6a
public loc_620a6d
public loc_620a85
public loc_620ad3
public loc_620aec
public loc_620af4
.text segment byte public use32 'CODE'
CTaskSimpleBeHit__m1C:
push edi
mov edi, ecx
mov al, byte ptr [edi + 0Ch]
test al, al
je short loc_620a30
mov al, 1
pop edi
ret 4
loc_620a30:
mov eax, dword ptr [edi + 020h]
test eax, eax
push esi
mov esi, dword ptr [esp + 0Ch]
jne short loc_620a85
mov eax, dword ptr [edi + 8]
test eax, eax
je short loc_620a85
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne short loc_620a85
mov eax, dword ptr [esi + 014h]
test eax, eax
lea edx, [eax + 030h]
jne short loc_620a5b
lea edx, [esi + 4]
loc_620a5b:
mov eax, dword ptr [edi + 8]
mov ecx, dword ptr [eax + 014h]
test ecx, ecx
je short loc_620a6a
lea eax, [ecx + 030h]
jmp short loc_620a6d
loc_620a6a:
add eax, 4
loc_620a6d:
fld dword ptr [eax]
fsub dword ptr [edx]
fld dword ptr [eax + 4]
fsub dword ptr [edx + 4]
fxch st(1)
fchs
fxch st(1)
fpatan
fstp dword ptr [esi + 055Ch]
loc_620a85:
mov eax, dword ptr [edi + 024h]
test eax, eax
jne short loc_620af4
mov ecx, dword ptr [edi + 8]
test ecx, ecx
je short loc_620ad3
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
je short loc_620ad3
cmp dword ptr [esi + 0598h], 8
jne short loc_620ad3
push 1
mov ecx, esi
call near ptr _ZN4CPed16DisablePedSpeechEs
mov ecx, esi
call near ptr _ZN4CPed15EnablePedSpeechEv
push 0
push 0
push 0
push 03F800000h
push 03E8h
push 010h
mov ecx, esi
call near ptr _ZN4CPed3SayEtjfhhh
test ax, ax
jge short loc_620aec
loc_620ad3:
push 0
push 0
push 0
push 03F800000h
push 0
mov ecx, esi
push 0159h
call near ptr _ZN4CPed3SayEtjfhhh
loc_620aec:
push esi
mov ecx, edi
call near ptr _ZN16CTaskSimpleBeHit9StartAnimEP4CPed
loc_620af4:
pop esi
xor al, al
pop edi
ret 4
db 090h,090h,090h,090h,090h
.text ends
end
