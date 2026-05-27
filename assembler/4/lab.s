bits	64
default rel
section .data
msg1:
	db "Input x and accuracy: ", 0
msg2:
	db "%lf %lf", 0
msg3:
	db "ln(x+sqrt(1+x^2)) = %.10g", 10, 0
msg4:
	db "myln(x) = %.10g", 10, 0
msg5:
	db "n=%d term=%.10g", 10, 0
err_x:
	db "Error: |x| must be < 1", 10, 0
err_file:
	db "Error: cannot open file", 10, 0
err_inp:
	db "Error: invalid input", 10, 0
err_args:
	db "Usage: ./lab4 <output_file>", 10, 0
mode_w: 
	db "w", 0
one:
	dq 1.0
six:
	dq 6.0
section .text
extern printf
extern scanf
extern sqrt
extern log
extern fabs
extern fopen
extern fprintf
extern fclose
global main
my_long_ln:
	push rbp
	mov rbp, rsp
	sub rsp, 128
	
	movsd [rbp-16], xmm0
	movsd [rbp-24], xmm1
	mov [rbp-32], rdi
	
	movsd xmm0, [rbp-16]
	movsd [rbp-40], xmm0

	movsd xmm0, [rbp-16]
	mulsd xmm0, [rbp-16]
	mulsd xmm0, [rbp-16]
	xorps xmm1, xmm1
	subsd xmm1, [one]
	mulsd xmm0, xmm1
	movsd xmm2, [six]
	divsd xmm0, xmm2
	movsd [rbp-48], xmm0

	mov dword [rbp-52], 1
.loop:
	movsd xmm0, [rbp-48]
	call fabs
	movsd xmm1, [rbp-24]
	comisd xmm0, xmm1
	jb .finish

	movsd xmm5, [rbp-48]
	addsd xmm5, [rbp-40]
	movsd [rbp-40], xmm5

	mov rdi, [rbp-32]
	lea rsi, [msg5]
	mov edx, [rbp-52]
	movsd xmm0, [rbp-48]
	mov al, 1
	call fprintf

	inc dword [rbp-52]

	mov eax, [rbp-52]
	shl eax, 1
	mov ecx, eax
	dec ecx
	mov edx, ecx
	imul edx, ecx

	lea ecx, [eax+1]
	imul eax, ecx

	cvtsi2sd xmm0, edx
	cvtsi2sd xmm1, eax
	divsd xmm0, xmm1

	movsd xmm2, [rbp-16]
	mulsd xmm2, xmm2
	mulsd xmm0, xmm2
	
	movsd xmm3, [one]
	xorps xmm4, xmm4
	subsd xmm4, xmm3
	mulsd xmm0, xmm4

	movsd xmm2, [rbp-48]
	mulsd xmm2, xmm0
	movsd [rbp-48], xmm2
	jmp .loop
.finish:
	movsd xmm0, [rbp-40]
	leave
	ret
main:
	push rbp
	mov rbp, rsp
	sub rsp, 128

	cmp rdi, 2
	jl .err_args
	mov rax, [rsi+8]
	mov [rbp-8], rax

	lea rdi, [msg1]
	xor eax, eax
	call printf

	lea rdi, [msg2]
	lea rsi, [rbp-16]
	lea rdx, [rbp-24]
	xor eax, eax
	call scanf
	cmp rax, 2
	jne .err_inp

	movsd xmm0, [rbp-16]
	call fabs
	movsd xmm1, [one]
	comisd xmm0, xmm1
	ja .err_x

	movsd xmm0, [rbp-16]
	mulsd xmm0, xmm0
	movsd xmm1, [one]
	addsd xmm1, xmm0
	movsd xmm0, xmm1
	call sqrt
	addsd xmm0, [rbp-16]
	call log
	movsd [rbp-40], xmm0

	mov rdi, [rbp-8]
	lea rsi, [mode_w]
	call fopen
	test rax, rax
	jz .err_file
	mov [rbp-48], rax

	movsd xmm0, [rbp-16]
	movsd xmm1, [rbp-24]
	mov rdi, [rbp-48]
	call my_long_ln
	movsd [rbp-56], xmm0

	lea rdi, [msg3]
	movsd xmm0, [rbp-16]
	movsd xmm1, [rbp-40]
	mov al, 2
	call printf

	lea rdi, [msg4]
	movsd xmm0, [rbp-16]
	movsd xmm1, [rbp-56]
	mov al, 2
	call printf

	mov rdi, [rbp-48]
	call fclose
	xor eax, eax
	leave
	ret
.err_args:
	lea rdi, [err_args]
	xor eax, eax
	call printf
	mov eax, 1
	leave 
	ret
.err_inp:
	lea rdi, [err_inp]
	xor eax, eax
	call printf
	mov eax, 1
	leave
	ret
.err_x:
	lea rdi, [err_x]
	xor eax, eax
	call printf
	mov eax, 1
	leave
	ret
.err_file:
	lea rdi, [err_file]
	xor eax, eax
	call printf
	mov eax, 1
	leave
	ret
	
