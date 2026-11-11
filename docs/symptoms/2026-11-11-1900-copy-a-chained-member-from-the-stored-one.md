# Copy a chained member from the one stored

Family: order

**Symptom:** after `p->a = p->b = x;` the original has `mov edx, ecx` and stores through both registers, and cl stores
one register twice.

**Try:** `p->b = x; p->a = p->b;`. Matched `CConversations::DoneSettingUpConversation` (43adb0; neither chain order, nor
two stores of `x`, did).
