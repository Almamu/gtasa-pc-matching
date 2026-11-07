.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN23CAEPedSpeechAudioEntity28GetVoiceAndTypeForSpecialPedEj:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
extern sub_4c7300:near
public _ZN23CAEPedSpeechAudioEntity10InitialiseEP7CEntity
public loc_4e6970
public loc_4e69b1
public loc_4e69c8
public loc_4e69cf
public loc_4e69d5
.text segment byte public use32 'CODE'
_ZN23CAEPedSpeechAudioEntity10InitialiseEP7CEntity:
mov eax, dword ptr [esp + 4]
push ebx
xor ebx, ebx
push esi
mov esi, ecx
mov dword ptr [esi + 4], eax
push edi
xor eax, eax
mov dword ptr [esi + 0A0h], ebx
mov dword ptr [esi + 0ACh], 0C2C80000h
mov word ptr [esi + 0B0h], 0FFFFh
mov word ptr [esi + 096h], bx
lea edi, [esi + 0B4h]
mov ecx, 013h
rep stosd
mov ecx, dword ptr [esi + 4]
mov byte ptr [esi + 098h], bl
mov byte ptr [esi + 099h], bl
mov byte ptr [esi + 09Ah], bl
mov byte ptr [esi + 09Bh], bl
mov byte ptr [esi + 09Ch], bl
movsx edi, word ptr [ecx + 022h]
cmp edi, ebx
jl near ptr loc_4e69d5
mov ecx, dword ptr [edi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ax, word ptr [ecx + 03Ch]
cmp ax, bx
mov word ptr [esi + 092h], ax
jl near ptr loc_4e69d5
db 066h,03Dh,06h,00h ; cmp ax, 6
jge short loc_4e69d5
db 066h,03Dh,05h,00h ; cmp ax, 5
jne short loc_4e69b1
mov ecx, dword ptr [ecx + 4]
push ecx
mov ecx, esi
call near ptr _ZN23CAEPedSpeechAudioEntity28GetVoiceAndTypeForSpecialPedEj
db 03Ah,0C3h ; cmp al, bl
je short loc_4e69d5
loc_4e6970:
mov edi, dword ptr [edi*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov ax, word ptr [edi + 03Ch]
cmp ax, bx
jl short loc_4e69d5
db 066h,03Dh,06h,00h ; cmp ax, 6
jge short loc_4e69d5
db 066h,03Dh,05h,00h ; cmp ax, 5
mov ecx, 1
je short loc_4e69cf
mov edi, dword ptr [edi + 028h]
cmp edi, 5
je short loc_4e69c8
cmp edi, 016h
je short loc_4e69c8
pop edi
mov word ptr [esi + 096h], bx
mov byte ptr [esi + 090h], cl
pop esi
pop ebx
ret 4
loc_4e69b1:
mov ax, word ptr [ecx + 042h]
cmp ax, bx
mov word ptr [esi + 094h], ax
jl short loc_4e69d5
call near ptr sub_4c7300
jmp short loc_4e6970
loc_4e69c8:
mov word ptr [esi + 096h], cx
loc_4e69cf:
mov byte ptr [esi + 090h], cl
loc_4e69d5:
pop edi
pop esi
pop ebx
ret 4
db 090h,090h,090h,090h,090h
.text ends
end
