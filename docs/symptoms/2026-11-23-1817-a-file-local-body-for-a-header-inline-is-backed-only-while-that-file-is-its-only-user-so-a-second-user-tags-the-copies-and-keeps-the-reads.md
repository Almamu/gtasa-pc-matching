# A file-local body for a header inline is backed only while that file is its only user, so a second user tags the copies and keeps the reads

Family: calls

**Symptom:** a class's header declares an inline with no body, as Android's does, and one .cpp of another class
defines the body for itself, with a note that it is the only user. A later change finds the inline in a second file
(by libGTASA's columns, say) and gives that file its own copy of the body too.

**Try:** keep the second file's calls, and tag both copies FAKEMATCH, rather than going back to the member reads.
Camera.h declares `CCamera::GetViewMatrix()` with no body, as Android's does, and libGTASA has no out-of-line copy.
#3259 put the body in Sprite.cpp because Sprite.cpp was its only user, and Sprite.cpp has a copy of its own at 70cdd0
(Sprite.cpp:24-27). acc (#3950) then found the getter in occlusion.cpp. libGTASA's rows 68 and 93 (:11, :39) and 821,
822, 837 and 838 (:50, :52, :74, :76) are exact for `TheCamera.GetViewMatrix()` at tab depth, and the member would put
them 3 columns to the left
([11-23-1635](2026-11-23-1635-a-reference-accessor-of-a-global-object-leaves-no-inlined-record-so-only-the-columns-shift-shows-it.md)).
So acc gave occlusion.cpp a second file-local body. aud35 (#3963) found that this breaks CONTRIBUTING's rule that an
inline body lives in its class's own .h or .cpp (maintainer, #3045). Sprite.cpp being the only user was what let it
sit there, and that no longer holds. Going back to `m_viewMatrix` would trade a form the columns back for one they
contradict, so aud35 kept the six getter reads, tagged occlusion.cpp's body #3962 (occlusion.cpp:41-47), and made
Camera.h's comment above the declaration name both copies (Camera.h:780). The body costs 3 symbols in occlusion.cpp's
own stream, and no count-fragile unit compiles occlusion.cpp. #3962 says how to pay it off: the body goes in-class in
Camera.h and both file-local copies go. Camera has no upward count room, so that needs a backed payment.

The same audit set a rule for accessor choices with no libGTASA copy of the site. The access level alone doesn't back
one, because libGTASA's DWARF has no friend records. The class's own mobile code does, through inlined-call records,
and so does a DWARF-backed inline of that class using that accessor for that member. Both of acc's PC-only sites have
one of these
([11-21-0401](2026-11-21-0401-dw-at-accessibility-gives-the-access-section-of-a-declaration-nothing-defines.md)).
