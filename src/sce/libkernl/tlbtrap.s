/* libkernl.a member tlbtrap.o: the TLB refill and debug exception entries,
 * the launcher the refill entry erets into, and the return from a TLB
 * handler, which the kernel copies in as system call 84. An entry saves the
 * registers, then leaves exception level with an eret into the code that
 * calls the handler SetTLBHandler or SetDebugHandler was given.
 */


	.text
	.set	noreorder
	.set	noat
	.globl	_kTLBException
	.globl	_xlaunch
	.globl	_kExitTLBHandler
	.globl	_kDebugException

	.align	6
	.type	_kTLBException, @function
_kTLBException:
	lui	$26, %hi(EEREG)
	addiu	$26, $26, %lo(EEREG)

	sq	$1, 16($26)
	sq	$2, 32($26)
	sq	$3, 48($26)
	sq	$4, 64($26)
	sq	$5, 80($26)
	sq	$6, 96($26)
	sq	$7, 112($26)
	sq	$8, 128($26)
	sq	$9, 144($26)
	sq	$10, 160($26)
	sq	$11, 176($26)
	sq	$12, 192($26)
	sq	$13, 208($26)
	sq	$14, 224($26)
	sq	$15, 240($26)
	sq	$16, 256($26)
	sq	$17, 272($26)
	sq	$18, 288($26)
	sq	$19, 304($26)
	sq	$20, 320($26)
	sq	$21, 336($26)
	sq	$22, 352($26)
	sq	$23, 368($26)
	sq	$24, 384($26)
	sq	$25, 400($26)
	sq	$28, 448($26)
	sq	$29, 464($26)
	sq	$30, 480($26)
	sq	$31, 496($26)

	.set	at
	mfhi	$2
	sd	$2, EERH0
	mfhi1	$2
	sd	$2, EERH1
	mflo	$2
	sd	$2, EERL0
	mflo1	$2
	sd	$2, EERL1
	mfsa	$2
	sd	$2, EERSA
	.set	noat

	mfc0	$4, $12
	mfc0	$5, $13
	mfc0	$6, $14
	mfc0	$7, $8
	la	$8, EEREG
	.set	at
	sw	$6, EEEPC
	.set	noat

	lui	$1, %hi(_xlaunch)
	addiu	$1, $1, %lo(_xlaunch)
	mtc0	$1, $14
	sync.p

	mfc0	$1, $12
	li	$2, -2
	and	$1, $1, $2
	mtc0	$1, $12
	sync.p

	eret
_xlaunch:
	lw	$1, _kTLBRefillHandler
	lui	$29, %hi(EEREG)
	jalr	$1

	addiu	$29, $29, %lo(EEREG)
	li	$3, -84
	syscall
	.size	_kTLBException, . - _kTLBException

	.align	6

	.type	_kExitTLBHandler, @function
_kExitTLBHandler:
	mfc0	$1, $12
	li	$26, -28
	and	$1, $1, $26
	mtc0	$1, $12
	sync.p

	lw	$2, EEEPC
	mtc0	$2, $14
	sync.p

	ld	$2, EERH0
	mthi	$2
	ld	$2, EERH1
	mthi1	$2
	ld	$2, EERL0
	mtlo	$2
	ld	$2, EERL1
	mtlo1	$2
	ld	$2, EERSA
	mtsa	$2
	sync.p

	lui	$26, %hi(EEREG)
	addiu	$26, $26, %lo(EEREG)

	lq	$1, 16($26)
	lq	$2, 32($26)
	lq	$3, 48($26)
	lq	$4, 64($26)
	lq	$5, 80($26)
	lq	$6, 96($26)
	lq	$7, 112($26)
	lq	$8, 128($26)
	lq	$9, 144($26)
	lq	$10, 160($26)
	lq	$11, 176($26)
	lq	$12, 192($26)
	lq	$13, 208($26)
	lq	$14, 224($26)
	lq	$15, 240($26)
	lq	$16, 256($26)
	lq	$17, 272($26)
	lq	$18, 288($26)
	lq	$19, 304($26)
	lq	$20, 320($26)
	lq	$21, 336($26)
	lq	$22, 352($26)
	lq	$23, 368($26)
	lq	$24, 384($26)
	lq	$25, 400($26)
	lq	$28, 448($26)
	lq	$29, 464($26)
	lq	$30, 480($26)
	lq	$31, 496($26)

	mfc0	$26, $12
	ori	$26, $26, 0x13
	mtc0	$26, $12
	sync.p
	eret
	.size	_kExitTLBHandler, . - _kExitTLBHandler

	.align	6

	.type	_kDebugException, @function
_kDebugException:
	lui	$26, %hi(EEREG)
	addiu	$26, $26, %lo(EEREG)

	sq	$1, 16($26)
	sq	$2, 32($26)
	sq	$3, 48($26)
	sq	$4, 64($26)
	sq	$5, 80($26)
	sq	$6, 96($26)
	sq	$7, 112($26)
	sq	$8, 128($26)
	sq	$9, 144($26)
	sq	$10, 160($26)
	sq	$11, 176($26)
	sq	$12, 192($26)
	sq	$13, 208($26)
	sq	$14, 224($26)
	sq	$15, 240($26)
	sq	$16, 256($26)
	sq	$17, 272($26)
	sq	$18, 288($26)
	sq	$19, 304($26)
	sq	$20, 320($26)
	sq	$21, 336($26)
	sq	$22, 352($26)
	sq	$23, 368($26)
	sq	$24, 384($26)
	sq	$25, 400($26)
	sq	$28, 448($26)
	sq	$29, 464($26)
	sq	$30, 480($26)
	sq	$31, 496($26)

	.set	at
	mfhi	$2
	sd	$2, EERH0
	mfhi1	$2
	sd	$2, EERH1
	mflo	$2
	sd	$2, EERL0
	mflo1	$2
	sd	$2, EERL1
	mfsa	$2
	sd	$2, EERSA
	.set	noat

	mfc0	$4, $12
	mfc0	$5, $13
	mfc0	$6, $14
	mfc0	$7, $8
	mfc0	$8, $23
	la	$9, EEREG

	lui	$1, %hi(1f)
	addiu	$1, $1, %lo(1f)
	mtc0	$1, $14
	sync.p

	mfc0	$1, $12
	li	$2, -2
	and	$1, $1, $2
	mtc0	$1, $12
	sync.p

	eret
1:
	andi	$2, $5, 0x7c
	lui	$1, %hi(_kDebugHandler)
	addu	$1, $1, $2
	lw	$1, %lo(_kDebugHandler)($1)
	lui	$29, %hi(EEREG)
	jalr	$1
	addiu	$29, $29, %lo(EEREG)

	break	1023, 1023
	.size	_kDebugException, . - _kDebugException

/* the handlers' stack, whose top is the area the entries save the registers
 * in: the 32 general registers, then HI, HI1, LO, LO1, SA and the EPC */
	.bss
	.align	6
	.space	0x1000
hstack:
EEREG:
EER00:	.space	16
EERAT:	.space	16
EERV0:	.space	16
EERV1:	.space	16
EER04:	.space	16
EER05:	.space	16
EER06:	.space	16
EER07:	.space	16
EER08:	.space	16
EER09:	.space	16
EER10:	.space	16
EER11:	.space	16
EER12:	.space	16
EER13:	.space	16
EER14:	.space	16
EER15:	.space	16
EER16:	.space	16
EER17:	.space	16
EER18:	.space	16
EER19:	.space	16
EER20:	.space	16
EER21:	.space	16
EER22:	.space	16
EER23:	.space	16
EER24:	.space	16
EER25:	.space	16
EER26:	.space	16
EER27:	.space	16
EERGP:	.space	16
EERSP:	.space	16
EERFP:	.space	16
EERRA:	.space	16
EERH0:	.space	8
EERH1:	.space	8
EERL0:	.space	8
EERL1:	.space	8
EERSA:	.space	8
EEEPC:	.space	4
