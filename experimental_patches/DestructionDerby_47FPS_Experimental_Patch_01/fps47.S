/* Experimental extra scene render, for exact original SHA-256 in patch.py.
 * GNU as --32; ld -m elf_i386 -Ttext 0x4678c4 --oformat binary.
 * Position-independent accesses: EBX holds load delta from preferred base.
 * Main game thread only, no timer or queue modifications. */
.intel_syntax noprefix
.code32
.text
.global shim
shim:
    pushfd
    pushad
    call .base
.base:
    pop ebx
    sub ebx, OFFSET FLAT:.base
    call eligible
    mov edi,eax
    call 0x467858             /* timeGetTime */
    mov esi,eax
    call 0x41a1a6             /* original render, always */
    test edi,edi
    jz done
wait_midpoint:
    call eligible
    test eax,eax
    jz done
    mov ax,WORD PTR [ebx+0x47c151]
    cmp ax,WORD PTR [ebx+0x47c14f]
    jne done                  /* real update takes precedence */
    call 0x467858
    sub eax,esi               /* wrap-safe unsigned elapsed */
    cmp eax,30
    jae done                  /* missed deadline: do not catch up */
    cmp eax,21
    jae midpoint
    call 0x41b138             /* original message pump */
    push 1
    call 0x467828             /* Sleep(1), stdcall */
    jmp wait_midpoint
midpoint:
    cmp DWORD PTR [ebx+0x479f5f],1
    jne done                  /* require original later timer phase */
    mov ax,WORD PTR [ebx+0x47c151]
    cmp ax,WORD PTR [ebx+0x47c14f]
    jne done
    push DWORD PTR [ebx+0x479f63]
    mov DWORD PTR [ebx+0x479f63],2
    call extra_render
    pop DWORD PTR [ebx+0x479f63]
done:
    popad
    popfd
    ret
eligible:
    xor eax,eax
    cmp DWORD PTR [ebx+0x479f67],0
    jne ineligible
    cmp WORD PTR [ebx+0x479f4c],-1
    jne ineligible
    cmp WORD PTR [ebx+0x47a15c],1
    jne ineligible
    cmp DWORD PTR [ebx+0x479f6b],0
    jne ineligible
    cmp DWORD PTR [ebx+0x479f73],0
    jne ineligible
    cmp DWORD PTR [ebx+0x479f51],0
    jne ineligible
    cmp WORD PTR [ebx+0x531f7e],0
    jg ineligible
    cmp WORD PTR [ebx+0x531f76],0
    jne ineligible
    cmp WORD PTR [ebx+0x531f78],0
    jne ineligible
    cmp DWORD PTR [ebx+0x531f48],0
    je ineligible
    cmp DWORD PTR [ebx+0x479f63],1
    jne ineligible
    inc eax
ineligible:
    ret
extra_render:
    /* Original prologue, then bypass one-shot input handling at 41a1af..41a1d6. */
    push ebp
    mov ebp,esp
    push ebx
    push esi
    push edi
    sub esp,4
    jmp 0x41a1d7
