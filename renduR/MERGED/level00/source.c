bool main(void)

{
  int local_14 [4];

  puts("***********************************");
  puts("* \t     -Level00 -\t\t  *");
  puts("***********************************");
  printf("Password:");
  __isoc99_scanf(&DAT_08048636,local_14);
  if (local_14[0] != 0x149c) {
    puts("\nInvalid Password!");
  }
  else {
    puts("\nAuthenticated!");
    system("/bin/sh");
  }
  return local_14[0] != 0x149c;
}

/* ASM addresses */
/*
**************************************************************
*                          FUNCTION                          *
**************************************************************
bool __cdecl main(void)
bool              AL:1           <RETURN>
undefined4        Stack[-0x14]:4 local_14                                XREF[2]:     080484d3(*),
																	  080484e3(R)
undefined4        Stack[-0x2c]:4 local_2c                                XREF[1]:     080484d7(W)
undefined4        Stack[-0x30]:4 local_30                                XREF[8]:     0804849d(*),
																	  080484a9(*),
																	  080484b5(*),
																	  080484c6(*),
																	  080484db(*),
																	  080484ee(*),
																	  080484fa(*),
																	  0804850d(*)
main                                            XREF[4]:     Entry Point(*),
															 _start:080483f7(*), 08048678,
															 080486dc(*)
08048494 55              PUSH       EBP
08048495 89 e5           MOV        EBP,ESP
08048497 83 e4 f0        AND        ESP,0xfffffff0
0804849a 83 ec 20        SUB        ESP,0x20
0804849d c7 04 24        MOV        dword ptr [ESP]=>local_30,s_******************   = "*****************************
f0 85 04 08
080484a4 e8 e7 fe        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
ff ff
080484a9 c7 04 24        MOV        dword ptr [ESP]=>local_30,s_*_-Level00_-_*_080   = "* \t     -Level00 -\t\t  *"
14 86 04 08
080484b0 e8 db fe        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
ff ff
080484b5 c7 04 24        MOV        dword ptr [ESP]=>local_30,s_******************   = "*****************************
f0 85 04 08
080484bc e8 cf fe        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
ff ff
080484c1 b8 2c 86        MOV        EAX,s_Password:_0804862c                         = "Password:"
04 08
080484c6 89 04 24        MOV        dword ptr [ESP]=>local_30,EAX=>s_Password:_080   = "Password:"
080484c9 e8 b2 fe        CALL       <EXTERNAL>::printf                               int printf(char * __format, ...)
ff ff
080484ce b8 36 86        MOV        EAX,DAT_08048636                                 = 25h    %
04 08
080484d3 8d 54 24 1c     LEA        EDX=>local_14,[ESP + 0x1c]
080484d7 89 54 24 04     MOV        dword ptr [ESP + local_2c],EDX
080484db 89 04 24        MOV        dword ptr [ESP]=>local_30,EAX=>DAT_08048636      = 25h    %
080484de e8 ed fe        CALL       <EXTERNAL>::__isoc99_scanf                       undefined __isoc99_scanf()
ff ff
080484e3 8b 44 24 1c     MOV        EAX,dword ptr [ESP + local_14]
080484e7 3d 9c 14        CMP        EAX,0x149c
00 00
080484ec 75 1f           JNZ        LAB_0804850d
080484ee c7 04 24        MOV        dword ptr [ESP]=>local_30,s_Authenticated!_080   = "\nAuthenticated!"
39 86 04 08
080484f5 e8 96 fe        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
ff ff
080484fa c7 04 24        MOV        dword ptr [ESP]=>local_30,s_/bin/sh_08048649     = "/bin/sh"
49 86 04 08
08048501 e8 9a fe        CALL       <EXTERNAL>::system                               int system(char * __command)
ff ff
08048506 b8 00 00        MOV        EAX,0x0
00 00
0804850b eb 11           JMP        LAB_0804851e
LAB_0804850d                                    XREF[1]:     080484ec(j)
0804850d c7 04 24        MOV        dword ptr [ESP]=>local_30,s_Invalid_Password!_   = "\nInvalid Password!"
51 86 04 08
08048514 e8 77 fe        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
ff ff
08048519 b8 01 00        MOV        EAX,0x1
00 00
LAB_0804851e                                    XREF[1]:     0804850b(j)
0804851e c9              LEAVE
0804851f c3              RET
*/