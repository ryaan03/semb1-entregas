	.cpu cortex-m4
	.arch armv7e-m
	.fpu softvfp
	.eabi_attribute 20, 1
	.eabi_attribute 21, 1
	.eabi_attribute 23, 3
	.eabi_attribute 24, 1
	.eabi_attribute 25, 1
	.eabi_attribute 26, 1
	.eabi_attribute 30, 1
	.eabi_attribute 34, 1
	.eabi_attribute 18, 4
	.file	"seis.c"
	.text
	.align	1
	.global	soma6
	.syntax unified
	.thumb
	.thumb_func
	.type	soma6, %function
soma6:
	@ args = 8, pretend = 0, frame = 0
	@ frame_needed = 0, uses_anonymous_args = 0
	@ link register save eliminated.
	add	r0, r0, r1
	add	r0, r0, r2
	add	r0, r0, r3
	ldr	r3, [sp]
	add	r0, r0, r3
	ldr	r3, [sp, #4]
	add	r0, r0, r3
	bx	lr
	.size	soma6, .-soma6
	.ident	"GCC: (Arm GNU Toolchain 15.3.Rel1 (Build arm-15.149)) 15.3.1 20260627"
