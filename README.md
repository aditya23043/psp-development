# Why can't we just compile like on linux?

Normally on Linux, we build our C program using a single command: `gcc
main.c -o main` because it knows how to:
1. compile source code into object file
2. link libc
3. produce executable

For PSP, there are additional commands and we need to run each one
individually
1. Compile for PSP architecture. It is MIPS (Microprocessor without
   Interlocked pipeline stages; a type of RISC), not x86_64
2. Link PSP libraries
3. Convert ELF to PSP executable
4. package into one `EBOOT.PBP`

# Setup (on ArchLinux)
# 
```
paru -S psp-sdk-bin
fish_add_path /opt/pspdev/bin/
```

# How to build for PSP?

For now we will only be looking into how to build the `psp-hello/` program
because that is the only project that is completed as of writing this
README

## Compile

```
psp-gcc -Wall -c main.c -o main.o -I /opt/pspdev/psp/sdk/include
```

## Link

```
psp-gcc main.o \
        -L /opt/pspdev/psp/sdk/lib/ \
        -lpspdebug -lpspctrl -lpspdisplay \
        -o hello.elf
```

## Convert to PSP executable

```
psp-fixup-imports hello.elf
psp-strip hello.elf
psp-mksfo "Hello PSP" PARAM.SFO
pack-pbp EBOOT.PBP PARAM.SFO NULL NULL NULL NULL NULL hello.elf NULL
```

## Copy it over

```
mkdir -p ~/psp/PSP/GAME/HELLO/
cp EBOOT.PBP ~/psp/PSP/GAME/HELLO/
```
