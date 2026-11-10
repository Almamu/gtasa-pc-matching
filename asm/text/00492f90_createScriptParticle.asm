.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN11CTheScripts23ScriptEffectSystemArrayE:byte
extern __addScriptObject:near
extern unk_a44114:byte
extern unk_a44118:byte
public _ZN11CTheScripts21AddScriptEffectSystemEP10FxSystem_c
public loc_492f9f
public loc_492fb0
.text segment byte public use32 'CODE'
_ZN11CTheScripts21AddScriptEffectSystemEP10FxSystem_c:
mov cl, byte ptr ds:[_ZN11CTheScripts23ScriptEffectSystemArrayE]
xor eax, eax
test cl, cl
je short loc_492fb0
lea esp, [esp]
loc_492f9f:
cmp eax, 020h
jae short loc_492fb0
mov cl, byte ptr [eax*8 + unk_a44118]
inc eax
test cl, cl
jne short loc_492f9f
loc_492fb0:
mov ecx, dword ptr [esp + 4]
push 1
push eax
mov byte ptr [eax*8 + _ZN11CTheScripts23ScriptEffectSystemArrayE], 1
mov dword ptr [eax*8 + unk_a44114], ecx
call near ptr __addScriptObject
add esp, 8
ret
stc
.text ends
end
