.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _GeometryStreamGetSizeActual
public loc_74ce89
public loc_74ce97
public loc_74cea4
public loc_74ceb4
public loc_74cebf
public loc_74cec8
public loc_74cecd
.text segment byte public use32 'CODE'
_GeometryStreamGetSizeActual:
mov ecx, dword ptr [esp + 4]
push esi
push edi
mov eax, 010h
mov edx, dword ptr [ecx + 8]
test edx, 01000000h
jne short loc_74cec8
mov esi, dword ptr [ecx + 014h]
test esi, esi
je short loc_74ce97
test dl, 8
je short loc_74ce89
lea eax, [esi*4 + 010h]
loc_74ce89:
mov edx, dword ptr [ecx + 01Ch]
mov edi, dword ptr [ecx + 010h]
imul edx, esi
add edx, edi
lea eax, [eax + edx*8]
loc_74ce97:
mov edx, dword ptr [ecx + 018h]
test edx, edx
jle short loc_74cecd
mov ecx, dword ptr [ecx + 05Ch]
add ecx, 018h
loc_74cea4:
mov edi, dword ptr [ecx - 4]
add eax, 018h
test edi, edi
je short loc_74ceb4
lea edi, [esi + esi*2]
lea eax, [eax + edi*4]
loc_74ceb4:
cmp dword ptr [ecx], 0
je short loc_74cebf
lea edi, [esi + esi*2]
lea eax, [eax + edi*4]
loc_74cebf:
add ecx, 01Ch
dec edx
jne short loc_74cea4
pop edi
pop esi
ret
loc_74cec8:
mov eax, 028h
loc_74cecd:
pop edi
pop esi
ret
.text ends
end
