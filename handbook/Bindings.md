# DreiZehn Script: Bindings to C++

## Native Bindings (DreiZehnScript since Version 1.0)

Starting with Version 1.0 there are Easy Meta Bindings.

Include: `#include "templates/Trampolin.h"`
Using:   `using namespace DreiZehn;`

### Functions 

We have four Ways to bind a function. 
- Inside a Register `RegisterDocuExamples` function which must be called by your Programm:
    - `RegisterAutoFunction(string name, func, tuple defaults, string usage)`
    - `FunctionMap::RegisterFunction(name,CallBack cb,string desc)`
- As a Macro with inline code;
    - `DEFINE_FUNCTION(name, retType, args, defaults, usage)`
    - `DEFINE_NS_FUNCTION(ns, name, retType, args, defaults, usage)`

Examples:
```
// Define a script function with name, return type, parameters, default value (from back) and usage string:
DEFINE_FUNCTION(float_add, float, (float a, float b), (1.0f), "Add float a and b. b default value is 1.0") {
  return a+b;
}

// Define a script function with namespace name, return type, parameters, default value (from back) and usage string:
DEFINE_NS_FUNCTION(floats, add, float, (float a, float b), (1.0f), "Add float a and b. b default value is 1.0") {
  return a+b;
}
// Add a function we can bind laster:
float mySub(float a, float b) {
  return a-b;
}
// Your Register function for functions/constants/objects... should be called after Init:
void RegisterDocuExamples() {

  // ----
  // direct binding a c function:
  RegisterAutoFunction("floats::sub", mySub,std::make_tuple(1.0f), "floats::sub(a,b)");

  // the most flexible way:
  FunctionMap::RegisterFunction("floats::mul", [](ValueSpan args, Value& ret ) -> bool {
    // Validation
    if (args.size() < 1) {
      Tools::errorf("Usage: floats::mul(a,b)");
      return false;
    }

    float a = args[0].getFloat();

    // Default arguments
    float b = 1.f;
    if (args.size() > 1) b = args[1].getFloat();
    // set return value
    ret = Value(a*b);
    return true;
  } ,"floats::mul(a,b)");
  // ----

}

```
## Constants

Two easy ways to register a Constant:
- `REGISTER_CONST(constName)` 
- `U32 RegisterConstants(const std::string& name, const Value& value)`
   
I add the examples again to `RegisterDocuExamples`:

```# define NEGATIVE -1.0
void RegisterDocuExamples() {

  // ---- Constants
  // define the name and the value
  FunctionMap::RegisterConstants("ja", Value(1));
  FunctionMap::RegisterConstants("nein", Value(0));
  // both name and fetched value are the same: `NEGATIVE`
  FunctionMap::REGISTER_CONST(NEGATIVE);
}
    
```
Script:
```
> print(ja, nein, NEGATIVE);
1 0 -1 
```
    
## Structs
- use `IMPLEMENT_DREIZEHN_STRUCT` to bind a struct 
- add an construtor function 
- `REGISTER_STRUCT` inside your Register function to bind Fields. 
- `REGISTER_STRUCT_NAMED` same as REGISTER_STRUCT but you can set a name

````
//-----------------------------------------------------------------------------
// Structs:
//-----------------------------------------------------------------------------
struct FooPoint {
  float x,y;
};
IMPLEMENT_DREIZEHN_STRUCT(::FooPoint);

DEFINE_NS_FUNCTION(CoolPoint,new,FooPoint,(float x, float y),(0.f,0.f),"Constructor"){
  return FooPoint(x,y);
}

// Bind Fields in Register function:
void RegisterDocuExamples() {
  REGISTER_STRUCT_NAMED(FooPoint,CoolPoint)
      .addField("x", &::FooPoint::x)
      .addField("y", &::FooPoint::y);
}

````
Script:

```
> point = CoolPoint::new(1,2);
> print point.x, point.y
1 2 
```

## Object with Methods (TestObject)

Keywords:
    - ValueObject the base class - also implement dynamic fields and some methods like `->dump`
    - RegisterUserObjectType: register a new Object type
    - RegisterAutoField: register and bind a field
    - RegisterAutoProperty: register and bind a getter
    - RegisterAutoMethod: register and bind a method
    - IMPLEMENT_DREIZEHN_CLASS: implement the class 
    - RegisterSymbols: must be called to run the RegistAuto* functions. 

```
//-----------------------------------------------------------------------------
// Object
//-----------------------------------------------------------------------------
// Register Object ID:
const int TypeTestObject = RegisterUserObjectType("TestObject");

// Your Object
struct TestObject: public ValueObject {

  // Constructor need to set the Object ID:
  TestObject(): ValueObject(TypeTestObject) {}

  // A native field:
  F32 mProperty = 0.f;

  // A readonly field with getter
  int myInt = 47;

  // getter / setter
  int getMyInt() { return myInt;}

  // a method:
  int run(int count) {
    Tools::printSeparator(40,"TEST RUN");
    for (int i = 0; i < count; i++) Tools::printf("%d ", i);
    Tools::printf(".\n");
    return 4711;
  }

  // a other method:
  const char* time() {
      return "no time here :P";
  }

  // override the ValueObject's Dump method:
  void Dump() override {
    ValueObject::Dump();
    Tools::printSeparator(40);
    Tools::printf("prop is: %f\n", mProperty);
    Tools::printSeparator(40);
  }

  // Register Fields and Methods:
  static void RegisterSymbols() {
    RegisterAutoField(TypeTestObject, "prop", &TestObject::mProperty,false, "the Test Field");
    RegisterAutoProperty(TypeTestObject, "myint", &TestObject::getMyInt, "the Test Property");
    RegisterAutoMethod(TypeTestObject, "run", &TestObject::run,{}, "run!");
    RegisterAutoMethod(TypeTestObject, "time", &TestObject::time,{}, "time!");
  }

};
// IMPLEMENT
IMPLEMENT_DREIZEHN_CLASS(TestObject,TypeTestObject)
// Constructor
DEFINE_NS_FUNCTION(Test,new,TestObject*,(),(),"create a test object") {
    return new TestObject();
}


// Call static RegisterSymbols in Register function:
void RegisterDocuExamples() {
     TestObject::RegisterSymbols();
     //-----
     //... the other register stuff ...
}
```



## Module Foo (example for Versions)

Let's say we want to add a new Module "Foo"

We create a `RegisterFooFunctions` and add a function `foo::run`.

The RegisterFunction takes 2 Arguments:
- The script function name 
- The lamba which does the logic when the script function is called

The lamba takes 2 Arguments:
- std::vector<Value>& args - a list of the Values which are added when `foo::run` is called. 
Example: `foo::run 1 2 3` => three args all integer and are in arg[0]..arg[2].
- Value& ret - the return Value `print foo::run` will print the double value: 4711.0815

```
#include <span>
#include "core/FunctionMap.h"

void RegisterFooFunctions(Environment& env) {
    using namespace DreiZehn;
   
   FunctionMap::RegisterFunction("foo::run", [](std::span<Value> args, Value& ret) -> bool {
        printf("The Foo was here ...\n");
        ret = Value(4711.0815);
        return true;
    }, "Foo::run - return a magic number...");
}
```

DreiZehn uses a registry system so you have to add the RegisterFooFunctions to 
the ModuleRegistry when your Programm is loaded:

```
 FunctionMap::ModuleRegistry::Register("Foo", RegisterFooFunctions);
```

so in script you can load it with:
```
import Foo
```

if you don't need a import system you also can run `RegisterFooFunctions(env)` directly. 
The env comes from `Environment env;` see also main.cpp in the demo folder.


### Add a Object to Module::Foo

In your source before RegisterFooFunctions is called you can define a object like this:

```
using namespace DreiZehn;
const int TypeFooObject =  RegisterUserObjectType("FooObject");

struct FooObject : public ValueObject {
    FooObject() : ValueObject(TypeFooObject) { }
};

```

This is a very basic FooObject. In script you can use it like the `Object`. 

But you also need a Constructor for it. In you `void RegisterFooFunctions(Environment& env) {` add:

```
RegisterFunction("Foo::new", [&env](std::span<Value> args, Value& ret) -> bool {
    FooObject* obj = new FooObject();
    ret = Value(obj);
    return true;
}, "Create a new foo");
```

For an basic object that's it. From the ValueObject it got the dynamic FieldSystem and some methods.  

In Script you use it:

```
import Module::Foo
myFoo = Foo::new
myFoo.x = 10
myFoo.y = 20
myFoo->dump

```


For more informations and examples I suggest to look at 
**src/core/BaseObjects.cpp/h**, **src/functions/VectorFunctions.h**
or any other in the functions folder ;) 
