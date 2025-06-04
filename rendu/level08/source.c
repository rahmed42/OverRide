undefined8 main(int argc, undefined8 *argv)
{
	char cVar1;
	int __fd;
	int iVar2;
	FILE *logPtr; // Pointer to the log file
	FILE *filePtr;
	ulong uVar4;
	char *filePathPtr;
	long in_FS_OFFSET;
	byte bVar6;
	char local_79;
	char filePath[104];
	long local_10;

	bVar6 = 0;
	local_10 = *(long *)(in_FS_OFFSET + 0x28);
	local_79 = -1;
	if (argc != 2)
	{
		printf("Usage: %s filename\n", *argv);
	}
	logPtr = fopen("./backups/.log", "w"); // Open the ./backups/.log file for writing
	if (logPtr == (FILE *)0x0)
	{
		printf("ERROR: Failed to open %s\n", "./backups/.log");
		/* WARNING: Subroutine does not return */
		exit(1);
	}
	log_wrapper(logPtr, "Starting back up: ", argv[1]); // Log the start of the backup process for the given filename
	filePtr = fopen((char *)argv[1], "r");				// Open the file specified by the user for reading
	if (filePtr == (FILE *)0x0)
	{
		printf("ERROR: Failed to open %s\n", argv[1]);
		/* WARNING: Subroutine does not return */
		exit(1);
	}
	builtin_strncpy(filePath, "./backups/", 0xb); // Copy the backup directory path to filePath
	uVar4 = 0xffffffffffffffff;
	filePathPtr = filePath;
	do
	{
		if (uVar4 == 0)
			break;
		uVar4 = uVar4 - 1;
		cVar1 = *filePathPtr;
		filePathPtr = filePathPtr + (ulong)bVar6 * -2 + 1;
	} while (cVar1 != '\0');
	strncat(filePath, (char *)argv[1], 99 - (~uVar4 - 1));
	__fd = open(filePath, 0xc1, 0x1b0);
	if (__fd < 0)
	{
		printf("ERROR: Failed to open %s%s\n", "./backups/", argv[1]);
		/* WARNING: Subroutine does not return */
		exit(1);
	}
	while (true)
	{
		iVar2 = fgetc(filePtr);
		local_79 = (char)iVar2;
		if (local_79 == -1)
			break;
		write(__fd, &local_79, 1);
	}
	log_wrapper(logPtr, "Finished back up ", argv[1]);
	fclose(filePtr);
	close(__fd);
	if (local_10 != *(long *)(in_FS_OFFSET + 0x28))
	{
		/* WARNING: Subroutine does not return */
		__stack_chk_fail();
	}
	return 0;
}

void log_wrapper(FILE *logfilePtr, // Pointer to the log file to write to
				 char *messageStr, // Message string to log
				 char *filename)   // File to log
{
	char cVar1;
	size_t sVar2;
	ulong uVar3;
	ulong uVar4;
	char *pcVar5;
	long in_FS_OFFSET;
	byte bVar6;
	undefined8 local_120;
	char MessageToLog[264];
	long local_10;

	bVar6 = 0;
	local_10 = *(long *)(in_FS_OFFSET + 0x28);
	local_120 = logfilePtr;			  // Store the log file pointer in local_120
	strcpy(MessageToLog, messageStr); // Copy the message string to MessageToLog
	uVar3 = 0xffffffffffffffff;
	pcVar5 = MessageToLog;
	do
	{
		if (uVar3 == 0)
			break;
		uVar3 = uVar3 - 1;
		cVar1 = *pcVar5;
		pcVar5 = pcVar5 + (ulong)bVar6 * -2 + 1;
	} while (cVar1 != '\0');
	uVar4 = 0xffffffffffffffff;
	pcVar5 = MessageToLog;
	do
	{
		if (uVar4 == 0)
			break;
		uVar4 = uVar4 - 1;
		cVar1 = *pcVar5;
		pcVar5 = pcVar5 + (ulong)bVar6 * -2 + 1;
	} while (cVar1 != '\0');
	snprintf(MessageToLog + (~uVar4 - 1), 0xfe - (~uVar3 - 1), filename); // Append the filename to MessageToLog = "Starting back up: filename(argv[1])"
	sVar2 = strcspn(MessageToLog, "\n");								  // Find the length of the string until the first newline character
	MessageToLog[sVar2] = '\0';											  // Add a \0 to the end instead of \n
	fprintf(local_120, "LOG: %s\n", MessageToLog);						  // Write the log message to the log file
	if (local_10 != *(long *)(in_FS_OFFSET + 0x28))
	{
		/* WARNING: Subroutine does not return */
		__stack_chk_fail();
	}
	return;
}

/* ASM
undefined main()
			 undefined         AL:1           <RETURN>
			 undefined8        Stack[-0x10]:8 local_10                                XREF[2]:     00400a11(W),
																								   00400c42(R)
			 undefined1        Stack[-0x6e]:1 local_6e                                XREF[1]:     00400b24(W)
			 undefined2        Stack[-0x70]:2 local_70                                XREF[1]:     00400b1c(W)
			 undefined8        Stack[-0x78]:8 filePath                                XREF[5]:     00400b0e(*),
																								   00400b15(*),
																								   00400b27(*),
																								   00400b73(*),
																								   00400b82(*)
			 undefined1        Stack[-0x79]:1 local_79                                XREF[4]:     00400a17(W),
																								   00400bd5(*),
																								   00400bfa(W),
																								   00400bfd(R)
			 undefined4        Stack[-0x80]:4 local_80                                XREF[5]:     00400a1b(W),
																								   00400b9d(W),
																								   00400ba0(R),
																								   00400bd9(R),
																								   00400c33(R)
			 undefined8        Stack[-0x88]:8 local_88                                XREF[4]:     00400ad1(W),
																								   00400ad5(R),
																								   00400bee(R),
																								   00400c27(R)
			 undefined8        Stack[-0x90]:8 local_90                                XREF[4]:     00400a5f(W),
																								   00400a66(R),
																								   00400a9f(R),
																								   00400c13(R)
			 undefined4        Stack[-0x9c]:4 local_9c                                XREF[2]:     004009fb(W),
																								   00400a22(R)
			 undefined8        Stack[-0xa8]:8 local_a8                                XREF[8]:     00400a01(W),
																								   00400a2b(R),
																								   00400a91(R),
																								   00400ab8(R),
																								   00400adc(R),
																								   00400b62(R),
																								   00400ba6(R),
																								   00400c05(R)
			 undefined8        Stack[-0xb0]:8 local_b0                                XREF[2]:     00400b2b(W),
																								   00400b3e(R)
							 main                                            XREF[4]:     Entry Point(*),
																						  _start:004007fd(*), 00400e00,
																						  00400e80(*)
		004009f0 55              PUSH       RBP
		004009f1 48 89 e5        MOV        RBP,RSP
		004009f4 48 81 ec        SUB        RSP,0xb0
				 b0 00 00 00
		004009fb 89 bd 6c        MOV        dword ptr [RBP + local_9c],EDI
				 ff ff ff
		00400a01 48 89 b5        MOV        qword ptr [RBP + local_a8],RSI
				 60 ff ff ff
		00400a08 64 48 8b        MOV        RAX,qword ptr FS:[0x28]
				 04 25 28
				 00 00 00
		00400a11 48 89 45 f8     MOV        qword ptr [RBP + local_10],RAX
		00400a15 31 c0           XOR        EAX,EAX
		00400a17 c6 45 8f ff     MOV        byte ptr [RBP + local_79],0xff
		00400a1b c7 45 88        MOV        dword ptr [RBP + local_80],0xffffffff
				 ff ff ff ff
		00400a22 83 bd 6c        CMP        dword ptr [RBP + local_9c],0x2
				 ff ff ff 02
		00400a29 74 1f           JZ         LAB_00400a4a
		00400a2b 48 8b 85        MOV        RAX,qword ptr [RBP + local_a8]
				 60 ff ff ff
		00400a32 48 8b 10        MOV        RDX,qword ptr [RAX]
		00400a35 b8 57 0d        MOV        EAX,s_Usage:_%s_filename_00400d57                = "Usage: %s filename\n"
				 40 00
		00400a3a 48 89 d6        MOV        RSI,RDX
		00400a3d 48 89 c7        MOV        RDI=>s_Usage:_%s_filename_00400d57,RAX           = "Usage: %s filename\n"
		00400a40 b8 00 00        MOV        EAX,0x0
				 00 00
		00400a45 e8 e6 fc        CALL       <EXTERNAL>::printf                               int printf(char * __format, ...)
				 ff ff
							 LAB_00400a4a                                    XREF[1]:     00400a29(j)
		00400a4a ba 6b 0d        MOV        EDX,DAT_00400d6b                                 = 77h    w
				 40 00
		00400a4f b8 6d 0d        MOV        EAX,s_./backups/.log_00400d6d                    = "./backups/.log"
				 40 00
		00400a54 48 89 d6        MOV        RSI=>DAT_00400d6b,RDX                            = 77h    w
		00400a57 48 89 c7        MOV        RDI=>s_./backups/.log_00400d6d,RAX               = "./backups/.log"
		00400a5a e8 61 fd        CALL       <EXTERNAL>::fopen                                FILE * fopen(char * __filename,
				 ff ff
		00400a5f 48 89 85        MOV        qword ptr [RBP + local_90],RAX
				 78 ff ff ff
		00400a66 48 83 bd        CMP        qword ptr [RBP + local_90],0x0
				 78 ff ff
				 ff 00
		00400a6e 75 21           JNZ        LAB_00400a91
		00400a70 b8 7c 0d        MOV        EAX,s_ERROR:_Failed_to_open_%s_00400d7c          = "ERROR: Failed to open %s\n"
				 40 00
		00400a75 be 6d 0d        MOV        ESI,s_./backups/.log_00400d6d                    = "./backups/.log"
				 40 00
		00400a7a 48 89 c7        MOV        RDI=>s_ERROR:_Failed_to_open_%s_00400d7c,RAX     = "ERROR: Failed to open %s\n"
		00400a7d b8 00 00        MOV        EAX,0x0
				 00 00
		00400a82 e8 a9 fc        CALL       <EXTERNAL>::printf                               int printf(char * __format, ...)
				 ff ff
		00400a87 bf 01 00        MOV        EDI,0x1
				 00 00
		00400a8c e8 3f fd        CALL       <EXTERNAL>::exit                                 void exit(int __status)
				 ff ff
							 -- Flow Override: CALL_RETURN (CALL_TERMINATOR)
							 LAB_00400a91                                    XREF[1]:     00400a6e(j)
		00400a91 48 8b 85        MOV        RAX,qword ptr [RBP + local_a8]
				 60 ff ff ff
		00400a98 48 83 c0 08     ADD        RAX,0x8
		00400a9c 48 8b 10        MOV        RDX,qword ptr [RAX]
		00400a9f 48 8b 85        MOV        RAX,qword ptr [RBP + local_90]
				 78 ff ff ff
		00400aa6 be 96 0d        MOV        ESI,s_Starting_back_up:_00400d96                 = "Starting back up: "
				 40 00
		00400aab 48 89 c7        MOV        RDI,RAX
		00400aae e8 11 fe        CALL       log_wrapper                                      undefined log_wrapper()
				 ff ff
		00400ab3 ba a9 0d        MOV        EDX,DAT_00400da9                                 = 72h    r
				 40 00
		00400ab8 48 8b 85        MOV        RAX,qword ptr [RBP + local_a8]
				 60 ff ff ff
		00400abf 48 83 c0 08     ADD        RAX,0x8
		00400ac3 48 8b 00        MOV        RAX,qword ptr [RAX]
		00400ac6 48 89 d6        MOV        RSI=>DAT_00400da9,RDX                            = 72h    r
		00400ac9 48 89 c7        MOV        RDI,RAX
		00400acc e8 ef fc        CALL       <EXTERNAL>::fopen                                FILE * fopen(char * __filename,
				 ff ff
		00400ad1 48 89 45 80     MOV        qword ptr [RBP + local_88],RAX
		00400ad5 48 83 7d        CMP        qword ptr [RBP + local_88],0x0
				 80 00
		00400ada 75 2d           JNZ        LAB_00400b09
		00400adc 48 8b 85        MOV        RAX,qword ptr [RBP + local_a8]
				 60 ff ff ff
		00400ae3 48 83 c0 08     ADD        RAX,0x8
		00400ae7 48 8b 10        MOV        RDX,qword ptr [RAX]
		00400aea b8 7c 0d        MOV        EAX,s_ERROR:_Failed_to_open_%s_00400d7c          = "ERROR: Failed to open %s\n"
				 40 00
		00400aef 48 89 d6        MOV        RSI,RDX
		00400af2 48 89 c7        MOV        RDI=>s_ERROR:_Failed_to_open_%s_00400d7c,RAX     = "ERROR: Failed to open %s\n"
		00400af5 b8 00 00        MOV        EAX,0x0
				 00 00
		00400afa e8 31 fc        CALL       <EXTERNAL>::printf                               int printf(char * __format, ...)
				 ff ff
		00400aff bf 01 00        MOV        EDI,0x1
				 00 00
		00400b04 e8 c7 fc        CALL       <EXTERNAL>::exit                                 void exit(int __status)
				 ff ff
							 -- Flow Override: CALL_RETURN (CALL_TERMINATOR)
							 LAB_00400b09                                    XREF[1]:     00400ada(j)
		00400b09 ba ab 0d        MOV        EDX,s_./backups/_00400dab                        = "./backups/"
				 40 00
		00400b0e 48 8d 45 90     LEA        RAX=>filePath,[RBP + -0x70]
		00400b12 48 8b 0a        MOV        RCX,qword ptr [RDX]=>s_./backups/_00400dab       = "./backups/"
		00400b15 48 89 08        MOV        qword ptr [RAX]=>filePath,RCX
		00400b18 0f b7 4a 08     MOVZX      ECX,word ptr [RDX + 0x8]=>s_s/_00400dab+8        = "s/"
		00400b1c 66 89 48 08     MOV        word ptr [RAX + local_70],CX
		00400b20 0f b6 52 0a     MOVZX      EDX,byte ptr [RDX + 0xa]=>s__00400dab+10         = ""
		00400b24 88 50 0a        MOV        byte ptr [RAX + local_6e],DL
		00400b27 48 8d 45 90     LEA        RAX=>filePath,[RBP + -0x70]
		00400b2b 48 c7 85        MOV        qword ptr [RBP + local_b0],-0x1
				 58 ff ff
				 ff ff ff
		00400b36 48 89 c2        MOV        RDX,RAX
		00400b39 b8 00 00        MOV        EAX,0x0
				 00 00
		00400b3e 48 8b 8d        MOV        RCX,qword ptr [RBP + local_b0]
				 58 ff ff ff
		00400b45 48 89 d7        MOV        RDI,RDX
		00400b48 f2 ae           SCASB.RE   RDI
		00400b4a 48 89 c8        MOV        RAX,RCX
		00400b4d 48 f7 d0        NOT        RAX
		00400b50 48 8d 50 ff     LEA        RDX,[RAX + -0x1]
		00400b54 b8 63 00        MOV        EAX,0x63
				 00 00
		00400b59 48 89 c1        MOV        RCX,RAX
		00400b5c 48 29 d1        SUB        RCX,RDX
		00400b5f 48 89 ca        MOV        RDX,RCX
		00400b62 48 8b 85        MOV        RAX,qword ptr [RBP + local_a8]
				 60 ff ff ff
		00400b69 48 83 c0 08     ADD        RAX,0x8
		00400b6d 48 8b 00        MOV        RAX,qword ptr [RAX]
		00400b70 48 89 c1        MOV        RCX,RAX
		00400b73 48 8d 45 90     LEA        RAX=>filePath,[RBP + -0x70]
		00400b77 48 89 ce        MOV        RSI,RCX
		00400b7a 48 89 c7        MOV        RDI,RAX
		00400b7d e8 ce fb        CALL       <EXTERNAL>::strncat                              char * strncat(char * __dest, ch
				 ff ff
		00400b82 48 8d 45 90     LEA        RAX=>filePath,[RBP + -0x70]
		00400b86 ba b0 01        MOV        EDX,0x1b0
				 00 00
		00400b8b be c1 00        MOV        ESI,0xc1
				 00 00
		00400b90 48 89 c7        MOV        RDI,RAX
		00400b93 b8 00 00        MOV        EAX,0x0
				 00 00
		00400b98 e8 13 fc        CALL       <EXTERNAL>::open                                 int open(char * __file, int __of
				 ff ff
		00400b9d 89 45 88        MOV        dword ptr [RBP + local_80],EAX
		00400ba0 83 7d 88 00     CMP        dword ptr [RBP + local_80],0x0
		00400ba4 79 47           JNS        LAB_00400bed
		00400ba6 48 8b 85        MOV        RAX,qword ptr [RBP + local_a8]
				 60 ff ff ff
		00400bad 48 83 c0 08     ADD        RAX,0x8
		00400bb1 48 8b 10        MOV        RDX,qword ptr [RAX]
		00400bb4 b8 b6 0d        MOV        EAX,s_ERROR:_Failed_to_open_%s%s_00400db6        = "ERROR: Failed to open %s%s\n"
				 40 00
		00400bb9 be ab 0d        MOV        ESI,s_./backups/_00400dab                        = "./backups/"
				 40 00
		00400bbe 48 89 c7        MOV        RDI=>s_ERROR:_Failed_to_open_%s%s_00400db6,RAX   = "ERROR: Failed to open %s%s\n"
		00400bc1 b8 00 00        MOV        EAX,0x0
				 00 00
		00400bc6 e8 65 fb        CALL       <EXTERNAL>::printf                               int printf(char * __format, ...)
				 ff ff
		00400bcb bf 01 00        MOV        EDI,0x1
				 00 00
		00400bd0 e8 fb fb        CALL       <EXTERNAL>::exit                                 void exit(int __status)
				 ff ff
							 -- Flow Override: CALL_RETURN (CALL_TERMINATOR)
							 LAB_00400bd5                                    XREF[1]:     00400c03(j)
		00400bd5 48 8d 4d 8f     LEA        RCX=>local_79,[RBP + -0x71]
		00400bd9 8b 45 88        MOV        EAX,dword ptr [RBP + local_80]
		00400bdc ba 01 00        MOV        EDX,0x1
				 00 00
		00400be1 48 89 ce        MOV        RSI,RCX
		00400be4 89 c7           MOV        EDI,EAX
		00400be6 e8 15 fb        CALL       <EXTERNAL>::write                                ssize_t write(int __fd, void * _
				 ff ff
		00400beb eb 01           JMP        LAB_00400bee
							 LAB_00400bed                                    XREF[1]:     00400ba4(j)
		00400bed 90              NOP
							 LAB_00400bee                                    XREF[1]:     00400beb(j)
		00400bee 48 8b 45 80     MOV        RAX,qword ptr [RBP + local_88]
		00400bf2 48 89 c7        MOV        RDI,RAX
		00400bf5 e8 66 fb        CALL       <EXTERNAL>::fgetc                                int fgetc(FILE * filePtr)
				 ff ff
		00400bfa 88 45 8f        MOV        byte ptr [RBP + local_79],AL
		00400bfd 0f b6 45 8f     MOVZX      EAX,byte ptr [RBP + local_79]
		00400c01 3c ff           CMP        AL,0xff
		00400c03 75 d0           JNZ        LAB_00400bd5
		00400c05 48 8b 85        MOV        RAX,qword ptr [RBP + local_a8]
				 60 ff ff ff
		00400c0c 48 83 c0 08     ADD        RAX,0x8
		00400c10 48 8b 10        MOV        RDX,qword ptr [RAX]
		00400c13 48 8b 85        MOV        RAX,qword ptr [RBP + local_90]
				 78 ff ff ff
		00400c1a be d2 0d        MOV        ESI,s_Finished_back_up_00400dd2                  = "Finished back up "
				 40 00
		00400c1f 48 89 c7        MOV        RDI,RAX
		00400c22 e8 9d fc        CALL       log_wrapper                                      undefined log_wrapper()
				 ff ff
		00400c27 48 8b 45 80     MOV        RAX,qword ptr [RBP + local_88]
		00400c2b 48 89 c7        MOV        RDI,RAX
		00400c2e e8 dd fa        CALL       <EXTERNAL>::fclose                               int fclose(FILE * filePtr)
				 ff ff
		00400c33 8b 45 88        MOV        EAX,dword ptr [RBP + local_80]
		00400c36 89 c7           MOV        EDI,EAX
		00400c38 e8 33 fb        CALL       <EXTERNAL>::close                                int close(int __fd)
				 ff ff
		00400c3d b8 00 00        MOV        EAX,0x0
				 00 00
		00400c42 48 8b 7d f8     MOV        RDI,qword ptr [RBP + local_10]
		00400c46 64 48 33        XOR        RDI,qword ptr FS:[0x28]
				 3c 25 28
				 00 00 00
		00400c4f 74 05           JZ         LAB_00400c56
		00400c51 e8 ca fa        CALL       <EXTERNAL>::__stack_chk_fail                     undefined __stack_chk_fail()
				 ff ff
							 -- Flow Override: CALL_RETURN (CALL_TERMINATOR)
							 LAB_00400c56                                    XREF[1]:     00400c4f(j)
		00400c56 c9              LEAVE
		00400c57 c3              RET
		00400c58 90              ??         90h
		00400c59 90              ??         90h
		00400c5a 90              ??         90h
		00400c5b 90              ??         90h
		00400c5c 90              ??         90h
		00400c5d 90              ??         90h
		00400c5e 90              ??         90h
		00400c5f 90              ??         90h

undefined log_wrapper()
			 undefined         AL:1           <RETURN>
			 undefined8        Stack[-0x10]:8 local_10                                XREF[2]:     004008ed(W),
																								   004009da(R)
			 undefined1        Stack[-0x118   MessageToLog                               XREF[6]:     004008fa(*),
																								   00400913(*),
																								   0040094e(*),
																								   0040097e(*),
																								   0040099b(*),
																								   004009bc(*)
			 undefined8        Stack[-0x120   local_120                               XREF[2]:     004008cf(W),
																								   004009c3(R)
			 undefined8        Stack[-0x128   local_128                               XREF[2]:     004008d6(W),
																								   004008f3(R)
			 undefined8        Stack[-0x130   local_130                               XREF[2]:     004008dd(W),
																								   0040090c(R)
			 undefined8        Stack[-0x138   local_138                               XREF[4]:     0040091a(W),
																								   0040092d(R),
																								   00400955(W),
																								   00400968(R)
							 log_wrapper                                     XREF[5]:     Entry Point(*), main:00400aae(c),
																						  main:00400c22(c), 00400df8,
																						  00400e60(*)
		004008c4 55              PUSH       RBP
		004008c5 48 89 e5        MOV        RBP,RSP
		004008c8 48 81 ec        SUB        RSP,0x130
				 30 01 00 00
		004008cf 48 89 bd        MOV        qword ptr [RBP + local_120],RDI
				 e8 fe ff ff
		004008d6 48 89 b5        MOV        qword ptr [RBP + local_128],RSI
				 e0 fe ff ff
		004008dd 48 89 95        MOV        qword ptr [RBP + local_130],RDX
				 d8 fe ff ff
		004008e4 64 48 8b        MOV        RAX,qword ptr FS:[0x28]
				 04 25 28
				 00 00 00
		004008ed 48 89 45 f8     MOV        qword ptr [RBP + local_10],RAX
		004008f1 31 c0           XOR        EAX,EAX
		004008f3 48 8b 95        MOV        RDX,qword ptr [RBP + local_128]
				 e0 fe ff ff
		004008fa 48 8d 85        LEA        RAX=>MessageToLog,[RBP + -0x110]
				 f0 fe ff ff
		00400901 48 89 d6        MOV        RSI,RDX
		00400904 48 89 c7        MOV        RDI,RAX
		00400907 e8 e4 fd        CALL       <EXTERNAL>::strcpy                               char * strcpy(char * __dest, cha
				 ff ff
		0040090c 48 8b b5        MOV        RSI,qword ptr [RBP + local_130]
				 d8 fe ff ff
		00400913 48 8d 85        LEA        RAX=>MessageToLog,[RBP + -0x110]
				 f0 fe ff ff
		0040091a 48 c7 85        MOV        qword ptr [RBP + local_138],-0x1
				 d0 fe ff
				 ff ff ff
		00400925 48 89 c2        MOV        RDX,RAX
		00400928 b8 00 00        MOV        EAX,0x0
				 00 00
		0040092d 48 8b 8d        MOV        RCX,qword ptr [RBP + local_138]
				 d0 fe ff ff
		00400934 48 89 d7        MOV        RDI,RDX
		00400937 f2 ae           SCASB.RE   RDI
		00400939 48 89 c8        MOV        RAX,RCX
		0040093c 48 f7 d0        NOT        RAX
		0040093f 48 8d 50 ff     LEA        RDX,[RAX + -0x1]
		00400943 b8 fe 00        MOV        EAX,0xfe
				 00 00
		00400948 49 89 c0        MOV        R8,RAX
		0040094b 49 29 d0        SUB        R8,RDX
		0040094e 48 8d 85        LEA        RAX=>MessageToLog,[RBP + -0x110]
				 f0 fe ff ff
		00400955 48 c7 85        MOV        qword ptr [RBP + local_138],-0x1
				 d0 fe ff
				 ff ff ff
		00400960 48 89 c2        MOV        RDX,RAX
		00400963 b8 00 00        MOV        EAX,0x0
				 00 00
		00400968 48 8b 8d        MOV        RCX,qword ptr [RBP + local_138]
				 d0 fe ff ff
		0040096f 48 89 d7        MOV        RDI,RDX
		00400972 f2 ae           SCASB.RE   RDI
		00400974 48 89 c8        MOV        RAX,RCX
		00400977 48 f7 d0        NOT        RAX
		0040097a 48 8d 50 ff     LEA        RDX,[RAX + -0x1]
		0040097e 48 8d 85        LEA        RAX=>MessageToLog,[RBP + -0x110]
				 f0 fe ff ff
		00400985 48 01 d0        ADD        RAX,RDX
		00400988 48 89 f2        MOV        RDX,RSI
		0040098b 4c 89 c6        MOV        RSI,R8
		0040098e 48 89 c7        MOV        RDI,RAX
		00400991 b8 00 00        MOV        EAX,0x0
				 00 00
		00400996 e8 a5 fd        CALL       <EXTERNAL>::snprintf                             int snprintf(char * __s, size_t
				 ff ff
		0040099b 48 8d 85        LEA        RAX=>MessageToLog,[RBP + -0x110]
				 f0 fe ff ff
		004009a2 be 4c 0d        MOV        ESI,DAT_00400d4c                                 = 0Ah
				 40 00
		004009a7 48 89 c7        MOV        RDI,RAX
		004009aa e8 d1 fd        CALL       <EXTERNAL>::strcspn                              size_t strcspn(char * __s, char
				 ff ff
		004009af c6 84 05        MOV        byte ptr [RBP + RAX*0x1 + -0x110],0x0
				 f0 fe ff
				 ff 00
		004009b7 b9 4e 0d        MOV        ECX,s_LOG:_%s_00400d4e                           = "LOG: %s\n"
				 40 00
		004009bc 48 8d 95        LEA        RDX=>MessageToLog,[RBP + -0x110]
				 f0 fe ff ff
		004009c3 48 8b 85        MOV        RAX,qword ptr [RBP + local_120]
				 e8 fe ff ff
		004009ca 48 89 ce        MOV        RSI=>s_LOG:_%s_00400d4e,RCX                      = "LOG: %s\n"
		004009cd 48 89 c7        MOV        RDI,RAX
		004009d0 b8 00 00        MOV        EAX,0x0
				 00 00
		004009d5 e8 c6 fd        CALL       <EXTERNAL>::fprintf                              int fprintf(FILE * filePtr, cha
				 ff ff
		004009da 48 8b 45 f8     MOV        RAX,qword ptr [RBP + local_10]
		004009de 64 48 33        XOR        RAX,qword ptr FS:[0x28]
				 04 25 28
				 00 00 00
		004009e7 74 05           JZ         LAB_004009ee
		004009e9 e8 32 fd        CALL       <EXTERNAL>::__stack_chk_fail                     undefined __stack_chk_fail()
				 ff ff
							 -- Flow Override: CALL_RETURN (CALL_TERMINATOR)
							 LAB_004009ee                                    XREF[1]:     004009e7(j)
		004009ee c9              LEAVE
		004009ef c3              RET

*/