# A jump table whose entries all go to one place

Family: flow

**Symptom:** the original bounds-checks and jumps through a table of four entries with the same target (CPad::GetPedWalkLeftRight),
where stacked `case 0: case 1: case 2: case 3:` labels give compares.

**Try:** a separate statement per case, identical ones included. The copies merge afterwards, and the table stays. A case with the
same code as `default` needs the same: IsEntityPointerValid only starts its table at 0 with its own `return false`.
