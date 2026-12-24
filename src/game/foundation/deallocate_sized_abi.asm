; Preserve native deallocator residual RAX at the recovered Win64 boundary.
; This is unspecified ABI data,not a success code or original CRT equivalence.
option casemap:none
EXTERN ?Deallocate_Sized@foundation@@YAXPEAX_K@Z:PROC
PUBLIC Deallocate_Sized_Raw_Abi
.code
Deallocate_Sized_Raw_Abi PROC
    jmp ?Deallocate_Sized@foundation@@YAXPEAX_K@Z
Deallocate_Sized_Raw_Abi ENDP
END
