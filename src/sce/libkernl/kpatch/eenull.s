# the start of an alarm's handler in user mode, copied to 0x00082000: a stack
# of its own, the handler, whose address is in $3, and system call -8

	.text
	.set	noreorder
	lui	$29, %hi(0x00081FC0)
	jalr	$3
	addiu	$29, $29, %lo(0x00081FC0)
	li	$3, -8
	syscall
	nop
	nop
	nop
	nop
	nop
