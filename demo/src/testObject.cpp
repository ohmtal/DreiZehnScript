// Testing onMethodCall ... call as lambda instead of if ...

#include <string>
#include <vector>

#include "core/FunctionMap.h"
#include "Globals.h"
#include "templates/Trampolin.h"
#include "nativeStruct/NativeStructsTemplates.h"
#include "core/BaseObjects.h"
#include "core/VectorFunctionsImpl.h"

using namespace DreiZehn;

//-----------------------------------------------------------------------------
// For Docu
//-----------------------------------------------------------------------------
// Functions
//-----------------------------------------------------------------------------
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

int reduceTest(TypedRangeSpan<int, 1, 10> nums) {
  int result = 0;
  for(int n: nums) {
    result += n;
  }
  return result;
}

//-----------------------------------------------------------------------------
// Structs:
//-----------------------------------------------------------------------------
struct FooPoint {
  float x,y;
};
IMPLEMENT_DREIZEHN_STRUCT(::FooPoint);
void fooPointDelete(FooPoint* prt) {
  delete(prt);
}
IMPLEMENT_DREIZEHN_HANDLE(FooPoint*, fooPointDelete);

DEFINE_NS_FUNCTION(CoolPoint,new,FooPoint,(float x, float y),(0.f,0.f),"Constructor"){
  return FooPoint(x,y);
}
//-----------------------------------------------------------------------------
// RegisterDocuExamples
//-----------------------------------------------------------------------------
# define NEGATIVE -1.0
// Your Register function for functions/constants/objects... should be called after Init:
void RegisterDocuExamples() {

  RegisterAutoFunction("reduceTest", &reduceTest,{}, "");
  // ---- Constants
  // define the name and the value
  FunctionMap::RegisterConstants("ja", Value(1));
  FunctionMap::RegisterConstants("nein", Value(0));
  // both name and fetched value are the same: `NEGATIVE`
  FunctionMap::REGISTER_CONST(NEGATIVE);

  // ---- Functions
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

DEFINE_FUNCTION(test_array,U32,(U32 offset),(),"") {
  static U32 arr[10] = {0,11,22,33,44,55,66,77,88,99};
  if (offset > 9) return U32_MAX;
  U32* p = &arr[offset];
  return p[0];
}


//-----------------------------------------------------------------------------

DEFINE_FUNCTION(printnat,void,(),(),"print the list of natives") {
  NativeStructRegistry::printAllStats();
}

// // // // DEFINE_FUNCTION(RefTest2,void,(float* f),(),"") {
// // // //   *f = 47.11f;
// // // //   // if (refValue.isValuePointer()) *refValue.asValuePointer() = Value(47.11);
// // // //   // else Tools::errorf("RefValue is not a ValuePointer\n");
// // // //   // *vp = Value(47.11);
// // // // }


// USAGE: f = 0; RefTest(&f);print f
DEFINE_FUNCTION(RefTest,void,(Value refValue),(),"") {
  if (refValue.isValuePointer()) *refValue.asValuePointer() = Value(47.11);
  else Tools::errorf("RefValue is not a ValuePointer\n");
}

void getSize(float* x, float* y) {
  if (x) *x = 10.2;
  if (y) *y = 7.4;

}




//  x = 0; y = 0; wrappedsize(&x,&y); print x,y
// DEFINE_FUNCTION(wrappedsize,void,(float* x, float* y),(),"") {
//   getSize(x,y);
// }

// TEST with invalid y: x = 0; y = 0; getSizeTest(&x,y); print x,y
DEFINE_FUNCTION(getSizeTest,void,(Value xr,Value yr),(),"") {
  float x = 0.f;
  float y = 0.f;
  // read
  if (xr.isValuePointer()) x = xr.asValuePointer()->getFloat();
  if (yr.isValuePointer()) y = yr.asValuePointer()->getFloat();
  // call
  getSize(&x,&y);
  // write
  if (xr.isValuePointer()) *xr.asValuePointer() = Value(x);
  if (yr.isValuePointer()) *yr.asValuePointer() = Value(y);
}

//-----------------------------------------------------------------------------
// Object
//-----------------------------------------------------------------------------
// Register Object ID:
const int TypeTestObject = RegisterUserObjectType("TestObject");

struct TestSprite {
   FooPoint mFooPoint = {0.f,0.f};
   void printFoo() {
     Tools::printf("foo: %f,%f\n", mFooPoint.x,mFooPoint.y);
  }
};

// Your Object
struct TestObject: public ValueObject {

  // Constructor need to set the Object ID:
  TestObject(): ValueObject(TypeTestObject) {
    mObj = new BaseValueObject; mObj->setAssigned(true);
    mVec = new VectorValueObject;mVec->setAssigned(true);
    mFooPointP.ptr->x = 0.11f;
    mFooPointP.ptr->y = 0.12f;
  }

  ~TestObject() {
    if (mObj) mObj->setAssigned(false);
    if (mVec) mVec->setAssigned(false);
  }

  // A native field:
  F32 mProperty = 0.f;

  // A readonly field with getter
  int myInt = 47;
//
  FooPoint mFooPoint = {0.f,0.f};
  NonOwning<FooPoint*> mFooPointP = new FooPoint(0.f,0.f) ;
  TestSprite mTestSprite = {};

  VectorValueObject* mVec;
  BaseValueObject* mObj;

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
    RegisterAutoField(TypeTestObject, "vec", &TestObject::mVec);
    RegisterAutoField(TypeTestObject, "o", PATH(TestObject,mObj));
    // BAD! RegisterAutoField(TypeTestObject, "point", FIELD_PATH(TestObject,mFooPoint));
    // Same here toValue copy it to Storage ! >>>
    RegisterAutoField(TypeTestObject, "pointp", PATH(TestObject,mFooPointP));

    RegisterAutoField(TypeTestObject, "x", PATH(TestObject,mFooPoint,x));
    // &TestObject::mTestSprite::mFooPoint:x
    // // RegisterAutoField(TypeTestObject, "sx", &TestObject::mTestSprite,&TestSprite::mFooPoint,&FooPoint::x, false, "a point");
    RegisterAutoField(TypeTestObject, "sx", PATH(TestObject,mTestSprite,mFooPoint,x), false, "a point");
    RegisterAutoProperty(TypeTestObject, "myint", &TestObject::getMyInt, "the Test Property");
    RegisterAutoMethod(TypeTestObject, "run", &TestObject::run,{}, "run!");
    RegisterAutoMethod(TypeTestObject, "time", &TestObject::time,{}, "time!");

    // RegisterAutoMethod(TypeTestObject,"printfoo",&TestObject::mTestSprite,&TestSprite::printFoo);
    RegisterAutoMethod(TypeTestObject,"pf",PATH(TestObject,mTestSprite,printFoo));

    RegisterAutoFunction("Test::new",[]()->TestObject* {return new TestObject();});
  }

};
// IMPLEMENT
IMPLEMENT_DREIZEHN_CLASS(TestObject,TypeTestObject)
// Constructor
// DEFINE_NS_FUNCTION(Test,new,TestObject*,(),(),"create a test object") {
    // return new TestObject();
// }
// --------------------------------------------------------------------------------------

// TestObject* Test_new(){ return new TestObject(); }

void RegisterTest() {

  //  x = 0; y = 0; getSize2(&x,&y); print x,y
  //failed and rolled back! RegisterAutoFunction("getSize2", &getSize, std::make_tuple(), "getSize(float* x, float* y)");

  static bool registered = false; if (registered) return; registered = true;

  REGISTER_STRUCT_NAMED_CTOR(FooPoint,"CoolPoint")
      .addField("x", &::FooPoint::x)
      .addField("y", &::FooPoint::y);


  REGISTER_HANDLE_NAMED(FooPoint*,"FooPointPtr")
      .addField("x", &::FooPoint::x)
      .addField("y", &::FooPoint::y);

  TestObject::RegisterSymbols();
  // RegisterAutoFunction("Test::new",&Test_new,{},"create and return a TestObject");

  // ---------------
  RegisterDocuExamples();
}
