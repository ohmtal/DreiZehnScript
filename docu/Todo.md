# Todo for Version 1.0 (why not ;)) 

## Prepare 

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
    
- [ ] replace evaluatePtr
    - [ ] use in
        - BinaryInlineExpression::evaluate
        - AssignStatement::evaluate
        - AssignOPStatement::evaluate
        - BitAssignOPStatement::evaluate
        - StringConcatAssignExpression::evaluate
        - TupleAssignStatement::evaluate

- [ ] ValueObject replace all pointer stuff:
    - onGetFieldPtr
    - getDynamicFieldPtr
    - getDynamicFieldPtrByIndex
    - onMethodCallGetAssignPtr
    - onGetArrayIndexPtr
    - onGetArrayByStringSymId

    
- [ ] Syntax: 
    - [ ] Function and Method Calls require Paren '(,)'
    - [ ] Method also triggered by `.` + Paren and `->` removed
- ?? do i remove the block parsing ??
