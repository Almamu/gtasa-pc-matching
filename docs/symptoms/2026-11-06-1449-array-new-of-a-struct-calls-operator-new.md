# Array new of a plain struct calls operator new

Family: calls

**Symptom:** the original calls `_Znwj` and `_ZdlPv` (operator new and delete) for what Android writes as `new
DirectoryInfo[size]` and `delete[] m_pDirInfo`, while `_Znaj` and `_ZdaPv` exist in the executable too, so it looks as if the
source used plain `new` and `delete`.

**Try:** keep Android's `new T[n]` and `delete[]`. For a struct with no constructor or destructor `cl` calls `??2@YAPAXI@Z`
and `??3@YAXPAX@Z`, which went to `_Znwj` and `_ZdlPv` in `CDirectory::CDirectory(int32)` and `CDirectory::~CDirectory`.
