# A template instance's statics where Android has literals

Family: data

**Symptom:** a call passes two floats loaded from memory where Android's source has literals, and the two constants hold
the same value at two addresses among a file's `__real@` constants, so they can't be `__real@` COMDATs (those fold into one).
`CTaskComplexInvestigateDisturbance::CreateNextSubTask` (`6749f0`) passes `[870188]` and `[87018c]`, both 2.0f, as the
fSlowDownDistance and fFollowNodeThresholdHeightChange of `new CTaskComplexSeekEntity<CEntitySeekPosCalculatorFixedPos>`,
where Android writes `2.0f, 2.0f`.

**Try:** the instance's own statics, which the template declares (`ms_fSlowDownDistance`,
`ms_fFollowNodeThresholdHeightChange`), defined in the file as `template <typename T> const float
CTaskComplexSeekEntity<T>::ms_f... = 2.0f;`. It matched; the names are **unconfirmed** (the labels are placeholders), and
another instance's use of them would confirm them.
