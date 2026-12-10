// Testing onMethodCall ... call as lambda instead of if ...

#include <string>
#include <vector>

#include "core/FunctionMap.h"
#include "core/VariableFrame.h"
#include "Globals.h"
#include "templates/Trampolin.h"

using namespace DreiZehn;

const int TypeTestObject = RegisterUserObjectType("TestObject");

struct FooVec {
  float x,y;
};

struct TestObject: public ValueObject {

  //NOTE unordered_map would be faster .. but for test lazy push_back and iterate also works.
  static inline std::vector<ValueObjectProperty> methods;

#ifdef DREIZEHN_NATIV_FIELD_TYPES
  F32 mProperty;
  FooVec fooVec;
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
    // RegisterAutoField(TypeTestObject, "fooVec", &TestObject::fooVec::x,false, "the Test Property");
#endif
    // TODO : RegisterAutoProperty(TypeTestObject, "prop", &TestObject::mGetter, "the Test Property");
    RegisterAutoMethod(TypeTestObject, "run", &TestObject::run,{}, "run!");
    RegisterAutoMethod(TypeTestObject, "time", &TestObject::time,{}, "time!");
  }

};

IMPLEMENT_CLASS(TestObject,TypeTestObject)
// // Trampolin
// template<>
// struct UserObjectTraits<TestObject> {
//   static int getTypeID() { return TypeTestObject; }
// };
// --------------------------------------------------------------------------------------

// DEFINE_NS_FUNCTION(Test,new,TestObject*,{},"create a test object") {
TestObject* Test_new(){ return new TestObject(); }

void RegisterTest() {
  static bool registered = false; if (registered) return; registered = true;
  TestObject::RegisterSymbols();
  RegisterAutoFunction("Test::new",&Test_new,{},"create and return a TestObject");

}
