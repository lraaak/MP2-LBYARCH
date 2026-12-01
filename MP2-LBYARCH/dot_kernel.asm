section .text
bits 64
default rel
global dot_asm

dot_asm:
    xorps xmm0, xmm0
    xor rax, rax
    movsxd r8, r8d
    test r8, r8
    jle .done

.loop:
    movss xmm1, [rcx + rax*4]
    mulss xmm1, [rdx + rax*4]
    addss xmm0, xmm1
    inc rax
    cmp rax, r8
    jl .loop

.done:
    movss [r9], xmm0
    ret