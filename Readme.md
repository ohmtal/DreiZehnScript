# DreiZehn-Script

A modular, MIT-licenced, scripting language built from scratch in C++. 

**Current Development Version: 1.0c**

Last fast Version is 0.93. I added full nativ field and struct support at 1.0 
and had to restructure the AST Interpreter. The ByteCode is currently disabled.

-  High optimized AST-Interpreter
- ~~High optimized Byte-Code Compiler (WiP)~~

[Handbook](handbook/Main.md)

[Cheat Sheet](handbook/CheatSheet.md)

[Todo / Done List](docu/Todo.md)

[Benchmark Results](docu/Benchmark.md)


### Why is it called DreiZehn Script ? 
Dreizehn is the number 13 in german. I also work on ElfScript (Elf == 11 in german) and so i count up. 
I did not want to use the Umlaut "ö" in Zwölf (==12) so i stepped up to 13 which is DreiZehn.
Dreizehn is also a prime number, happy number, Fibonacci number, a lucky number and much more.


## Build the Demo:

```
cd demo
cmake -S . -B build
cmake --build build
```
