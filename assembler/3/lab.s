bits	64
section .data
size equ 4096
input_name db "INPUT_FILE=", 0
errlist:
	times 2 dq err2, err255
	times 10 dq err13, err255
	times 3 dq err17, err255
	times 3 dq err21, err255
	times 14 dq err36, err255
	times 113 dq err150, err255
	dq err151, err255
	times 154 dq err255, err255
err2: db "No such file or directory!", 10
err13: db "Permission denied!", 10
err17: db "File exists!", 10
err21: db "Is a directory!", 10
err36: db "File name too long!", 10
err150: db "Program does not require parameters!", 10
err151: db "Error reading filename!", 10
err255: db "Unknown error!", 10
msg1: db "INPUT_FILE not set!", 10
msg1len equ $ - msg1
space_char db ' '
nl_char db 10

section .bss
fdr: resd 1
buf: resb size
target: resb 1

section .text
global _start
_start:
	lea rsi, [rsp + 8]
	mov rcx, [rsp]
	inc rcx
.skip_argv:
	add rsi, 8
	loop .skip_argv
.find_env:
	mov rdi, [rsi]
	test rdi, rdi
	jz .no_env
	mov rcx, 11
	lea rdx, [input_name]
.compare:
	mov al, [rdi]
	mov bl, [rdx]
	cmp al, bl
	jne .next_env
	inc rdi
	inc rdx
	loop .compare
	call process_file
	jmp .exit
.next_env:
	add rsi, 8
	jmp .find_env
.no_env:
	mov rax, 1
	mov rdi, 2
	lea rsi, [msg1]
	mov rdx, msg1len
	syscall
	mov rax, 60
	mov rdi, 1
	syscall
.exit:
	mov rax, 60
	xor rdi, rdi
	syscall
process_file:
	mov rax, 2
	xor rsi, rsi
	syscall
	cmp rax, 0
	jl .open_err
	mov [fdr], eax
	xor rbx, rbx
.read_loop:
	mov rax, 0
	mov edi, [fdr]
	lea rsi, [buf + rbx]
	mov rdx, 1
	syscall
	
	test rax, rax
	jz .file_end

	mov al, [buf + rbx]
	
	cmp al, 10
	je .line_done
	inc rbx
	jmp .read_loop
.line_done:
	lea rdi, [buf]
	mov rdx, rbx
	call process_line
	xor rbx, rbx
	jmp .read_loop
.file_end:
	test rbx, rbx
	jz .close

	lea rdi, [buf]
	mov rdx, rbx
	call process_line
.close:
	mov rax, 3
	mov edi, [fdr]
	syscall
	ret
.open_err:
	neg eax
	mov edi, eax
	call print_error
	mov rax, 60
	mov rdi, 1
	syscall
process_line:
	push rbx
	push r12
	push r13
	push r14

	mov r12, rdi
	mov r13, rdx

	xor r14, r14
.find_first:
	cmp r14, r13
	jge .empty_line
	
	mov al, [r12 + r14]
	cmp al, ' '
	je .skip_space
	cmp al, 9
	je .skip_space
	
	mov r8, r14
	jmp .find_first_end
.skip_space:
	inc r14
	jmp .find_first
.find_first_end:
	inc r14
	cmp r14, r13
	jge .first_done
	
	mov al, [r12 + r14]
	cmp al, ' '
	je .first_done
	cmp al, 9
	je .first_done
	jmp .find_first_end
.first_done:
	mov r9, r14
	sub r9, r8

	test r9, r9
	je .empty_line

	mov al, [r12 + r14 - 1]
	mov [target], al

	mov rax, 1
	mov rdi, 1
	lea rsi, [r12 + r8]
	mov rdx, r9
	syscall

	mov r10, 1
.process_words:
	cmp r14, r13
	jge .done
.skip_sep:
	cmp r14, r13
	jge .done
	
	mov al, [r12 + r14]
	cmp al, ' '
	je .next_sep
	cmp al, 9
	je .next_sep

	jmp .found_word
.next_sep:
	inc r14
	jmp .skip_sep
.found_word:
	mov r8, r14
.find_word_end:
	inc r14
	cmp r14, r13
	jge .word_end
	
	mov al, [r12 + r14]
	cmp al, ' '
	je .word_end
	cmp al, 9
	je .word_end
	
	jmp .find_word_end
.word_end:
	mov r9, r14
	sub r9, r8

	test r9, r9
	jz .process_words
	
	mov al, [r12 + r14 - 1]
	cmp al, [target]
	jne .skip_sep
	
	mov rax, 1
	mov rdi, 1
	lea rsi, [space_char]
	mov rdx, 1
	syscall
	
	mov rax, 1
	mov rdi, 1
	lea rsi, [r12 + r8]
	mov rdx, r9
	syscall

	jmp .process_words
.empty_line:
.done:
	mov rax, 1
	mov rdi, 1
	lea rsi, [nl_char]
	mov rdx, 1
	syscall
	pop r14
	pop r13
	pop r12
	pop rbx
	ret
print_error:
	cmp edi, 255
	jbe .ok
	mov edi, 255
.ok:
	mov rsi, [errlist+rdi*8]
	xor rdx, rdx
.len:
	cmp byte [rsi + rdx], 0
	je .print
	inc rdx
	jmp .len
.print:
	mov rax, 1
	mov rdi, 2
	syscall
	ret

