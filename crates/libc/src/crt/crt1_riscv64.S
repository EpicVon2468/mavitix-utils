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
		ret

	_start:
		.cfi_startproc
		.cfi_undefined ra
		.option push
		.option norelax
		lla gp, __global_pointer$
		# 1: auipc gp, %pcrel_hi(__global_pointer$)
		# addi gp, gp, %pcrel_lo(1b)
		.option pop
		# set frame ptr to zero
		mv fp, zero
		# rtld_fini
		mv a5, a0
		# load main ptr
		la a0, main
		# argc
		lw a1, sp
		# ubp_av (argv + envp)
		addi a2, sp, 0x8 # [sp + 0x8]
		# legacy init
		la a3, _init
		# legacy fini
		la a4, _fini
		la a6, __stack_end_stub
		# stack ptr alignment
		andi sp, sp, -16
		call __libc_start_main
		unimp
		.cfi_endproc

# https://wiki.gentoo.org/wiki/Hardened/GNU_stack_quickstart
.section .note.GNU-stack, "", @progbits
