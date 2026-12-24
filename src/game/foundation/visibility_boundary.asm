; Preserve original5114f0's exact caller-home DWORD,including unwritten bytes.
; Slot4 receives incoming [entry_rsp+8]. Do not substitute a local or initialize it.
option casemap:none
PUBLIC Visibility_Qword_Boundary
.code
Visibility_Qword_Boundary PROC FRAME
    DB 40h
    push rbx
    .pushreg rbx
    sub rsp,20h
    .allocstack 20h
    .endprolog
    mov rax,[rcx]
    mov rbx,r8
    lea r8,[rsp+30h]
    call QWORD PTR [rax+20h]
    movsxd rcx,DWORD PTR [rsp+30h]
    mov [rbx],rcx
    add rsp,20h
    pop rbx
    ret
Visibility_Qword_Boundary ENDP
END
