; Native Win64 translation of 140178a00/140178ac0.
; Keep the original unwritten dword at entry RSP-0Ch, not a guessed threshold.
; Only the original image-cell accesses become explicit owned arguments.
option casemap:none
PUBLIC Native_Water_Quality_Request
PUBLIC Native_Water_Quality_Capability
.code
Native_Water_Quality_Request PROC FRAME
    sub rsp,18h
    .allocstack 18h
    .endprolog
    mov r9,r8
    movzx r8d,dx
    mov edx,3
    mov DWORD PTR [rsp],0
    mov DWORD PTR [rsp+4],103h
    mov DWORD PTR [rsp+8],200h
    cmp r8d,DWORD PTR [rsp+0Ch]
    jge request_done
    mov eax,edx
request_loop:
    test rax,rax
    jle request_done
    dec rax
    dec edx
    cmp r8d,DWORD PTR [rsp+rax*4]
    jl request_loop
request_done:
    cmp ecx,edx
    cmovg ecx,edx
    mov DWORD PTR [r9],ecx
    add rsp,18h
    ret
Native_Water_Quality_Request ENDP
Native_Water_Quality_Capability PROC FRAME
    sub rsp,18h
    .allocstack 18h
    .endprolog
    movzx edx,cx
    mov eax,3
    mov DWORD PTR [rsp],0
    mov DWORD PTR [rsp+4],103h
    mov DWORD PTR [rsp+8],200h
    cmp edx,DWORD PTR [rsp+0Ch]
    jge capability_done
    mov ecx,eax
    nop
capability_loop:
    test rcx,rcx
    jle capability_done
    dec rcx
    dec eax
    cmp edx,DWORD PTR [rsp+rcx*4]
    jl capability_loop
capability_done:
    add rsp,18h
    ret
Native_Water_Quality_Capability ENDP
END
