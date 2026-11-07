# `cl` keeps a value in edx across a call into its own file

Family: locals

**Symptom:** around a call to a function of the same file, the original saves ebx and keeps a value in it (`mov ebx, [esp +
0x14]` ... `call` ... `mov [esi + 0x18], bl; inc ebx`), where `cl` 13 keeps it in edx (`mov edx, [esp + 0x10]` ...
`call` ... `mov [esi + 0x18], dl; inc edx`) and saves one register fewer.

**Try:** `cl` 13 knows which registers the callee uses when it has compiled it in the same file, so it keeps values in the
caller-saved registers the callee leaves alone. Defining the callee further down the file didn't change it (palquant.c's
`ExtractNodes` calling `RepresentativeColor`, #380). Not found a way round yet: the SDK's compiler (48 build 9044) doesn't
do this, so such a function stays a draft when its callee is in the same file.
