.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _CAudioFileWindowsMedia__read
public _ZN13CAEWMADecoder10FillBufferEPvm
public loc_50282c
public loc_502871
public loc_502877
public loc_502880
public loc_5028f0
public loc_50292b
public loc_50294b
public loc_502955
public loc_50295b
public loc_502978
.text segment byte public use32 'CODE'
_CAudioFileWindowsMedia__read:
_ZN13CAEWMADecoder10FillBufferEPvm:
sub esp, 01Ch
push ebx
push ebp
mov ebp, dword ptr [esp + 02Ch]
xor eax, eax
push esi
mov ebx, ecx
mov ecx, dword ptr [ebx + 020020h]
push edi
xor edi, edi
cmp ecx, eax
mov dword ptr [esp + 01Ch], eax
mov dword ptr [esp + 028h], eax
mov dword ptr [esp + 024h], eax
mov dword ptr [esp + 020h], eax
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 010h], edi
mov dword ptr [esp + 018h], eax
jbe short loc_502880
cmp ecx, ebp
jae short loc_50282c
mov edi, dword ptr [esp + 030h]
mov edx, ecx
shr ecx, 2
lea esi, [ebx + 020h]
rep movsd
mov ecx, edx
and ecx, 3
rep movsb
mov ecx, dword ptr [ebx + 020020h]
mov dword ptr [esp + 010h], ecx
jmp short loc_502871
loc_50282c:
cmp ecx, eax
jbe short loc_502880
mov edi, dword ptr [esp + 030h]
lea eax, [ebx + 020h]
mov ecx, ebp
mov edx, ecx
shr ecx, 2
mov esi, eax
rep movsd
mov ecx, edx
and ecx, 3
rep movsb
mov ecx, dword ptr [ebx + 020020h]
sub ecx, ebp
mov edi, eax
mov eax, ecx
shr ecx, 2
lea esi, [ebx + ebp*1 + 020h]
rep movsd
mov ecx, eax
and ecx, 3
rep movsb
mov eax, dword ptr [ebx + 020020h]
mov dword ptr [esp + 010h], ebp
sub eax, ebp
loc_502871:
mov dword ptr [ebx + 020020h], eax
loc_502877:
mov edi, dword ptr [esp + 010h]
jmp short loc_502880
db 08Dh,049h,00h ; lea ecx, [ecx]
loc_502880:
cmp edi, ebp
jae near ptr loc_502978
mov eax, dword ptr [ebx + 020030h]
mov ecx, dword ptr [eax]
lea edx, [esp + 020h]
push edx
lea edx, [esp + 028h]
push edx
lea edx, [esp + 030h]
push edx
lea edx, [ebx + 018h]
push edx
lea edx, [ebx + 010h]
push edx
lea edx, [esp + 030h]
push edx
xor edx, edx
mov dx, word ptr [ebx + 020024h]
push edx
push eax
call dword ptr [ecx + 01Ch]
test eax, eax
jl near ptr loc_502978
mov ax, word ptr [ebx + 020024h]
cmp ax, word ptr [esp + 020h]
jne short loc_502880
mov eax, dword ptr [esp + 01Ch]
mov ecx, dword ptr [eax]
lea edx, [esp + 014h]
push edx
lea edx, [esp + 01Ch]
push edx
push eax
sub ebp, edi
call dword ptr [ecx + 01Ch]
mov ecx, dword ptr [esp + 014h]
cmp ecx, ebp
jb short loc_5028f0
mov ecx, ebp
loc_5028f0:
mov eax, dword ptr [esp + 030h]
mov esi, dword ptr [esp + 018h]
mov edx, ecx
shr ecx, 2
add edi, eax
rep movsd
mov ecx, edx
and ecx, 3
rep movsb
mov edx, dword ptr [esp + 014h]
cmp edx, ebp
jbe short loc_50294b
mov eax, edx
sub eax, ebp
cmp eax, 020000h
mov dword ptr [ebx + 020020h], eax
jbe short loc_50292b
mov dword ptr [ebx + 020020h], 020000h
loc_50292b:
mov ecx, dword ptr [ebx + 020020h]
mov eax, dword ptr [esp + 018h]
lea esi, [eax + ebp*1]
mov eax, ecx
shr ecx, 2
lea edi, [ebx + 020h]
rep movsd
mov ecx, eax
and ecx, 3
rep movsb
jmp short loc_502955
loc_50294b:
mov dword ptr [ebx + 020020h], 0
loc_502955:
cmp edx, ebp
jb short loc_50295b
mov edx, ebp
loc_50295b:
mov esi, dword ptr [esp + 010h]
mov eax, dword ptr [esp + 01Ch]
mov ecx, dword ptr [eax]
add esi, edx
push eax
mov dword ptr [esp + 014h], esi
call dword ptr [ecx + 8]
mov ebp, dword ptr [esp + 034h]
jmp near ptr loc_502877
loc_502978:
mov eax, edi
pop edi
pop esi
pop ebp
pop ebx
add esp, 01Ch
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
