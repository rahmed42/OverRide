# Project Global instructions
## log with SSH on localhost or IP shown on network (routed to 4242 in QEMU)
```bash
ssh level03@127.0.0.1 -p 42420
```

> Once logged-in, you will have to find a way to read the ".pass" file with the "level0X" user account of the next level (X = number of next level).
This ".pass" file is located at the home root of each (level00 exclu) user.

***********************************

## LOGIN
Login: level03
password : Hh74RPnuQ9sa5JAEXgNWCqz7sXGnh5J5M9KfPg3H

## Check the home directory and permissions
```bash
level03@OverRide:~$ ls -l
total 8
-rwsr-s---+ 1 level04 users 7677 Sep 10  2016 level03
```

We have an executable file level03 with the SUID bit set, owned by level04.

## Try to run the executable
```bash
level03@OverRide:~$ ./level03
***********************************
*		level03		**
***********************************
Password:test_password

Invalid Password
```

## Check the file type
```bash
level03@OverRide:~$ file level03 
level03: setuid setgid ELF 32-bit LSB executable, Intel 80386, version 1 (SYSV), dynamically linked (uses shared libs), for GNU/Linux 2.6.24, BuildID[sha1]=0x9e834af52f4b2400d5bd38b3dac04d1a5faa1729, not stripped
```

It's a 32-bit ELF executable.

## Decompile the executable with Ghidra or other decompiler
Open the executable in Ghidra; we need to import the executable locally.

```bash
scp -P 42420 level03@127.0.0.1:level03 .
```

## Key findings from the C code
```bash
// Simplified relevant parts from decompiled code:
int decrypt(char key_char) {
  char buffer[29];
  strcpy(buffer, "Q}|u`sfg~sf{}|a3"); // Encoded string
  unsigned int len = strlen(buffer);
  for (unsigned int i = 0; i < len; ++i) {
    buffer[i] ^= key_char; // XOR each char with key_char
  }
  if (!strcmp(buffer, "Congratulatilevel03@OverRide:~$ ./level03
***********************************
*		level03		**
***********************************
Password:322424827
$ ons!")) { // Compare with target string
    return system("/bin/sh");
  } else {
    return puts("\nInvalid Password");
  }
}

int test(int user_input, int constant_val) { // constant_val is 322424845
  int diff = constant_val - user_input;
  switch (diff) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
    case 16: case 17: case 18: case 19: case 20: case 21:
      return decrypt(diff); // Call decrypt with the calculated difference
    default:
      return decrypt(rand()); // Call decrypt with a random value (undesirable path)
  }
}

int main(void) {
  int user_password;
  // ... srand(time(0)) ...
  printf("Password:");
  scanf("%d", &user_password); // Read integer input
  test(user_password, 322424845);
  return 0;
}
```

> The main function reads an integer password from the user.
> This input is passed to the test function along with the constant 322424845.
> The test function calculates diff = 322424845 - user_input.
> If diff is one of the specific values (1-9 or 16-21), decrypt(diff) is called. Otherwise, decrypt is called with a random number.
> The decrypt function XORs the hardcoded string "Q}|u\sfg~sf{}|a3"with thediffvalue (passed askey_char). If the result of the XOR operation is"Congratulations!",system("/bin/sh")` is executed.

## Exploit Plan: Reverse the XOR and Satisfy Conditions

1- Find the XOR key:
We need encoded_string[i] ^ key == target_string[i].
Therefore, key == encoded_string[i] ^ target_string[i].
Using the first characters: key = 'Q' ^ 'C'.
ASCII 'Q' = 81, ASCII 'C' = 67.
key = 81 ^ 67 = 18.
So, the diff value passed to decrypt must be 18.

2- Satisfy the test function's switch case:
The value 18 is in the allowed list of cases (case 16: case 17: case 18: ...). This means if diff is 18, decrypt(18) will be called, which is what we want.

3- Calculate the required user input:
We need diff = 18.
We know diff = 322424845 - user_input.
So, 18 = 322424845 - user_input.
user_input = 322424845 - 18.
user_input = 322424827.

## Exploit
Provide the calculated integer 322424827 as the password.

```bash
level03@OverRide:~$ ./level03
***********************************
*		level03		**
***********************************
Password:322424827
$ 
```
We are authenticated and have a shell with level04 privileges.

## Get the flag
```bash
$ whoami
level04
$ cd ../level04
$ pwd
/home/users/level04
$ cat .pass
kgv3tkEb9h2mLkRsPkXRfc2mHbjMxQzvb2FrgKkf
```

## Access level04
```bash
level03@OverRide:~$ su level04
Password: kgv3tkEb9h2mLkRsPkXRfc2mHbjMxQzvb2FrgKkf
RELRO           STACK CANARY      NX            PIE             RPATH      RUNPATH      FILE
Partial RELRO   No canary found   NX disabled   No PIE          No RPATH   No RUNPATH   /home/users/level04/level04
level04@OverRide:~$
```