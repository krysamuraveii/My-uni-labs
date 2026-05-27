bits 64
section .data
	size: db 5
	align 8
	matrix: 		dq 5, 2, 9, 1, 3
			dq 4, 8, 7, 6, 0
			dq 1, 3, 5, 7, 9
			dq 2, 4, 6, 8, 0
			dq 9, 8, 7, 6, 9
	sort_order: db 1
section .text
global _start
_start:
	movzx rcx, byte [size]
	lea rbx, [matrix]
	movzx r15, byte [sort_order]
	
	mov rax, rcx
	shl rax, 3
	mov r8, rax

	mov rax, rcx
	shl rax, 1
	dec rax
	mov r14, rax

	mov rdi, 0
loop_diagonals:
	cmp rdi, r14
	jge end_prog
	
	mov r9, r8
	add r9, 8
	mov r12, 0
	cmp rdi, rcx
	jl .diag_start_lower

	mov rax, rdi
	sub rax, rcx
	inc rax
	mov r12, rcx
	sub r12, rax

	mov r13, rbx
	mov rdx, rax
	shl rdx, 3
	add r13, rdx
	jmp .calc_sort
.diag_start_lower:
	mov r12, rcx
	sub r12, rdi

	mov r13, rbx
	mov rax, rdi
	imul rax, r8
	add r13, rax
.calc_sort:
	cmp r12, 2
	jl .next_diagonal

	push rdi
	push rcx
	push r8
	push r14
	push r15
	push rbx
	push r9
	push r12
	push r13
	
	call sort_odd_even

	pop r13
	pop r12
	pop r9
	pop rbx
	pop r15
	pop r14
	pop r8
	pop rcx
	pop rdi
.next_diagonal:
	inc rdi
	jmp loop_diagonals
sort_odd_even:
	push r12
	push r13
	push r14
	push r15
	push r8
	push r9
	push rsi
	push rdi
	push r10
	mov r14, 0
.sort_way:
	mov r14, 0
	mov r10, 0
.phase_even:
	mov rax, r10
	inc rax
	cmp rax, r12
	jge .phase_odd

	mov rax, r10
	imul rax, r9
	add rax, r13
	mov rsi, rax
	
	mov rax, r10
	inc rax
	imul rax, r9
	add rax, r13
	mov rdi, rax
	
	mov rax, [rsi]
	mov rdx, [rdi]
	
	cmp r15, 0
	je .check_asc_even
	cmp rax, rdx
	jge .no_swap_even
	jmp .do_swap_even
.check_asc_even:
	cmp rax, rdx
	jle .no_swap_even
.do_swap_even:
	mov [rsi], rdx
	mov [rdi], rax
	mov r14, 1
.no_swap_even:
	add r10, 2
	jmp .phase_even
.phase_odd:
	mov r10, 1
.phase_odd_loop:
	mov rax, r10
	inc rax
	cmp rax, r12
	jge .check_finished
	
	mov rax, r10
	imul rax, r9
	add rax, r13
	mov rsi, rax
	
	mov rax, r10
	inc rax
	imul rax, r9
	add rax, r13
	mov rdi, rax
		
	mov rax, [rsi]
	mov rdx, [rdi]
	
	cmp r15, 0
	je .check_asc_odd
	
	cmp rax, rdx
	jge .no_swap_odd
	jmp .do_swap_odd
.check_asc_odd:
	cmp rax, rdx
	jle .no_swap_odd
.do_swap_odd:
	mov [rsi], rdx
	mov [rdi], rax
	mov r14, 1
.no_swap_odd:
	add r10, 2
	jmp .phase_odd_loop
.check_finished:
	test r14, r14
	jz .sort_done
	jmp .sort_way
.sort_done:
	pop r10
	pop rdi
	pop rsi
	pop r9
	pop r8
	pop r15
	pop r14
	pop r13
	pop r12
	ret
end_prog:
	mov eax, 60
	mov edi, 0
	syscall
err:
	mov eax, 60
	mov edi, 1
	syscall
