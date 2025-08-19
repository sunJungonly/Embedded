
Button.o:     file format elf32-littlearm


Disassembly of section .text.Button_Init:

00000000 <Button_Init>:
   0:	b480      	push	{r7}
   2:	b085      	sub	sp, #20
   4:	af00      	add	r7, sp, #0
   6:	60f8      	str	r0, [r7, #12]
   8:	60b9      	str	r1, [r7, #8]
   a:	4613      	mov	r3, r2
   c:	80fb      	strh	r3, [r7, #6]
   e:	68fb      	ldr	r3, [r7, #12]
  10:	68ba      	ldr	r2, [r7, #8]
  12:	601a      	str	r2, [r3, #0]
  14:	68fb      	ldr	r3, [r7, #12]
  16:	88fa      	ldrh	r2, [r7, #6]
  18:	809a      	strh	r2, [r3, #4]
  1a:	68fb      	ldr	r3, [r7, #12]
  1c:	2201      	movs	r2, #1
  1e:	80da      	strh	r2, [r3, #6]
  20:	bf00      	nop
  22:	3714      	adds	r7, #20
  24:	46bd      	mov	sp, r7
  26:	f85d 7b04 	ldr.w	r7, [sp], #4
  2a:	4770      	bx	lr

Disassembly of section .text.Button_GetState:

00000000 <Button_GetState>:
   0:	b580      	push	{r7, lr}
   2:	b084      	sub	sp, #16
   4:	af00      	add	r7, sp, #0
   6:	6078      	str	r0, [r7, #4]
   8:	687b      	ldr	r3, [r7, #4]
   a:	681a      	ldr	r2, [r3, #0]
   c:	687b      	ldr	r3, [r7, #4]
   e:	889b      	ldrh	r3, [r3, #4]
  10:	4619      	mov	r1, r3
  12:	4610      	mov	r0, r2
  14:	f7ff fffe 	bl	0 <HAL_GPIO_ReadPin>
  18:	4603      	mov	r3, r0
  1a:	60fb      	str	r3, [r7, #12]
  1c:	687b      	ldr	r3, [r7, #4]
  1e:	88db      	ldrh	r3, [r3, #6]
  20:	2b01      	cmp	r3, #1
  22:	d10a      	bne.n	3a <Button_GetState+0x3a>
  24:	68fb      	ldr	r3, [r7, #12]
  26:	2b00      	cmp	r3, #0
  28:	d107      	bne.n	3a <Button_GetState+0x3a>
  2a:	2002      	movs	r0, #2
  2c:	f7ff fffe 	bl	0 <HAL_Delay>
  30:	687b      	ldr	r3, [r7, #4]
  32:	2200      	movs	r2, #0
  34:	80da      	strh	r2, [r3, #6]
  36:	2301      	movs	r3, #1
  38:	e00f      	b.n	5a <Button_GetState+0x5a>
  3a:	687b      	ldr	r3, [r7, #4]
  3c:	88db      	ldrh	r3, [r3, #6]
  3e:	2b00      	cmp	r3, #0
  40:	d10a      	bne.n	58 <Button_GetState+0x58>
  42:	68fb      	ldr	r3, [r7, #12]
  44:	2b01      	cmp	r3, #1
  46:	d107      	bne.n	58 <Button_GetState+0x58>
  48:	2002      	movs	r0, #2
  4a:	f7ff fffe 	bl	0 <HAL_Delay>
  4e:	687b      	ldr	r3, [r7, #4]
  50:	2201      	movs	r2, #1
  52:	80da      	strh	r2, [r3, #6]
  54:	2302      	movs	r3, #2
  56:	e000      	b.n	5a <Button_GetState+0x5a>
  58:	2300      	movs	r3, #0
  5a:	4618      	mov	r0, r3
  5c:	3710      	adds	r7, #16
  5e:	46bd      	mov	sp, r7
  60:	bd80      	pop	{r7, pc}
