/* Replay-only companion for Test 02. All absolute data accesses are rebased.
 * GNU as --32; ld -m elf_i386 -Ttext 0x467a00 --oformat binary -e replay_shim.
 * Preserve original replay update call, playback index and countdown. */
.intel_syntax noprefix
.code32
.text
.global replay_shim
replay_shim:
    pushfd
    pushad
    sub esp,28
    mov ebp,DWORD PTR [esp+68] /* original cdecl camera-mode argument */
    call .base
.base:
    pop ebx
    sub ebx,OFFSET FLAT:.base
    /* Mode 1's camera renderer adds a phase-scaled delta in place.
       Save the base before the original render, and its committed result after. */
    mov eax,[ebx+0x539e0e]
    mov [esp],eax
    mov eax,[ebx+0x539e12]
    mov [esp+4],eax
    mov eax,[ebx+0x539e16]
    mov [esp+8],eax
    call 0x467858
    mov esi,eax
    push ebp
    call 0x420eba
    add esp,4
    mov eax,[ebx+0x539e0e]
    mov [esp+12],eax
    mov eax,[ebx+0x539e12]
    mov [esp+16],eax
    mov eax,[ebx+0x539e16]
    mov [esp+20],eax
    call eligible
    test eax,eax
    jz done
    mov edi,14
wait_slot:
    call eligible
    test eax,eax
    jz done
    call 0x467858
    sub eax,esi
    cmp eax,34
    jae done
    cmp eax,edi
    jae slot
    call 0x41b138
    test eax,eax
    jnz done
    push 1
    call 0x467828
    jmp wait_slot
slot:
    lea ecx,[edi+6]
    cmp eax,ecx
    jae next_slot
    cmp DWORD PTR [ebx+0x479f5f],1
    jne next_slot
    call eligible
    test eax,eax
    jz done
    mov eax,[ebx+0x479f63]
    mov [esp+24],eax
    mov eax,2
    cmp edi,14
    je set_phase
    inc eax
set_phase:
    mov [ebx+0x479f63],eax
    cmp ebp,1
    jne render
    mov eax,[esp]
    mov [ebx+0x539e0e],eax
    mov eax,[esp+4]
    mov [ebx+0x539e12],eax
    mov eax,[esp+8]
    mov [ebx+0x539e16],eax
render:
    push ebp
    call 0x420eba
    add esp,4
    mov eax,[esp+24]
    mov [ebx+0x479f63],eax
    cmp ebp,1
    jne next_slot
    mov eax,[esp+12]
    mov [ebx+0x539e0e],eax
    mov eax,[esp+16]
    mov [ebx+0x539e12],eax
    mov eax,[esp+20]
    mov [ebx+0x539e16],eax
next_slot:
    add edi,14
    cmp edi,42
    jb wait_slot
done:
    add esp,28
    popad
    popfd
    ret
eligible:
    xor eax,eax
    cmp ebp,3
    ja ineligible
    cmp WORD PTR [ebx+0x479f4c],-1
    jne ineligible
    cmp WORD PTR [ebx+0x47a15c],1
    jne ineligible
    cmp WORD PTR [ebx+0x47a2f8],0
    jne ineligible
    cmp DWORD PTR [ebx+0x479f63],1
    jne ineligible
    mov cx,WORD PTR [ebx+0x47c151]
    cmp cx,WORD PTR [ebx+0x47c14f]
    jne ineligible
    mov cx,WORD PTR [ebx+0x531f50]
    cmp cx,-1
    je good
    test cl,0xc0
    jnz ineligible
good:
    inc eax
ineligible:
    ret
