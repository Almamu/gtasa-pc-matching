.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CTaskTimer11IsOutOfTimeEv:near
extern CTaskComplexSunbathe__CanSunbathe:near
extern _ZN18CInterestingEvents3AddENS_5ETypeEP7CEntity:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern g_InterestingEvents:byte
extern random:near
extern sub_632190:near
extern sub_638290:near
public CTaskComplexSunbathe__m20
public loc_639a09
public loc_639a16
public loc_639a3e
public loc_639a62
public loc_639a77
public loc_639aa0
public loc_639ae5
public loc_639afa
public loc_639b31
public loc_639b46
public loc_639b5b
public loc_639b7a
public loc_639b8c
public loc_639b9f
public loc_639ba8
public loc_639bc0
.text segment byte public use32 'CODE'
CTaskComplexSunbathe__m20:
push ebp
mov ebp, dword ptr [esp + 8]
mov eax, dword ptr [ebp + 0598h]
cmp eax, 016h
push esi
push edi
mov esi, ecx
je short loc_639a09
cmp eax, 5
jne short loc_639a16
loc_639a09:
push ebp
push 2
mov ecx, offset g_InterestingEvents
call near ptr _ZN18CInterestingEvents3AddENS_5ETypeEP7CEntity
loc_639a16:
mov ecx, dword ptr [esi + 8]
mov eax, dword ptr [ecx]
xor edi, edi
call dword ptr [eax + 010h]
add eax, 0FFFFFF36h
cmp eax, 0E4h
db 0Fh,087h,06Fh,01h,00h,00h ; ja 0x639b9f
db 0Fh,0B6h,088h ; movzx ecx, byte ptr [eax + 0x639bc0]
dd offset loc_639bc0
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x639ba8]
dd offset loc_639ba8
loc_639a3e:
mov al, byte ptr [esi + 0Dh]
test al, al
je short loc_639a77
mov ecx, esi
call near ptr sub_632190
test al, al
je near ptr loc_639ae5
mov edx, dword ptr [esi + 028h]
mov al, byte ptr [edx + 010h]
test al, al
je near ptr loc_639ae5
loc_639a62:
push ebp
push 01AEh
mov ecx, esi
call near ptr sub_638290
mov edi, eax
pop edi
pop esi
pop ebp
ret 4
loc_639a77:
mov eax, dword ptr [esi + 028h]
mov cl, byte ptr [eax + 010h]
test cl, cl
je short loc_639ae5
mov ecx, dword ptr [esi + 024h]
mov al, byte ptr [ecx + 010h]
test al, al
je short loc_639ae5
push ebp
push 01ACh
mov ecx, esi
call near ptr sub_638290
mov edi, eax
pop edi
pop esi
pop ebp
ret 4
loc_639aa0:
mov edx, dword ptr [esi + 024h]
mov al, byte ptr [edx + 010h]
test al, al
je short loc_639ae5
mov edi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
push 0186A0h
push 04E20h
call near ptr random
add esp, 8
push ebp
push 01A2h
mov ecx, esi
mov dword ptr [esi + 014h], edi
mov dword ptr [esi + 018h], eax
mov byte ptr [esi + 01Ch], 1
call near ptr sub_638290
mov edi, eax
pop edi
mov byte ptr [esi + 0Dh], 1
pop esi
pop ebp
ret 4
loc_639ae5:
push ebp
push 0516h
mov ecx, esi
call near ptr sub_638290
mov edi, eax
pop edi
pop esi
pop ebp
ret 4
loc_639afa:
mov eax, dword ptr [esi + 028h]
mov cl, byte ptr [eax + 010h]
test cl, cl
je short loc_639b46
call near ptr CTaskComplexSunbathe__CanSunbathe
test al, al
je near ptr loc_639a62
lea ecx, [esi + 014h]
call near ptr _ZNK10CTaskTimer11IsOutOfTimeEv
test al, al
jne near ptr loc_639a62
mov eax, dword ptr [esi + 020h]
test eax, eax
je short loc_639b31
cmp eax, 2
jne near ptr loc_639a62
loc_639b31:
push ebp
push 01ADh
mov ecx, esi
call near ptr sub_638290
mov edi, eax
pop edi
pop esi
pop ebp
ret 4
loc_639b46:
push ebp
push 0CAh
mov ecx, esi
call near ptr sub_638290
mov edi, eax
pop edi
pop esi
pop ebp
ret 4
loc_639b5b:
mov ecx, dword ptr [esi + 024h]
mov al, byte ptr [ecx + 010h]
test al, al
mov ecx, esi
push ebp
je short loc_639b7a
push 01A2h
call near ptr sub_638290
mov edi, eax
pop edi
pop esi
pop ebp
ret 4
loc_639b7a:
push 0516h
call near ptr sub_638290
mov edi, eax
pop edi
pop esi
pop ebp
ret 4
loc_639b8c:
push ebp
push 0516h
mov ecx, esi
call near ptr sub_638290
mov byte ptr [esi + 0Dh], 0
mov edi, eax
loc_639b9f:
mov eax, edi
pop edi
pop esi
pop ebp
ret 4
nop
loc_639ba8:
dd offset loc_639a3e
dd offset loc_639afa
dd offset loc_639aa0
dd offset loc_639b5b
dd offset loc_639b8c
dd offset loc_639b9f
loc_639bc0:
db 00h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h
db 05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h
db 05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h
db 05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h
db 05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h
db 05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h
db 05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h
db 05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h
db 05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h
db 05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h
db 05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h
db 05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h
db 05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h,05h
db 05h,05h,05h,05h,05h,05h,05h,05h,01h,05h,05h,05h,05h,05h,05h,05h
db 05h,05h,02h,03h,04h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
