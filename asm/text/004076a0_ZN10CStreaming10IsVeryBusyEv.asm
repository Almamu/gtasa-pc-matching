.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CStreaming21ms_numModelsRequestedE:byte
extern _ZN9CRenderer17m_loadingPriorityE:byte
public _ZN10CStreaming10IsVeryBusyEv
public loc_4076b5
.text segment byte public use32 'CODE'
_ZN10CStreaming10IsVeryBusyEv:
mov al, byte ptr ds:[_ZN9CRenderer17m_loadingPriorityE]
test al, al
jne short loc_4076b5
cmp dword ptr ds:[_ZN10CStreaming21ms_numModelsRequestedE], 5
jg short loc_4076b5
xor eax, eax
ret
loc_4076b5:
mov eax, 1
ret
db 090h,090h,090h,090h,090h
.text ends
end
