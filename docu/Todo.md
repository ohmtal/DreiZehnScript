# Todo and Roadmap for Version 1.0

Pre 1.0 was designed using Value's only and work a lot with pointers to fast
assign new values. Assign did fetch a pointer, cache it if possible, update
gc on old value, update gc for new value and finally write directly to the pointer. 
So fields for example was sooo fast. But with Version 1 i want to link native data types. 
Experimenting with write back cache was bad, as expected, so i changed the 
design to: load value, update gc on old and new then write the new value back.
So it need to fetch a field by symid twice and the native fields pointer can't
be cached so field and writable methods access is much slower. I disabled 
Bytecode complety to go ahead with Interpreter first. When this is done i can
start implementing the bytecode again. 

## Let's make it slow but supporting native types:

- [X] Disable bytecode - i will rewrite it after AST is running *byebye*
    - [X] VM: disable run
    - [X] AST disable all Compile stuff
    - [X] test it + commit
- [X] remove ValuePtr + Expressions and Parser `foo=&bar` stuff
    - [X] AST ReferenceExpression and PointerExpression
    - [X] Parser 
    - [X] test it + commit
    - [X] removed Type ValuePtr
    - [X] test it + commit
    
- [X] Last fast Benchmark (Interpreter)    
    - scripts/test_var.13: 1.816u 0.009s 0:01.82 99.4% 
    - scripts/test_field.13: 2.182u 0.003s 0:02.18 100.0%
    - scripts/test_fibonacci.13: 0.696u 0.003s 0:00.70 98.5%
    - scripts/StarField2.13 bench: 6.213u 0.205s 0:06.65 96.3% 
    
- [X] replace evaluatePtr
    - [X] add evaluateAssign
        - [X] LocalVariableExpression
        - [X] GlobalVariableExpression
        - [X] ArrayVariableExpression
        - [X] ObjectFieldExpression
        - [X] MethodExpression
        
    - [X] replace evaluatePtr with evaluateAssign 
        - [X] BinaryInlineExpression::evaluate
        - [X] AssignStatement::evaluate
        - [X] AssignOPStatement::evaluate
        - [X] BitAssignOPStatement::evaluate
        - [X] StringConcatAssignExpression::evaluate
        - [X] TupleAssignStatement::evaluate << heavy stuff!!
        
    - [X] remove evaluatePtr 
    - [X] move shadow write back to obsolete 
        
    - [X] run test script Interpreter (without redirect output)
        - scripts/tuple.13: OK
        - scripts/test_method.13:   12.657u 0.003s 0:12.69 99.6% 
        - scripts/test_global.13:   2.057u 0.009s 0:02.07 99.0%
        - scripts/test_var.13:      2.066u 0.006s 0:02.07 99.5%
        - scripts/test_field.13:    8.843u 0.019s 0:08.89 99.5% 😞
        - scripts/test_struct.13:   9.898u 0.013s 0:09.93 99.6%
        - scripts/test_nativeField.13: 8.130u 0.006s 0:08.14 99.8%
        - scripts/test_fibonacci.13: 0.802u 0.003s 0:00.80 100.0%
        - scripts/StarField2.13 bench: 6.883u 0.175s 0:07.29 96.7%

        
- [X] Validation for evaluatePtr agaist NaNValue is NOT possible for assign 
        - do i need to rewrite evalute??? 
        - no only evaluateAssign must must be checked!
                
- NOT! ValueObject replace all pointer stuff:
    - **WAIT** check what still can be used! GC!!
    - onGetFieldPtr
    - getDynamicFieldPtr
    - getDynamicFieldPtrByIndex
    - onMethodCallGetAssignPtr
    - onGetArrayIndexPtr
    - onGetArrayByStringSymId
    
## Make it Faster again (1.0b)

- Fields and Methods:
    - The old onGet/SetField vitual methods should be removed since it's a call 
    which can NOT be cached any more. The problem are the optional or flexible 
    parameters. 
    - Methods can be cached when i remove the vitual calls and replace it with 
    registered methods.
    - Struct fields index can be cached - need to replace the maps with lookup/index
    - Dynamic fields index can be cached 
    - Static fields index can be cached 
    
- [X] check RegisterAutoAssignMethod and GC!     
    
- [X] onGetField
    - [X] core/BaseObjects.h
    - [X] functions/PointVectorObjectFunctions.h
    - [X] functions/PixelBufferFunctions.h
    - [X] SDL3/SDL3Functions.cpp << was only a test 
    - [X] Raylib/RaylibFunctions.cpp


- [X] inline std::unordered_map <int,UserObjectDefintion> gUserObjectTypes;
    - used by `const ValueObjectProperty* FindUserObjectProperty(int typeID, uint32_t symbolId)`
    - this was designed to lookup the help and not the field and function calls
    so it need a redesign!

    
- [X] testing Native Struct with raylib Color
    - [X] print should show the values
    - [X] RegisterAutoConst with Color cause `Abort (core dumped)` ==> ShutDown()
    - [X] Native Struct inline cacheing

- [X] TODO: ->fill does not clone Native Structs

- [X] GC glitch - abnorm assign on byteBeat.13 running beat object count down on method call.
    i guess it's my new FunctionMap::CallMethod ... stupid assign/release on 
    every function/method call
    
- [X] check why `NaN == NaN` is not working. `print isNaN(NaN)` is ok.

- onMethod
    - [X] core/BaseObjects.cpp / core/BaseObjects.h
        - [X] KeyValueObject::onMethodCall + KeyValueObject::onMethodCallGetAssignPtr
        - [X] StructObject::onMethodCall !! lol 2nd and stuck !! 1-999 parameters! v
        - [X] ArrayObject::onMethodCall
    - [X] functions/PointVectorObjectFunctions.h
    - [X] functions/PixelBufferFunctions.h 
    - [X] Fenster/FensterFunctions.cpp 
    - [X] Fenster/FensterAudioFunctions.cpp
    - [X] Miniaudio/MiniAudioFunctions.cpp
    - [X] minifb/MinifbFunctions.cpp
    - [X] functions/FileFunctions.h
    - [X] core/VectorFunctions.cpp/.h << the hardest at least :P
    

- [X] remove the virtuals 
    - [X] fields
        - onGetField
        - onSetField
        - onGetFieldPtr << dedabled
    - [X] methods

- [X] Method Cache
    - Assign ValueObjectProperty cache
        - before: 29.591u 0.003s 0:29.62 99.8%    0+0k 0+0io 0pf+0w
        - after:  28.895u 0.006s 0:28.93 99.8%  
    - Script function cache nullptr << hot reload ?! 
        - before:  28.895u 0.006s 0:28.93 99.8%  
        - after:  16.130u 0.006s 0:16.16 99.8% 
    - Assign changed to MethodCache struct 
        - 16.285u 0.003s 0:16.30 99.8% 
    - Call Method with cache:
        - 14.555u 0.013s 0:14.59 99.7%

- [X] ValueObjects errors out of Hot path:
        -  throw_MethodCallError(this,methodNameSymbolId);
        - 13.911u 0.009s 0:13.94 99.7%

- [X] all Ast error/warning messages out of Hot path
    - 14.338u 0.006s 0:14.36 99.7% !!!lalala - i love it: 2 hours wasted and worse !!!!
    - test_var also raised from 2.0 to 2.2 ! :/
    
- [X] added evaluatePtr for locals and globals again ^^ but not faster ? - i get mad    
    
- [X] local is slower than global because of the  `index + mLocalOffset`? i should use a pointer!!
    - no difference! 
    
- [X] removed cold inline 
    - 14.106u 0.006s 0:14.13 99.7%    0+0k 0+0io 0pf+0w
    - removed static 
        - test_method: 13.701u 0.016s 0:13.74 99.7%    0+0k 0+0io 0pf+0w
        - test_var: 1.813u 0.006s 0:01.82 99.4% << thats good again :)
    - i guess i dont get methods faster 
    
- [X] ValueObjectProperty much taller and saver! using variant
    
- [X] Field Cache
    - [X] static
    - [X] dynamic 
    
- [X] added Functioncache struct - removed the callfunc/call lamda single variable caches.    
    
    
    
- Benchmark Tests (dev/null):
    - test_var:   1.836u 0.003s 0:01.84 99.4% (DreiZehn(0.91c): 1.746u 0.006s 0:01.75 99.4%)
    - test_global: 1.855u 0.003s 0:01.86 99.4% 
    - test_field(dynamic): 2.449u 0.009s 0:02.46 99.1% (DreiZehn(0.91c): 2.122u 0.005s 0:02.13 99.5%)
    - test_array(Vector): 3.004u 0.003s 0:03.01 99.6%
    - test_struct(float): 5.165u 0.009s 0:05.18 99.6%
    - test_staticfield(double): 5.452u 0.000s 0:05.45 100.0%
    - test_method(Vector): 11.056u 0.003s 0:11.06 99.9%
    - test_fibonacci: 0.758u 0.003s 0:00.76 98.6% (DreiZehn(0.91c): 0.677u 0.007s 0:00.68 98.5%)
    - StarField2(static fields): 7.519u 0.202s 0:07.93 97.2% :(DreiZehn(0.91c): 6.213u 0.196s 0:06.65 96.2%)
    - StarField3(native struct): 6.521u 0.205s 0:06.93 96.9% 
    - StarField5(local vectors array access): 6.046u 0.188s 0:06.50 95.6% 
    - StarField6(defined structs): 7.572u 0.208s 0:08.01 97.0%  !!!why??!!

    
# new features and fixes (1.0c)
    
- [X] native struct 
    - [X] [core] static Clone command -- should be also used for all other types ? 
    - [X] [core] static toVector all values pushed into a vector (look at print)
    - [X] [struct] static toString (look at print)
    - nö: static fromVector 

    
- [X] enclosed Struct (see also baseFlux13 / EnclosedStruct in bindings)
    - `struct EnclosedStruct { SDL_FRect rect; SDL_FPoint point; };`
    - i can construct it
    - i can set complete rect or point but not it's members
    - brain damage 
    - ... it lives! ...
    - test_struct(float): 6.883u 0.006s 0:06.90 99.7%     0+0k 8+0io 0pf+0w 
    - better but slower !
    - Starfield3 7.054u 0.192s 0:07.45 97.1% :( lost a second
    - yes resolveNativeStructPtr need to be looked up ^^ and my flat vector is useless here 
    - i dont care - more features is better than more speed. I'am the only one who use this anyway :P
    
- i started testing again - the only way would be separate get/set into flat cache if possible.

- [X] my json parser fail at : `{"file":"SDL_audio.h","kind":"callback","name":"SDL_AudioStreamDataCompleteCallback","return_type":"void","params":[{"index":0,"type":"void *"},{"index":1,"type":"const void *"},{"index":2,"type":"int"}]}`

- [X] str::implode/str::explode


- [X] Parser did not detect an function call argument which is not defined and
    cause drop an: `error] LOAD: LOCALS REGISTER OUT OF BOUNDS: [1|18] => 65536`
    or did not return false because of include ?! 
    
- [X] Parser Error need to show the Filename !!! with includes it's guessing! 
    - Include 
        - Env has current file but this is not enough - it should be a vector 
    - Console
    
- [X] Foreach does not like paren and comma << should! and tested .. no idea 

- [ ] add optional function foo() { return bar; } instead of end

    
## Port SDL3 (1.0d)
Only Bugfixes now! Do not go to i want it faster madness - fast enough for small games.
When i get the field access fast"er" again it's time to use it ;) << I did but i got it slower again *lol* 4.9sec => 6.8sec test_struct
With native types and trampoline in place it should be much easier to "auto" link SDL3. 
I need to skip some but i will start with `SDL_rect.h` then renderer and input.

- [X] enum problem : SDL_AudioFormat
    - [X] they are not handled as CONST ==> "kind":"enum_constant"
    - [X] they are unknown when add as a struct member ==> `struct ValueConverter<T, std::enable_if_t<std::is_enum_v<T>>>`
    
    
- [X] const: `./run.sh SDL_keycode.h`
- [X] structs: `/run.sh SDL_rect.h`

- [X] handles: 
    - [X] broke my json parser: `[error] Expected ',' or ']'`
    - [X]  {"file":"SDL_video.h","kind":"handle","subkind":"opaque_struct","name":"SDL_Window"}
        - [X] SDL_Window => `kind::handle` + `subkind:opaque_struct`
            - [X] need a list of destructors: example: SDL_Window => SDL_DestroyWindow
                - `src/dynapi/SDL_dynapi_procs.h`
                    - `SDL_DYNAPI_PROC(void,SDL_DestroyWindow,(SDL_Window *a),(a),)`
                    - `SDL_Destroy*`, `SDL_Close`
        - [X] SDL_WindowID => `kind::handle` + `subkind:id`
            - `typedef Uint32 SDL_WindowID;` it's a type alias ... do i need it ?  
            -  add to code as "hint"
        - [X] SDL_GLContext => `kind::handle` + `subkind:pointer` 
            - `typedef struct SDL_GLContextState *SDL_GLContext;` no idea what todo with it
            -  add to code as "hint"
    - [ ] `./run.sh SDL_video.h`

- [X] Functions
    
- NOTE errors in files: 
    - json/SDL_endian.h.json
        - [warn] Field `union (unnamed at /usr/include/SDL3/SDL_endian.h:410:5)` is not a valid variable name
            - SDL_SwapFloat
    - json/SDL_haptic.h.json
        - [error] usage size: int size() - get to size (count)
            - must be a empty param ???
    - json/SDL_gamepad.h.json 
        - LOTS OF: [warn] Field `union (unnamed at /usr/include/SDL3/SDL_gamepad.h:271:5)` is not a valid variable name
            - SDL_GamepadBinding
    
- a bit frustrated with the autogen at the moment. i guess manually would be better
    
`------------------------------------------------------------------------------`
`------------------------------------------------------------------------------`
    
`!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!`

**ported to SDL3 with templates - StarField_new (from StarField2) => ~10sec - the templates sucks ...**

`!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!`
    
- do i try to rollback single structs or what ? - i dont know - this is not funny.
- do i rollback to 0.93 ??!!! and put this in a dead Branch ?? shit i added some 
  new functions and fixed some issues. I wish i had tagged to 4.9 sec struct
  the direct pointer access for struct in struct made it soo slow. The storage
  is also altered for that. 
  
`------------------------------------------------------------------------------`
`------------------------------------------------------------------------------`
    
- [ ] the implementBody must go into a header file! 

- [ ] not created in
    - SDL_pixels: IMPLEMENT_DREIZEHN_HANDLE(SDL_Color*, nullptr) ??
    - SDL_Surface:  IMPLEMENT_DREIZEHN_HANDLE(SDL_Surface*, SDL_DestroySurface)   
    
    
- [ ] unions:
    - SDL_Event => `kind:union` 

- [ ] callback        

## ByteCode (after SDL3! and maybe raylib)

Should i think about bytecode registers now ? since i disabled all i can 
redesign it. But this in only fast for local variables not for fields or 
methods -- or i need a sync again -- 

    - pro: less bytecodes
    - pro: fast math
    - contra: more complicated 


    
## Maybe
- [ ] regular expressions.

- [ ] Interpreter like in BC: i should lock gc and dissable the assign/release madness.    

- [ ] deny assign an call expression `function foo();; foo = 3;` cause trouble on bad programming. 
- [ ] assign an const should post an error and NOT a assign a shadow variable `math::pi = 9`
    - i had added it but it colide with my option `=` in define. So it need to check if a define is set.

- [ ] "slow" for i = ....
- [ ] switch / case ; break; end; but elif does the same so really ? 
- [ ] will i add a constructor ?! foo = new Bar()  ? or keep the foo = Bar::new()

---

- [ ] i need to get rid of the current Block stuff!! parser frame should be able to 
    handle this. keyword Lambda hackfest!
- [ ] dynamic default params: `function foo(a = math::randomf); print a;;foo()`
    - this need the "get rid" of block stuff, since the function definition
    is saved in functions. So the parameters are not a list of symbols
    but a list of expressions with also a local variable reserve ...
    I think this is kick my ass. 
