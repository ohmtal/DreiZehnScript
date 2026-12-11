# DreiZehn-Script

A modular, MIT-licenced, scripting language built from scratch in C++. 

Last fast Version is 0.93. I added full nativ field and struct support and had
to rewrite the AST Interpreter. The ByteCode is currently disabled. Field 
access is much slower than before, because on Assign I have to load the 
current Value to check Garbage Collection assignment and set the new Value. 

- ~~High optimized~~ AST-Interpreter
- ~~High optimized Byte-Code Compiler (WiP)~~

[Handbook](handbook/Main.md)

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
