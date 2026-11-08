.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CStreaming12ms_imageSizeE:byte
extern _ZN10CStreaming15ms_imageOffsetsE:byte
extern _ZN10CStreaming16ms_lastImageReadE:byte
extern unk_8e4c90:byte
extern unk_8e4c94:byte
extern unk_8e4c98:byte
extern unk_8e4c9c:byte
extern unk_8e4ca0:byte
extern unk_b71b60:byte
extern unk_b71b64:byte
public _sub_407860
public loc_407895
public loc_4078b0
public loc_4078c6
public loc_4078d2
public loc_4078dc
public loc_4078e2
public loc_4078ec
public loc_4078ff
public loc_407914
public loc_40791a
public loc_407928
public loc_40793d
public loc_407943
public loc_407951
public loc_407966
public loc_40796c
public loc_40797a
public loc_40798f
public loc_407995
public loc_4079a3
public loc_4079b8
public loc_4079be
public loc_4079cc
public loc_4079de
public loc_4079e4
public loc_4079f0
public loc_407a00
.text segment byte public use32 'CODE'
_sub_407860:
push ecx
mov eax, dword ptr ds:[_ZN10CStreaming16ms_lastImageReadE]
mov eax, dword ptr [eax*4 + _ZN10CStreaming15ms_imageOffsetsE]
mov ecx, dword ptr [esp + 8]
cmp ecx, eax
push ebx
push ebp
mov ebp, dword ptr ds:[_ZN10CStreaming12ms_imageSizeE]
mov dword ptr [esp + 8], 0FFFFFFFFh
mov ebx, 07FFFFFFFh
jbe short loc_407895
lea edx, [eax + ebp*1]
cmp ecx, edx
jbe near ptr loc_407a00
loc_407895:
mov eax, dword ptr ds:[unk_b71b60]
test eax, eax
je short loc_4078ff
push esi
push edi
mov edi, dword ptr ds:[unk_b71b64]
xor esi, esi
jmp short loc_4078b0
db 08Dh,09Bh,00h,00h,00h,00h ; lea ebx, [ebx]
loc_4078b0:
mov edx, dword ptr [esi*4 + _ZN10CStreaming15ms_imageOffsetsE]
cmp edx, -1
je short loc_4078ec
cmp ecx, edx
ja short loc_4078c6
mov eax, edx
sub eax, ecx
jmp short loc_4078d2
loc_4078c6:
mov ebp, dword ptr ds:[_ZN10CStreaming12ms_imageSizeE]
mov eax, ecx
sub eax, edx
sub eax, ebp
loc_4078d2:
cmp ecx, edi
jae short loc_4078dc
cmp edx, edi
ja short loc_4078ec
cmp ecx, edi
loc_4078dc:
jbe short loc_4078e2
cmp edx, edi
jb short loc_4078ec
loc_4078e2:
cmp eax, ebx
jge short loc_4078ec
mov ebx, eax
mov dword ptr [esp + 010h], esi
loc_4078ec:
inc esi
cmp esi, 6
jl short loc_4078b0
cmp dword ptr [esp + 010h], -1
pop edi
pop esi
jne near ptr loc_4079f0
loc_4078ff:
mov edx, dword ptr ds:[_ZN10CStreaming15ms_imageOffsetsE]
cmp edx, -1
je short loc_407928
cmp ecx, edx
ja short loc_407914
sub edx, ecx
mov eax, edx
jmp short loc_40791a
loc_407914:
mov eax, ecx
sub eax, edx
sub eax, ebp
loc_40791a:
cmp eax, ebx
jge short loc_407928
mov ebx, eax
mov dword ptr [esp + 8], 0
loc_407928:
mov edx, dword ptr ds:[unk_8e4c90]
cmp edx, -1
je short loc_407951
cmp ecx, edx
ja short loc_40793d
sub edx, ecx
mov eax, edx
jmp short loc_407943
loc_40793d:
mov eax, ecx
sub eax, edx
sub eax, ebp
loc_407943:
cmp eax, ebx
jge short loc_407951
mov ebx, eax
mov dword ptr [esp + 8], 1
loc_407951:
mov edx, dword ptr ds:[unk_8e4c94]
cmp edx, -1
je short loc_40797a
cmp ecx, edx
ja short loc_407966
sub edx, ecx
mov eax, edx
jmp short loc_40796c
loc_407966:
mov eax, ecx
sub eax, edx
sub eax, ebp
loc_40796c:
cmp eax, ebx
jge short loc_40797a
mov ebx, eax
mov dword ptr [esp + 8], 2
loc_40797a:
mov edx, dword ptr ds:[unk_8e4c98]
cmp edx, -1
je short loc_4079a3
cmp ecx, edx
ja short loc_40798f
sub edx, ecx
mov eax, edx
jmp short loc_407995
loc_40798f:
mov eax, ecx
sub eax, edx
sub eax, ebp
loc_407995:
cmp eax, ebx
jge short loc_4079a3
mov ebx, eax
mov dword ptr [esp + 8], 3
loc_4079a3:
mov edx, dword ptr ds:[unk_8e4c9c]
cmp edx, -1
je short loc_4079cc
cmp ecx, edx
ja short loc_4079b8
sub edx, ecx
mov eax, edx
jmp short loc_4079be
loc_4079b8:
mov eax, ecx
sub eax, edx
sub eax, ebp
loc_4079be:
cmp eax, ebx
jge short loc_4079cc
mov ebx, eax
mov dword ptr [esp + 8], 4
loc_4079cc:
mov eax, dword ptr ds:[unk_8e4ca0]
cmp eax, -1
je short loc_4079f0
cmp ecx, eax
ja short loc_4079de
sub eax, ecx
jmp short loc_4079e4
loc_4079de:
sub ecx, eax
sub ecx, ebp
mov eax, ecx
loc_4079e4:
cmp eax, ebx
jge short loc_4079f0
mov dword ptr [esp + 8], 5
loc_4079f0:
mov eax, dword ptr [esp + 8]
mov dword ptr ds:[_ZN10CStreaming16ms_lastImageReadE], eax
mov eax, dword ptr [eax*4 + _ZN10CStreaming15ms_imageOffsetsE]
loc_407a00:
pop ebp
pop ebx
pop ecx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
