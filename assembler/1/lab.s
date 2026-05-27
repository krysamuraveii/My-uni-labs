bits	64
; res = (a*(b+c)-d*(e+a))/ (d^2-c^2*b)
section	.data
res:
	dq	0
a:
	dw	10
b:
	dw	10
c:
	dd	10
d:
	dd	10
e:
	dd	10
section	.text
global	_start
_start:
	movsx	rbx, word[b]
	movsx	rcx, dword[c]
	movsx	rax, word[a]
	movsx	rsi, dword[e]
	movsx   rdx, dword[d]
	mov r8, rdx
	imul r8, rdx
	jo err
	mov r9, rcx
	imul r9, rcx
	imul r9, rbx
	sub r8, r9
	jo err
	or r8, r8
	jz err
	mov r10,rbx
	add r10, rcx
	jo err
	imul r10, rax
	mov r11, rsi
	add r11, rax
	jo err
	imul r11, rdx
	sub r10, r11
	jo err
	mov rax, r10
	cqo
	idiv r8
	mov [res], rax
	mov	eax, 60
	mov	edi, 0
	syscall
err:
	mov	eax, 60
	mov	edi, 1
	syscall
