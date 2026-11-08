# Recompute an expression, as Android does, to keep its local on the FPU stack

Family: floats

**Symptom:** a loop computes `f1` and `f2`, and the original keeps `f1` on the FPU stack (`fst [f1]`, compared from `st(0)`) and gives `f2` a stack slot, where ours stores `f1` and keeps `f2`: the frame is 4 bytes smaller, and every `[esp + N]` after it shifts (537 bytes off). Seen in `CPedGeometryAnalyser::GetIsLineOfSightClear(const CPed &, ...)` (`5f5a30`, #238), where the draft reused `f1` as `t = -f1 / fDot`.

**Try:** write the later use as Android does, recomputing the expression, `t = -(DotProduct(v1, normals[i]) + ds[i]) / fDot`. cl merges it with `f1`, and the merged value is what gets the slot: 16 bytes were left (the dot products' term order).
