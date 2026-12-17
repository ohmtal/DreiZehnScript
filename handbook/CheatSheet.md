# DreiZehn Cheat Sheet

| Example | Description |
| --- | --- | 
| 📌 basic |  |
| `print "hello world" 12 3.13`| no paren, space separated |
| `print("hello world",12,3.13);`| optional with Paren, Commas and Semicolon |
| `i=1; j=2`|semicolon only to separate multiple statement is on line else it's optional|
| `print (math::rand) 12`|encapsulate your nested function calls with paren|
| `print(math::rand(),12);`|or use the non space after command paren with commas|
| `if foo == 1; print "it's one"; end`|if, while, function need a `end`|
| `if foo == 1; print "it's one";;`| lazy alias for end is `;;` |
| 📌 comments |  |
| `// this is a comment` | '//' comment. it can be used for one line| 
| `# this is a comment` | '#' comment. it can be used for one line| 
| `-- this is a comment` | '--' comment. it can be used for one line| 
| `print "hello" # this is a comment` | '#' also on the end| 
| `print "hello" // this is a comment` | '//' also on the end| 
| 📌 linebreak |  |
| `print "hello" \ ignored` | to break a line use `\`. everything behind is ignored| 
| `      "World" ` | but on the next line the code continue.| 
| 📌 Math | |
| `f = (10 * 5 + 2 ) / 4 - 1`| basic math - it respect the order|
| `b = true && false` |  boolean and, or |
| `b++;b--` |  increment one and then decrement one |
| `b *= 2` |  multiply by 2 (`*=`, `+=`, `-=`, `/=`) |
| `b ^= 2` |  also bitwise operators and assign (`|=`, `&=`, `^=`, `>>=`, `<<=`) |
| 📌 Loops |  |
| `forRange i 10; print i; end`|  for range loop from 0 to 9. | 
| `for i 10 1 2; print i; end`|  for loop from 10 down to 1 step 2| 
| `forEach item myVec; print item; end`|  iterate a object like a Vector for each item | 
| `i = 5; while i > 0; print i; i = i - 1; end`| while loop | 
| `i = 5; while i > 0; print i; if i == 2; continue;; if i == 1 break;; end`| continue and break | 
| 📌 Condition |  |
| `if true == false; print "Thats wrong!"; elif true != 1; print "also wrong!";else print "OK"; end`  | if elif else |
| `a = true == false ? -1 : 1` | ternary short if/then |
| 📌 Function |  |
| `function greeting name; print "Hello" name; end; greeting "there"`  | function greeting with parameter name  |
| `function getPI; return 3.1415 end; print getPI`  | function getPI return 3.1415  |
| 📌 Sequence |  |
| `obj = ( tmp = Object::new(), tmp->setClassName("MyClass"), tmp)`  | comma separated Sequence, the last value is returned. Should be encapsulated in Paren. Does not support postfixes like(`->`). |
| `print((a = 1, b = 2, a+b))`  | Sequence with function call double paren: print `3`  |
| `print("Result is:",(a = 1, b = 2, a+b))`  | Like before but print `Result is: 3`  |
| 📌 Lambda *fn()*| **Note** The lamdas are stateless. So they are using it's own scope like other functions. There is no Capture. |
| `myRand = fn() => math::random 10 20` | Lambda single Statement with `=>`  |
| `myRand = fn() return math::random 10 20;;` | Lambda without `=>`. It need a `end` and can be multiple statements. **Note** Multiline Lambda can be only defined when they are assigned not as parameter like the single statement lambda. But the Variable can be used as a parameter then.|
| `{10,20,30}->map(fn(v,i,this) => (s = this->size(),v * 3 + i + s) )->dump`   | Usage with a Vector. Supported Vector methods: map, filter, reduce, find, some and every. |
| 📌 Vector | **very powerful** with lambda see also `help::objects "Vector"`  |
| `v = [10, 20]` | Construct an Vector Object.  |
| `v = {10, 20}` | `[]` and also `{}` is valid for constructor. |
| `v = Vector::new(10, 20)` | Same as above. |
| `a =  @[10, 20][math::random(0,1)]` | Construct an static Vector Object. This is useful when it's used in a loop. to not create an Vector object every time. Warning the Vector is not copied on assign! I use this in ByteBeat loops.|
| `vec = []->fill(1000,0)` | Create and fill an Vector with 1k value 0. |
| 📌 Array |  |
| `a = ["x" => 10, "y" => 20]` | In DreiZehn Arrays are Key-Value Tables. |
| `a = Array::new("x" => 10, "y" => 20)` | Same as above |
| 📌 Help |  |
| `help()`  | print the help overview |
| `help::function()`  | print all available functions |
| `help::function("str::")`  | print functions filtered by "str::"|
| `help::objects()`  | print all available classes with it's id|
| `help::objects(2)`  | print information about class with id '2'"|
| `help::const()`  | print all defined constants "|
| `help::const("SDL")`  | print constants filtered by "SDL""|

