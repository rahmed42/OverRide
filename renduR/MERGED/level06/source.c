bool main(void)

{
  int iVar1;
  int in_GS_OFFSET;
  char local_34 [32];
  int local_14;

  local_14 = *(int *)(in_GS_OFFSET + 0x14);
  puts("***********************************");
  puts("*\t\tlevel06\t\t  *");
  puts("***********************************");
  printf("-> Enter Login: ");
  fgets(local_34,0x20,stdin);
  puts("***********************************");
  puts("***** NEW ACCOUNT DETECTED ********");
  puts("***********************************");
  printf("-> Enter Serial: ");
  __isoc99_scanf();
  iVar1 = auth();
  if (iVar1 == 0) { // If authentication is successful == 0, we will have the /bin/sh shell
    puts("Authenticated!");
    system("/bin/sh");
  }
  if (local_14 != *(int *)(in_GS_OFFSET + 0x14)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar1 != 0;
}

undefined4 auth(char *param_1,uint param_2) //param1 is the login, param2 is the serial

{
  size_t sVar1;
  undefined4 uVar2;
  long lVar3;
  int local_18;
  uint local_14;

  sVar1 = strcspn(param_1,"\n");
  param_1[sVar1] = '\0'; // replace the \n of the login by \0
  sVar1 = strnlen(param_1,0x20);
  if ((int)sVar1 < 6) {
    uVar2 = 1; //return an error if login is under 6 characters
  }
  else {
    lVar3 = ptrace(PTRACE_TRACEME);
    if (lVar3 == -1) {
      puts("\x1b[32m.---------------------------.");
      puts("\x1b[31m| !! TAMPERING DETECTED !!  |");
      puts("\x1b[32m\'---------------------------\'");
      uVar2 = 1; // return an error if ptrace fails
    }
    else {
      local_14 = ((int)param_1[3] ^ 0x1337U) + 0x5eeded; // calculate the initial value of the serial (local_14)
      for (local_18 = 0; local_18 < (int)sVar1; local_18 = local_18 + 1) { // loop through each character (local_18) of the login
        if (param_1[local_18] < ' ') {
          return 1; // return an error if the character is not printable
        }
        local_14 = local_14 + ((int)param_1[local_18] ^ local_14) % 0x539; // update local_14 with the new calculated value
      }
      if (param_2 == local_14) {
        uVar2 = 0;
      }
      else {
        uVar2 = 1;
      }
    }
  }
  return uVar2;
}

/* ASM
undefined auth(undefined4 param_1, undefined4 param_2)
             undefined         AL:1           <RETURN>
             undefined4        Stack[0x4]:4   param_1                                 XREF[6]:     08048756(R),
                                                                                                   08048761(R),
                                                                                                   0804876f(R),
                                                                                                   080487ed(R),
                                                                                                   08048812(R),
                                                                                                   08048826(R)
             undefined4        Stack[0x8]:4   param_2                                 XREF[1]:     08048863(R)
             undefined4        Stack[-0x10]:4 local_10                                XREF[3]:     0804877a(W),
                                                                                                   08048786(R),
                                                                                                   0804885e(R)
             undefined4        Stack[-0x14]:4 local_14                                XREF[4]:     08048803(W),
                                                                                                   08048831(R),
                                                                                                   08048854(RW),
                                                                                                   08048866(R)
             undefined4        Stack[-0x18]:4 local_18                                XREF[5]:     08048806(W),
                                                                                                   0804880f(R),
                                                                                                   08048823(R),
                                                                                                   08048857(RW),
                                                                                                   0804885b(R)
             undefined4        Stack[-0x1c]:4 local_1c                                XREF[1]:     08048796(W)
             undefined4        Stack[-0x20]:4 local_20                                XREF[1]:     0804879e(W)
             undefined4        Stack[-0x24]:4 local_24                                XREF[1]:     080487a6(W)
             undefined4        Stack[-0x28]:4 local_28                                XREF[6]:     0804874e(W),
                                                                                                   08048767(W),
                                                                                                   080487ae(*),
                                                                                                   080487bf(*),
                                                                                                   080487cb(*),
                                                                                                   080487d7(*)
             undefined4        Stack[-0x2c]:4 local_2c                                XREF[2]:     08048759(*),
                                                                                                   08048772(*)
                             auth                                            XREF[4]:     Entry Point(*), main:08048941(c),
                                                                                          08048ba0, 08048c8c(*)
        08048748 55              PUSH       EBP
        08048749 89 e5           MOV        EBP,ESP
        0804874b 83 ec 28        SUB        ESP,0x28
        0804874e c7 44 24        MOV        dword ptr [ESP + local_28],DAT_08048a63          = 0Ah
                 04 63 8a
                 04 08
        08048756 8b 45 08        MOV        EAX,dword ptr [EBP + param_1]
        08048759 89 04 24        MOV        dword ptr [ESP]=>local_2c,EAX
        0804875c e8 bf fd        CALL       <EXTERNAL>::strcspn                              size_t strcspn(char * __s, char
                 ff ff
        08048761 03 45 08        ADD        EAX,dword ptr [EBP + param_1]
        08048764 c6 00 00        MOV        byte ptr [EAX],0x0
        08048767 c7 44 24        MOV        dword ptr [ESP + local_28],0x20
                 04 20 00
                 00 00
        0804876f 8b 45 08        MOV        EAX,dword ptr [EBP + param_1]
        08048772 89 04 24        MOV        dword ptr [ESP]=>local_2c,EAX
        08048775 e8 56 fe        CALL       <EXTERNAL>::strnlen                              size_t strnlen(char * __string,
                 ff ff
        0804877a 89 45 f4        MOV        dword ptr [EBP + local_10],EAX
        0804877d 50              PUSH       EAX
        0804877e 31 c0           XOR        EAX,EAX
        08048780 74 03           JZ         LAB_08048785
        08048782 83 c4 04        ADD        ESP,0x4
                             LAB_08048785                                    XREF[1]:     08048780(j)
        08048785 58              POP        EAX
        08048786 83 7d f4 05     CMP        dword ptr [EBP + local_10],0x5
        0804878a 7f 0a           JG         LAB_08048796
        0804878c b8 01 00        MOV        EAX,0x1
                 00 00
        08048791 e9 e1 00        JMP        LAB_08048877
                 00 00
                             LAB_08048796                                    XREF[1]:     0804878a(j)
        08048796 c7 44 24        MOV        dword ptr [ESP + local_1c],0x0
                 0c 00 00
                 00 00
        0804879e c7 44 24        MOV        dword ptr [ESP + local_20],0x1
                 08 01 00
                 00 00
        080487a6 c7 44 24        MOV        dword ptr [ESP + local_24],0x0
                 04 00 00
                 00 00
        080487ae c7 04 24        MOV        dword ptr [ESP]=>local_28,0x0
                 00 00 00 00
        080487b5 e8 36 fe        CALL       <EXTERNAL>::ptrace                               long ptrace(__ptrace_request __r
                 ff ff
        080487ba 83 f8 ff        CMP        EAX,-0x1
        080487bd 75 2e           JNZ        LAB_080487ed
        080487bf c7 04 24        MOV        dword ptr [ESP]=>local_28,DAT_08048a68           = 1Bh
                 68 8a 04 08
        080487c6 e8 c5 fd        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
                 ff ff
        080487cb c7 04 24        MOV        dword ptr [ESP]=>local_28,DAT_08048a8c           = 1Bh
                 8c 8a 04 08
        080487d2 e8 b9 fd        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
                 ff ff
        080487d7 c7 04 24        MOV        dword ptr [ESP]=>local_28,DAT_08048ab0           = 1Bh
                 b0 8a 04 08
        080487de e8 ad fd        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
                 ff ff
        080487e3 b8 01 00        MOV        EAX,0x1
                 00 00
        080487e8 e9 8a 00        JMP        LAB_08048877
                 00 00
                             LAB_080487ed                                    XREF[1]:     080487bd(j)
        080487ed 8b 45 08        MOV        EAX,dword ptr [EBP + param_1]
        080487f0 83 c0 03        ADD        EAX,0x3
        080487f3 0f b6 00        MOVZX      EAX,byte ptr [EAX]
        080487f6 0f be c0        MOVSX      EAX,AL
        080487f9 35 37 13        XOR        EAX,0x1337
                 00 00
        080487fe 05 ed ed        ADD        EAX,0x5eeded
                 5e 00
        08048803 89 45 f0        MOV        dword ptr [EBP + local_14],EAX
        08048806 c7 45 ec        MOV        dword ptr [EBP + local_18],0x0
                 00 00 00 00
        0804880d eb 4c           JMP        LAB_0804885b
                             LAB_0804880f                                    XREF[1]:     08048861(j)
        0804880f 8b 45 ec        MOV        EAX,dword ptr [EBP + local_18]
        08048812 03 45 08        ADD        EAX,dword ptr [EBP + param_1]
        08048815 0f b6 00        MOVZX      EAX,byte ptr [EAX]
        08048818 3c 1f           CMP        AL,0x1f
        0804881a 7f 07           JG         LAB_08048823
        0804881c b8 01 00        MOV        EAX,0x1
                 00 00
        08048821 eb 54           JMP        LAB_08048877
                             LAB_08048823                                    XREF[1]:     0804881a(j)
        08048823 8b 45 ec        MOV        EAX,dword ptr [EBP + local_18]
        08048826 03 45 08        ADD        EAX,dword ptr [EBP + param_1]
        08048829 0f b6 00        MOVZX      EAX,byte ptr [EAX]
        0804882c 0f be c0        MOVSX      EAX,AL
        0804882f 89 c1           MOV        ECX,EAX
        08048831 33 4d f0        XOR        ECX,dword ptr [EBP + local_14]
        08048834 ba 2b 3b        MOV        EDX,0x88233b2b
                 23 88
        08048839 89 c8           MOV        EAX,ECX
        0804883b f7 e2           MUL        EDX
        0804883d 89 c8           MOV        EAX,ECX
        0804883f 29 d0           SUB        EAX,EDX
        08048841 d1 e8           SHR        EAX,0x1
        08048843 01 d0           ADD        EAX,EDX
        08048845 c1 e8 0a        SHR        EAX,0xa
        08048848 69 c0 39        IMUL       EAX,EAX,0x539
                 05 00 00
        0804884e 89 ca           MOV        EDX,ECX
        08048850 29 c2           SUB        EDX,EAX
        08048852 89 d0           MOV        EAX,EDX
        08048854 01 45 f0        ADD        dword ptr [EBP + local_14],EAX
        08048857 83 45 ec 01     ADD        dword ptr [EBP + local_18],0x1
                             LAB_0804885b                                    XREF[1]:     0804880d(j)
        0804885b 8b 45 ec        MOV        EAX,dword ptr [EBP + local_18]
        0804885e 3b 45 f4        CMP        EAX,dword ptr [EBP + local_10]
        08048861 7c ac           JL         LAB_0804880f
        08048863 8b 45 0c        MOV        EAX,dword ptr [EBP + param_2]
        08048866 3b 45 f0        CMP        EAX,dword ptr [EBP + local_14]
        08048869 74 07           JZ         LAB_08048872
        0804886b b8 01 00        MOV        EAX,0x1
                 00 00
        08048870 eb 05           JMP        LAB_08048877
                             LAB_08048872                                    XREF[1]:     08048869(j)
        08048872 b8 00 00        MOV        EAX,0x0
                 00 00
                             LAB_08048877                                    XREF[4]:     08048791(j), 080487e8(j),
                                                                                          08048821(j), 08048870(j)
        08048877 c9              LEAVE
        08048878 c3              RET


undefined main(undefined param_1, undefined4 param_2)
             undefined         AL:1           <RETURN>
             undefined         Stack[0x4]:1   param_1
             undefined4        Stack[0x8]:4   param_2                                 XREF[1]:     08048882(R)
             undefined4        Stack[-0x10]:4 local_10                                XREF[1]:     0804896e(R)
             undefined4        Stack[-0x14]:4 local_14                                XREF[1]:     0804888f(W)
             undefined1        Stack[-0x30]:1 local_30                                XREF[2]:     080488e0(*),
                                                                                                   0804893a(*)
             undefined4        Stack[-0x34]:4 local_34                                XREF[2]:     08048922(*),
                                                                                                   08048932(R)
             undefined4        Stack[-0x44]:4 local_44                                XREF[1]:     08048885(W)
             undefined4        Stack[-0x54]:4 local_54                                XREF[1]:     080488d4(W)
             undefined4        Stack[-0x58]:4 local_58                                XREF[3]:     080488d8(W),
                                                                                                   08048926(W),
                                                                                                   08048936(W)
             undefined4        Stack[-0x5c]:4 local_5c                                XREF[13]:    0804889e(*),
                                                                                                   080488aa(*),
                                                                                                   080488b6(*),
                                                                                                   080488c7(*),
                                                                                                   080488e4(*),
                                                                                                   080488ec(*),
                                                                                                   080488f8(*),
                                                                                                   08048904(*),
                                                                                                   08048915(*),
                                                                                                   0804892a(*),
                                                                                                   0804893e(*),
                                                                                                   0804894a(*),
                                                                                                   08048956(*)
                             main                                            XREF[4]:     Entry Point(*),
                                                                                          _start:08048617(*), 08048ba8,
                                                                                          08048cac(*)
        08048879 55              PUSH       EBP
        0804887a 89 e5           MOV        EBP,ESP
        0804887c 83 e4 f0        AND        ESP,0xfffffff0
        0804887f 83 ec 50        SUB        ESP,0x50
        08048882 8b 45 0c        MOV        EAX,dword ptr [EBP + param_2]
        08048885 89 44 24 1c     MOV        dword ptr [ESP + local_44],EAX
        08048889 65 a1 14        MOV        EAX,GS:[0x14]
                 00 00 00
        0804888f 89 44 24 4c     MOV        dword ptr [ESP + local_14],EAX
        08048893 31 c0           XOR        EAX,EAX
        08048895 50              PUSH       EAX
        08048896 31 c0           XOR        EAX,EAX
        08048898 74 03           JZ         LAB_0804889d
        0804889a 83 c4 04        ADD        ESP,0x4
                             LAB_0804889d                                    XREF[1]:     08048898(j)
        0804889d 58              POP        EAX
        0804889e c7 04 24        MOV        dword ptr [ESP]=>local_5c,s_******************   = "*****************************
                 d4 8a 04 08
        080488a5 e8 e6 fc        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
                 ff ff
        080488aa c7 04 24        MOV        dword ptr [ESP]=>local_5c,s_*_level06_*_08048af8 = "*\t\tlevel06\t\t  *"
                 f8 8a 04 08
        080488b1 e8 da fc        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
                 ff ff
        080488b6 c7 04 24        MOV        dword ptr [ESP]=>local_5c,s_******************   = "*****************************
                 d4 8a 04 08
        080488bd e8 ce fc        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
                 ff ff
        080488c2 b8 08 8b        MOV        EAX,s_->_Enter_Login:_08048b08                   = "-> Enter Login: "
                 04 08
        080488c7 89 04 24        MOV        dword ptr [ESP]=>local_5c,EAX=>s_->_Enter_Logi   = "-> Enter Login: "
        080488ca e8 41 fc        CALL       <EXTERNAL>::printf                               int printf(char * __format, ...)
                 ff ff
        080488cf a1 60 a0        MOV        EAX,[stdin]
                 04 08
        080488d4 89 44 24 08     MOV        dword ptr [ESP + local_54],EAX
        080488d8 c7 44 24        MOV        dword ptr [ESP + local_58],0x20
                 04 20 00
                 00 00
        080488e0 8d 44 24 2c     LEA        EAX=>local_30,[ESP + 0x2c]
        080488e4 89 04 24        MOV        dword ptr [ESP]=>local_5c,EAX
        080488e7 e8 64 fc        CALL       <EXTERNAL>::fgets                                char * fgets(char * __s, int __n
                 ff ff
        080488ec c7 04 24        MOV        dword ptr [ESP]=>local_5c,s_******************   = "*****************************
                 d4 8a 04 08
        080488f3 e8 98 fc        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
                 ff ff
        080488f8 c7 04 24        MOV        dword ptr [ESP]=>local_5c,s_*****_NEW_ACCOUNT_   = "***** NEW ACCOUNT DETECTED **
                 1c 8b 04 08
        080488ff e8 8c fc        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
                 ff ff
        08048904 c7 04 24        MOV        dword ptr [ESP]=>local_5c,s_******************   = "*****************************
                 d4 8a 04 08
        0804890b e8 80 fc        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
                 ff ff
        08048910 b8 40 8b        MOV        EAX,s_->_Enter_Serial:_08048b40                  = "-> Enter Serial: "
                 04 08
        08048915 89 04 24        MOV        dword ptr [ESP]=>local_5c,EAX=>s_->_Enter_Seri   = "-> Enter Serial: "
        08048918 e8 f3 fb        CALL       <EXTERNAL>::printf                               int printf(char * __format, ...)
                 ff ff
        0804891d b8 60 8a        MOV        EAX,DAT_08048a60                                 = 25h    %
                 04 08
        08048922 8d 54 24 28     LEA        EDX=>local_34,[ESP + 0x28]
        08048926 89 54 24 04     MOV        dword ptr [ESP + local_58],EDX
        0804892a 89 04 24        MOV        dword ptr [ESP]=>local_5c,EAX=>DAT_08048a60      = 25h    %
        0804892d e8 ae fc        CALL       <EXTERNAL>::__isoc99_scanf                       undefined __isoc99_scanf()
                 ff ff
        08048932 8b 44 24 28     MOV        EAX,dword ptr [ESP + local_34]
        08048936 89 44 24 04     MOV        dword ptr [ESP + local_58],EAX
        0804893a 8d 44 24 2c     LEA        EAX=>local_30,[ESP + 0x2c]
        0804893e 89 04 24        MOV        dword ptr [ESP]=>local_5c,EAX
        08048941 e8 02 fe        CALL       auth                                             undefined auth(undefined4 param_
                 ff ff
        08048946 85 c0           TEST       EAX,EAX
        08048948 75 1f           JNZ        LAB_08048969
        0804894a c7 04 24        MOV        dword ptr [ESP]=>local_5c,s_Authenticated!_080   = "Authenticated!"
                 52 8b 04 08
        08048951 e8 3a fc        CALL       <EXTERNAL>::puts                                 int puts(char * __s)
                 ff ff
        08048956 c7 04 24        MOV        dword ptr [ESP]=>local_5c,s_/bin/sh_08048b61     = "/bin/sh"
                 61 8b 04 08
        0804895d e8 3e fc        CALL       <EXTERNAL>::system                               int system(char * __command)
                 ff ff
        08048962 b8 00 00        MOV        EAX,0x0
                 00 00
        08048967 eb 05           JMP        LAB_0804896e
                             LAB_08048969                                    XREF[1]:     08048948(j)
        08048969 b8 01 00        MOV        EAX,0x1
                 00 00
                             LAB_0804896e                                    XREF[1]:     08048967(j)
        0804896e 8b 54 24 4c     MOV        EDX,dword ptr [ESP + local_10]
        08048972 65 33 15        XOR        EDX,dword ptr GS:[0x14]
                 14 00 00 00
        08048979 74 05           JZ         LAB_08048980
        0804897b e8 00 fc        CALL       <EXTERNAL>::__stack_chk_fail                     undefined __stack_chk_fail()
                 ff ff
                             -- Flow Override: CALL_RETURN (CALL_TERMINATOR)
                             LAB_08048980                                    XREF[1]:     08048979(j)
        08048980 c9              LEAVE
        08048981 c3              RET
        08048982 90              ??         90h
        08048983 90              ??         90h
        08048984 90              ??         90h
        08048985 90              ??         90h
        08048986 90              ??         90h
        08048987 90              ??         90h
        08048988 90              ??         90h
        08048989 90              ??         90h
        0804898a 90              ??         90h
        0804898b 90              ??         90h
        0804898c 90              ??         90h
        0804898d 90              ??         90h
        0804898e 90              ??         90h
        0804898f 90              ??         90h
*/