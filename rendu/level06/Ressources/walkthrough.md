# Project Global instructions
## log with SSH on localhost or IP shown on network (routed to 4242 in QEMU)
```bash
ssh level06@127.0.0.1 -p 42420
```

> Once logged-in, you will have to find a way to read the ".pass" file with the "level0X" user account of the next level (X = number of next level).  
This ".pass" file is located at the home root of each (level00 exclu) user.

***********************************

## LOGIN
Login: level06  
password : h4GtNnaMs2kZFN92ymTr2DcJHAzMfzLW25Ep59mq

## Check the home directory and permissions
```bash
level06@OverRide:~$ ls -l
total 8
-rwsr-s---+ 1 level07 users 7907 Sep 10  2016 level06
```
> We have an executable file level06 with the SUID bit set, owned by level07.

## Try to run the executable
```bash
level06@OverRide:~$ ./level06
***********************************
*		level06		  *
***********************************
-> Enter Login: test
***********************************
***** NEW ACCOUNT DETECTED ********
***********************************
-> Enter Serial: blabla
```
The program prompts for a login and serial number, but does not provide any further instructions or output.

## Check the file type
```bash
level06@OverRide:~$ file level06
level06: setuid setgid ELF 32-bit LSB executable, Intel 80386, version 1 (SYSV), dynamically linked (uses shared libs), for GNU/Linux 2.6.24, BuildID[sha1]=0x459bcb819bfdde7ecfa5612c8445e7dd0831cc48, not stripped
```
it’s a 32-bit ELF executable

## Decompile the executable with Ghidra software or online Decompiler Explorer (https://dogbolt.org)
- Open the executable in Ghidra, we need to import locally the executable.
```bash
❯ scp -P 42420 level06@127.0.0.1:level06 .
level06 100% 7907   385.4KB/s   00:00
```
- Analyze the file in Ghidra (or review the provided source.c).
- Check the decompiled code (or provided source from angr on dogbolt.org).

In the code we have this algo to check the serial number, it have to return 0 (serial == calculated local_14 from given login) to validate the serial.
```c
      local_14 = ((int)param_1[3] ^ 0x1337U) + 0x5eeded; // Initialize local_14 with a value based on the 4th character of param_1
      for (local_18 = 0; local_18 < (int)sVar1; local_18 = local_18 + 1) { //
		  if (param_1[local_18] < ' ') {
			  return 1;
        }
        local_14 = local_14 + ((int)param_1[local_18] ^ local_14) % 0x539;
      }
      if (param_2 == local_14) {
		  uVar2 = 0;
      }
```

We have to reverse engineer this algo to find the correct serial for a given login input.  
Then we have to find the correct serial for a given login input from this algorithm.

``` bash
level06@OverRide:~$ echo "rahmed&hboukhor" | python -c "
login = raw_input().strip() # Read the login input from stdin
if len(login) >= 6 and all(ord(c) >= 32 for c in login): # Check if login is valid
    serial = (ord(login[3]) ^ 0x1337) + 0x5eeded # Initialize serial with a value based on the 4th character of login from the C code algo
    for char in login: # Iterate over each character in the login
        serial = serial + (ord(char) ^ serial) % 0x539 # Update serial with the new calculated value from the C code algo
    print 'Login: ' + login
    print 'Serial: ' + str(serial)
else:
    print 'Login invalide'
"
```

We will get the correct serial for the login "rahmed&hboukhor":
``` bash
Login: rahmed&hboukhor
Serial: 6237657
```

## Run the executable with the correct login and serial

We can authnenticate with the login "rahmed&hboukhor" and the serial "6237657", and we will be authenticated as level07 user to get the password for the next level password file.

```bash
level06@OverRide:~$ ./level06
***********************************
*		level06		  *
***********************************
-> Enter Login: rahmed&hboukhor
***********************************
***** NEW ACCOUNT DETECTED ********
***********************************
-> Enter Serial: 6237657
Authenticated!
$ whoami
level07
$ cd ../level07
$ cat .pass
GbcPDRgsFK77LNnnuh7QyFYA2942Gp8yKj9KrWD8
```

# Access level07
```bash
level06@OverRide:~$ su level07
Password: GbcPDRgsFK77LNnnuh7QyFYA2942Gp8yKj9KrWD8
RELRO           STACK CANARY      NX            PIE             RPATH      RUNPATH      FILE
Partial RELRO   Canary found      NX disabled   No PIE          No RPATH   No RUNPATH   /home/users/level07/level07
level07@OverRide:~$
```
