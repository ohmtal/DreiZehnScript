# Todo for Version 1.0 (why not ;)) 

## Let's make it slow:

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
        
    - [X] run test script (without redirect output)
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

- Should i think about bytecode registers now ? since i disabled all i can 
redesign it. But this in only fast for local variables not for fields or 
methods -- or i need a sync again -- 

    - pro: less bytecodes
    - pro: fast math
    - contra: sync madness: methods/fields/array

    
- [ ] Syntax: 
    - [ ] Function and Method Calls require Paren '(,)'
    - [ ] Method also triggered by `.` + Paren and `->` removed
- ?? do i remove the block parsing ??
