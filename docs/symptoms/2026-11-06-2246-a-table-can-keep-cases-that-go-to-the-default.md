# A table can keep cases that go to the default

Family: flow

**Symptom:** a jump table has leading entries going to the default code (`cmp eax, 6`), where yours starts further on (`add
eax, -2; cmp eax, 4`), or the reverse.

**Try:** Give those cases a body of their own. Measured on 13.00.9466 with a small test, at `/O2 /Gy /GX /MT`. `case 0:
return 3; case 1: return 3; case 2: return a(); ... default: return 3;` keeps the table from 0, and `case 0: case 1: default:
return 3;` trims it.
