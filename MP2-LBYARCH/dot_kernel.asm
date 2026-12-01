section .text
bits 64
default rel
global dot_asm

dot_asm:
    xorpd xmm0, xmm0
    xor rax, rax
    movsxd r8, r8d
    test r8, r8
    jle .done

.loop:
    movsd xmm1, [rcx + rax*8]
    mulsd xmm1, [rdx + rax*8]
    addsd xmm0, xmm1
    inc rax
    cmp rax, r8
    jl .loop

.done:
    movsd [r9], xmm0
    ret