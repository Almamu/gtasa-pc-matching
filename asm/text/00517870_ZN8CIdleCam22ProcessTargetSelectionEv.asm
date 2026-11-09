.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z13FindPlayerPedi:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZN8CIdleCam9SetTargetEP7CEntity:near
extern _ZN8CIdleCam15SetTargetPlayerEv:near
extern g_InterestingEvents:byte
extern sub_517770:near
extern sub_6028a0:near
extern sub_602960:near
extern sub_6029c0:near
extern unk_858c54:byte
public _ZN8CIdleCam22ProcessTargetSelectionEv
public loc_51789d
public loc_5178bb
public loc_5178f4
public loc_517907
public loc_517927
public loc_517940
public loc_517943
public loc_517944
public loc_517967
public loc_51799b
public loc_5179ba
public loc_5179d7
.text segment byte public use32 'CODE'
_ZN8CIdleCam22ProcessTargetSelectionEv:
sub esp, 8
push ebx
push esi
push edi
push -1
mov esi, ecx
call near ptr _Z13FindPlayerPedi
fild dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov edi, eax
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add esp, 4
test eax, eax
mov dword ptr [esp + 010h], edi
jge short loc_51789d
fadd dword ptr ds:[unk_858c54]
loc_51789d:
cmp dword ptr [esi + 058h], 3
fsub dword ptr [esi + 034h]
fst dword ptr [esp + 0Ch]
je short loc_5178bb
mov eax, dword ptr [esi + 054h]
test eax, eax
jg short loc_5178bb
fdiv dword ptr [esi + 084h]
fst dword ptr [esp + 0Ch]
loc_5178bb:
fcomp dword ptr [esi + 038h]
mov bl, 1
fnstsw ax
test ah, 041h
jne short loc_517944
push ebp
mov ecx, offset g_InterestingEvents
call near ptr sub_6029c0
mov ecx, offset g_InterestingEvents
call near ptr sub_6028a0
mov ebp, eax
test ebp, ebp
jne short loc_517907
mov eax, dword ptr [esi]
test eax, eax
je short loc_5178f4
push eax
mov ecx, esi
call near ptr sub_517770
test al, al
jne short loc_517943
loc_5178f4:
cmp dword ptr [esi], edi
je short loc_517943
cmp dword ptr [esi + 058h], 3
jne short loc_517940
mov ecx, esi
call near ptr _ZN8CIdleCam15SetTargetPlayerEv
jmp short loc_517943
loc_517907:
mov edi, dword ptr [ebp + 8]
cmp dword ptr [esi], edi
mov ecx, esi
push edi
jne short loc_517927
call near ptr sub_517770
test al, al
jne short loc_517943
push ebp
mov ecx, offset g_InterestingEvents
call near ptr sub_602960
jmp short loc_517943
loc_517927:
call near ptr sub_517770
test al, al
je short loc_517943
cmp dword ptr [esi + 058h], 3
jne short loc_517940
push edi
mov ecx, esi
call near ptr _ZN8CIdleCam9SetTargetEP7CEntity
jmp short loc_517943
loc_517940:
mov byte ptr [esi + 078h], bl
loc_517943:
pop ebp
loc_517944:
cmp dword ptr [esi], 0
jne short loc_517967
mov ecx, dword ptr [esp + 010h]
push -1
mov byte ptr [esi + 078h], bl
mov dword ptr [esi], ecx
call near ptr _Z13FindPlayerPedi
add esp, 4
push eax
mov ecx, esi
call near ptr _ZN8CIdleCam9SetTargetEP7CEntity
mov byte ptr [esi + 078h], bl
loc_517967:
mov edx, dword ptr [esi]
push edx
mov ecx, esi
call near ptr sub_517770
test al, al
jne short loc_5179ba
fld dword ptr [esp + 0Ch]
fcomp dword ptr [esi + 038h]
fnstsw ax
test ah, 041h
jne short loc_5179ba
cmp dword ptr [esi + 058h], 3
jne short loc_51799b
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
push eax
mov ecx, esi
call near ptr _ZN8CIdleCam9SetTargetEP7CEntity
loc_51799b:
mov eax, dword ptr [esi + 054h]
test eax, eax
mov byte ptr [esi + 078h], bl
jle short loc_5179ba
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
push eax
mov ecx, esi
call near ptr _ZN8CIdleCam9SetTargetEP7CEntity
mov byte ptr [esi + 078h], bl
loc_5179ba:
mov eax, dword ptr [esi + 054h]
cmp eax, dword ptr [esi + 050h]
jle short loc_5179d7
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
push eax
mov ecx, esi
call near ptr _ZN8CIdleCam9SetTargetEP7CEntity
mov byte ptr [esi + 078h], bl
loc_5179d7:
pop edi
pop esi
pop ebx
add esp, 8
ret
db 090h,090h
.text ends
end
