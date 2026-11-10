.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _loadQuickTime:near
extern _loadWmvcore:near
extern _readSaUtraxDat:near
extern unk_8cbb3c:byte
public _ZN16CUserTracksStuff15InitializeUtraxEv
public loc_4f35ef
.text segment byte public use32 'CODE'
_ZN16CUserTracksStuff15InitializeUtraxEv:
push esi
mov esi, ecx
call near ptr _readSaUtraxDat
mov byte ptr [esi + 5], al
mov byte ptr [esi + 4], al
xor eax, eax
mov dword ptr [esi + 8], eax
mov byte ptr [esi + 0Ch], al
mov byte ptr [esi + 9], 1
mov byte ptr [esi + 0Ah], 1
call near ptr _loadWmvcore
mov byte ptr [esi + 0Bh], al
call near ptr _loadQuickTime
mov byte ptr [esi + 0Ch], al
test al, al
pop esi
mov al, 1
jne short loc_4f35ef
mov dword ptr ds:[unk_8cbb3c], 3
loc_4f35ef:
ret
.text ends
end
