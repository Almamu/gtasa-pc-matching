.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern RetrievePathFromShortcutFile:near
extern _ZN8CFileMgr5WriteEiPci:near
extern _ZdaPv:near
extern _Znaj:near
extern _Znwj:near
extern __imp__FindClose@4:byte
extern __imp__FindFirstFileA@8:byte
extern __imp__FindNextFileA@8:byte
extern __imp__GetFileAttributesA@4:byte
extern __imp__lstrcatA@8:byte
extern __imp__lstrcpyA@8:byte
extern __imp__lstrlenA@4:byte
extern _getAudioFileTypeByName:near
extern _strrchr:near
extern a_:byte
extern a_lnk:byte
extern strcasecmp:near
extern sub_4f4620:near
extern unk_859f7c:byte
public _writeSaUtraxDat
public _ZN16CUserTracksStuff15writeSaUtraxDatEPcPSt6vectorIP14tUserTrackInfoSaIS3_EEiPii
public loc_4f46af
public loc_4f4720
public loc_4f47a9
public loc_4f488e
public loc_4f490f
public loc_4f491d
public loc_4f49e6
public loc_4f4a09
.text segment byte public use32 'CODE'
_writeSaUtraxDat:
_ZN16CUserTracksStuff15writeSaUtraxDatEPcPSt6vectorIP14tUserTrackInfoSaIS3_EEiPii:
sub esp, 0154h
cmp dword ptr [esp + 0168h], 0Fh
mov dword ptr [esp + 8], ecx
jl short loc_4f46af
xor eax, eax
add esp, 0154h
ret 014h
loc_4f46af:
push ebx
mov ebx, dword ptr [esp + 015Ch]
push ebp
push esi
push edi
mov edi, dword ptr ds:[__imp__lstrlenA@4]
push ebx
call edi
add eax, 6
push eax
call near ptr _Znaj
add esp, 4
mov esi, eax
push ebx
push esi
call dword ptr ds:[__imp__lstrcpyA@8]
push offset a_
push esi
call dword ptr ds:[__imp__lstrcatA@8]
lea eax, [esp + 024h]
push eax
push esi
mov dword ptr [esp + 01Ch], 0
call dword ptr ds:[__imp__FindFirstFileA@8]
mov ebp, eax
push esi
mov dword ptr [esp + 024h], ebp
call near ptr _ZdaPv
add esp, 4
cmp ebp, -1
je near ptr loc_4f4a09
mov ebp, dword ptr [esp + 0174h]
jmp short loc_4f4720
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_4f4720:
cmp byte ptr [esp + 050h], 02Eh
je near ptr loc_4f49e6
test byte ptr [esp + 024h], 010h
je short loc_4f47a9
push ebx
call edi
lea ecx, [esp + 050h]
push ecx
mov esi, eax
call edi
lea edx, [esi + eax*1 + 2]
push edx
call near ptr _Znaj
add esp, 4
mov esi, eax
push ebx
push esi
call dword ptr ds:[__imp__lstrcpyA@8]
push offset unk_859f7c
push esi
call dword ptr ds:[__imp__lstrcatA@8]
lea eax, [esp + 050h]
push eax
push esi
call dword ptr ds:[__imp__lstrcatA@8]
mov ecx, dword ptr [esp + 0178h]
mov edx, dword ptr [esp + 0170h]
mov eax, dword ptr [esp + 016Ch]
inc ecx
push ecx
mov ecx, dword ptr [esp + 01Ch]
push ebp
push edx
push eax
push esi
call near ptr _writeSaUtraxDat
mov edx, dword ptr [esp + 014h]
add edx, eax
push esi
mov dword ptr [esp + 018h], edx
call near ptr _ZdaPv
add esp, 4
jmp near ptr loc_4f49e6
loc_4f47a9:
mov eax, dword ptr [esp + 0178h]
test eax, eax
jne near ptr loc_4f491d
lea ecx, [esp + 050h]
push 02Eh
push ecx
call near ptr _strrchr
add esp, 8
test eax, eax
je near ptr loc_4f491d
push offset a_lnk
push eax
call near ptr strcasecmp
add esp, 8
test eax, eax
jne near ptr loc_4f491d
push ebx
call edi
lea edx, [esp + 050h]
push edx
mov esi, eax
call edi
lea eax, [esi + eax*1 + 2]
push eax
call near ptr _Znaj
add esp, 4
mov esi, eax
push ebx
push esi
mov dword ptr [esp + 018h], esi
call dword ptr ds:[__imp__lstrcpyA@8]
push offset unk_859f7c
push esi
call dword ptr ds:[__imp__lstrcatA@8]
lea ecx, [esp + 050h]
push ecx
push esi
call dword ptr ds:[__imp__lstrcatA@8]
mov ecx, dword ptr [esp + 018h]
push esi
call near ptr RetrievePathFromShortcutFile
mov edx, dword ptr [esp + 010h]
push edx
mov esi, eax
call near ptr _ZdaPv
add esp, 4
test esi, esi
je near ptr loc_4f49e6
push esi
call dword ptr ds:[__imp__GetFileAttributesA@4]
cmp eax, -1
je near ptr loc_4f490f
test al, 010h
je short loc_4f488e
mov eax, dword ptr [esp + 0170h]
mov ecx, dword ptr [esp + 016Ch]
push 1
push ebp
push eax
push ecx
mov ecx, dword ptr [esp + 028h]
push esi
call near ptr _writeSaUtraxDat
mov ecx, dword ptr [esp + 014h]
add ecx, eax
push esi
mov dword ptr [esp + 018h], ecx
call near ptr _ZdaPv
add esp, 4
jmp near ptr loc_4f49e6
loc_4f488e:
mov ecx, dword ptr [esp + 018h]
push esi
call near ptr _getAudioFileTypeByName
test eax, eax
je short loc_4f490f
push esi
call edi
push 0Ch
mov dword ptr [esp + 014h], eax
call near ptr _Znwj
movzx ecx, word ptr [esp + 014h]
mov edx, dword ptr [ebp]
add esp, 4
mov dword ptr [eax], edx
mov dword ptr [esp + 010h], ecx
mov dword ptr [eax + 4], ecx
mov ecx, dword ptr [esp + 018h]
push esi
mov dword ptr [esp + 020h], eax
call near ptr _getAudioFileTypeByName
mov edx, dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 01Ch]
push edx
mov dword ptr [ecx + 8], eax
mov eax, dword ptr [esp + 0174h]
push esi
push eax
call near ptr _ZN8CFileMgr5WriteEiPci
add esp, 0Ch
lea ecx, [esp + 01Ch]
push ecx
mov ecx, dword ptr [esp + 0170h]
call near ptr sub_4f4620
mov ecx, dword ptr [esp + 014h]
mov eax, dword ptr [ebp]
mov edx, dword ptr [esp + 010h]
inc ecx
add eax, edx
mov dword ptr [ebp], eax
mov dword ptr [esp + 014h], ecx
loc_4f490f:
push esi
call near ptr _ZdaPv
add esp, 4
jmp near ptr loc_4f49e6
loc_4f491d:
mov ecx, dword ptr [esp + 018h]
lea eax, [esp + 050h]
push eax
call near ptr _getAudioFileTypeByName
test eax, eax
je near ptr loc_4f49e6
push ebx
call edi
lea ecx, [esp + 050h]
push ecx
mov esi, eax
call edi
lea edx, [esi + eax*1 + 2]
push edx
call near ptr _Znaj
add esp, 4
mov esi, eax
push ebx
push esi
call dword ptr ds:[__imp__lstrcpyA@8]
mov ebx, dword ptr ds:[__imp__lstrcatA@8]
push offset unk_859f7c
push esi
call ebx
lea eax, [esp + 050h]
push eax
push esi
call ebx
push esi
call edi
push 0Ch
mov dword ptr [esp + 014h], eax
call near ptr _Znwj
mov ecx, dword ptr [ebp]
mov ebx, eax
movzx eax, word ptr [esp + 014h]
add esp, 4
mov dword ptr [ebx], ecx
mov ecx, dword ptr [esp + 018h]
push esi
mov dword ptr [esp + 020h], ebx
mov dword ptr [esp + 014h], eax
mov dword ptr [ebx + 4], eax
call near ptr _getAudioFileTypeByName
mov edx, dword ptr [esp + 0170h]
mov dword ptr [ebx + 8], eax
mov ebx, dword ptr [esp + 010h]
push ebx
push esi
push edx
call near ptr _ZN8CFileMgr5WriteEiPci
push esi
call near ptr _ZdaPv
mov ecx, dword ptr [esp + 017Ch]
add esp, 010h
lea eax, [esp + 01Ch]
push eax
call near ptr sub_4f4620
mov ecx, dword ptr [esp + 014h]
mov eax, dword ptr [ebp]
inc ecx
add eax, ebx
mov ebx, dword ptr [esp + 0168h]
mov dword ptr [esp + 014h], ecx
mov dword ptr [ebp], eax
loc_4f49e6:
mov edx, dword ptr [esp + 020h]
lea ecx, [esp + 024h]
push ecx
push edx
call dword ptr ds:[__imp__FindNextFileA@8]
test eax, eax
jne near ptr loc_4f4720
mov eax, dword ptr [esp + 020h]
push eax
call dword ptr ds:[__imp__FindClose@4]
loc_4f4a09:
mov eax, dword ptr [esp + 014h]
pop edi
pop esi
pop ebp
pop ebx
add esp, 0154h
ret 014h
db 090h,090h,090h,090h,090h,090h
.text ends
end
