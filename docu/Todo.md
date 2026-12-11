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
    
- [ ] replace evaluatePtr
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
