default rel
section .text
global gaussian_blur_asm

gaussian_blur_asm:
	push rbx
	push r12
	push r13
	push r14
	push r15
	mov r12d, ecx
	mov r13d, edx
	movsxd r14, r8d
	pxor xmm7, xmm7
	xor r15d, r15d
.y_loop:
	cmp r15d, r12d
	jge .done
	xor ebx, ebx
.x_loop:
	cmp ebx, r13d
	jge .next_row
	mov rax, r15
	imul rax, r14
	add rax, rdi
	mov r9, rax
	sub r9, r14
	mov r10, rax
	mov r11, rax
	add r11, r14
	
	movq xmm0, [r9 + rbx - 1]
	movq xmm1, [r9 + rbx]
	movq xmm2, [r9 + rbx + 1]
	movq xmm3, [r10 + rbx - 1]
	movq xmm4, [r10 + rbx]
	movq xmm5, [r10 + rbx + 1]
	movq xmm6, [r11 + rbx - 1]
	movq xmm8, [r11 + rbx]
	movq xmm9, [r11 + rbx + 1]

	punpcklbw xmm0, xmm7
	punpcklbw xmm1, xmm7
	punpcklbw xmm2, xmm7
	punpcklbw xmm3, xmm7
	punpcklbw xmm4, xmm7
	punpcklbw xmm5, xmm7
	punpcklbw xmm6, xmm7
	punpcklbw xmm8, xmm7
	punpcklbw xmm9, xmm7

	psllw xmm1, 1
	psllw xmm3, 1
	psllw xmm5, 1
	psllw xmm8, 1
	psllw xmm4, 2

	paddw xmm0, xmm1
	paddw xmm0, xmm2
	paddw xmm0, xmm3
	paddw xmm0, xmm4
	paddw xmm0, xmm5
	paddw xmm0, xmm6
	paddw xmm0, xmm8
	paddw xmm0, xmm9

	psrlw xmm0, 4
	packuswb xmm0, xmm0
	mov rcx, r15
	imul rcx, r13
	add rcx, rbx
	movq [rsi + rcx], xmm0
	add ebx, 8
	jmp .x_loop
.next_row:
	inc r15d
	jmp .y_loop
.done:
	pop r15
	pop r14
	pop r13
	pop r12
	pop rbx
	ret
