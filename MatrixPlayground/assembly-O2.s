	.build_version macos, 27, 0	sdk_version 27, 0
	.section	__TEXT,__text,regular,pure_instructions
	.globl	_dot_product                    ; -- Begin function dot_product
	.p2align	2
_dot_product:                           ; @dot_product
	.cfi_startproc
; %bb.0:
	cbz	x2, LBB0_3
; %bb.1:
	cmp	x2, #3
	b.hi	LBB0_4
; %bb.2:
	mov	x9, #0                          ; =0x0
	mov	w8, #0                          ; =0x0
	b	LBB0_13
LBB0_3:
	mov	w8, #0                          ; =0x0
	mov	x0, x8
	ret
LBB0_4:
	cmp	x2, #16
	b.hs	LBB0_6
; %bb.5:
	mov	x9, #0                          ; =0x0
	mov	w8, #0                          ; =0x0
	b	LBB0_10
LBB0_6:
	and	x9, x2, #0xfffffffffffffff0
	add	x8, x0, #32
	add	x10, x1, #32
	movi.2d	v0, #0000000000000000
	mov	x11, x9
	movi.2d	v1, #0000000000000000
	movi.2d	v2, #0000000000000000
	movi.2d	v3, #0000000000000000
LBB0_7:                                 ; =>This Inner Loop Header: Depth=1
	ldp	q4, q5, [x8, #-32]
	ldp	q6, q7, [x8], #64
	ldp	q16, q17, [x10, #-32]
	ldp	q18, q19, [x10], #64
	mla.4s	v0, v16, v4
	mla.4s	v1, v17, v5
	mla.4s	v2, v18, v6
	mla.4s	v3, v19, v7
	subs	x11, x11, #16
	b.ne	LBB0_7
; %bb.8:
	add.4s	v0, v1, v0
	add.4s	v1, v3, v2
	add.4s	v0, v1, v0
	addv.4s	s0, v0
	fmov	w8, s0
	cmp	x2, x9
	b.eq	LBB0_15
; %bb.9:
	tst	x2, #0xc
	b.eq	LBB0_13
LBB0_10:
	mov	x10, x9
	and	x9, x2, #0xfffffffffffffffc
	movi.2d	v0, #0000000000000000
	mov.s	v0[0], w8
	sub	x8, x10, x9
	lsl	x11, x10, #2
	add	x10, x1, x11
	add	x11, x0, x11
LBB0_11:                                ; =>This Inner Loop Header: Depth=1
	ldr	q1, [x11], #16
	ldr	q2, [x10], #16
	mla.4s	v0, v2, v1
	adds	x8, x8, #4
	b.ne	LBB0_11
; %bb.12:
	addv.4s	s0, v0
	fmov	w8, s0
	cmp	x2, x9
	b.eq	LBB0_15
LBB0_13:
	sub	x10, x2, x9
	lsl	x11, x9, #2
	add	x9, x1, x11
	add	x11, x0, x11
LBB0_14:                                ; =>This Inner Loop Header: Depth=1
	ldr	w12, [x11], #4
	ldr	w13, [x9], #4
	madd	w8, w13, w12, w8
	subs	x10, x10, #1
	b.ne	LBB0_14
LBB0_15:
	mov	x0, x8
	ret
	.cfi_endproc
                                        ; -- End function
.subsections_via_symbols
