/* Experimental two extra scene renders, for exact original SHA-256 in patch.py.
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
    mov edi,14                /* first slot, relative to original render start */
wait_slot:
    call eligible
    test eax,eax
    jz done
    mov ax,WORD PTR [ebx+0x47c151]
    cmp ax,WORD PTR [ebx+0x47c14f]
    jne done                  /* real update takes precedence */
    call 0x467858
    sub eax,esi               /* wrap-safe unsigned elapsed */
    cmp eax,34
    jae done                  /* no late catch-up */
    cmp eax,edi
    jae slot
    call 0x41b138             /* original message pump */
    push 1
    call 0x467828             /* Sleep(1), stdcall */
    jmp wait_slot
slot:
    lea ecx,[edi+6]
    cmp eax,ecx
    jae next_slot             /* missed first slot: skip it */
    cmp DWORD PTR [ebx+0x479f5f],1
    jne next_slot             /* require later timer phase */
    mov ax,WORD PTR [ebx+0x47c151]
    cmp ax,WORD PTR [ebx+0x47c14f]
    jne done
    push DWORD PTR [ebx+0x479f63]
    mov eax,2
    cmp edi,14
    je set_phase
    inc eax                   /* phase 3: experimental extrapolation */
set_phase:
    mov DWORD PTR [ebx+0x479f63],eax
    call extra_render
    pop DWORD PTR [ebx+0x479f63]
next_slot:
    add edi,14
    cmp edi,42
    jb wait_slot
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
