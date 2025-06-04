int main(unsigned int a0, struct_0 **a1, struct_0 **a2)
{
	unsigned int v0;	  // [bp-0x1cc]
	struct_0 **v1;		  // [bp-0x1c8]
	struct_0 **v2;		  // [bp-0x1c4]
	unsigned int v3[100]; // [bp-0x1bc]
	unsigned int v4;	  // [bp-0x2c]
	void *v5;			  // [sp-0x2c]
	void *v6;			  // [bp-0x28]
	void *v7;			  // [bp-0x24]
	void *v8;			  // [bp-0x20]
	void *v9;			  // [bp-0x1c]
	void *v10;			  // [bp-0x18]
	unsigned int v11;	  // [bp-0x14]
	unsigned long v12;	  // ldt
	unsigned long v13;	  // gdt
	unsigned short v14;	  // gs
	void **v15;			  // edi
	unsigned int v16;	  // ecx
	char *v17;			  // eax
	char *v18;			  // eax
	char *v19;			  // edi
	unsigned int v20;	  // eax
	unsigned int v21;	  // cc_op
	unsigned int v22;	  // cc_dep2
	void *v23;			  // cc_ndep
	unsigned int v24;	  // ecx
	char *v25;			  // esi
	char *v26;			  // edi
	unsigned int v27;	  // eax
	unsigned int v28;	  // cc_op
	void *v29;			  // cc_dep2
	void *v30;			  // cc_ndep
	unsigned int v31;	  // ecx
	char *v32;			  // esi
	char *v33;			  // edi
	unsigned int v34;	  // eax
	unsigned int v35;	  // cc_op
	void *v36;			  // cc_dep2
	void *v37;			  // cc_ndep
	unsigned int v38;	  // ecx
	char *v39;			  // esi
	char *v40;			  // edi

	v2 = a1;
	v1 = a2;
	v11 = *((int *)x86g_use_seg_selector(v12, v13, (unsigned int)v14, 20));
	v5 = 0;
	v6 = 0;
	v7 = 0;
	v8 = 0;
	v9 = 0;
	v10 = 0;
	v15 = &v3;
	for (v16 = 100; v16; v15 += 1)
	{
		v16 -= 1;
		*(v15) = 0;
	}
	for (; *(v2); v2 += 1)
	{
		v17 = *(v2);
		v0 = 4294967295;
		do
		{
			if (!v0)
				break;
		} while (*(v17));
		memset(*(v2), 0, ~(v0)-1);
	}
	for (; *(v1); v1 += 1)
	{
		v18 = *(v1);
		v0 = 4294967295;
		do
		{
			if (!v0)
				break;
		} while (*(v18));
		memset(*(v1), 0, ~(v0)-1);
	}
	puts("----------------------------------------------------\n  Welcome to wil's crappy number storage service!   \n----------------------------------------------------\n Commands:                                          \n    store - store a number into the data storage    \n    read  - read a number from the data storage     \n    quit  - exit the program                        \n----------------------------------------------------\n   wil has reserved some storage :>                 \n----------------------------------------------------\n");
	while (true)
	{
		printf("Input command: ");
		v4 = 1;
		fgets(&v6, 20, stdin);
		v0 = 4294967295;
		v19 = &v6;
		do
		{
			if (!v0)
				break;
		} while (*(v19));
		v20 = ~(v0)-1;
		v21 = 6;
		v22 = 1;
		v23 = 0;
		(&(char)v4)[v20] = 0;
		v24 = 5;
		v25 = &v6;
		v26 = "store";
		do
		{
			if (!v24)
				break;
		} while (*(v25) == *(v26));
		v27 = x86g_calculate_condition(7, v21, v20, v22, v23) - x86g_calculate_condition(2, v21, v20, v22, v23) & 255;
		v28 = 15;
		v29 = 0;
		v30 = 0;
		if (!v27)
		{
			v4 = store_number(&v3);
		}
		else
		{
			v31 = 4;
			v32 = &v6;
			v33 = "read";
			do
			{
				if (!v31)
					break;
			} while (*(v32) == *(v33));
			v34 = x86g_calculate_condition(7, v28, v27, v29, v30) - x86g_calculate_condition(2, v28, v27, v29, v30) & 255;
			v35 = 15;
			v36 = 0;
			v37 = 0;
			if (!v34)
			{
				v4 = read_number(&v3);
			}
			else
			{
				v38 = 4;
				v39 = &v6;
				v40 = "quit";
				do
				{
					if (!v38)
						break;
				} while (*(v39) == *(v40));
				if (!(char)(x86g_calculate_condition(7, v35, v34, v36, v37) - x86g_calculate_condition(2, v35, v34, v36, v37)))
					break;
			}
		}
		if (v4)
			printf(" Failed to do %s command\n");
		else
			printf(" Completed %s command successfully\n");
		v6 = 0;
		v7 = 0;
		v8 = 0;
		v9 = 0;
		v10 = 0;
	}
	if (!(v11 ^ *((int *)x86g_use_seg_selector(v12, v13, (unsigned int)v14, 20))))
		return 0;
	__stack_chk_fail(); /* do not return */
}

int store_number(unsigned int *a0)
{
	void *v0; // [bp-0x14], Other Possible Types: unsigned int
	void *v1; // [bp-0x10], Other Possible Types: unsigned int

	v0 = 0;
	v1 = 0;
	printf(" Number: ");
	v0 = get_unum();
	printf(" Index: ");
	v1 = get_unum();
	if (v1 % 3 && v0 >> 24 != 183)
	{
		a0[v1] = v0;
		return 0;
	}
	puts(" *** ERROR! ***");
	puts("   This index is reserved for wil!");
	puts(" *** ERROR! ***");
	return 1;
}

int read_number(unsigned int *a0)
{
	unsigned int v0; // [bp-0x28]
	unsigned int v1; // [bp-0x24]
	void *v2;		 // [bp-0x10], Other Possible Types: unsigned int

	v2 = 0;
	printf(" Index: ");
	v2 = get_unum();
	v1 = a0[v2];
	v0 = v2;
	printf(" Number at data[%u] is %u\n");
	return 0;
}

int get_unum()
{
	char *v0;				// [bp-0x28]
	struct struct_0 v1[12]; // [bp-0x10]

	*((unsigned int *)&v1[0]) = 0;
	fflush(stdout);
	v0 = &v1[0].field_0;
	__isoc99_scanf("%u");
	clear_stdin();
	return v1;
}

/* ASM store_number
undefined store_number(undefined4 param_1)
			 undefined         AL:1           <RETURN>
			 undefined4        Stack[0x4]:4   param_1                                 XREF[1]:     080486c8(R)
			 undefined4        Stack[-0x10]:4 local_10                                XREF[4]:     0804863d(W),
																								   0804866b(W),
																								   0804866e(R),
																								   080486c2(R)
			 undefined4        Stack[-0x14]:4 local_14                                XREF[4]:     08048636(W),
																								   08048656(W),
																								   0804868a(R),
																								   080486cb(R)
			 undefined4        Stack[-0x2c]:4 local_2c                                XREF[5]:     08048649(*),
																								   0804865e(*),
																								   08048697(*),
																								   080486a3(*),
																								   080486af(*)
							 store_number                                    XREF[4]:     Entry Point(*), main:080488ea(c),
																						  08048dd8, 08048eac(*)
		08048630 55              PUSH       EBP
		08048631 89 e5           MOV        EBP,ESP
		08048633 83 ec 28        SUB        ESP,0x28
		08048636 c7 45 f0        MOV        dword ptr [EBP + local_14],0x0
				 00 00 00 00
		0804863d c7 45 f4        MOV        dword ptr [EBP + local_10],0x0
				 00 00 00 00
		08048644 b8 d3 8a        MOV        EAX,s_Number:_08048ad3                           = " Number: "
				 04 08
		08048649 89 04 24        MOV        dword ptr [ESP]=>local_2c,EAX=>s_Number:_08048   = " Number: "
		0804864c e8 1f fe        CALL       <EXTERNAL>::printf                               int printf(char * __format, ...)
				 ff ff
		08048651 e8 91 ff        CALL       get_unum                                         undefined get_unum()
				 ff ff
		08048656 89 45 f0        MOV        dword ptr [EBP + local_14],EAX
		08048659 b8 dd 8a        MOV        EAX,s_Index:_08048add                            = " Index: "
				 04 08
		0804865e 89 04 24        MOV        dword ptr [ESP]=>local_2c,EAX=>s_Index:_08048add = " Index: "
		08048661 e8 0a fe        CALL       <EXTERNAL>::printf                               int printf(char * __format, ...)
				 ff ff
		08048666 e8 7c ff        CALL       get_unum                                         undefined get_unum()
				 ff ff
		0804866b 89 45 f4        MOV        dword ptr [EBP + local_10],EAX
		0804866e 8b 4d f4        MOV        ECX,dword ptr [EBP + local_10]
		08048671 ba ab aa        MOV        EDX,0xaaaaaaab
				 aa aa
		08048676 89 c8           MOV        EAX,ECX
		08048678 f7 e2           MUL        EDX
		0804867a d1 ea           SHR        EDX,0x1
		0804867c 89 d0           MOV        EAX,EDX
		0804867e 01 c0           ADD        EAX,EAX
		08048680 01 d0           ADD        EAX,EDX
		08048682 89 ca           MOV        EDX,ECX
		08048684 29 c2           SUB        EDX,EAX
		08048686 85 d2           TEST       EDX,EDX
		08048688 74 0d           JZ         LAB_08048697
		0804868a 8b 45 f0        MOV        EAX,dword ptr [EBP + local_14]
		0804868d c1 e8 18        SHR        EAX,0x18
		08048690 3d b7 00        CMP        EAX,0xb7
				 00 00
		08048695 75 2b           JNZ        LAB_080486c2
							 LAB_08048697                                    XREF[1]:     08048688(j)
		08048697 c7 04 24        MOV        dword ptr [ESP]=>local_2c,s_***_ERROR!_***_080   = " *** ERROR! ***"
				 e6 8a 04 08
		0804869e e8 1d fe        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
				 ff ff
		080486a3 c7 04 24        MOV        dword ptr [ESP]=>local_2c,s_This_index_is_rese   = "   This index is reserved for
				 f8 8a 04 08
		080486aa e8 11 fe        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
				 ff ff
		080486af c7 04 24        MOV        dword ptr [ESP]=>local_2c,s_***_ERROR!_***_080   = " *** ERROR! ***"
				 e6 8a 04 08
		080486b6 e8 05 fe        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
				 ff ff
		080486bb b8 01 00        MOV        EAX,0x1
				 00 00
		080486c0 eb 13           JMP        LAB_080486d5
							 LAB_080486c2                                    XREF[1]:     08048695(j)
		080486c2 8b 45 f4        MOV        EAX,dword ptr [EBP + local_10]
		080486c5 c1 e0 02        SHL        EAX,0x2
		080486c8 03 45 08        ADD        EAX,dword ptr [EBP + param_1]
		080486cb 8b 55 f0        MOV        EDX,dword ptr [EBP + local_14]
		080486ce 89 10           MOV        dword ptr [EAX],EDX
		080486d0 b8 00 00        MOV        EAX,0x0
				 00 00
							 LAB_080486d5                                    XREF[1]:     080486c0(j)
		080486d5 c9              LEAVE
		080486d6 c3              RET

undefined read_number(undefined4 param_1)
			 undefined         AL:1           <RETURN>
			 undefined4        Stack[0x4]:4   param_1                                 XREF[1]:     080486ff(R)
			 undefined4        Stack[-0x10]:4 local_10                                XREF[4]:     080486dd(W),
																								   080486f6(W),
																								   080486f9(R),
																								   0804870d(R)
			 undefined4        Stack[-0x24]:4 local_24                                XREF[1]:     08048709(W)
			 undefined4        Stack[-0x28]:4 local_28                                XREF[1]:     08048710(W)
			 undefined4        Stack[-0x2c]:4 local_2c                                XREF[2]:     080486e9(*),
																								   08048714(*)
							 read_number                                     XREF[4]:     Entry Point(*), main:0804892b(c),
																						  08048de0, 08048ecc(*)
		080486d7 55              PUSH       EBP
		080486d8 89 e5           MOV        EBP,ESP
		080486da 83 ec 28        SUB        ESP,0x28
		080486dd c7 45 f4        MOV        dword ptr [EBP + local_10],0x0
				 00 00 00 00
		080486e4 b8 dd 8a        MOV        EAX,s_Index:_08048add                            = " Index: "
				 04 08
		080486e9 89 04 24        MOV        dword ptr [ESP]=>local_2c,EAX=>s_Index:_08048add = " Index: "
		080486ec e8 7f fd        CALL       <EXTERNAL>::printf                               int printf(char * __format, ...)
				 ff ff
		080486f1 e8 f1 fe        CALL       get_unum                                         undefined get_unum()
				 ff ff
		080486f6 89 45 f4        MOV        dword ptr [EBP + local_10],EAX
		080486f9 8b 45 f4        MOV        EAX,dword ptr [EBP + local_10]
		080486fc c1 e0 02        SHL        EAX,0x2
		080486ff 03 45 08        ADD        EAX,dword ptr [EBP + param_1]
		08048702 8b 10           MOV        EDX,dword ptr [EAX]
		08048704 b8 1b 8b        MOV        EAX,s_Number_at_data[%u]_is_%u_08048b1b          = " Number at data[%u] is %u\n"
				 04 08
		08048709 89 54 24 08     MOV        dword ptr [ESP + local_24],EDX
		0804870d 8b 55 f4        MOV        EDX,dword ptr [EBP + local_10]
		08048710 89 54 24 04     MOV        dword ptr [ESP + local_28],EDX
		08048714 89 04 24        MOV        dword ptr [ESP]=>local_2c,EAX=>s_Number_at_dat   = " Number at data[%u] is %u\n"
		08048717 e8 54 fd        CALL       <EXTERNAL>::printf                               int printf(char * __format, ...)
				 ff ff
		0804871c b8 00 00        MOV        EAX,0x0
				 00 00
		08048721 c9              LEAVE
		08048722 c3              RET


undefined main(undefined param_1, undefined4 param_2, un
			 undefined         AL:1           <RETURN>
			 undefined         Stack[0x4]:1   param_1
			 undefined4        Stack[0x8]:4   param_2                                 XREF[1]:     08048732(R)
			 undefined4        Stack[0xc]:4   param_3                                 XREF[1]:     08048739(R)
			 undefined1        Stack[-0x10]:1 local_10                                XREF[1]:     080489ea(*)
			 undefined4        Stack[-0x14]:4 local_14                                XREF[2]:     08048746(W),
																								   080489d5(R)
			 undefined4        Stack[-0x18]:4 local_18                                XREF[2]:     08048786(W),
																								   080489c3(W)
			 undefined4        Stack[-0x1c]:4 local_1c                                XREF[2]:     0804877b(W),
																								   080489bc(W)
			 undefined4        Stack[-0x20]:4 local_20                                XREF[2]:     08048770(W),
																								   080489b5(W)
			 undefined4        Stack[-0x24]:4 local_24                                XREF[2]:     08048765(W),
																								   080489ae(W)
			 undefined4        Stack[-0x28]:4 local_28                                XREF[10]:    0804875a(W),
																								   08048878(*),
																								   08048887(*),
																								   080488b7(*),
																								   080488f8(*),
																								   08048939(*),
																								   08048974(*),
																								   0804898e(*),
																								   080489a1(*),
																								   080489a8(*)
			 undefined4        Stack[-0x2c]:4 local_2c                                XREF[5]:     0804874f(W),
																								   0804885c(W),
																								   080488ef(W),
																								   08048930(W),
																								   08048965(R)
			 undefined1        Stack[-0x1bc   local_1bc                               XREF[3]:     08048791(*),
																								   080488e3(*),
																								   08048924(*)
			 undefined4        Stack[-0x1c4   local_1c4                               XREF[5]:     08048735(W),
																								   080487a7(R),
																								   080487cb(R),
																								   080487e5(RW),
																								   080487ea(R)
			 undefined4        Stack[-0x1c8   local_1c8                               XREF[5]:     0804873c(W),
																								   080487f6(R),
																								   0804881a(R),
																								   08048834(RW),
																								   08048839(R)
			 undefined4        Stack[-0x1cc   local_1cc                               XREF[6]:     080487ad(W),
																								   080487bc(R),
																								   080487fc(W),
																								   0804880b(R),
																								   0804888e(W),
																								   0804889d(R)
			 undefined4        Stack[-0x1d8   local_1d8                               XREF[3]:     080487d1(W),
																								   08048820(W),
																								   0804886c(W)
			 undefined4        Stack[-0x1dc   local_1dc                               XREF[5]:     080487d5(W),
																								   08048824(W),
																								   08048870(W),
																								   0804897b(W),
																								   08048995(W)
			 undefined4        Stack[-0x1e0   local_1e0                               XREF[9]:     080487dd(*),
																								   0804882c(*),
																								   08048843(*),
																								   08048854(*),
																								   0804887f(*),
																								   080488e7(*),
																								   08048928(*),
																								   0804897f(*),
																								   08048999(*)
							 main                                            XREF[4]:     Entry Point(*),
																						  _start:08048527(*), 08048de8,
																						  08048eec(*)
		08048723 55              PUSH       EBP
		08048724 89 e5           MOV        EBP,ESP
		08048726 57              PUSH       EDI
		08048727 56              PUSH       ESI
		08048728 53              PUSH       EBX
		08048729 83 e4 f0        AND        ESP,0xfffffff0
		0804872c 81 ec d0        SUB        ESP,0x1d0
				 01 00 00
		08048732 8b 45 0c        MOV        EAX,dword ptr [EBP + param_2]
		08048735 89 44 24 1c     MOV        dword ptr [ESP + local_1c4],EAX
		08048739 8b 45 10        MOV        EAX,dword ptr [EBP + param_3]
		0804873c 89 44 24 18     MOV        dword ptr [ESP + local_1c8],EAX
		08048740 65 a1 14        MOV        EAX,GS:[0x14]
				 00 00 00
		08048746 89 84 24        MOV        dword ptr [ESP + local_14],EAX
				 cc 01 00 00
		0804874d 31 c0           XOR        EAX,EAX
		0804874f c7 84 24        MOV        dword ptr [ESP + local_2c],0x0
				 b4 01 00
				 00 00 00
		0804875a c7 84 24        MOV        dword ptr [ESP + local_28],0x0
				 b8 01 00
				 00 00 00
		08048765 c7 84 24        MOV        dword ptr [ESP + local_24],0x0
				 bc 01 00
				 00 00 00
		08048770 c7 84 24        MOV        dword ptr [ESP + local_20],0x0
				 c0 01 00
				 00 00 00
		0804877b c7 84 24        MOV        dword ptr [ESP + local_1c],0x0
				 c4 01 00
				 00 00 00
		08048786 c7 84 24        MOV        dword ptr [ESP + local_18],0x0
				 c8 01 00
				 00 00 00
		08048791 8d 5c 24 24     LEA        EBX=>local_1bc,[ESP + 0x24]
		08048795 b8 00 00        MOV        EAX,0x0
				 00 00
		0804879a ba 64 00        MOV        EDX,0x64
				 00 00
		0804879f 89 df           MOV        EDI,EBX
		080487a1 89 d1           MOV        ECX,EDX
		080487a3 f3 ab           STOSD.REP  ES:EDI
		080487a5 eb 43           JMP        LAB_080487ea
							 LAB_080487a7                                    XREF[1]:     080487f2(j)
		080487a7 8b 44 24 1c     MOV        EAX,dword ptr [ESP + local_1c4]
		080487ab 8b 00           MOV        EAX,dword ptr [EAX]
		080487ad c7 44 24        MOV        dword ptr [ESP + local_1cc],0xffffffff
				 14 ff ff
				 ff ff
		080487b5 89 c2           MOV        EDX,EAX
		080487b7 b8 00 00        MOV        EAX,0x0
				 00 00
		080487bc 8b 4c 24 14     MOV        ECX,dword ptr [ESP + local_1cc]
		080487c0 89 d7           MOV        EDI,EDX
		080487c2 f2 ae           SCASB.RE   ES:EDI
		080487c4 89 c8           MOV        EAX,ECX
		080487c6 f7 d0           NOT        EAX
		080487c8 8d 50 ff        LEA        EDX,[EAX + -0x1]
		080487cb 8b 44 24 1c     MOV        EAX,dword ptr [ESP + local_1c4]
		080487cf 8b 00           MOV        EAX,dword ptr [EAX]
		080487d1 89 54 24 08     MOV        dword ptr [ESP + local_1d8],EDX
		080487d5 c7 44 24        MOV        dword ptr [ESP + local_1dc],0x0
				 04 00 00
				 00 00
		080487dd 89 04 24        MOV        dword ptr [ESP]=>local_1e0,EAX
		080487e0 e8 0b fd        CALL       <EXTERNAL>::memset                               void * memset(void * __s, int __
				 ff ff
		080487e5 83 44 24        ADD        dword ptr [ESP + local_1c4],0x4
				 1c 04
							 LAB_080487ea                                    XREF[1]:     080487a5(j)
		080487ea 8b 44 24 1c     MOV        EAX,dword ptr [ESP + local_1c4]
		080487ee 8b 00           MOV        EAX,dword ptr [EAX]
		080487f0 85 c0           TEST       EAX,EAX
		080487f2 75 b3           JNZ        LAB_080487a7
		080487f4 eb 43           JMP        LAB_08048839
							 LAB_080487f6                                    XREF[1]:     08048841(j)
		080487f6 8b 44 24 18     MOV        EAX,dword ptr [ESP + local_1c8]
		080487fa 8b 00           MOV        EAX,dword ptr [EAX]
		080487fc c7 44 24        MOV        dword ptr [ESP + local_1cc],0xffffffff
				 14 ff ff
				 ff ff
		08048804 89 c2           MOV        EDX,EAX
		08048806 b8 00 00        MOV        EAX,0x0
				 00 00
		0804880b 8b 4c 24 14     MOV        ECX,dword ptr [ESP + local_1cc]
		0804880f 89 d7           MOV        EDI,EDX
		08048811 f2 ae           SCASB.RE   ES:EDI
		08048813 89 c8           MOV        EAX,ECX
		08048815 f7 d0           NOT        EAX
		08048817 8d 50 ff        LEA        EDX,[EAX + -0x1]
		0804881a 8b 44 24 18     MOV        EAX,dword ptr [ESP + local_1c8]
		0804881e 8b 00           MOV        EAX,dword ptr [EAX]
		08048820 89 54 24 08     MOV        dword ptr [ESP + local_1d8],EDX
		08048824 c7 44 24        MOV        dword ptr [ESP + local_1dc],0x0
				 04 00 00
				 00 00
		0804882c 89 04 24        MOV        dword ptr [ESP]=>local_1e0,EAX
		0804882f e8 bc fc        CALL       <EXTERNAL>::memset                               void * memset(void * __s, int __
				 ff ff
		08048834 83 44 24        ADD        dword ptr [ESP + local_1c8],0x4
				 18 04
							 LAB_08048839                                    XREF[1]:     080487f4(j)
		08048839 8b 44 24 18     MOV        EAX,dword ptr [ESP + local_1c8]
		0804883d 8b 00           MOV        EAX,dword ptr [EAX]
		0804883f 85 c0           TEST       EAX,EAX
		08048841 75 b3           JNZ        LAB_080487f6
		08048843 c7 04 24        MOV        dword ptr [ESP]=>local_1e0,s_-----------------   = "-----------------------------
				 38 8b 04 08
		0804884a e8 71 fc        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
				 ff ff
							 LAB_0804884f                                    XREF[1]:     080489ca(j)
		0804884f b8 4b 8d        MOV        EAX,s_Input_command:_08048d4b                    = "Input command: "
				 04 08
		08048854 89 04 24        MOV        dword ptr [ESP]=>local_1e0,EAX=>s_Input_comman   = "Input command: "
		08048857 e8 14 fc        CALL       <EXTERNAL>::printf                               int printf(char * __format, ...)
				 ff ff
		0804885c c7 84 24        MOV        dword ptr [ESP + local_2c],0x1
				 b4 01 00
				 00 01 00
		08048867 a1 40 a0        MOV        EAX,[stdin]
				 04 08
		0804886c 89 44 24 08     MOV        dword ptr [ESP + local_1d8],EAX
		08048870 c7 44 24        MOV        dword ptr [ESP + local_1dc],0x14
				 04 14 00
				 00 00
		08048878 8d 84 24        LEA        EAX=>local_28,[ESP + 0x1b8]
				 b8 01 00 00
		0804887f 89 04 24        MOV        dword ptr [ESP]=>local_1e0,EAX
		08048882 e8 19 fc        CALL       <EXTERNAL>::fgets                                char * fgets(char * __s, int __n
				 ff ff
		08048887 8d 84 24        LEA        EAX=>local_28,[ESP + 0x1b8]
				 b8 01 00 00
		0804888e c7 44 24        MOV        dword ptr [ESP + local_1cc],0xffffffff
				 14 ff ff
				 ff ff
		08048896 89 c2           MOV        EDX,EAX
		08048898 b8 00 00        MOV        EAX,0x0
				 00 00
		0804889d 8b 4c 24 14     MOV        ECX,dword ptr [ESP + local_1cc]
		080488a1 89 d7           MOV        EDI,EDX
		080488a3 f2 ae           SCASB.RE   ES:EDI
		080488a5 89 c8           MOV        EAX,ECX
		080488a7 f7 d0           NOT        EAX
		080488a9 83 e8 01        SUB        EAX,0x1
		080488ac 83 e8 01        SUB        EAX,0x1
		080488af c6 84 04        MOV        byte ptr [ESP + EAX*0x1 + 0x1b8],0x0
				 b8 01 00
				 00 00
		080488b7 8d 84 24        LEA        EAX=>local_28,[ESP + 0x1b8]
				 b8 01 00 00
		080488be 89 c2           MOV        EDX,EAX
		080488c0 b8 5b 8d        MOV        EAX,s_store_08048d5b                             = "store"
				 04 08
		080488c5 b9 05 00        MOV        ECX,0x5
				 00 00
		080488ca 89 d6           MOV        ESI,EDX
		080488cc 89 c7           MOV        EDI,EAX
		080488ce f3 a6           CMPSB.REPE ES:EDI=>s_store_08048d5b,ESI                     = "store"
		080488d0 0f 97 c2        SETA       DL
		080488d3 0f 92 c0        SETC       AL
		080488d6 89 d1           MOV        ECX,EDX
		080488d8 28 c1           SUB        CL,AL
		080488da 89 c8           MOV        EAX,ECX
		080488dc 0f be c0        MOVSX      EAX,AL
		080488df 85 c0           TEST       EAX,EAX
		080488e1 75 15           JNZ        LAB_080488f8
		080488e3 8d 44 24 24     LEA        EAX=>local_1bc,[ESP + 0x24]
		080488e7 89 04 24        MOV        dword ptr [ESP]=>local_1e0,EAX
		080488ea e8 41 fd        CALL       store_number                                     undefined store_number(undefined
				 ff ff
		080488ef 89 84 24        MOV        dword ptr [ESP + local_2c],EAX
				 b4 01 00 00
		080488f6 eb 6d           JMP        LAB_08048965
							 LAB_080488f8                                    XREF[1]:     080488e1(j)
		080488f8 8d 84 24        LEA        EAX=>local_28,[ESP + 0x1b8]
				 b8 01 00 00
		080488ff 89 c2           MOV        EDX,EAX
		08048901 b8 61 8d        MOV        EAX,DAT_08048d61                                 = 72h
				 04 08
		08048906 b9 04 00        MOV        ECX,0x4
				 00 00
		0804890b 89 d6           MOV        ESI,EDX
		0804890d 89 c7           MOV        EDI,EAX
		0804890f f3 a6           CMPSB.REPE ES:EDI=>DAT_08048d61,ESI                         = 72h
		08048911 0f 97 c2        SETA       DL
		08048914 0f 92 c0        SETC       AL
		08048917 89 d1           MOV        ECX,EDX
		08048919 28 c1           SUB        CL,AL
		0804891b 89 c8           MOV        EAX,ECX
		0804891d 0f be c0        MOVSX      EAX,AL
		08048920 85 c0           TEST       EAX,EAX
		08048922 75 15           JNZ        LAB_08048939
		08048924 8d 44 24 24     LEA        EAX=>local_1bc,[ESP + 0x24]
		08048928 89 04 24        MOV        dword ptr [ESP]=>local_1e0,EAX
		0804892b e8 a7 fd        CALL       read_number                                      undefined read_number(undefined4
				 ff ff
		08048930 89 84 24        MOV        dword ptr [ESP + local_2c],EAX
				 b4 01 00 00
		08048937 eb 2c           JMP        LAB_08048965
							 LAB_08048939                                    XREF[1]:     08048922(j)
		08048939 8d 84 24        LEA        EAX=>local_28,[ESP + 0x1b8]
				 b8 01 00 00
		08048940 89 c2           MOV        EDX,EAX
		08048942 b8 66 8d        MOV        EAX,DAT_08048d66                                 = 71h
				 04 08
		08048947 b9 04 00        MOV        ECX,0x4
				 00 00
		0804894c 89 d6           MOV        ESI,EDX
		0804894e 89 c7           MOV        EDI,EAX
		08048950 f3 a6           CMPSB.REPE ES:EDI=>DAT_08048d66,ESI                         = 71h
		08048952 0f 97 c2        SETA       DL
		08048955 0f 92 c0        SETC       AL
		08048958 89 d1           MOV        ECX,EDX
		0804895a 28 c1           SUB        CL,AL
		0804895c 89 c8           MOV        EAX,ECX
		0804895e 0f be c0        MOVSX      EAX,AL
		08048961 85 c0           TEST       EAX,EAX
		08048963 74 6a           JZ         LAB_080489cf
							 LAB_08048965                                    XREF[2]:     080488f6(j), 08048937(j)
		08048965 83 bc 24        CMP        dword ptr [ESP + local_2c],0x0
				 b4 01 00
				 00 00
		0804896d 74 1a           JZ         LAB_08048989
		0804896f b8 6b 8d        MOV        EAX,s_Failed_to_do_%s_command_08048d6b           = " Failed to do %s command\n"
				 04 08
		08048974 8d 94 24        LEA        EDX=>local_28,[ESP + 0x1b8]
				 b8 01 00 00
		0804897b 89 54 24 04     MOV        dword ptr [ESP + local_1dc],EDX
		0804897f 89 04 24        MOV        dword ptr [ESP]=>local_1e0,EAX=>s_Failed_to_do   = " Failed to do %s command\n"
		08048982 e8 e9 fa        CALL       <EXTERNAL>::printf                               int printf(char * __format, ...)
				 ff ff
		08048987 eb 18           JMP        LAB_080489a1
							 LAB_08048989                                    XREF[1]:     0804896d(j)
		08048989 b8 88 8d        MOV        EAX,s_Completed_%s_command_successfull_08048d88  = " Completed %s command success
				 04 08
		0804898e 8d 94 24        LEA        EDX=>local_28,[ESP + 0x1b8]
				 b8 01 00 00
		08048995 89 54 24 04     MOV        dword ptr [ESP + local_1dc],EDX
		08048999 89 04 24        MOV        dword ptr [ESP]=>local_1e0,EAX=>s_Completed_%s   = " Completed %s command success
		0804899c e8 cf fa        CALL       <EXTERNAL>::printf                               int printf(char * __format, ...)
				 ff ff
							 LAB_080489a1                                    XREF[1]:     08048987(j)
		080489a1 8d 84 24        LEA        EAX=>local_28,[ESP + 0x1b8]
				 b8 01 00 00
		080489a8 c7 00 00        MOV        dword ptr [EAX]=>local_28,0x0
				 00 00 00
		080489ae c7 40 04        MOV        dword ptr [EAX + local_24],0x0
				 00 00 00 00
		080489b5 c7 40 08        MOV        dword ptr [EAX + local_20],0x0
				 00 00 00 00
		080489bc c7 40 0c        MOV        dword ptr [EAX + local_1c],0x0
				 00 00 00 00
		080489c3 c7 40 10        MOV        dword ptr [EAX + local_18],0x0
				 00 00 00 00
		080489ca e9 80 fe        JMP        LAB_0804884f
				 ff ff
							 LAB_080489cf                                    XREF[1]:     08048963(j)
		080489cf 90              NOP
		080489d0 b8 00 00        MOV        EAX,0x0
				 00 00
		080489d5 8b b4 24        MOV        ESI,dword ptr [ESP + local_14]
				 cc 01 00 00
		080489dc 65 33 35        XOR        ESI,dword ptr GS:[0x14]
				 14 00 00 00
		080489e3 74 05           JZ         LAB_080489ea
		080489e5 e8 c6 fa        CALL       <EXTERNAL>::__stack_chk_fail                     undefined __stack_chk_fail()
				 ff ff
							 -- Flow Override: CALL_RETURN (CALL_TERMINATOR)
							 LAB_080489ea                                    XREF[1]:     080489e3(j)
		080489ea 8d 65 f4        LEA        ESP=>local_10,[EBP + -0xc]
		080489ed 5b              POP        EBX
		080489ee 5e              POP        ESI
		080489ef 5f              POP        EDI
		080489f0 5d              POP        EBP
		080489f1 c3              RET
		080489f2 90              ??         90h
		080489f3 90              ??         90h
		080489f4 90              ??         90h
		080489f5 90              ??         90h
		080489f6 90              ??         90h
		080489f7 90              ??         90h
		080489f8 90              ??         90h
		080489f9 90              ??         90h
		080489fa 90              ??         90h
		080489fb 90              ??         90h
		080489fc 90              ??         90h
		080489fd 90              ??         90h
		080489fe 90              ??         90h
		080489ff 90              ??         90h

*/