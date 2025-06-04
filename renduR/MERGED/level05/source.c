int main()
{
    unsigned int v0;  // [bp-0x80]
    char v1[100];  // [bp-0x74]
    void* v2;  // [bp-0x10], Other Possible Types: char *
    unsigned int v3;  // [bp-0xc]
    unsigned int v4;  // [bp-0x8]
    unsigned int v6;  // edi
    unsigned int v7;  // ebx
    char *v8;  // edi

    v4 = v6;
    v3 = v7;
    v2 = 0;
    fgets(&v1, 100, __bss_start);
    v2 = 0;
    while (true)
    {
        v0 = 4294967295;
        v8 = &v1;
        do
        {
            if (!v0)
                break;
        } while (*(v8));
        if (v2 >= ~(v0) - 1)
            break;
        if (*((char *)(&v1 + v2)) > 64 && *((char *)(&v1 + v2)) <= 90)
            *((char *)(&v1 + v2)) = *((char *)(&v1 + v2)) ^ 32;
        v2 += 1;
    }
    printf(&v1);
    exit(0); /* do not return */
}

/* ASM
                             **************************************************************
                             *                          FUNCTION                          *
                             **************************************************************
                             undefined main()
             undefined         AL:1           <RETURN>
             undefined4        Stack[-0x14]:4 local_14                                XREF[8]:     08048452(W),
                                                                                                   0804847a(W),
                                                                                                   0804848b(R),
                                                                                                   0804849d(R),
                                                                                                   080484af(R),
                                                                                                   080484c2(R),
                                                                                                   080484cb(RW),
                                                                                                   080484d3(R)
             undefined1        Stack[-0x78]:1 local_78                                XREF[7]:     0804846e(*),
                                                                                                   08048487(*),
                                                                                                   08048499(*),
                                                                                                   080484ab(*),
                                                                                                   080484be(*),
                                                                                                   080484da(*),
                                                                                                   08048500(*)
             undefined4        Stack[-0x84]:4 local_84                                XREF[2]:     080484de(W),
                                                                                                   080484ed(R)
             undefined4        Stack[-0x98]:4 local_98                                XREF[1]:     08048462(W)
             undefined4        Stack[-0x9c]:4 local_9c                                XREF[1]:     08048466(W)
             undefined4        Stack[-0xa0]:4 local_a0                                XREF[3]:     08048472(*),
                                                                                                   08048504(*),
                                                                                                   0804850c(*)
                             main                                            XREF[4]:     Entry Point(*),
                                                                                          _start:080483a7(*), 08048604,
                                                                                          08048668(*)
        08048444 55              PUSH       EBP
        08048445 89 e5           MOV        EBP,ESP
        08048447 57              PUSH       EDI
        08048448 53              PUSH       EBX
        08048449 83 e4 f0        AND        ESP,0xfffffff0
        0804844c 81 ec 90        SUB        ESP,0x90
                 00 00 00
        08048452 c7 84 24        MOV        dword ptr [ESP + local_14],0x0
                 8c 00 00
                 00 00 00
        0804845d a1 f0 97        MOV        EAX,[stdin]
                 04 08
        08048462 89 44 24 08     MOV        dword ptr [ESP + local_98],EAX
        08048466 c7 44 24        MOV        dword ptr [ESP + local_9c],0x64
                 04 64 00
                 00 00
        0804846e 8d 44 24 28     LEA        EAX=>local_78,[ESP + 0x28]
        08048472 89 04 24        MOV        dword ptr [ESP]=>local_a0,EAX
        08048475 e8 d6 fe        CALL       <EXTERNAL>::fgets                                char * fgets(char * __s, int __n
                 ff ff
        0804847a c7 84 24        MOV        dword ptr [ESP + local_14],0x0
                 8c 00 00
                 00 00 00
        08048485 eb 4c           JMP        LAB_080484d3
                             LAB_08048487                                    XREF[1]:     080484fe(j)
        08048487 8d 44 24 28     LEA        EAX=>local_78,[ESP + 0x28]
        0804848b 03 84 24        ADD        EAX,dword ptr [ESP + local_14]
                 8c 00 00 00
        08048492 0f b6 00        MOVZX      EAX,byte ptr [EAX]
        08048495 3c 40           CMP        AL,0x40
        08048497 7e 32           JLE        LAB_080484cb
        08048499 8d 44 24 28     LEA        EAX=>local_78,[ESP + 0x28]
        0804849d 03 84 24        ADD        EAX,dword ptr [ESP + local_14]
                 8c 00 00 00
        080484a4 0f b6 00        MOVZX      EAX,byte ptr [EAX]
        080484a7 3c 5a           CMP        AL,0x5a
        080484a9 7f 20           JG         LAB_080484cb
        080484ab 8d 44 24 28     LEA        EAX=>local_78,[ESP + 0x28]
        080484af 03 84 24        ADD        EAX,dword ptr [ESP + local_14]
                 8c 00 00 00
        080484b6 0f b6 00        MOVZX      EAX,byte ptr [EAX]
        080484b9 89 c2           MOV        EDX,EAX
        080484bb 83 f2 20        XOR        EDX,0x20
        080484be 8d 44 24 28     LEA        EAX=>local_78,[ESP + 0x28]
        080484c2 03 84 24        ADD        EAX,dword ptr [ESP + local_14]
                 8c 00 00 00
        080484c9 88 10           MOV        byte ptr [EAX],DL
                             LAB_080484cb                                    XREF[2]:     08048497(j), 080484a9(j)
        080484cb 83 84 24        ADD        dword ptr [ESP + local_14],0x1
                 8c 00 00
                 00 01
                             LAB_080484d3                                    XREF[1]:     08048485(j)
        080484d3 8b 9c 24        MOV        EBX,dword ptr [ESP + local_14]
                 8c 00 00 00
        080484da 8d 44 24 28     LEA        EAX=>local_78,[ESP + 0x28]
        080484de c7 44 24        MOV        dword ptr [ESP + local_84],0xffffffff
                 1c ff ff
                 ff ff
        080484e6 89 c2           MOV        EDX,EAX
        080484e8 b8 00 00        MOV        EAX,0x0
                 00 00
        080484ed 8b 4c 24 1c     MOV        ECX,dword ptr [ESP + local_84]
        080484f1 89 d7           MOV        EDI,EDX
        080484f3 f2 ae           SCASB.RE   ES:EDI
        080484f5 89 c8           MOV        EAX,ECX
        080484f7 f7 d0           NOT        EAX
        080484f9 83 e8 01        SUB        EAX,0x1
        080484fc 39 c3           CMP        EBX,EAX
        080484fe 72 87           JC         LAB_08048487
        08048500 8d 44 24 28     LEA        EAX=>local_78,[ESP + 0x28]
        08048504 89 04 24        MOV        dword ptr [ESP]=>local_a0,EAX
        08048507 e8 34 fe        CALL       <EXTERNAL>::printf                               int printf(char * __format, ...)
                 ff ff
        0804850c c7 04 24        MOV        dword ptr [ESP]=>local_a0,0x0
                 00 00 00 00
        08048513 e8 58 fe        CALL       <EXTERNAL>::exit                                 void exit(int __status)
                 ff ff
                             -- Flow Override: CALL_RETURN (CALL_TERMINATOR)
        08048518 90              NOP
        08048519 90              NOP
        0804851a 90              NOP
        0804851b 90              NOP
        0804851c 90              NOP
        0804851d 90              NOP
        0804851e 90              NOP
        0804851f 90              NOP
*/