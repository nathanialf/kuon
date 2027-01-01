# runs an alarm's handler in user mode: CallHandler leaves exception level
# with an eret into the code InitAlarm copied to user memory (eenull.s), which
# comes back by system call 8, ReturnHandler

	.text
	.set	noreorder
	.set	noat
	.globl	CallHandler
	.globl	ReturnHandler

	.align	6
CallHandler:
	lui	$26, %hi(save_ra)
	sw	$31, %lo(save_ra)($26)
	lui	$26, %hi(save_sp)
	sw	$29, %lo(save_sp)($26)
	mtc0	$4, $14
	sync.p
	move	$3, $5
	move	$4, $6
	move	$5, $7
	move	$6, $8
	mfc0	$26, $12
	ori	$26, $26, 0x12
	mtc0	$26, $12
	sync.p
	eret

	.align	6
ReturnHandler:
	mfc0	$1, $12
	li	$26, -28
	and	$1, $1, $26
	mtc0	$1, $12
	sync.p
	lui	$26, %hi(save_ra)
	lw	$31, %lo(save_ra)($26)
	lui	$26, %hi(save_sp)
	jr	$31
	lw	$29, %lo(save_sp)($26)

	.bss
	.align	4
save_ra:
	.space	16
save_sp:
	.space	16
