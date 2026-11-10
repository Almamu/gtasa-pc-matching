.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern AEAudioHardware:byte
extern AESoundManager:byte
extern _ZN14CAEAudioEntity20m_pAudioEventVolumesE:byte
extern _ZN15CAESoundManager15RequestNewSoundEP8CAESound:near
extern _ZN16CAEAudioHardware17IsSoundBankLoadedEts:near
extern _ZN8CAESound10InitialiseEssP14CAEAudioEntity7CVectorffffhtfs:near
extern _ZN8CAESound18StopSoundAndForgetEv:near
extern unk_859014:byte
extern unk_8cbec4:byte
extern unk_8cbec8:byte
extern unk_8cbecc:byte
public _ZN21CAEVehicleAudioEntity15PlayHornOrSirenEhhhR14cVehicleParams
public loc_4f9a49
public loc_4f9a7e
public loc_4f9a8d
public loc_4f9a90
public loc_4f9adc
public loc_4f9b08
public loc_4f9b29
public loc_4f9b52
public loc_4f9b64
public loc_4f9bc5
public loc_4f9be0
public loc_4f9be3
public loc_4f9c36
public loc_4f9c55
public loc_4f9c57
public loc_4f9c67
public loc_4f9c69
public loc_4f9c7d
public loc_4f9c7f
public loc_4f9ce9
public loc_4f9cec
public loc_4f9d1c
public loc_4f9d2b
public loc_4f9d2e
public loc_4f9d5c
public loc_4f9d96
public loc_4f9daf
public loc_4f9df8
public loc_4f9dfb
public loc_4f9e6b
public loc_4f9e84
.text segment byte public use32 'CODE'
_ZN21CAEVehicleAudioEntity15PlayHornOrSirenEhhhR14cVehicleParams:
sub esp, 0Ch
mov eax, dword ptr ds:[_ZN14CAEAudioEntity20m_pAudioEventVolumesE]
movsx edx, byte ptr [eax + 060h]
push ebx
push ebp
push esi
mov esi, ecx
movsx ecx, byte ptr [eax + 05Fh]
movsx eax, byte ptr [eax + 061h]
mov dword ptr [esp + 0Ch], ecx
xor ebx, ebx
push edi
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], edx
fstp dword ptr [esp + 018h]
fild dword ptr [esp + 010h]
mov dword ptr [esp + 010h], eax
mov al, byte ptr [esi + 090h]
db 03Ah,0C3h ; cmp al, bl
fstp dword ptr [esp + 014h]
fild dword ptr [esp + 010h]
fstp dword ptr [esp + 010h]
jne near ptr loc_4f9b64
cmp byte ptr [esp + 020h], bl
je near ptr loc_4f9b08
cmp byte ptr [esi + 0BEh], bl
jne near ptr loc_4f9b08
mov ecx, dword ptr [esi + 0178h]
cmp ecx, ebx
je short loc_4f9a49
call near ptr _ZN8CAESound18StopSoundAndForgetEv
mov dword ptr [esi + 0178h], ebx
loc_4f9a49:
mov ecx, dword ptr [esp + 014h]
push 011h
mov dword ptr [esi + 0C4h], ecx
push 04Ah
mov ecx, offset AEAudioHardware
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
jne short loc_4f9a7e
push 013h
push 08Ah
mov ecx, offset AEAudioHardware
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
je near ptr loc_4f9e84
loc_4f9a7e:
mov eax, dword ptr [esi + 4]
mov ecx, dword ptr [eax + 014h]
cmp ecx, ebx
je short loc_4f9a8d
lea eax, [ecx + 030h]
jmp short loc_4f9a90
loc_4f9a8d:
add eax, 4
loc_4f9a90:
mov edx, dword ptr [esi + 0C4h]
push ebx
push ebx
push ebx
push ebx
push 03F800000h
push 03F800000h
push 03F800000h
push edx
mov edx, dword ptr [eax]
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 4], edx
mov dword ptr [ecx + 8], eax
movsx cx, byte ptr [esi + 090h]
push esi
lea edi, [esi + 8]
push ecx
push 011h
mov ecx, edi
call near ptr _ZN8CAESound10InitialiseEssP14CAEAudioEntity7CVectorffffhtfs
mov dword ptr [esi + 024h], 03F800000h
loc_4f9adc:
mov edx, dword ptr ds:[unk_8cbec4]
push edi
mov ecx, offset AESoundManager
mov word ptr [esi + 05Eh], 4
mov dword ptr [esi + 020h], 040200000h
mov dword ptr [esi + 058h], edx
call near ptr _ZN15CAESoundManager15RequestNewSoundEP8CAESound
mov dword ptr [esi + 0178h], eax
jmp near ptr loc_4f9c57
loc_4f9b08:
fld dword ptr [esi + 0C4h]
fsub dword ptr ds:[unk_8cbecc]
fcom dword ptr ds:[unk_859014]
fnstsw ax
test ah, 041h
je short loc_4f9b29
fstp st(0)
fld dword ptr ds:[unk_859014]
loc_4f9b29:
mov ecx, dword ptr [esi + 0178h]
fst dword ptr [esi + 0C4h]
cmp ecx, ebx
je near ptr loc_4f9c55
fcom dword ptr ds:[unk_859014]
fnstsw ax
test ah, 041h
jne short loc_4f9b52
fstp dword ptr [ecx + 014h]
jmp near ptr loc_4f9c57
loc_4f9b52:
fstp st(0)
call near ptr _ZN8CAESound18StopSoundAndForgetEv
mov dword ptr [esi + 0178h], ebx
jmp near ptr loc_4f9c57
loc_4f9b64:
cmp byte ptr [esp + 020h], bl
je near ptr loc_4f9c36
cmp byte ptr [esi + 0BEh], bl
jne near ptr loc_4f9c57
db 03Ah,0C3h ; cmp al, bl
jle near ptr loc_4f9e84
cmp al, 9
jg near ptr loc_4f9e84
fld dword ptr [esp + 018h]
push 011h
fadd dword ptr [esi + 0A0h]
push 04Ah
mov ecx, offset AEAudioHardware
fstp dword ptr [esi + 0C4h]
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
jne short loc_4f9bc5
push 013h
push 08Ah
mov ecx, offset AEAudioHardware
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
je near ptr loc_4f9e84
loc_4f9bc5:
cmp dword ptr [esi + 0178h], ebx
jne near ptr loc_4f9e84
mov eax, dword ptr [esi + 4]
mov ecx, dword ptr [eax + 014h]
cmp ecx, ebx
je short loc_4f9be0
lea eax, [ecx + 030h]
jmp short loc_4f9be3
loc_4f9be0:
add eax, 4
loc_4f9be3:
mov ecx, dword ptr [esi + 0C4h]
push ebx
push ebx
push ebx
push ebx
push 03F800000h
push 03F800000h
push 03F800000h
push ecx
mov ecx, dword ptr [eax]
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
mov dword ptr [edx + 4], ecx
movsx cx, byte ptr [esi + 090h]
push esi
lea edi, [esi + 8]
mov dword ptr [edx + 8], eax
push ecx
push 011h
mov ecx, edi
call near ptr _ZN8CAESound10InitialiseEssP14CAEAudioEntity7CVectorffffhtfs
fld dword ptr [esi + 094h]
fstp dword ptr [esi + 024h]
jmp near ptr loc_4f9adc
loc_4f9c36:
cmp byte ptr [esi + 0BEh], bl
je short loc_4f9c57
mov ecx, dword ptr [esi + 0178h]
cmp ecx, ebx
je short loc_4f9c57
call near ptr _ZN8CAESound18StopSoundAndForgetEv
mov dword ptr [esi + 0178h], ebx
jmp short loc_4f9c57
loc_4f9c55:
fstp st(0)
loc_4f9c57:
cmp byte ptr [esp + 024h], bl
je short loc_4f9c67
cmp byte ptr [esp + 028h], bl
jne short loc_4f9c67
mov cl, 1
jmp short loc_4f9c69
loc_4f9c67:
xor cl, cl
loc_4f9c69:
cmp byte ptr [esi + 0BFh], bl
je short loc_4f9c7d
cmp byte ptr [esi + 0C0h], bl
jne short loc_4f9c7d
mov al, 1
jmp short loc_4f9c7f
loc_4f9c7d:
xor al, al
loc_4f9c7f:
db 03Ah,0CBh ; cmp cl, bl
mov ebp, dword ptr [esp + 010h]
je near ptr loc_4f9d96
db 03Ah,0C3h ; cmp al, bl
jne near ptr loc_4f9daf
push 011h
push 04Ah
mov ecx, offset AEAudioHardware
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
je near ptr loc_4f9e84
cmp dword ptr [esi + 017Ch], ebx
jne near ptr loc_4f9e84
mov eax, dword ptr [esp + 02Ch]
mov ecx, dword ptr [eax + 010h]
cmp word ptr [ecx + 022h], 01A7h
jne short loc_4f9d1c
push 028h
push 04Fh
mov ecx, offset AEAudioHardware
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
je near ptr loc_4f9e84
mov eax, dword ptr [esi + 4]
mov ecx, dword ptr [eax + 014h]
cmp ecx, ebx
je short loc_4f9ce9
lea eax, [ecx + 030h]
jmp short loc_4f9cec
loc_4f9ce9:
add eax, 4
loc_4f9cec:
mov ecx, dword ptr [eax]
push ebx
push ebx
push ebx
push ebx
push 03F800000h
push 03F800000h
push 03F800000h
push ebp
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
push esi
mov dword ptr [edx + 4], ecx
push 3
mov dword ptr [edx + 8], eax
push 028h
jmp short loc_4f9d5c
loc_4f9d1c:
mov eax, dword ptr [esi + 4]
mov ecx, dword ptr [eax + 014h]
cmp ecx, ebx
je short loc_4f9d2b
lea eax, [ecx + 030h]
jmp short loc_4f9d2e
loc_4f9d2b:
add eax, 4
loc_4f9d2e:
mov edx, dword ptr [eax]
push ebx
push ebx
push ebx
push ebx
push 03F800000h
push 03F800000h
push 03F800000h
push ebp
sub esp, 0Ch
mov ecx, esp
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
push esi
mov dword ptr [ecx + 4], edx
push 0Ah
mov dword ptr [ecx + 8], eax
push 011h
loc_4f9d5c:
lea edi, [esi + 8]
mov ecx, edi
call near ptr _ZN8CAESound10InitialiseEssP14CAEAudioEntity7CVectorffffhtfs
mov ecx, dword ptr ds:[unk_8cbec8]
mov dword ptr [esi + 058h], ecx
push edi
mov ecx, offset AESoundManager
mov dword ptr [esi + 024h], 03F800000h
mov word ptr [esi + 05Eh], 4
mov dword ptr [esi + 020h], 040400000h
call near ptr _ZN15CAESoundManager15RequestNewSoundEP8CAESound
mov dword ptr [esi + 017Ch], eax
jmp short loc_4f9daf
loc_4f9d96:
db 03Ah,0C3h ; cmp al, bl
je short loc_4f9daf
mov ecx, dword ptr [esi + 017Ch]
cmp ecx, ebx
je short loc_4f9daf
call near ptr _ZN8CAESound18StopSoundAndForgetEv
mov dword ptr [esi + 017Ch], ebx
loc_4f9daf:
cmp byte ptr [esp + 028h], bl
mov al, byte ptr [esi + 0C0h]
je near ptr loc_4f9e6b
db 03Ah,0C3h ; cmp al, bl
jne near ptr loc_4f9e84
push 011h
push 04Ah
mov ecx, offset AEAudioHardware
call near ptr _ZN16CAEAudioHardware17IsSoundBankLoadedEts
test al, al
je near ptr loc_4f9e84
cmp dword ptr [esi + 0180h], ebx
jne near ptr loc_4f9e84
mov eax, dword ptr [esi + 4]
mov ecx, dword ptr [eax + 014h]
cmp ecx, ebx
je short loc_4f9df8
lea eax, [ecx + 030h]
jmp short loc_4f9dfb
loc_4f9df8:
add eax, 4
loc_4f9dfb:
mov ecx, dword ptr [eax]
push ebx
push ebx
push ebx
push ebx
push 03F800000h
push 03F800000h
push 03F800000h
push ebp
sub esp, 0Ch
mov edx, esp
mov dword ptr [edx], ecx
mov ecx, dword ptr [eax + 4]
mov eax, dword ptr [eax + 8]
push esi
mov dword ptr [edx + 4], ecx
push 0Bh
lea edi, [esi + 8]
push 011h
mov ecx, edi
mov dword ptr [edx + 8], eax
call near ptr _ZN8CAESound10InitialiseEssP14CAEAudioEntity7CVectorffffhtfs
mov ecx, dword ptr ds:[unk_8cbec8]
mov dword ptr [esi + 058h], ecx
push edi
mov ecx, offset AESoundManager
mov dword ptr [esi + 024h], 03F800000h
mov word ptr [esi + 05Eh], 4
mov dword ptr [esi + 020h], 040400000h
call near ptr _ZN15CAESoundManager15RequestNewSoundEP8CAESound
mov dword ptr [esi + 0180h], eax
pop edi
pop esi
pop ebp
pop ebx
add esp, 0Ch
ret 010h
loc_4f9e6b:
db 03Ah,0C3h ; cmp al, bl
je short loc_4f9e84
mov ecx, dword ptr [esi + 0180h]
cmp ecx, ebx
je short loc_4f9e84
call near ptr _ZN8CAESound18StopSoundAndForgetEv
mov dword ptr [esi + 0180h], ebx
loc_4f9e84:
pop edi
pop esi
pop ebp
pop ebx
add esp, 0Ch
ret 010h
db 090h,090h
.text ends
end
