.intel_syntax noprefix

.file "crt1.s"

.section .text
	.global _start
	.type _start, @function

	.global __stack_end_stub
	.type __stack_end_stub, @function

	.extern main
	.type main, @function

	.extern _init
	.type _init, @function

	.extern _fini
	.type _fini, @function

	.extern __libc_start_main
	.type __libc_start_main, @function

	__stack_end_stub:
		endbr64
		ret

	_start:
		.cfi_startproc
		.cfi_undefined rip
		endbr64
		# "The content of this register is unspecified at process initialisation time, but the user code should mark the deepest stack frame by setting the frame pointer to zero"
		# zero the frame ptr
		xor rbp, rbp
		# load the main function ptr
		lea rdi, main
		# argc
		mov rsi, [rsp]
		# "a function pointer that the application should register with atexit (BA_OS)."
		# rtld_fini
		mov r9, rdx
		# upb_av (argv + envp)
		mov rdx, rsp
		add rdx, 0x8
		# align the stack ptr
		and rsp, -16
		# legacy init
		lea rcx, _init
		# legacy fini
		lea r8, _fini
		# begin "evil fucking thing I copied from godbolt"
		lea rax, __stack_end_stub
		mov rsp, rax
		# end
		call __libc_start_main
		ud2
		.cfi_endproc

# https://wiki.gentoo.org/wiki/Hardened/GNU_stack_quickstart
.section .note.GNU-stack, "", @progbits
