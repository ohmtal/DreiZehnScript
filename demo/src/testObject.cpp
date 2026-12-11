// Testing onMethodCall ... call as lambda instead of if ...

#include <string>
#include <vector>

#include "core/FunctionMap.h"
#include "Globals.h"
#include "templates/Trampolin.h"
#include "templates/NativeStructs.h"

using namespace DreiZehn;

DEFINE_FUNCTION(printnat,void,(),(),"print the list of natives") {
  NativeStructRegistry::printAllStats();
}

const int TypeTestObject = RegisterUserObjectType("TestObject");

struct FooPoint {
  float x,y;
};
IMPLEMENT_STRUCT(::FooPoint);

DEFINE_NS_FUNCTION(CoolPoint,new,FooPoint,(float x, float y),(0.f,0.f),"Constructor"){
  return FooPoint(x,y);
}


struct TestObject: public ValueObject {

  //NOTE unordered_map would be faster .. but for test lazy push_back and iterate also works.
  static inline std::vector<ValueObjectProperty> methods;

#ifdef DREIZEHN_NATIV_FIELD_TYPES
  F32 mProperty;
#endif
  TestObject(): ValueObject(TypeTestObject) {}

  // bool onMethodCall(Environment& env,uint32_t methodId, std::span<Value> args, Value& ret) override {
  //   for (auto& m: methods) {
  //     if (m.mIsMethod && m.mSymbolId == methodId) {
  //       return m.callMethod(this, methodId, args, ret) == 1;
  //     }
  //   }
  //   return ValueObject::onMethodCall(env,methodId,args,ret);
  // }

  int run(int count) {
    Tools::printSeparator(40,"TEST RUN");
    for (int i = 0; i < count; i++) Tools::printf("%d ", i);
    Tools::printf(".\n");
    return 4711;
  }

  const char* time() {
      return "no time here :P";
  }

  void Dump() override {
    ValueObject::Dump();
    Tools::printSeparator(40);
    #ifdef DREIZEHN_NATIV_FIELD_TYPES
    Tools::printf("prop is: %f\n", mProperty);
    #endif
    Tools::printSeparator(40);
  }

  static void RegisterSymbols() {
#ifdef DREIZEHN_NATIV_FIELD_TYPES
    RegisterAutoField(TypeTestObject, "prop", &TestObject::mProperty,false, "the Test Property");
#endif
    // TODO : RegisterAutoProperty(TypeTestObject, "prop", &TestObject::mGetter, "the Test Property");
    RegisterAutoMethod(TypeTestObject, "run", &TestObject::run,{}, "run!");
    RegisterAutoMethod(TypeTestObject, "time", &TestObject::time,{}, "time!");
  }

};

IMPLEMENT_CLASS(TestObject,TypeTestObject)
// --------------------------------------------------------------------------------------

// DEFINE_NS_FUNCTION(Test,new,TestObject*,{},"create a test object") {
TestObject* Test_new(){ return new TestObject(); }

void RegisterTest() {
  static bool registered = false; if (registered) return; registered = true;

  REGISTER_STRUCT_NAMED(FooPoint,CoolPoint)
      .addField("x", &::FooPoint::x)
      .addField("y", &::FooPoint::y);


  TestObject::RegisterSymbols();
  RegisterAutoFunction("Test::new",&Test_new,{},"create and return a TestObject");

}
