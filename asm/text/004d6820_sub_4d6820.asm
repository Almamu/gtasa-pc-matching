.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ClumpOffset:byte
public sub_4d6820
public loc_4d6840
public loc_4d6851
public loc_4d685b
public loc_4d6863
.text segment byte public use32 'CODE'
sub_4d6820:
mov eax, dword ptr [esp + 4]
mov ecx, dword ptr ds:[ClumpOffset]
mov eax, dword ptr [ecx + eax*1]
mov eax, dword ptr [eax]
test eax, eax
je short loc_4d6863
push esi
push edi
mov edi, dword ptr [esp + 010h]
db 08Dh,0A4h,024h,00h,00h,00h,00h ; lea esp, [esp]
loc_4d6840:
test edi, edi
mov esi, dword ptr [eax]
lea ecx, [eax - 4]
je short loc_4d6851
movzx edx, word ptr [ecx + 02Eh]
db 085h,0D7h ; test edi, edx
je short loc_4d685b
loc_4d6851:
test ecx, ecx
je short loc_4d685b
mov eax, dword ptr [ecx]
push 1
call dword ptr [eax]
loc_4d685b:
test esi, esi
mov eax, esi
jne short loc_4d6840
pop edi
pop esi
loc_4d6863:
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
