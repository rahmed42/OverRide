# Project Global instructions
## log with SSH on localhost or IP shown on network (routed to 4242 in QEMU)
```bash
ssh level00@127.0.0.1 -p 42420
```

> Once logged-in, you will have to find a way to read the ".pass" file with the "level0X" user account of the next level (X = number of next level).
This ".pass" file is located at the home root of each (level00 exclu) user.

***********************************

## LOGIN
Login: level00
password : level00

## Check the home directory and permissions
```bash
level00@OverRide:~$ ls -l
total 8
-rwsr-s---+ 1 level01 users 7280 Sep 10  2016 level00
```
We have an executable file level00 with suid bit set.

## Try to run the executable
```bash
level00@OverRide:~$ ./level00
***********************************
* 	     -Level00 -		  *
***********************************
Password:
```
The program is asking for a password, we need to find a way to bypass this.

## Check the file type
```bash
level00@OverRide:~$ file level00
level00: setuid setgid ELF 32-bit LSB executable, Intel 80386, version 1 (SYSV), dynamically linked (uses shared libs), for GNU/Linux 2.6.24, BuildID[sha1]=0x20352633f776024748e9f8a5ebab6686df488bcf, not stripped
```
it’s a 32-bit ELF executable

## Decompile the executable with Ghidra software or online Decompiler Explorer (https://dogbolt.org)
- Open the executable in Ghidra, we need to import locally the executable.
``` bash
scp -P 42420 level00@127.0.0.1:level00 .
level00			100% 7280   429.2KB/s   00:00
```
- Open Ghidra and create a new Non-shared project
- Tool chest > CodeBrowser, Then : File > Import File
- Select the file and click OK
- Select the file format as ELF and click OK
- Click OK on the next window to analyze the file (cf source file)
- After analysis, review the decompiled code for vulnerabilities.

## Check the decompiled code
```c
if (local_14[0] != 0x149c) {
    puts("\nInvalid Password!");
}
```
We have the value to authenticate, it is 0x149c in hexadecimal, which is 5276 in decimal.

## Exploit
We can exploit the program by running it with the correct password.
```bash
level00@OverRide:~$ ./level00
***********************************
* 	     -Level00 -		  *
***********************************
Password:5276

Authenticated!
$
```
We are now in the shell with the level00 privileges.

## Get the flag in level01 home directory
```bash
$ pwd
/home/users/level00
$ cd ../level01
$ pwd
/home/users/level01
$ cat .pass
uSq2ehEGT6c9S24zbshexZQBXUGrncxn5sD5QfGL
```

## Access level01
```bash
level00@OverRide:~$ su level01
Password: uSq2ehEGT6c9S24zbshexZQBXUGrncxn5sD5QfGL
RELRO           STACK CANARY      NX            PIE             RPATH      RUNPATH      FILE
Partial RELRO   No canary found   NX disabled   No PIE          No RPATH   No RUNPATH   /home/users/level01/level01
level01@OverRide:~$
```
