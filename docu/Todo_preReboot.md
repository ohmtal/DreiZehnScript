# DreiZehn Todo

## 0.2

- [X] fix Identifier and Keywords can be delimited by a '.' or ':'
- [X] neg numbers and fix '.' somewhere outside a number  
- [X] fix Garbage collection to current scope, using a current scope global env 
It needs to be done in "end" 
- [X] add preprocessor with ';' break to lines
- [X] added multiline statement parser and fixed issues with undetected syntax errors - endless loop
- [X] while or similar while(true) loop

## 0.3 

- add some basic SDL3 bindings ;) Test if i can use my ElfScript macros - but i 
don't have  PoD Types here at the moment. 
- [X] setup project Simply added to current CMake
- [X] add some basic bindings
- [X] fixed if statement broken after while inserted
- [X] added getDouble/getInt for auto type convert
- [X] BinaryExpression::evaluate uses getDouble
- [X] Added else and finally fixed If as BlockStatement - run in a own execute !! .. variables ?!?
- [X] "!=" as compare 
- [X] add a constant system ...
    - true and false added in core
- [X] write the starfield demo in DreiZehn
- [X] test params  => if (math.random 10 20) != 4 print "huhu" end
- [X] need: ||, &&, <=, >=, >>, <<, |, &
- [X] Pointer method calles with Array '->' \o/
- [X] rewrote RunScript .. 
- [X] added Symbols Table for fast lookup variables/functions/constants ....
- [X] optimized a bit found 3 sek on test_var bench ;) 

## 0.4
- [X] VariableFrame for variables and garbage collection
- [X] ValueObject type registry (gUserObjectTypes / registerUserObjectType)
- [X] When a new String is set the old should be deleted!!! ..
    => added an mAssigned flag
- [~] add delete method to ALL object.  .. onMethod must call the parent 
    => let the garbage collection do that - i added the assigned flag. 
- [X] Bytecode 
    - [X] change the direct threading like it is in ElfScript
    - [X] While i port it use the new VariableFrame 
- [X] Better Garbage collection and array also keep track of object assignment
- [X] Before I continue with ByteCode I'll optimize the current code i guess i can get
under 15 sec and beat python here without bytecode ;)
    - [X] Operator ++, --, +=, -=, *=, /= 
    - [X] other BinaryExpression to switch case
- **12.478u 0.002s 0:12.52 99.6%    0+0k 0+0io 0pf+0w** 

## 0.5
- [X] changed all static calls to ":" like math:random or Array:new... so i can use Dot for fields!

- [X] object fields Vector3 example: `v = Vector3.new 1.0 2.2 3.3`
    - [X] using v.x instead of a method -> caller . At the moment the lexer add the '.' to the variable name
        - [X] onGetField => `v = Vector3:new 1 2 2; print v.x v.y v.z` => `1.000000 2.000000 2.000000`
        - [X] onSetField
                TODO: v.x = 1 Syntax-Error: Unexpected token 'Assign' (v.x = 1:1)

    - [~] fix method expression:
        - this only return the first value: `print v->x v->y v->z` => 1.0
            This is because the method call v->x eat v->y v->z .. thats where my syntax kick my ass.
        - The method may tell how may arguments it did consume. 

- [X] Field Assign
- [X] Field Inline MathOp (++/--)

## 0.5c: 
- [X] math fixed: order of operations
- [X] added `ForRange i 10` is the same as in C: `for (int i=0; i < 10; i++)`
- [X] fixed bug in function (fn) parameter variable scope - and force parameter as in local scope
- [X] added optional "Fenster" lib - had to modify fenster.h a bit -. It's handled as Object with methods. 
- [X] ported Fenster Drawing Example to DreiZehn 
- [X] bug on "-" => print (10-1) is 0! , print (10 -1) is error and  print (10 - 1) is 9, while print(10+1) is 11 ok 
    ==> print (10 -1) is still an error but thats ok i guess. 


## 0.5d:
- [X] renamed static / tool calls. Now and finally separated by '::'
- [X] Fenster added some: KEY_ COLOR_ constants
- [X] Added some help commands 
- [X] add core::breath to enable console while running a loop 
- [X] Added StringTable and set all variable strings here with new Value Type StringId
- [X] Since main loop input is non blocking i need a sleep
- [X] added Not `!` or `not` and Module `%` - when both are float it's an fmod
- [X] added `;;` for lazy end
- [X] added export to Fenster 
- [X] changed the register system to only one line per prop
- [X] added one line func for method or field match (matchMethod/matchField)
- [X] Fenster added to the Register System 
- [X] Fenster audio
- [X] Added XAudio

## 0.5e
- [X] separate StringFunctions
- [X] add a toString in ValueObject 
- [X] core::getType

## 0.6a
- [X] moved src to demo and engine to src and add an DreiZehn.cmake file
- [X] Add Base Nodes to clean Enviroment::execute **hope this does not slowdown**
- [X] :( cleaner code cost me about 2 sec in test_var/test_field - i think it's the assign ? 
- [X] found my 2 seconds and got one more

## 0.6b
- started at test_var time:  11.218u 0.012s 0:11.28 99.4%    0+0k 0+0io 0pf+0w
- [X] LiteralExpression :: optimized - value is cached after evaluate! :D - 3sec :)
        => test_var: 8.306u 0.002s 0:08.33 99.6%     0+0k 0+0io 0pf+0w
- [X]  BinaryOpExpression::evaluate optimized using switch - not faster. 
        => 8.383u 0.000s 0:08.41 99.6%     0+0k 0+0io 0pf+0w
- [X] nested if / else: `if (i == 1) print 1; end else print "not"; end`
            only this works: `if (i == 1) print 1; else print "not"; end` and cant
            be nested. Also added mIsImplicit so only one end must be set :)
- [X] string format str::format `"Hello %s" "World"` 
- [X] string OP: 
    - [X] '==' '!=' BAD:  print ("UHU" == "HU") => 1 
    - [X] also '+' '+=' 
- [X] fixed Lexer `t=0;print(t-2);` had problems with the "-" which is used for neg numbers
- [X] parse '#' in lexer as comment - it also can close a comment ! 
- [X] Multiline Statements !! :) ==> Backslash as line break ignore 
- [X] added short if ? : 
- [X] fixed math order again and added BitXOr to order


## 0.6c
- [X] BUG: my mIsImplicit addon `not` became bad `!`
        - cant add an if inside an else statement!!
    
- [X] need continue!!! 
    - [X] while
    - [X] for
    - [X] range
- [X] need an `elif` \o/

- Objects 
    - [X] Object Methods - have to rebuild the call name -- which is not very fast!
        - [X] user defined methods like: `fn Array::foo this; print this; end;` called with `myArr->foo`
        - NOTE: All objects must call =>  `return ValueObject::onMethodCall(methodId, args, ret);`
        - [X] add *class* to call: `myArr->setClassName "SuperArray"`; `fn SuperArray::foo this; print this; end;` called with `myArr->foo`
        - [X]  cache the methods ! 
    
    - [X] Object dynamic fields - can be cached in a table 
        - [X] IMPORTANT ALL OBJECTS MUST CALL Parent:
            - bool onGetField(uint32_t fieldSymbolId, Value& ret) 
            - Value* onGetFieldPtr(uint32_t fieldSymbolId)
            - bool onSetField(uint32_t fieldSymbolId, const Value& value)
            
        - [X] add a map for the field symid/value 
            
    - [X] add a base ValueObject Class Object::new
    
- [X] Bug in assigned counting up like hell (module/RayFirst ) => #29 [0x55fddc2524c0] assigned: 1293 type:1 Object
        was the "this" in function call - i decrement it again after call return 
- [X] core::gc does not remove the not assigned objects ?? 

- [X] create ValueObject->isScriptMethod => need also to do the same as the calling code  so I should add a function 
    - [X] dump should also list the registered scriptMethods!

    
## 0.6d     
- [X] bug return without value: __return_value__ << return 0 if not expression is found
- [X] Fenster Scale 
- [X] help print constants 
- [X] Fenster PixelBuffer object 
- [X] GC: on local var and function parameters: gc count up but is not decremented when frame is deleted 
- [X] alot of stuff to FensterFunctions added

## 0.7a

### Attepmt: instead of hack in array[] with dummy variables try to add an assignment on methods!

- `a = Array::new (Object::new) "cow"`
- `a->at 1 = "Jo cow!"`
- `(a->at 0)->myMethod`
- `(a->at 0).foo = 1`
- what about a this `[a->at 1]="YES!"` - maybe
- object must return a methodValuePtr to get it work or nullptr if not supported 
- if i add the [] for this it could be parsed as a Variable Method Expression , then i also add a Variable Field Expression ?!
- At the moment the Field is hacked in special and does not allow nesting
- No idea if I get this work but i like it more then the `arr[0]` expression because i had affed arr____0 var for this .. 
- writing to a method directly would be much cooler using the ArrayObject or something else which would support it
- or to keep it simple it should be this => `(a->at 0) = "freitag"` parser must except this so the runtime can 
    handle it. 
- same for getter. `a = Array::new Object::new; (a->at 0)->dump; and not tmp = a->at 0; tmp->dump`
`(a->at 0)` return the Value to it also can accept the method call or field access ... 
- i maybe get in trouble with my fast op variable lookup then, because it's runtime stuff not compiletime 
- **FINALLY** `(a->at 0)->dump` does NOT work! but `a[0]->dump` does :) and i renamed Array to Vector
- **FINALLY** `(a->at 0).x = 0` does NOT work! but `a[0].x=0` does :) and i renamed Array to Vector
- **FINALLY** `a = Vector::new 0; a[0] = Vector::new 10 20` and `print a[0][1]` does work! 

- [X] parseLine change from if to switch
       - became slower ?! => 8.897u 0.005s 0:08.93 99.5%     0+0k 0+0io 0pf+0w 
       - NOT i just checked 0.6 pre switch it's same speed i did add a break somewhere before! 
- [X] Rewrite of =, ++,--, !, *=,... 
    - [X] added a evalute to get the pointer virtual Value* evaluatePtr(Environment& env)
        - [X] VariableExpression
        - [X] ObjectFieldExpression
        - **NOTE** more to come if it works! 
        
    - [X] add left expression and change the parser:
        - [X] BinaryInlineExpression (++/--)
            - [X] added to isMathType
            - [X] added to getPrecedence
            - [X] Definition
            - [X] evaluate
            - [X] parser (parseMath!)
        - [X] Assignment     
        - [X] OPAssignment     
            
    - [X] Benchmark .. will be slower i guess .. << NOT 
        same as before: 8.947u 0.004s 0:08.97 99.6%     0+0k 0+0io 0pf+0w
    
- [?] Else is broken ? => `b = !b; if !b; print "is not"; else; "it is"; end; print b`
    => works `a = !a; if !a; print "ja"; else print "not not"; end; print a`
    
- [X] fixed variable and field must return a new Value(0) in getPtr if not found!
    
- [X] now we are in ... add ptr return to Array.at 
    - [X] add a new method caller => onMethodCallGetAssignPtr
    - [X] MethodExpression << Value* evaluatePtr(Environment& env) override;
    - [X] Test: `a = Array::new 10 20;(a->at 0)++;print (a->at 0)` 
    
- [X] did this also: `a = Object::new; a.o = Object::new;`    
    - I guess i need a extra parser like the parse math ? 
    - [X] field: `a.o.x = 1` << Syntax-Error: Unexpected token 'Dot Object field access' (a.o.x = 1:1)
    - [X] method: `a.o->dump` << Syntax-Error: Unexpected token 'Arrow Object Method call' (a.o->dump:1)
    - YAY!
    
## SOLVED in 0.7a :) => Variable problematic 

At the moment it uses flat assignments Identifier = | Identifier.field = . this allows fast setup using Symbols
varid and varid.fieldid. If I change this to a variable expression i need to parse it on runtime which is much 
slower than on compile time. So at the moment only flat variables are allowed and i dont get the array assign
working. I did add it as a "dummy" variable which is not the best idea anyway.

    
## 0.7b    
    
- [X] Vector, Array, [] 
    - [X] rename VectorObjectFunctions => PointVectorFunctions
    - [X] copy ArrayFunctions to VectorObjectFunctions
    - [X] ValueObject add getIndexPtr for ArrayVariable Expression 
    - [X] Add this to Vector 
    
    
    - [X] ValueObject: virtual clone where  the dynamic fields and className
          is cloned when mSupportClone is true and it's called from child with 
          ValueObject::clone 
```
foo = struct "x" "y" "z"
v = Vector::new
v->fill 10 foo
forRange i 10; print v[i];;
Struct [0x5576cc6a4380] 
Struct [0x5576cc6a4540] 
Struct [0x5576cc6a4720] 
Struct [0x5576cc6a4900] 
Struct [0x5576cc6a4ae0] 
Struct [0x5576cc6a4cc0] 
Struct [0x5576cc6a4ea0] 
Struct [0x5576cc6a5080] 
Struct [0x5576cc6a5260] 
Struct [0x5576cc6a5440] 
```
**Also GC is fine**

- [X] fix memleaks fenster

- [X] forEach with ValueObject iter call `v = Vector::new 10 20; foreach item v; print item; end`

- [X] why is it slower ? i changed math a bit , when i worked on bytebeat << this ?
    yes it's the math. after long time trying to make it faster - i give up here!
   AssignOPStatement maybe changed like I did on normal math but i guess it's not faster

   
   
## 0.7c
- [X] optimized iter loops :)
- [X] small optimize register ReturnValueSymbol once
- [X] removed string concat from += !! tryed to optimize it but this is slow!
- [X] Added FunctionMap::ModuleRegistry using `modules` and `import`
- [X] Syntax complete for 1.0 ? 
    - [X] added some examples in examples/
    - [X] inital handbook and examples

    
## 0.7d 
- [X] import does not work when it's running :
    lol the function is looked up while parsing so the Interpreter do not 
    get a function and it's intepreted as unknown variable!
    The lookup on parsing is the best for speed so my Module system is useless!
    ===> the whole script needs to be parsed again since it's in the wrong
         token type or i need to change the preparser ... looking for import 
    THIS => add `#import` to lexer/parser and call it directly , as function was nice but 
            it sucks because of the lookup before the rest of the tokens is generated!!!
- [X] `#` fully to lexer/parser and remove it from preparser  (ScriptLoader)    
- [X] add a `#define name value` for constanted also in lexer/parser to setup constants 
- [X] update scripts with import
- [X] move pixel_buffer to toolbox/
- [X] printf errorf to a overwritable class or add a handler 
        ==> LogHandler
- [X] cleaned up stuff
- [~] Variable Cache attepmt - was fast but did not work so well.... 

## 0.7e
- [X] working on "str::" functions - disabled String object ?! 
- [X] -4 and !true must be capsulate by () ,,,mhh
    - not fixed
    - `-` must be encapsulate 
    
## 0.7f    
- [X] added FlowStatus with return value .. good boost and fixed bug :)


## 0.7g
- [X] Value Reference
    - [X] '&' Tokenizer / Parser => `foo = 1; print (& foo)`
    - [X] '*' Tokenizer / Parser => `foo = 1; ptr = & foo; print ptr (*ptr)`
    - [X] `foo = Struct::new "x" "y"; ptr = &foo.x; *ptr = 99; print foo.x`
    - [X] StarField3.13 with pointer! << not faster - a bit slower ! than StarField2
    - conclusion: not faster but funny

## 0.8a
- worked on handbook and added buildin functions description
- added copyright note zserge/fenster because of used parts in PixelBuffer
- replaced the fill algo with a fast save fill_scanline 
- a bit cleanup
- [X] GarbageCollection as Singleton Class (removed from VariableFrame)
- [~] VariableFrame pool --- **rolled changes back it was slower than before!!!!!!**
- [X] VariableExpression cache 
- [~] Object Field cache **only works on dynamic fields!!!!**


## 0.8b
- [X] guarded all Register functions 
- [X] nailed gcc Release build to -02. Some tests run slower but StarField2 for example result in much better FPS (260 instead of 230)

## 0.8c
- [X] FileStream base also for stdin/stdout :)
- [X] refactored dynamic field and added getFieldCount, getField INDEX, setField INDEX value
- [X] FIXME Auto GarbageCollection is disabled at the moment !  
- [X] FIXME Variable scope - i guess i broke it somewhere - look at scripts/test_Scope.13 !!!!
    - i did at Variable cache!! , removed gCurrentFrame!!
- [X] FIXME something is still wrong with Assign ! scripts/test_Scope.13 at the end it should be cleared
    - it works but since my change the childs are not removed directly so i have to call it more than once
- [X] test in text \\n i added it but not sure it it fail on my print!    


## 0.8d - the global var change 
- [X] I need to change the variable scope .. 
    - [X] since i fixed the scope bug, StarField2 is slower 
            ==> optimized the getCurrentFrame a bit 
    - [X] check if ONLY script functions run in it's own Enviroment << YES
    - [X] changed all loops to current env !!!!!!!
    - [X] if so we can go ahead and add "global" to lexer and Expression
    - [X] modify the Variable Frame Lookup to only toggle main or current
    - ==> funny this is not faster :/
- [X] fill unset parameter with 0 at function call
- [X] fixed foreach issue with assigned
- [X] changed Varableframe Value to unique_ptr
- [X] add Arrow and Dot to expression to also use a constant or methodcall 
    - `o = Object::new; o.struct = Struct::new "x" "y";`
    - [X] Dot: `((o->getField "struct").x)++; print (o->getField "struct").x;`
    - [X] Arrow: `(o->getField "struct")->dump`
    
- [X] test why define constants sometimes fail (prio ?! ) 
      happend on modules/RayFirst.13 screenWidth screenHeight
      , note: FensterShooter was loaded before 
      ==> test.13 test says define overide varable   
      
- [X] added optional "=" in `define foo = "bar"` easier to change from a var ;)


## 0.8e - Inline Field cache :D
- [X] fieldcache again ... i want this ;) 
    - works ok in most tests but on FensterShooter - using object :
        - i have a global object Game with className Game
        - key space is pressed Game::reset is called 
        - this.gameOver = false ; does not change the field!
            - Object [0x55ec88cf05b0]   gameover = 1
            - RESET  Object [0x55ec88cf05b0]  lastSpawn= 1791852217955.000000 GameOver: 1 
    - [X] changed dynamic fields also to unique_ptr ! this fixed it :D


## 0.8f  
- [X] moved Parser header source to cpp
- [X] moved Lexer header source to cpp
- [X] print  0xff0000ff ==> -16776961 . its correct but bad 
      also   print  float::cast 0xff0000ff does! should added as uint32 
      i cast it as double!
- [X] added desc map and parameter to RegisterFunctions 
- [X] coding and testing common tools
- [X] added core::getEnv and core::fetchEnv to get enviroment stuff
- [X] added core::time, core::date and  core::dateutc
- [X] Comma hack to separate parameter at a function call. this works fine but when it is a function call WITH 
        parameter inside a function call - it still need the () !!!!! I dont want to change it to a foo(a,b,c)! i like my
        foo a b c  or now foo a,b,c
- [X] added a third value to `for` the step.
- [X] added `include filename`
        
## 0.8g
- [X] added noExec parameter to `include filename` 
- [X] moved addons from ext/ and src/functions/ to addons/ and added cpp instead of h
- [X] linenoise.c does not work on ms
    => changed to cpp-linenoise in a thread
- [X] made linenoise optional 
- [X] * try to fix msvc build * 
    - 1. disable all addons in cmake
    - 2. start hunting 
- [X] Added KeyValue with => constuctor for Array and Struct :)
- [X] Added ArrayObject / key value table 
- [X] Array: foreach array keys ...but how ..
    - php does foreach ($array as $key => $value)
    - lua for key, value in pairs(my_table) do
    - python keys = my_dict.keys() ... for key in my_dict:
    - at the moment it can be done with:
        `forRange i a->getFieldCount; print (a->getFieldName i) a[i];;`
      this is because Array inherit from ValueObject's dynamic fields
    - I could add a method ->getKeys which return a array ..
    - THIS=> `a = Array::new "x"=>10, "name"=>"hello"; a["adress"] = Array::new "street" => "Elmstreet", "zip" => 12345; forRange i a->count; print (a->key i) "=>" (a->value i);;`
    
- [X] if args on AND (&&) are all evaluated also if the first one is false !! 
    
- [X] check where i added an object with count and "_" values as an Object =>  instead it can be a array now! 
    - [X] sys::args << need to change all script .. i added it alot .. lol
    - [X] fetchEnv
    - [X] exec result - it's one dimanonal so i simply add the index as string too
   
- [X] Script Tree to c++

## 0.9 Bytecode
-  AST-Interpreter: StarField2 is really slow now dropped down from 340 in 0.8e to now 285
but why ?! - i added array ...and moved the SDL3 Functions to cpp?! I just fetched 0.8
it's the same problem.
    - [X] is it the SDL3 move to cpp ? => NO
    - [X] i switch to linenoise cpp => NO
    - NOTE: lol since yesterday 500ms lost on scripts/testBC_simplevar.13 
        did if have a lucky binary yesterday ? 
        
- [X] TOO much is inlined! 
        
- [X] DREIZEHN_DEBUG flag! 
- [X] DECISION pure byte code ot ast/bytecode hybrid ==> pure bytecode which caching ptr :P 

- [X] **removed**: VariableReferenceExpression and VariablePointerExpression!
    While it was funny, it make no sence! ... maybe a comeback when i can do thinks like
    `foo = &(vec->at 0)` which was not possible. It was not faster and i do not port this
    to ByteCode!
    
todos listed here: [TodoByteCode](./TodoByteCode.md)

- 0.9e: Wooot! found the handbreak in Ast-Interpreter  
    - test_var: 2.631u 0.000s 0:02.63 100.0%    0+0k 0+0io 0pf+0w
    - test_field: 3.149u 0.008s 0:03.16 99.3%     0+0k 0+0io 0pf+0w
    - test_fibonacci: 2.388u 0.004s 0:02.39 99.5%     0+0k 0+0io 0pf+0w
    - StarField2: 330-350 FPS
    - *NOTE:* -O2 is still faster than -O3

- 0.9f: more Optimize (replace CFunction call vector with span (c++20))
    - tests with **-O2 and > /dev/null** and best of three
    - test_var: 2.341u 0.005s 0:02.35 99.5% 
    - test_field: 2.936u 0.004s 0:02.94 99.6%
    - test_fibonacci: 2.382u 0.003s 0:02.39 99.5%
    - StarField2 (bench): 6.878u 0.199s 0:07.30 96.7% 
    - i had test_var down to 2.1 and field down to 2.7 no idea what it make it slower again 
    
    
    
# 0.9g    
    
- [X] pointer and reference 
    - [X] reactivate 
    - [X] add bytecode compiler
    - [X] test StarField3
- [X] Curly as Vector Constructor
    - [X] moved vector to core like the base object
    - [X] lexer / parser
    - [X] Interpreter
    - [X] ByteCode
    
- [X] comma not working here: `print math::rand, 12` yes! use ()! DLS have a different parser 
    
    
- [X] Better Error messages: Parser i added linenumber to base AST Node but it's not used anywhere !
    - most terrible error is missing end !! << need to backward check the start points 

- [X] change `#` should not be a block !    
    
### ----------------- tagged 0.9 ----------------- 

# 0.91

- [X] Objects
    - [.] mClassName is a String not a Symbol?!  << is cached! 
    - [X] need ->clone method on ValueObject

- [X] ByteCode i guess i broke it with codelet ? 
    console does nothing on execute but chunk is filled!
    functions attach and patch is stupid !! 
    - rewrite to really add the functions when they are added in code.
    - remove the attach stuff 
    
``` here:
                    if (outerBlock.mType == BlockType::Function) {
                        FunctionMap::RegisteredScriptFunctions[outerBlock.mFuncNameSymbolId].body.push_back(sharedLoop);

                    } else
```

``` and here:
                if (currentBlock.mType == BlockType::Function) {
                    FunctionMap::RegisteredScriptFunctions[currentBlock.mFuncNameSymbolId].body.push_back(sharedAst);
                } else {
```



- [X] Testing BaseFlux13
    - [X] eval is a bad idea to call events like onRender
        - on Interpreter i can simply use => FunctionMap::CallScriptFunction
        - on Bytecode it's compiled in !
            - CallExpression::compile create the chunk with a placeholder for the 
              FunctionPointer
            - I may compile a new call with a single chunk, and patch it
            - i also have all parameters as LiteralExpressions in the AST
            - it should look like
                - for each param:
                    - OP_CONST 
                    - U32 constIdx (pushed as chunk.addConstant(this->evaluate(env));)
                - call
                    - OP_CALL_SF_FUNCTION
                    - U32 argCount
                    - pointer to ScriptFunction
                    - IF NOT RESULT IS REQUESTES: OP_POP_STACK
            - example flux::init is 5 bytes
                - OP_CALL_SF_FUNCTION
                - 0
                - 0x... pointer 
                - OP_POP_STACK
            - example flux::OnMouse x y button isDown << 13 ( 4 * 2 + 5) bytes 
                - chunk.addConstant x, patch pos + 1 
                - chunk.addConstant y, patch pos + 3
                - chunk.addConstant button, patch pos + 5
                - chunk.addConstant isDown, patch pos + 7
                - ONCE! patch pointer: pos + 10
                
              
- [X] adjusted garbage collection again.
- [X] ByteCode: fixed object assign for GarbageCollection on forEach iter var and global var

- [X] Tools::LogHandler should be added to Init

### <<<<< internal 0.90 ----- 0.91 >>>>>>>

- [X] work on parser
    - [X] renamed parseStatements to parse and parseLine to parseStatements
    - [X] parseStatements changed to switch/case and added eol/semicolon here
    - [X] ParseIdenifier separated in it's own function 
    - [X] get rid of globals currentline !! used in AST Node !!
    - [X] full code instead of line by line  !!
    - [X] Blockstack not longer working !!! 
    - [X] Backslash
    - [X] EOL 
    - [X] '--' and '//' comments 
    - [X] runtime error current line is missing after i removed the globals
    - NOTE: ParseScriptToAST is nearly empty now !! 
    - [X] getLine on end check fail - linenumber is wrong in block ! -- fetch the linenumber from nodes :)
    
- [X] added types from DLS and put it into core/Types.h
- [X] continue with Globals cleanup! 
    - [X] Globals::gCurEnv / gMainEnv
        - onMethodCall(uint32_t => onMethodCall(Environment& env, uint32_t
        -> ValueObject::onMethodCall(methodId, => ValueObject::onMethodCall(env, methodId,
    - [X] PrintRuntimeError
    - [X] GlobalVarList to Enviroment now using Globals::MasterVariableFrame-> , i fix this later
    - [~] OnBreath ?!
        
- [ ] new created issues
    - [X] Variable NOT found! => i guess it's the GlobalVarList 
    - [X] Backslash not working correctly look at scripts/fenster.13 
        - its not working when in parameter scan when it's directly after function call
            - this works: `a = print 0\`
            - this not: `a = print \`
            - isContinueToken check isMathType and it is 
    
- [X] ParserFrame is also global !
    
- [X] ByteCode
    - encapsulate VM with chunk in a class/struct 
        - MasterChunk
        - CompilerScope scope
        - ValueVector locals
    - [X] inital 
    - TOBAD: !!bytecode became slower!! test_var is about 100-200 ms slower. it's the mLocalVar! 
    - [X] some expression linenumbers was not set 
        
        
        
----------------------------------------------------------------------------
                --- USING BRANCH EXPERIMENTAL ---
                git switch [main | experimental]
----------------------------------------------------------------------------
- [X] VariableFrame:
    - LocalVariable enviroment is done:
        - AstNodes.cpp CallScriptFunc :: arguments as expression 
        - Functionmap CallScriptFunction :: arguments as ValueSpan
    
    - symId
        - [X/X] VariableExpression
        - [X] ForStatement
        - [X] ForRangeStatement
        - [X] ForEachStatement
        - 
    
    - _____________________________
    - the key is: guessGlobalVarAndInsertLocalIfNot - here i could resolve the index 
    - bytecode: but whats about the redundant CompilerScope ? i guess this is obsolete then ?! 
    - save varcount then in AST Node! 
    - NOTE: i started but restored again .. must think about it more.
    - [X] VariableFrame stuff can be added directly to Enviroment
    - [X] globals should use register like in DLS
    - [X] Interpreter: locals should have a offset and not spawn a new Variable frame
    - [X] IMPORTANT!  get rid of : Globals::MasterVariableFrame 
    
### Ok some problems:

At the moment i test with starfield.. need something better where i see whats wrong.

    
- ByteCode 
    - [X] registers are out of sync - VM localvars use different Register as ParserFrame 
        - GET LOCAL COUNT: 16 : 0 1 2 8 3 9 4 5 6 10 11 12 13 14 15 7
        - changed this scope insert it on the correct position but did not help
            - GET LOCAL COUNT: 16 : 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15
        - was a bug in insertLocalVar i return the size of the main vector! 

- [X] shooter.13    
    - [X] linenumber is still a problem!!!! << BinaryAndOrExpression!!!
    - [X] line concat Backslash not working sometimes (shooter.13)=>  Special is isContinueToken handling
    - [X] Message: Runtime Error in native function call ?! 

- Interpreter:
    - [X?] main variables does not push a count and so nothing does work!
        - added varCount to BlockStatement but i have a lot of Blockstatements
          so a new push kick the stack to somewhere !
    - [X] found out when a file is included the result of a function is not assigned!
        - when i directly print it it works
        - when i assign it is works not!
        - i guess it's my pointer handling the pointer is changes ?! 
    
    -  handling: **Variable not found** must stop also on Interpreter
    
    
- I dont like this! what to push into main:
    - [X] Backslash fix
    - [X] Comma break remove 
    
    
it works now :) But it's usually NOT faster (except fibo is) as before and i lost
the local access in console. Also bytecode is slower on baseFlux13 ... ?!
    
    
I moved this to main also if it's a bit slower. So: back on track 
    
----------------------------------------------------------------------------

- 0.91 Interpreter: **-O2 and > /dev/null** and best of three
    - test_var: 2.375u 0.005s 0:02.38 99.5% << slower since change to global/local register changes ahead see below
    - test_field: 2.799u 0.002s 0:02.80 99.6%
    - test_fibonacci: 0.743u 0.002s 0:00.74 100.0% << must faster with the register :)
    - StarField2 (bench): 6.607u 0.192s 0:07.03 96.5%

- 0.91 ByteCode: **-O2 and > /dev/null** and best of three
    - test_var: 1.211u 0.004s 0:01.21 100.0%  << slower since localvar is part of VM and not global or in function
    - test_field: 1.725u 0.003s 0:01.73 99.4%
    - test_fibonacci: 0.347u 0.005s 0:00.35 97.1%
    - StarField2 (bench): 5.230u 0.180s 0:05.64 95.9% 

    
### <<<<< internal 0.91 ----- 0.91b >>>>>>>    
    
- [X] Want the localvar access back to Interpreter and maybe bytecode
    - at the moment i have two local vars one in bytecode and one for Interpreter
    - change the code so i only use one localvars - the Enviroment one 
    - ParserFrame stuff can be done by enviroment so i can add a localvar lookup 
      for the root locals and use it when code is added via console. 
    - CompilerScope for variables is obsolete then ?! 
    - Remove recurive stuff (parent) from Enviroment
    - maybe merge variable frames again and use a pointer array to the variables 
        - 0 points to local (needs to be updated every push/pop)
        - 1 points to globals 
        - fetch it like mVariableBase[isGlobal][varRegister]
    - i need a setVariable for globals like i had in VariableFrame 
    
    - [X] added reserve and lookup for root locals and modified parserFrame, remove varCount from Ast Node
    - [X] added code to Enviroment.cpp 
    - i keep the locals in bytecode as they are 
    
    
- 0.91b Interpreter: **-O2 and > /dev/null** and best of three
    - test_var: 2.009u 0.003s 0:02.01 99.5% 
    - test_global: 2.019u 0.005s 0:02.03 99.0%
    - test_field: 2.396u 0.004s 0:02.40 99.5% 
    - test_fibonacci: 0.736u 0.004s 0:00.74 98.6%
    - StarField2 (bench): 6.432u 0.196s 0:06.84 96.7%  

- 0.91b ByteCode: **-O2 and > /dev/null** and best of three
    - test_var: 1.238u 0.004s 0:01.24 99.1%
    - test_global: 1.443u 0.005s 0:01.45 99.3% 
    - test_field: 1.654u 0.001s 0:01.65 100.0%
    - test_fibonacci: 0.343u 0.007s 0:00.35 97.1%
    - StarField2 (bench): 5.057u 0.215s 0:05.50 95.6%
    
### <<<<< internal 0.91b ----- 0.91c >>>>>>>    

- [X] With the new local variable system unknown variables no longer cause a parse error
this is not a problem for the program but for finding a misstype 

- [X] removed inline cache for globals since globals are also registers 
    
- [X] replaced std::rand with xoshiro256 (toolbox/FastRng.h)    
    
- 0.91c Interpreter: **-O2 and > /dev/null** and best of three
    - test_var: 1.746u 0.006s 0:01.75 99.4%
    - test_global: 1.743u 0.004s 0:01.75 99.4% 
    - test_field: 2.122u 0.005s 0:02.13 99.5%
    - test_fibonacci: 0.677u 0.007s 0:00.68 98.5%
    - StarField2 (bench): 6.213u 0.196s 0:06.65 96.2%

- 0.91c ByteCode: **-O2 and > /dev/null** and best of three
    - test_var: 1.085u 0.003s 0:01.09 99.0%
    - test_global: 1.276u 0.004s 0:01.28 99.2%
    - test_field: 1.575u 0.003s 0:01.58 99.3%
    - test_fibonacci: 0.313u 0.007s 0:00.32 96.8%
    - StarField2 (bench): 5.063u 0.184s 0:05.45 96.1% 
  
**lucky binary!**
    
### <<<<< internal 0.91c ----- 0.91d >>>>>>>        
- [X] Curly creates an Array if all values are keyvalue else it creates an Vector

- [X] i cancled this serveral times but keyvalue object need methods : ->key ->value
keyvalue was designed as an Array Object Construct helper but it should be also have
this two methods. no idea what it can be used for - but it's implemented.
    - [X] methods
    - [X] enable assign for value ...

- NOTE added a new OP_CODE and test_var raised from 1.085 to 1.300 sec ... grrrr    
 
- [X] Test and port thread safe symboltable from DLS 
   
- [X] Interpreter Test Garbage Assign test_Garbage have lots of objects left 
    - passed: `foo = Object::new` multiple times 
    - passed: `v = Vector::new; v->push (Object::new); core::printgc;`
    - fail: `fn lala; v = Vector::new; v->push (Object::new);; lala;core::printgc;`
        - it keep the last assigned - so it's the function and test_garbage is much more nested
    - `fn lala; forRange i 10; v = Vector::new; v->push (Object::new) end;end; lala;core::printgc;`
        -  here also one vector left and one object so it's the Script function call
        which does not unassign the local variables after exit. Caused by my latest change
        to local variable stack from VariableFrame. This was done be VariableFrame pop before!
    - [X] Enviroment.h about line 130 when the stack is popped.
    - [X] test_Garbage    
        
- [X] init VM/Interpreter locals only when it's really runs << save some bytes
        
        
- [X] another Interpreter root locals bug: when running Benchmark doBenchMark is 
not detected or not set ?!
    - passed: `foo = 10; i = 0;if i == 0; while i < 4; i++; print foo;; end`
    - mhh i'am sure it did work yesterday - i did a benchmark 
    - look like it's removed ... garbage collection fix ?!  << THIS!
        
- [X] ByteCode Bug: Method Script calls "this" is not attached !!!
    - [X] `foo = Object::new; fn Object::bar this; print this;;foo->bar`
        - `[warn] [Parser LINE:1]: Unknown Identifier: foo`
        - parser status on last foo it is in a block! called from parseIdentifier
        - i had disabled endFunc in `TokenType::End` not sure why tagged: 2026-11-23
        - now i now this cause a crash testing with "main.13" multipe endFunc
        - the problem with the onliner is it does not find the way back to "::parse"
        - i added ::End Token in Blocks check: `if (peekPrev().mType == TokenType::EOLToken || peekPrev().mType == TokenType::End)`
      
      
    - `fn Object::bar this; print this;;foo = Object::new;foo->bar`
      ==> This works on both ?! 

    - [X] but in miniFB bc also does not work when it's global! i broke it somewhere 
        - debug start at: handle_OP_CALL_OBJECT_METHOD 
        - scrambled order: `this: 800 w: 430 h: 2 fontscale: MiniFB [0x556cf8e663b0]`
        - i guess it's my register change with the new frameParser ? 
            - passed order: `INSERT:VAR this [REG:0] {block:1}` so it's in the VM!
            - i push "this" to the bottom: `PUSH_STACK(obj); //push this`
                - lol thats why it's the last : `OP_CALL_SF_FUNCTION` push it reverse!
            - added new OP_CODE: OP_CALL_SF_METHOD is the same as OP_CALL_SF_FUNCTION but repair the param order.

    
### <<<<< 0.91 ----- 0.92 >>>>>>>     
- [X] renamed mByteCode to mTape - i like this name more ;)
- [X] added script reload and infos from DLS Baseflux

- [X] ByteCode 
    - [X] RuntimeError should goto OP_EXIT 
        - define as VM method so i can easier so it
        - the "exit 1" can be removed then - bad practice
        - macro: THROW_VM_ERROR
        
    - [X] when i have a function and do a assign to it bytecode compile fail without an 
        error message why and Interpreter ignores it ?! 

    - [X] test.13 (this thing became a mess ;)): but `VM Locals Stack Overflow` should never happen
        mLocalsStartIndex at maximum 65535 !!!! WTF! 
        - OP_CALL_SF_FUNCTION runs in an endless loop on IP 0?!?!?
            - it's the `include "scripts/test_include.13"` ?!
        - [X] added disassembleCode :D
        - [X] fixed IncludeStatement \o/


- [X] Interpreter
    - [X] on interpreter it should also end on a RunTimeError.
        - splittes runtime and compile error to set `InterpreterFatalError`
        - added FlowStatus::Error
        

- [X] BaseElf13: interpreter and bytecode reload fail. Do i need to  register the events again?!
    - **testing on Interpreter**
    - global Rects are 0 after reload - objects are still assigned in GC
    - when i set global/root locals before reload the values are still ok. 
    - when i assign Rects to a varible it's still set after reload
    - LOL! in code we have `global Rects = 0` thats why it's 0 after reload!
    - FIX: only define not set! => `global Rects`
    
- Finally: reload with *event driven loop* runs with Interpreter and ByteCode :D


- [X] Value getDouble return silent nan and convert string to number, getInt use not getDouble

- Understanding bytebeats and js specials
    - "[]" operators
        - `"123"[0]` is `1` on math the string is casted to number so `"123"[0]*5` is 5
            - parser string literal is the same as a isString() Value
            - getDouble on String return the converted number like my int::cast automaticly 
        - `true + "1"` => `"true1"` << i replaced string concat with ".." so doesnt matter
        - `[] + 1` => `"1"` << this would be a number 1 but i dont have [] lists. 
        - but i could have `{1,2,3}[0]`
        - [X] move the "[" "." "->" to a new parsePostFix and attach it 
            easier than i thought :)
    
    - ',' in assign expressions calulate inline a value like: return t+5,t*2
        Comma (,): Precedence 1 
        - started and added SequenceExpression but did not get parser working so far
        - tagged with "NOTE CANCEL"
        - need to find a position where it works with Paren : 
            - `a = b=10,b*5;print a` => `10` this is ok 
                (i had this in parseComp.. but paren does not work there)
            - `a = (b=10,b*5);print a` => now it should be `50`
            debug::printAst "scripts/l.13"


Removed all comma handling for sequence and get:

```
error] [Parser LINE:2]: Error: Missing closing bracket (parsePrimary)   
  ==> c = (x=4,x++)
[error] [Parser LINE:2]: Assignment but no Assign Expression!   
  ==> c = (x=4,x++)
[error] Syntax-Error: Unexpected token 'Comma' (c = (x=4,x++):2)
[error] Syntax-Error: Unexpected token 'RParen )' (c = (x=4,x++):2)
+-- Main Programm Block [L:0] (1 items)
    +-- BinaryInlineExpression [L:2]
```
so this is a good point to start ;)
- it only create the x++ (this would be mLeft)
- need to change Paren parsing - i guess
- must be added to parse math and Assign, AssignOp need a higher Precedence ? 

   
debug::printAst "scripts/l.13"; run "scripts/l.13"

- WORKS: `a = (b=2),b*3`
- NOT: `a = b=5,b*3;` if b ==1 it does a and b => 3 9 27
- NOT: `a = (b=5,b*3)` like before 3 9 27 or stays on 0
- NOT: `print a,b` : only print a


- [X] from DLS optimize
    - [X] beautify bytecode dump
    - [X] c function void 
    - [X] mConstants accept dups - we can save some data here ! 
    - [X] op dup 

- [X] Added MathFunc to sync Interpreter and ByteCode Math - ByteCode is a bit slower now 
    .. 1.4sec for test_var! i was at 1.1sec :( - but sync is more imortant!

- [X] added lot more math:: functions and constants 

- [X] finally Comma rocks - need to be more tested and COMMA_MADNESS flag removed.
    
- 0.92 Interpreter: **-O2 and > /dev/null** and best of three
    - test_var: 1.758u 0.003s 0:01.76 99.4%
    - test_global: 1.755u 0.003s 0:01.76 99.4%
    - test_field: 2.168u 0.009s 0:02.18 99.0%
    - test_fibonacci: 0.637u 0.009s 0:00.64 98.4%
    - StarField2 (bench): 6.238u 0.252s 0:06.68 97.0% 

- 0.92 ByteCode: **-O2 and > /dev/null** and best of three
    - test_var: 1.315u 0.009s 0:01.32 99.2% :(
    - test_global: 1.459u 0.006s 0:01.47 98.6%
    - test_field: 1.785u 0.013s 0:01.80 99.4%
    - test_fibonacci: 0.366u 0.006s 0:00.37 97.2%
    - StarField2 (bench): 5.121u 0.211s 0:05.52 96.5% 

i should have stop at *0.91c* and never touch it again ;)
    
### <<<<< 0.92 ----- 0.92b >>>>>>>  
    
- [X] find the lost performance *235ms* at test_var! since 0.91c , also StarField2 is slower 
    - OP_FUNC_VOID, OP_DUP or my math changes - or localvars ?
    - found some (disabled locals size check) and removed FORCE_INLINE from ValueMath 1.214
    so the gap is *134ms* - i could add the locals to the function which should be faster
    but then i cant access the root locals in console. 
    - ok i stop now :P 
    

- BAD or GOOD? : functioncall fail now:   item["vec"] = Vector::new (math::randomf * 2.0 - 1.0) (math::randomf * 2.0 - 1.0)
    - i could use `  item["vec"] = Vector::new (math::randomf * 2.0 - 1.0, math::randomf * 2.0 - 1.0)`
    and i like this more so i keep it  - this means CHECK all written script ^^ 
    - reverted again .. need to fiddle more ! =>   `c = MiniFB::color (math::random 150 255) (math::random 150 255) (math::random 150 255)`
        - when i check for LParen here it becomes "required" !
    - to paren or not to paren this is the question ;) 
    - NOT!:  Like in the function call. accept (,) on for, forRange and forEach 

- [X] ` print "hello", "world", (-1 *55 -1)` the "-" is still a problem Unary should be a math type! 
    - [X] remove "-" from TokenType number

- [X] function call with optional () as long we have no whitespace    
- [X] COMMA_MADNESS cleanup - looks good so far so i guess: GO!
- [X] unary again :( => `print 200 - 200 / 4` => 0 !!!!! changed Precedence
- [X] optional () as long we have no whitespace 
      - [X] For
      - [X] forRange
      - [X] forEach
      - [X] method calls 
      
- [X] unarry 
    - [X] '~' 
    - [X] '++'/'--' ==> print ++4  ==> use print as left so it must be: `print (++4)` or `print((++a))`
        - [X] ByteCode : 2 new Opcodes : OP_UNARY_INC_LOCAL, OP_UNARY_INC_PTR
        - [X] Interpreter:
            - [X] handles `a++` as `++a`
        ==> I just tested ElfScript also handle a++ as unaray so it `%a=0; print(%a++);` print `1` wrong!
            Also Auteria does so it's a feature? 
    
- [~] No error on: `if (false) prunt jji;;`  when it's used before - looks like a variable is added ?! 
        ==>  varRegister = parserFrame.insertLocalVar(nameTokenSymbolId);
        i dont want changes this - i give a warning once.  
        
- [X] '//' not working after define ?! but '#' does

- short test_var check => 1.124u 0.003s 0:01.12 100.0% :: PASSED but still 44ms gap

- [X] BUG HolyCow starting Starfield runs a loop and open windows until i kill it!
    - if: is working 
    - fail: `Points->fill STAR_COUNT (Vector3::new)`
    - lol i moved the '-' Minus in Lexer - bad idea
    
- [X] ByteCode: Minus Again Starfield have no neg value and start at the middle of the screen
    - [X] Minus - bug in compile - forgot a return!
    - [X] Tilde is also missing in bytecode!

- test_var : lol one opcode added for BIT_NOT => 1.179u 0.003s 0:01.18 99.1% , gap 100ms!


### <<<<< 0.92b ----- 0.92c >>>>>>>  

- [X] missing assign ops  `|=` `&=` `^=`  `>>=` `<<=` `%=`
- [X] Interpreter config for HaltOnError and save errors to a list  ==> `env.HaltOnError = true;`

- short test_var check => 1.249u 0.009s 0:01.26 98.4% :: BAD GAP 169ms BUT PASSED 

- [X] Function Paren => function foo(a,b) print(a,b);end;

- [X] in BaseFlux:
    - [X] Method - GarbageCollection
        - GarbageCollection unassign objects from local variables after Functions ends.
        - If the Object is used as an Argument this is also unassigned
            - Two ways to solve this:
                - THIS -> ignore argument variables on leave 
                - MUCH EASIER - but SLOWER => assign argument variable on first use 
                    - [X] interpreter
                    - [X] bytecode
    - [X] WTF: `#00002 [0x562641864db0] assigned: 266095 type:4 Array age:557683`
        - it the Rects but why is it so high ?!
        - it steady count up in the "::Update" loop where forEach is used.
            - Testing with a Array assiging a entry with object does not count up
            - it's a Vector! :
                - adding objects with push does not count up
                - a foreach on the vector does nicht count up
                - i guess it's only in a function?!
                
        - LOL **GC is no fun**:
            - `#00029 [0x55c4428139e0] assigned: -871 type:5 Vector age:136583`
            - `#00030 [0x55c442817f00] assigned: -11569 type:4 Array age:136583`
            - need a printgc param for abnorm values => `core::printgc 2`
                - ***THIS IN ONLY IN BYTECODE MODE!!!!!!***
            - when update is running (forEach) it's:
                - Rects: `#00029 [0x55636b9cadd0] assigned: -15994 type:5 Vector age:133352`
                    - in Update!
                - Rects[0]: `#00030 [0x55636b9cf270] assigned: 80016 type:4 Array age:133352`
                - Rects[1]: `#00031 [0x55636b9cf510] assigned: 72024 type:4 Array age:133352`
                
            - so what is the difference in BC?! Used in:
                - OP_CALL_SF_METHOD 
                - **THIS IS STRANGE:** OP_LOAD_ARRAY_SYMID 
                    - after i disabled the last Array in  Rects[1] still count up 
                    - it's the last in the list of ForEach so it's `item` when 
                    leave
                    - i guess i broke something else with removeing the assing - i 
                    did not add it for nothing. 
                    - how to solve this stupid thing - it's all about the locals inside
                    a function and forEach
                - OP_SET_LOCAL
                - OP_CALL_SF_FUNCTION
                - OP_CONSTRUCT_VECTOR
                - OP_RETURN
                
            - [X] I disabled all gc assign on locals!!! So i need to lock gc when i enter
              a funktion!
              - i did not change Interpreter - AssignStatement-Evalulate does not check it's 
              global or a local.
              
    - [X] what's about the Root locals ?!?!?!?!? ... bsss ... i'am so ... *lol*

### <<<<< 0.92c ----- 0.92d >>>>>>>  

- [X] fixed ParserFrame mIsInBlock ... and prepared it for lamda

- thinking of lamda:
    - reusing fn - instead of an error because of no function name it should
      switch into lamda mode.
    - Ticky: Capture-by-Value need to copy the parent values into the lamda stack
            every time it is called!
        - Alternativ: only it's local and global scope like the other functions. 
    - `abFun = fn(a,b); print a + b ; return a+b;;`
    - `print(abFun 10 20) // => should print 30 2 times.`
    - i also have to think about map or filter to make a usage of it 

    
- [X] ByteCode methods:
    - Problem: i rewite the bytecode to `OP_CALL_SF_METHOD` nice idea but BAD!
        - when i change the object like in main_objects.13 `Loader::Load`
            - it call the rewrite with `targetIP` and not lookup the object again!
                - too bad the "holy cow" must die !
                    - need to think about this ^^ 
    - mhh in my testscript => scripts/method.13 it works perfect .. 
        - let the holy cow live! 
    - so what went wrong in main_objects?!??!??
        - in my test script it change to TESTTEST 
        - in main_objects it use the right object but call the wrong method!
        - when i call it manually `loader.modules[1]->Enter` it works
        - is it the include this is the only difference between method.13 and main_objects.13
            -> NOT!
        - still try to find out what the difference between method.13 and main_objects.13 or main_pack.13
            -> still think it'a the "holy cow" rewrite. why it's working in method.13 - no idea
    - [X] replaced the bytecode rewrite so OP_CALL_SF_METHOD is obsolete 
    
    
- [X] Method Call: classname should be looked up first ! 
    
- Stateless lamda => only it's own local scope and globals like the other functions
    - [X] fn is now excluive used for lambda!
        - [X] updated lexer/Parser to TokenType::Function
        - [X] replaced all "fn " in scripts with "function "
        - [X] removed fn from help
        
    - [X] To Script
        - [X] Add to AST 
        - [X] parseFn
        - [X] Caller Add to AST 
        - [X] parsePostFix for Caller expect () after var
        
    - [X] Nameless fn becomes a lamda.
        - register with "fake" function name like `___lamda__id__`
        - implement with => single call fiddle with KeyValue - should lookup 
          last AST and create a the function call here. NOTE: the right of => is
          the return value! maybe mixed with sequence ? 

    - [X] Value 
        - [X] TAG_SF_ID 
        - [X] add 
            - [X] constructor => Value(U32, U64 tag)
            - [X] getter 
            - [X] validator 
            
    - [X] 'fn' functiondef return a value ? but since i save the symid it should not be 
        - [X] Bytecode  
        - [X] Interpreter simple return it's symId
        
    - [X] parse Identifier need to handle new calls using parsePostFix for arguments
    
    - [X] Add to AST 
        - [X] Add to Interpreter to call the ScriptFunction 
        - [X] Add to ByteCode to call the ScriptFunction 
    
    - [X] VectorValueObject
        - bytecode: i need to allow a second VM::run instance then - why should'nt this work?! 
            - look at FireScriptEvent here i do what i need . 
        - [X] map : Returns a new modified by lambda calculation vector 
            - fn(value, [index], [this]): value
            - check we have at least ONE argument in function
            - call the script with the current value
            - add the result to an new result 
        - [X] filter: Return a new Vector filtered by condition result
            - fn(value, [index], [this]): boolean
            - check we have at least ONE argument 
            - call the script with the current value
            - add the current value to a new if condition is true
        - [X] reduce(fn, [initialValue]) : Returns ONE aggregated Value
            - fn(accumulator, currentValue, [index], [this]): value
            - check we have at least ONE argument (fn), second (initialValue) is optional
            - if initialValue is given: start with initialValue as accumulator at index 0
            - if no initialValue: use vector[0] as accumulator and start at index
        - [X] also added: find, some every.    
    
    - [X] Vector.cpp - too much in header! 
    
### <<<<< 0.92c ----- 0.92d >>>>>>>  

- short test_var -bc check => 1.242u 0.006s 0:01.25 99.2% : GAP: 162ms
- short test_var check => 1.740u 0.013s 0:01.75 100.0%: GAP: -6ms !
- short Starfield2 check => 5.159u 0.165s 0:05.53 96.0% : GAP 97ms
    
- I added alignass for dispatch table again, in my first tests i had 64 and it
was slower then without - now set to 1024! lol :

- 0.92d Interpreter: **-O2 and > /dev/null** and best of three
    - test_var: 1.743u 0.003s 0:01.74 100.0%
    - test_global: 1.753u 0.003s 0:01.75 100.0%
    - test_field: 2.164u 0.006s 0:02.17 99.5% 
    - test_fibonacci: 0.665u 0.003s 0:00.67 98.5%
    - StarField2 (bench): 6.121u 0.232s 0:06.55 96.9%

- 0.92d ByteCode: **-O2 and > /dev/null** and best of three
-  alignas(1024)
    - test_var: 1.148u 0.006s 0:01.15 99.1% 
    - test_global: 1.371u 0.003s 0:01.37 100.0%
    - test_field: 1.674u 0.006s 0:01.68 99.4%
    - test_fibonacci: 0.322u 0.006s 0:00.32 100.0%
    - StarField2 (bench): 4.932u 0.185s 0:05.32 96.0%

- 0.92d ByteCode: **-O2 and > /dev/null** and best of three
-  alignas(2048) ! i would say to high but:
    - test_var:     1.085u 0.006s 0:01.09 99.0%
    - test_global:  1.427u 0.003s 0:01.43 99.3%
    - test_field:   1.784u 0.003s 0:01.79 99.4%
    - test_fibonacci: 0.293u 0.013s 0:00.30 100.0% 
    - StarField2 (bench): 4.921u 0.211s 0:05.32 96.4%
- some better some worse ... i keep 1024! all op code should 
be aligned than ! 

Next time i need to change alignment again i guess ;)
    
- [X] ByteCode: bytebeat strato 
    - inline `global d` is not a good idea - i guess it set it to 0 every time.
        - is bad practice anyway
    - CRITICAL: eat memory like hell!! 
        - byte code should be ONLY used on event driven caller like baseFlux 
            , since i locked the GC here.
        - [~] or core::breath should call it with force ?! 
            - REMOVED IT AGAIN!
            - but event driven would be better ! 
    - something is bad here anyway - create vectors like hell!
    - changed it into a class with init the vectors once
        
- [X] ByteCode again: 
    - the beats sounds different => like melody is shifted backward! - i changed the vector constuctor!
        - lol yes constuctor is reversed!
    
- [X] added also `[]` as array constructor in parser 

- [X] VectorObject: 
    - set mElements private    
    - added reserveElements 
    - added addElement with gc assignment
    - added fill with Lambda parameter \o/
    - reviewed Vector methods some return (this) now
    
- [X] Segfault: `vec=[10,20,30]; forEach(n,vec) print vec->pop();;`    
    
- [X] PointVectors 
    - set accept same type or VectorObject
    - make it a function and also call it on constuctor! 
    - [X] Vector3
    - [X] Vector4
    - [X] Vector2
    
    
- [X] Lambda inside lambda local scope problem: 
    `foo = fn() => print "foo"; bar = fn() => foo()` 
    ==> Unknown Identifier : foo 
    ==> Yes it's a local so it's not in the scope :/
    
- [X] math::cbrt can be negativ!     
- [X] fn multiline    
    - [X] separated processBlocks  
    - [X] HACK fest! 
    
    
- [X] define
    - i defined a startnode but then directly push and 
      value is not longer working - while the evaluate hack works
      great to pre compile an constant it failes with lamda functions because
      the function body is there but not defined at all.
    -  STOP and ROLLBACK, see below!! i keep it like it was! 
        - i define it in functions but then it's not in the bytecode and
            cause problems like:
        - BaseFlux bytecode: RegisterScriptEvent cause Segfault when function is missing!
    - Solution kick the bytecode -- no! :
        - bytecodeAdress need to be MAX value to set to invalid
        - can i compile the bytecode out of the Function - should be. => Post compile
        - !!!!! changed CALL_SF to emit symId and added it's symId to the ScriptFunction struct !!!
            - => lol i get it slower and slower but safer and more flexible.
        - fixed ScriptFunction initialized with bytecode adress 0!
        
        
- [X] literal for arrays: `[0.2,0,0.25]` in a loop is created every time. so 
i can test gc but it makes no sense. Parser need to detect this -> evaluate and
replace it with a const literal. Something like this is heavy used in bytebeats.
Don't forget to assign it! 
Good idea but when do I need to give the value and when do I need to copy it ?!
=> ValueExpr .. 
    - define would work in a "big" fn but on parse define is overwritten every tine.
    - need a flag to make an array static 
    - or better check it we had a assign before ! << NOT array push or something also need
      a copy. bummer. 
    - I did not have At so far this is my static key ;)
        - `bb = fn(t) =>  (t*=12,((((128+(t * "1232"[t >> 14 & 3] * [0.2,0,0.25][t >> 12  & 2] )   ) & 255))))  `
        - `bb2 = fn(t) =>  (t*=12,((((128+(t * "1232"[t >> 14 & 3] * @[0.2,0,0.25][t >> 12  & 2] )   ) & 255))))`
        - `bb2(); core::printgc`
        
          
    
    
- [X] Tuple assign: `[ a , b ] = [ b , a ]` or  `{a,b} = {b,a}` not sure
    
    - [X] Parser : new lookAhead and PacMan ;) start with array constructor and 
        change to TuppleAssign when lookAhead match
   
    - [X] Interpreter: save results/var into lists and build the new tuple 
        finally return a new vector object with the result \o/
        - tested: `[ a , b ] = 10; print a,b`
        - tested: `a=5;b=10;[ a , b ] = [ b , a ]; print a,b`
        - tested: `v=[10,20];[ v[1] , v[0] ] = v; print v`
        - tested: `v=[33,99];[ v->at(1) , v->at(0) ] = v; print v`
    
    - [X] ByteCode
        - scripts/tuple.13
    


- [X] add a parse only options - like "-gc" => "-p"
    - [X] parse only function 
    - [X] demo: argument parser depends on implementation "-bc" is done on main.cpp
          at the moment.

- NOTE: Starfield2 now with testing LUT for randoms values.
          
- 0.92d Interpreter: **-O2 and > /dev/null** and best of three
    - test_var: 1.803u 0.006s 0:01.81 99.4%
    - test_global: 1.800u 0.006s 0:01.80 100.0%
    - test_field: 2.148u 0.006s 0:02.15 99.5% 
    - test_fibonacci: 0.665u 0.006s 0:00.67 98.5% 
    - StarField2 (bench): 6.288u 0.205s 0:06.74 96.1%

- 0.92d ByteCode: **-O2 and > /dev/null** and best of three
    - Alignas removed again!
    - test_var: 1.159u 0.013s 0:01.17 99.1%
    - test_global: 1.387u 0.003s 0:01.39 99.2%
    - test_field: 1.726u 0.003s 0:01.73 99.4%
    - test_fibonacci: 0.454u 0.006s 0:00.46 97.8%
    - StarField2 (bench): 4.944u 0.202s 0:05.34 96.2%
     
- [X] Build and run check interpreter and bytecode
    - [X] demo
    - [X] miniFB
    - [X] baseFlux13
     
- git commit -a -m "0.92 completed"; git push; git tag -a 0.92 -m "version 0.92"; git push --tags
     
          
### <<<<< 0.92d ----- 0.93 >>>>>>>  
    
- [X] problem with: `a=1;b=2;c=true?a:b` << Invalid Identifier: a:b
    - [X] Identifier should NOT start with "::"
    - [X] Only double "::" inside identifier allowed
    
- [X] Trampolin :D \o/ Templates
    
- [X] rename to DEFINE_FUNCTION and DEFINE_NS_FUNCTION 
- [X] fix trampolin does not register help  - simply add it at RegisterFunction (last param)
- [X] noexcept to trampolin (see also DLS)
```
template <typename R, typename... Args>
struct FunctionTraits<R(*)(Args...) noexcept> : FunctionTraits<R(*)(Args...)> {};
```
- [X] move the macros out of namespace but must be called inside DreiZehn ^^ 
        
- for external objects allways "::" set root namespace 
- DECLARE_SCRIPT_STRUCT should be called in header to make sure it's done.

- [X] continue with ValueObject Methods 
    - [X] add ValueObject index 0 to help 
    - [X] port all methods 
        - [X] write test script ==> object_methods_test.13
    - [X] test RegisterAutoAssignMethod for getField
        - [X] add caller loop 
        - [X] add to test script 
        
- [~] Check array object for isAt and the help about it
    - i guess i need to rethink array object :P 
        - i use currently the fields and the methods like setField are 
            available but not supported and so not work 
        
        
- [X] if i call FindUserObjectProperty twice with current mType and 0 for base
    i do not need to overwrite the methods only on specials ! 
    isAt is ignored here anyway.

    
    
- [X] Trampolin Field: add loop to ValueObject Test with 
   - TestObject with readonly fields 
    
    
    
- [X] DREIZEHN_NATIV_FIELD_TYPES     
    - `     t = Test::new; t.prop=10; t->dump     `
    - **TEST** VM: ObjectFieldExpression::compilePtr can be removed or 
        byte code works and write to the FIELD_USE_GET_SET?!
        ==> but not as expected ! 
        build a fallback !!! ==> bytecode WORKS and writes to 
        the DUMMY OBJECT ?!?!??!?!
        - !!! disable ObjectFieldExpression::compilePtr completly disable the field !!!!
            - i thougth i had fallbacks implemented 
     
    - **TEST** AST: ObjectFieldExpression::evaluatePtr this is tricky i did NOT
    - **NOTE** what's about: ReferenceExpression and PointerExpression?
    
    - !!! DISABLED !!! 

- [X] OP_INC_PTR does not work with DREIZEHN_NATIV_FIELD_TYPES
    - `     t = Test::new; t.prop++; t->dump    `

- new field benchmark NATIV ON
    - AST (was  2.148u  before) : 2.305u
    - BC (was 1.726u before) : 8.370u <<< `NOOOOO!` thats not acceptable
        
- new field benchmark NATIV OFF
    - AST (was  2.148u  before) : 2.259u 
    - BC (was 1.726u before) : 1.730u << `OK` same speed with  Trampolin but caching
    
- [X] BC field `NATIV ON` i expected it's a bit slower but not 4 times slower than AST
    - [X] rewrite load save with cache + nativ
        - time NATIV OFF => 1.729u 0.006s 0:01.73 99.4%
        - time NATIV ON  => 1.854u 0.003s 0:01.86 99.4% 
    - need more nativ testing before i can say it works.
    
- Native Struct 
    - [X] ID Registry << auto assign in IMPLEMENT_STRUCT (DreiZehn::NativeStructRegistry::allocateTypeId)
    - [X] get field / set field on native struct !!! added an example with functions 
    - [X] GC need a better ->setAssigned only once!! - if possible
        - Added methods Assign and Release to Value Class
        
        
- [X] Native Structs :: The Tricky part
    - [X] Add fields to AST Interpreter
        - [X] evaluate
        - [X] compilePtr:  using Shadow only with `DREIZEHN_NATIV_FIELD_TYPES` on! 
    - [X] Add fields to ByteCode
        - [X] OP_LOAD_OBJECT_FIELD
        - [X] OP_SAVE_OBJECT_FIELD
        - [X] OP_PUSHPTR_OBJECT_FIELD
        - [X] check flushes=> `p = CoolPoint::new(); p.x++; print p.x` print 0

        
- [~] speedup too many hash tables so it's too slow 12sec (DSL test_struct takes under 5sec) for test_var!
    - [X] storages and infos 
    - not only slow (still 9sec) it does not work in Interpreter: `Final sum should be 33 ==  67.568962097167`
        - `f = CoolPoint::new; f.x = f.x +1;print f.x;`
        - => it get the pointer for f.x assignemnt then calulate f.x+1 and the 
        there is a flush so the assignemnt goes to nothing. I knew this FieldWriteBackPool
        is not the best idea ^^ 
    - BC: `Final sum should be 33 ==  7.995880126953125` 

    
- git commit -a -m "0.93 saved"; git push; git tag -a 0.93 -m "version 0.93"; git push --tags
    
## REBOOT!    
    
    
- [ ] Native structs as "field" sucks here! Back to the getter setter idea!!!!!!!!!!!!!
    - i added all pointer assignemnt for speed but this does not work with nativ
        fields. I desined it with "all fields are Value" concept. But binding 
        normal structs is not possible here. 
    
    
- [ ] FieldWriteBackPool: the flush is a real handbreak and not very consistent !!! 
    - need better performance - the call per pointer itself is not the best idea.
    - lost 100FPS on starfield :( accept or what - no idea - 
    - cant push it as static this kill the mutlithreading - which i did not test so far
    - also the if is field ... is bad 

- [ ] Value: print a native struct
    - [X] print the name is enough? .. guess not :P
        
- [ ] parser / lexer: $a becommes symid of "a" for usage as parameter
        Obj::get(o, $a) => get field "a" from object `:a` would be nicer but 
        breaks the TernaryExpression `t?a:b` for example
        OR i only allow ":a" when arguments are parsed als unaray ":"
        would need a low precedence like ','
        
- [ ] GC: list native structs 
        

### <<<<< 0.92d ----- 0.93b >>>>>>>  
- [ ] add help strings for classes
    
- [ ] parser should pre compile (evalute) expressions with only literals and consts 
    
- [ ] Threaded bytebeat test like i did in DLS
    - [ ] Expression compiler/runner
        - [ ] port DLS Marshall 
        - [ ] port DLS Expression compiler / runner
    - [ ] port bytebeat SDL3 code from DLS BaseFlux to run a forumla inside a thread
        - add as object so it can do it's own shutdown inside destuctor
    - [ ] bytebeat with expression 
    
- [ ] build the bytebeat application with DreiZehn on top of OhmFlux
    - [ ] Dreizehn as Bytebeat forumla compiler using ImGui as input 
    - [ ] maybe add it to the Audio Testbed with recording ? or into SoundStudio or better 
        it's own project. 
    - [ ] using some Effects and visualilzer 
    

================================================================================

## still missing:
- [~] ByteCode: hot reload and run! << it works when it's in "Eventmode" like with BaseFlux 
        no idea how to do this when the loop is running. 
- [ ] FileStream ->getError and test modi 
- [ ] from hex: int::cast "0x37" ==> 7 , note: float::cast works but depends on compiler! 

## maybe:
- [ ] i need to get rid of the current Block stuff!! parser frame should be able to 
    handle this. keyword Lambda hackfest!
- [ ] dynamic default params: `function foo(a = math::randomf); print a;;foo()`
        - this need the "get rid" of block stuff, since the function definition
          is saved in functions. So the parameters are not a list of symbols
          but a list of expressions with also a local variable reserve ...
          I think this is kick my ass. 
- [ ] bytecode global lamdas does not work because of loop the old problem
- [ ] ByteCode: if you want script function fast again. add the patch system again!
    i need to path bytecodeAdress and var count if in list. OR add a inline 
    cache << maybe better.
-  Array: compileAssignment still uses SymbolTable::insert! - not sure how to change
- [X] Handbook: CheatSheet for basic syntax and functions.
- [~] while `foo = "abc"; print foo[2]` is working foo[2] = "a" is not. 
      ok yes, it is only working with object which support it like Vector
      not sure if i want do change this

## maybe maybe
- need a die command ?! 
- finish SDL3 bindings 
- finish Raylib importer << stuck at structs inside structs and pointer returns 
- switch / case

 
## aborted but still in code:
- [ ] Marshall ===> my fast Pointer caching make this impossible! DLS would be able to use this.
    mhh how to make the bridge?! onGetFieldPtr is a bit tricky since i do not have
    a Value pointer for setting a new Value .... is fast but not usable for 
    that.
