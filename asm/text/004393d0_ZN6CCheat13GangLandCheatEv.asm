.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11CPopulation30m_bOnlyCreateRandomGangMembersE:byte
extern unk_96915b:byte
public _ZN6CCheat13GangLandCheatEv
.text segment byte public use32 'CODE'
_ZN6CCheat13GangLandCheatEv:
mov al, byte ptr ds:[unk_96915b]
test al, al
sete al
test al, al
mov byte ptr ds:[unk_96915b], al
setne al
mov byte ptr ds:[_ZN11CPopulation30m_bOnlyCreateRandomGangMembersE], al
ret
db 090h,090h,090h,090h,090h,090h
.text ends
end
