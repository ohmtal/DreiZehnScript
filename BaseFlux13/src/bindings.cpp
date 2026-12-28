#include <SDL3/SDL.h>

#include <string>
#include <format>
#include <optional>
#include <span>

// BaseFlux
#include "BaseFlux/Main.h"
#include "BaseFlux/Draw.h"
#include "BaseFlux/Collision.h"
#include "ColorConstants.h"
#include "core/VectorFunctions.h"

// DreiZehn
#include "Globals.h"
#include "core/FunctionMap.h"
#include "core/BaseObjects.h"
#include "Environment.h"
#include "core/engineApi.h"
#include <SDL3/SDL_audio.h>



extern BaseFlux::Main app;
extern SDL_Point gMousePos;
using namespace DreiZehn;
typedef SDL_Color Color;



// -----------------------------------------------------------------------------
// native struct test
// -----------------------------------------------------------------------------
/*
    p = Point::new(1,2);Point::dump(p); print Point::setbyname(p,"x",7);Point::dump(p);
*/
// -----------------------------------------------------------------------------
// // // // struct EnclosedStruct { SDL_FRect rect; SDL_FPoint point; };
// // // //
// // // // static bool testInitDone = false;
// // // // IMPLEMENT_DREIZEHN_STRUCT(::SDL_Rect)
// // // // IMPLEMENT_DREIZEHN_STRUCT(::SDL_Point)
// // // // IMPLEMENT_DREIZEHN_STRUCT(::SDL_FRect)
// // // // IMPLEMENT_DREIZEHN_STRUCT(::SDL_FPoint)
// // // //
// // // // IMPLEMENT_DREIZEHN_STRUCT(::EnclosedStruct)
// // // //
// // // // IMPLEMENT_DREIZEHN_HANDLE(SDL_Window*, SDL_DestroyWindow)
// // // //
// // // // IMPLEMENT_DREIZEHN_STRUCT(::SDL_AudioSpec)
// // // // IMPLEMENT_DREIZEHN_HANDLE(SDL_AudioStream*, SDL_DestroyAudioStream)
// // // // //NOTE Subtype(id) >>SDL_AudioDeviceID<< is unhandled!
// // // //
// // // //
// // // //
// // // // // SDL_Window* _Construct_SDL_Window(const char* title, int w, int h, Uint32 flags) {
// // // //     // return SDL_CreateWindow(title, w, h, flags);
// // // // // }
// // // //
// // // // DEFINE_FUNCTION(SDL_DestroyWindow, bool, (const Value& winVal), (), "") {
// // // //     if (!winVal.isNativeStruct(DreiZehn::NativeStructTraits<SDL_Window*>::getTypeID())) {
// // // //         return false;
// // // //     }
// // // //     uint32_t id = static_cast<uint32_t>(winVal.getNativeStruct());
// // // //     return DreiZehn::NativeStructTraits<SDL_Window*>::getStorage().destroy(id);
// // // // }
// // // //
// // // // void initStructs() {
// // // //     if (testInitDone) return; testInitDone = true;
// // // //
// // // //     RegisterAutoConstant("SDL_AUDIO_UNKNOWN",SDL_AUDIO_UNKNOWN); //ENUM: SDL_AUDIO_UNKNOWN
// // // //     RegisterAutoConstant("SDL_AUDIO_U8",SDL_AUDIO_U8); //ENUM: SDL_AUDIO_U8
// // // //     RegisterAutoConstant("SDL_AUDIO_S8",SDL_AUDIO_S8); //ENUM: SDL_AUDIO_S8
// // // //     RegisterAutoConstant("SDL_AUDIO_S32",SDL_AUDIO_S32); //ENUM: SDL_AUDIO_S32
// // // //     RegisterAutoConstant("SDL_AUDIO_S32LE",SDL_AUDIO_S32LE); //ENUM: SDL_AUDIO_S32LE
// // // //     RegisterAutoConstant("SDL_AUDIO_S32BE",SDL_AUDIO_S32BE); //ENUM: SDL_AUDIO_S32BE
// // // //     RegisterAutoConstant("SDL_AUDIO_S16",SDL_AUDIO_S16); //ENUM: SDL_AUDIO_S16
// // // //     RegisterAutoConstant("SDL_AUDIO_S16LE",SDL_AUDIO_S16LE); //ENUM: SDL_AUDIO_S16LE
// // // //     RegisterAutoConstant("SDL_AUDIO_S16BE",SDL_AUDIO_S16BE); //ENUM: SDL_AUDIO_S16BE
// // // //     RegisterAutoConstant("SDL_AUDIO_F32",SDL_AUDIO_F32); //ENUM: SDL_AUDIO_F32
// // // //     RegisterAutoConstant("SDL_AUDIO_F32LE",SDL_AUDIO_F32LE); //ENUM: SDL_AUDIO_F32LE
// // // //     RegisterAutoConstant("SDL_AUDIO_F32BE",SDL_AUDIO_F32BE); //ENUM: SDL_AUDIO_F32BE
// // // //     RegisterAutoConstant("SDL_PROP_AUDIOSTREAM_AUTO_CLEANUP_BOOLEAN",SDL_PROP_AUDIOSTREAM_AUTO_CLEANUP_BOOLEAN);
// // // //     RegisterAutoConstant("SDL_AUDIO_MASK_SIGNED",SDL_AUDIO_MASK_SIGNED);
// // // //     RegisterAutoConstant("SDL_AUDIO_MASK_FLOAT",SDL_AUDIO_MASK_FLOAT);
// // // //     RegisterAutoConstant("SDL_AUDIO_MASK_BITSIZE",SDL_AUDIO_MASK_BITSIZE);
// // // //     RegisterAutoConstant("SDL_  AUDIO_MASK_BIG_ENDIAN",SDL_AUDIO_MASK_BIG_ENDIAN);
// // // //     RegisterAutoConstant("SDL_AUDIO_DEVICE_DEFAULT_RECORDING",SDL_AUDIO_DEVICE_DEFAULT_RECORDING);
// // // //     RegisterAutoConstant("SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK",SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK);
// // // //
// // // //
// // // //
// // // //     REGISTER_STRUCT(::SDL_AudioSpec)
// // // //     .addField("freq", &::SDL_AudioSpec::freq)
// // // //     .addField("format", &::SDL_AudioSpec::format)
// // // //     .addField("channels", &::SDL_AudioSpec::channels)
// // // //     ;
// // // //
// // // //
// // // //     // RegisterAutoFunction("SDL_CreateWindow", &_Construct_SDL_Window, std::make_tuple(0));
// // // //
// // // //     REGISTER_STRUCT_NAMED_CTOR(::SDL_Point,"SDL_Point")
// // // //     .addField("x", &::SDL_Point::x)
// // // //     .addField("y", &::SDL_Point::y)
// // // //     ;
// // // //     REGISTER_STRUCT_NAMED_CTOR(::SDL_FPoint,"SDL_FPoint")
// // // //     .addField("x", &::SDL_FPoint::x)
// // // //     .addField("y", &::SDL_FPoint::y)
// // // //     ;
// // // //     REGISTER_STRUCT_NAMED_CTOR(::SDL_Rect,"SDL_Rect")
// // // //     .addField("x", &::SDL_Rect::x)
// // // //     .addField("y", &::SDL_Rect::y)
// // // //     .addField("w", &::SDL_Rect::w)
// // // //     .addField("h", &::SDL_Rect::h)
// // // //     ;
// // // //     REGISTER_STRUCT_NAMED_CTOR(::SDL_FRect,"SDL_FRect")
// // // //     .addField("x", &::SDL_FRect::x)
// // // //     .addField("y", &::SDL_FRect::y)
// // // //     .addField("w", &::SDL_FRect::w)
// // // //     .addField("h", &::SDL_FRect::h)
// // // //     ;
// // // //
// // // //     RegisterAutoFunction("SDL_DEFINE_AUDIO_FORMAT", [](int64_t arg0, int64_t arg1, int64_t arg2, int64_t arg3) { return SDL_DEFINE_AUDIO_FORMAT(arg0, arg1, arg2, arg3); });
// // // //     RegisterAutoFunction("SDL_AUDIO_BITSIZE", [](int64_t arg0) { return SDL_AUDIO_BITSIZE(arg0); });
// // // //     RegisterAutoFunction("SDL_AUDIO_BYTESIZE", [](int64_t arg0) { return SDL_AUDIO_BYTESIZE(arg0); });
// // // //     RegisterAutoFunction("SDL_AUDIO_ISFLOAT", [](int64_t arg0) { return SDL_AUDIO_ISFLOAT(arg0); });
// // // //     RegisterAutoFunction("SDL_AUDIO_ISBIGENDIAN", [](int64_t arg0) { return SDL_AUDIO_ISBIGENDIAN(arg0); });
// // // //     RegisterAutoFunction("SDL_AUDIO_ISLITTLEENDIAN", [](int64_t arg0) { return SDL_AUDIO_ISLITTLEENDIAN(arg0); });
// // // //     RegisterAutoFunction("SDL_AUDIO_ISSIGNED", [](int64_t arg0) { return SDL_AUDIO_ISSIGNED(arg0); });
// // // //     RegisterAutoFunction("SDL_AUDIO_ISINT", [](int64_t arg0) { return SDL_AUDIO_ISINT(arg0); });
// // // //     RegisterAutoFunction("SDL_AUDIO_ISUNSIGNED", [](int64_t arg0) { return SDL_AUDIO_ISUNSIGNED(arg0); });
// // // //     RegisterAutoFunction("SDL_AUDIO_FRAMESIZE", [](const SDL_AudioSpec& arg0) { return SDL_AUDIO_FRAMESIZE(arg0); });
// // // //     RegisterAutoFunction("SDL_AUDIO_BITSIZE", [](int64_t x) { return SDL_AUDIO_BITSIZE(x); });
// // // //
// // // //     //----
// // // //     RegisterAutoFunction("SDL_STRINGIFY_ARG", [](int64_t arg0) { return SDL_STRINGIFY_ARG(arg0); });
// // // //     RegisterAutoFunction("SDL_FOURCC", [](int64_t arg0, int64_t arg1, int64_t arg2, int64_t arg3) { return SDL_FOURCC(arg0, arg1, arg2, arg3); });
// // // //     RegisterAutoFunction("SDL_IN_BYTECAP", [](int64_t arg0) { return SDL_IN_BYTECAP(arg0); });
// // // //     RegisterAutoFunction("SDL_INOUT_Z_CAP", [](int64_t arg0) { return SDL_INOUT_Z_CAP(arg0); });
// // // //     RegisterAutoFunction("SDL_OUT_Z_CAP", [](int64_t arg0) { return SDL_OUT_Z_CAP(arg0); });
// // // //     RegisterAutoFunction("SDL_OUT_CAP", [](int64_t arg0) { return SDL_OUT_CAP(arg0); });
// // // //     RegisterAutoFunction("SDL_OUT_BYTECAP", [](int64_t arg0) { return SDL_OUT_BYTECAP(arg0); });
// // // //     RegisterAutoFunction("SDL_OUT_Z_BYTECAP", [](int64_t arg0) { return SDL_OUT_Z_BYTECAP(arg0); });
// // // //     RegisterAutoFunction("SDL_WPRINTF_VARARG_FUNC", [](int64_t arg0) { return SDL_WPRINTF_VARARG_FUNC(arg0); });
// // // //     RegisterAutoFunction("SDL_WPRINTF_VARARG_FUNCV", [](int64_t arg0) { return SDL_WPRINTF_VARARG_FUNCV(arg0); });
// // // //     RegisterAutoFunction("SDL_min", [](int64_t arg0, int64_t arg1) { return SDL_min(arg0, arg1); });
// // // //     RegisterAutoFunction("SDL_max", [](int64_t arg0, int64_t arg1) { return SDL_max(arg0, arg1); });
// // // //     RegisterAutoFunction("SDL_clamp", [](int64_t arg0, int64_t arg1, int64_t arg2) { return SDL_clamp(arg0, arg1, arg2); });
// // // //
// // // //     //----
// // // //     RegisterAutoFunction("SDL_OpenAudioDevice", &::SDL_OpenAudioDevice);
// // // //     RegisterAutoFunction("SDL_IsAudioDevicePhysical", &::SDL_IsAudioDevicePhysical);
// // // //     RegisterAutoFunction("SDL_IsAudioDevicePlayback", &::SDL_IsAudioDevicePlayback);
// // // //     RegisterAutoFunction("SDL_PauseAudioDevice", &::SDL_PauseAudioDevice);
// // // //     RegisterAutoFunction("SDL_ResumeAudioDevice", &::SDL_ResumeAudioDevice);
// // // //     RegisterAutoFunction("SDL_AudioDevicePaused", &::SDL_AudioDevicePaused);
// // // //     RegisterAutoFunction("SDL_GetAudioDeviceGain", &::SDL_GetAudioDeviceGain);
// // // //     RegisterAutoFunction("SDL_SetAudioDeviceGain", &::SDL_SetAudioDeviceGain);
// // // //     RegisterAutoFunction("SDL_CloseAudioDevice", &::SDL_CloseAudioDevice);
// // // //     RegisterAutoFunction("SDL_BindAudioStreams", &::SDL_BindAudioStreams);
// // // //     RegisterAutoFunction("SDL_BindAudioStream", &::SDL_BindAudioStream);
// // // //     RegisterAutoFunction("SDL_UnbindAudioStreams", &::SDL_UnbindAudioStreams);
// // // //     RegisterAutoFunction("SDL_UnbindAudioStream", &::SDL_UnbindAudioStream);
// // // //     RegisterAutoFunction("SDL_GetAudioStreamDevice", &::SDL_GetAudioStreamDevice);
// // // //     RegisterAutoFunction("SDL_CreateAudioStream", &::SDL_CreateAudioStream);
// // // //     RegisterAutoFunction("SDL_GetAudioStreamProperties", &::SDL_GetAudioStreamProperties);
// // // //     RegisterAutoFunction("SDL_GetAudioStreamFormat", &::SDL_GetAudioStreamFormat);
// // // //     RegisterAutoFunction("SDL_SetAudioStreamFormat", &::SDL_SetAudioStreamFormat);
// // // //     RegisterAutoFunction("SDL_GetAudioStreamFrequencyRatio", &::SDL_GetAudioStreamFrequencyRatio);
// // // //     RegisterAutoFunction("SDL_SetAudioStreamFrequencyRatio", &::SDL_SetAudioStreamFrequencyRatio);
// // // //     RegisterAutoFunction("SDL_GetAudioStreamGain", &::SDL_GetAudioStreamGain);
// // // //     RegisterAutoFunction("SDL_SetAudioStreamGain", &::SDL_SetAudioStreamGain);
// // // //
// // // //     // RegisterAutoFunction("SDL_GetRectEnclosingPointsFloat", &::SDL_GetRectEnclosingPointsFloat);
// // // //
// // // //
// // // //
// // // //     // RegisterAutoFunction("SDL_PRINTF_VARARG_FUNC", [](int64_t arg0) { return SDL_PRINTF_VARARG_FUNC(arg0); });
// // // //
// // // //     REGISTER_STRUCT(EnclosedStruct)
// // // //         .addField("rect", &::EnclosedStruct::rect)
// // // //         .addField("point", &::EnclosedStruct::point)
// // // //         ;
// // // //
// // // //     RegisterAutoFunction("EnclosedStruct",[](SDL_FRect r,SDL_FPoint p)->EnclosedStruct {
// // // //         auto o = EnclosedStruct(r,p); return o;}, std::make_tuple(SDL_FRect(),SDL_FPoint()));
// // // //
// // // //
// // // //
// // // //     RegisterAutoFunction("XXSDL_GetRectEnclosingPoints",
// // // //             [](const std::vector<SDL_FPoint>& points, const SDL_FRect* clip) -> std::optional<SDL_FRect>
// // // //             {
// // // //                 SDL_FRect result{};
// // // //                 if (SDL_GetRectEnclosingPointsFloat(points.data(), (int)points.size(), clip, &result)) {
// // // //                     return result;
// // // //                 }
// // // //                 return std::nullopt;
// // // //             },
// // // //             std::make_tuple(static_cast<const SDL_FRect*>(nullptr))
// // // //     );
// // // //
// // // //
// // // //     //...................................................
// // // //     RegisterAutoFunction("SDL_CreateWindow", &::SDL_CreateWindow);
// // // //     RegisterAutoFunction("SDL_CreatePopupWindow", &::SDL_CreatePopupWindow);
// // // //     RegisterAutoFunction("SDL_CreateWindowWithProperties", &::SDL_CreateWindowWithProperties);
// // // //
// // // //     //...................................................
// // // //     RegisterAutoFunction("SDL_RectToFRect", [](const SDL_Rect * arg0, SDL_FRect * arg1) { return ::SDL_RectToFRect(arg0, arg1); }, std::make_tuple(static_cast<const SDL_Rect *>(nullptr), static_cast<SDL_FRect *>(nullptr)));
// // // //     RegisterAutoFunction("SDL_PointInRect", [](const SDL_Point * arg0, const SDL_Rect * arg1) { return ::SDL_PointInRect(arg0, arg1); }, std::make_tuple(static_cast<const SDL_Point *>(nullptr), static_cast<const SDL_Rect *>(nullptr)));
// // // //     RegisterAutoFunction("SDL_RectEmpty", [](const SDL_Rect * arg0) { return ::SDL_RectEmpty(arg0); }, std::make_tuple(static_cast<const SDL_Rect *>(nullptr)));
// // // //     RegisterAutoFunction("SDL_RectsEqual", [](const SDL_Rect * arg0, const SDL_Rect * arg1) { return ::SDL_RectsEqual(arg0, arg1); }, std::make_tuple(static_cast<const SDL_Rect *>(nullptr), static_cast<const SDL_Rect *>(nullptr)));
// // // //     RegisterAutoFunction("SDL_HasRectIntersection", [](const SDL_Rect * arg0, const SDL_Rect * arg1) { return ::SDL_HasRectIntersection(arg0, arg1); }, std::make_tuple(static_cast<const SDL_Rect *>(nullptr), static_cast<const SDL_Rect *>(nullptr)));
// // // //     RegisterAutoFunction("SDL_GetRectIntersection", [](const SDL_Rect * arg0, const SDL_Rect * arg1) -> std::optional<SDL_Rect> { SDL_Rect outResult{};
// // // //     if (::SDL_GetRectIntersection(arg0, arg1, &outResult)) { return outResult; } return std::nullopt; }, std::make_tuple(static_cast<const SDL_Rect *>(nullptr), static_cast<const SDL_Rect *>(nullptr)));
// // // //     RegisterAutoFunction("SDL_GetRectUnion", [](const SDL_Rect * arg0, const SDL_Rect * arg1) -> std::optional<SDL_Rect> { SDL_Rect outResult{};
// // // //     if (::SDL_GetRectUnion(arg0, arg1, &outResult)) { return outResult; } return std::nullopt; }, std::make_tuple(static_cast<const SDL_Rect *>(nullptr), static_cast<const SDL_Rect *>(nullptr)));
// // // //     RegisterAutoFunction("SDL_GetRectEnclosingPoints",
// // // //                          [](const std::vector<SDL_Point>& points, const SDL_Rect* clip) -> std::optional<SDL_Rect>
// // // //                          {
// // // //                              SDL_Rect result{};
// // // //                              if (SDL_GetRectEnclosingPoints(points.data(), (int)points.size(), clip, &result)) {
// // // //                                  return result;
// // // //                              }
// // // //                              return std::nullopt;
// // // //                          },
// // // //                          std::make_tuple(static_cast<const SDL_Rect*>(nullptr))
// // // //     );
// // // //     RegisterAutoFunction("SDL_GetRectAndLineIntersection",
// // // //                          [](const SDL_Rect& rect, int x1, int y1, int x2, int y2) -> std::optional<std::vector<SDL_Point>> {
// // // //                              if (::SDL_GetRectAndLineIntersection(&rect, &x1, &y1, &x2, &y2)) {
// // // //                                  return std::vector<SDL_Point>{ SDL_Point{x1, y1}, SDL_Point{x2, y2} };
// // // //                              }
// // // //                              return std::nullopt;
// // // //                          }
// // // //     );
// // // //     RegisterAutoFunction("SDL_PointInRectFloat", [](const SDL_FPoint * arg0, const SDL_FRect * arg1) { return ::SDL_PointInRectFloat(arg0, arg1); }, std::make_tuple(static_cast<const SDL_FPoint *>(nullptr), static_cast<const SDL_FRect *>(nullptr)));
// // // //     RegisterAutoFunction("SDL_RectEmptyFloat", [](const SDL_FRect * arg0) { return ::SDL_RectEmptyFloat(arg0); }, std::make_tuple(static_cast<const SDL_FRect *>(nullptr)));
// // // //     RegisterAutoFunction("SDL_RectsEqualEpsilon", [](const SDL_FRect * arg0, const SDL_FRect * arg1, float arg2) { return ::SDL_RectsEqualEpsilon(arg0, arg1, arg2); }, std::make_tuple(static_cast<const SDL_FRect *>(nullptr), static_cast<const SDL_FRect *>(nullptr), float{}));
// // // //     RegisterAutoFunction("SDL_RectsEqualFloat", [](const SDL_FRect * arg0, const SDL_FRect * arg1) { return ::SDL_RectsEqualFloat(arg0, arg1); }, std::make_tuple(static_cast<const SDL_FRect *>(nullptr), static_cast<const SDL_FRect *>(nullptr)));
// // // //     RegisterAutoFunction("SDL_HasRectIntersectionFloat", [](const SDL_FRect * arg0, const SDL_FRect * arg1) { return ::SDL_HasRectIntersectionFloat(arg0, arg1); }, std::make_tuple(static_cast<const SDL_FRect *>(nullptr), static_cast<const SDL_FRect *>(nullptr)));
// // // //     RegisterAutoFunction("SDL_GetRectIntersectionFloat", [](const SDL_FRect * arg0, const SDL_FRect * arg1) -> std::optional<SDL_FRect> { SDL_FRect outResult{};
// // // //     if (::SDL_GetRectIntersectionFloat(arg0, arg1, &outResult)) { return outResult; } return std::nullopt; }, std::make_tuple(static_cast<const SDL_FRect *>(nullptr), static_cast<const SDL_FRect *>(nullptr)));
// // // //     RegisterAutoFunction("SDL_GetRectUnionFloat", [](const SDL_FRect * arg0, const SDL_FRect * arg1) -> std::optional<SDL_FRect> { SDL_FRect outResult{};
// // // //     if (::SDL_GetRectUnionFloat(arg0, arg1, &outResult)) { return outResult; } return std::nullopt; }, std::make_tuple(static_cast<const SDL_FRect *>(nullptr), static_cast<const SDL_FRect *>(nullptr)));
// // // //     RegisterAutoFunction("SDL_GetRectEnclosingPointsFloat",
// // // //                          [](const std::vector<SDL_FPoint>& points, const SDL_FRect* clip) -> std::optional<SDL_FRect>
// // // //                          {
// // // //                              SDL_FRect result{};
// // // //                              if (SDL_GetRectEnclosingPointsFloat(points.data(), (int)points.size(), clip, &result)) {
// // // //                                  return result;
// // // //                              }
// // // //                              return std::nullopt;
// // // //                          },
// // // //                          std::make_tuple(static_cast<const SDL_FRect*>(nullptr))
// // // //     );
// // // //     RegisterAutoFunction("SDL_GetRectAndLineIntersectionFloat",
// // // //                          [](const SDL_FRect& rect, float x1, float y1, float x2, float y2) -> std::optional<std::vector<SDL_FPoint>> {
// // // //                              if (::SDL_GetRectAndLineIntersectionFloat(&rect, &x1, &y1, &x2, &y2)) {
// // // //                                  return std::vector<SDL_FPoint>{ SDL_FPoint{x1, y1}, SDL_FPoint{x2, y2} };
// // // //                              }
// // // //                              return std::nullopt;
// // // //                          }
// // // //     );
// // // //
// // // //
// // // //     //...................................................
// // // // }
// // // //
// // // //
// // // //
// // // // Value getPointFieldValue(const Value& struct_value, std::string fieldName) {
// // // //     U32 symId = SymbolTable::insert(fieldName);
// // // //     Value result = NaNValue;
// // // //     if (struct_value.isAnyNativeStruct()) {
// // // //         uint16_t typeId = struct_value.getNativeStructTypeId();
// // // //         const auto* fieldCb = DreiZehn::NativeStructRegistry::findField(typeId, symId);
// // // //         if (!fieldCb || !fieldCb->get(struct_value,fieldCb->offset, result)) {
// // // //             Tools::errorf("Load Struct Field::Unknown Field: %s in struct: %s\n", SymbolTable::getName(symId).c_str(),
// // // //                             NativeStructRegistry::getTypeName(typeId));
// // // //         }
// // // //     } else {
// // // //         Tools::errorf("Value is not a Struct! %s", struct_value.toString().c_str());
// // // //     }
// // // //     return result;
// // // // }
// // // // Value setPointFieldValue(const Value& struct_value, std::string fieldName, const Value& value) {
// // // //     U32 symId = SymbolTable::insert(fieldName);
// // // //     Value result = NaNValue;
// // // //     if (struct_value.isAnyNativeStruct()) {
// // // //         uint16_t typeId = struct_value.getNativeStructTypeId();
// // // //         const auto* fieldCb = DreiZehn::NativeStructRegistry::findField(typeId, symId);
// // // //
// // // //         if (!fieldCb || !fieldCb->set(struct_value, fieldCb->offset,value)) {
// // // //             Tools::errorf("Save Struct Field::Unknown Field: %s in struct: %s\n", SymbolTable::getName(symId).c_str(),
// // // //                           NativeStructRegistry::getTypeName(typeId));
// // // //             return result;
// // // //         }
// // // //         result = value;
// // // //     } else {
// // // //         Tools::errorf("Value is not a Struct! %s", struct_value.toString().c_str());
// // // //     }
// // // //     return result;
// // // // }
// // // //
// // // // DEFINE_NS_FUNCTION(Point,new,SDL_FPoint,(float x ,float y),(0.f,0.f),"construct a float point and return the value") {
// // // //     initStructs();
// // // //     SDL_FPoint p{ x, y };
// // // //     return p;
// // // // }
// // // //
// // // // // DEFINE_NS_FUNCTION(Point,new,Value,(float x ,float y),(0.f,0.f),"construct a float point and return the value") {
// // // // //     SDL_FPoint p{ x, y };
// // // // //     return DreiZehn::ValueConverter<SDL_FPoint>::toValue(p);
// // // // // }
// // // //
// // // // DEFINE_NS_FUNCTION(Point,setbyname,Value,(Value v, const char* fieldname, float f),(),"TEST set a field by string and value") {
// // // //    return setPointFieldValue(v,fieldname,Value(f));
// // // // }
// // // //
// // // // DEFINE_NS_FUNCTION(Point,dump,void,(SDL_FPoint p),(),"dump values of a  Point") {
// // // //     Tools::printf("%.2f %.2f", p.x, p.y);
// // // // }

// DEFINE_NS_FUNCTION(Point,get,void,(SDL_FPoint p, float x ,float y),(0.f,0.f),"set x,y in a float Point") {
//     p.x = x;
//     p.y = y;
// }

// // // // -----------------------------------------------------------------------------
// // // struct SDL_BaseObject: public ValueObject {
// // //     bool onGetField(uint32_t fieldSymbolId, Value& ret) override {
// // //         Value* shadow = onGetFieldPtr(fieldSymbolId);
// // //         if (!shadow) return false;
// // //         ret = *shadow;
// // //         return true;
// // //     }
// // //
// // //
// // //     bool onSetField(uint32_t fieldSymbolId, const Value& value) override {
// // //         Value* shadow = onGetFieldPtr(fieldSymbolId);
// // //         if (!shadow) return false;
// // //         *shadow = value;
// // //         return true;
// // //     }
// // // protected:
// // //     SDL_BaseObject(int t): ValueObject(t) { }
// // //
// // // };
// // // // ---------------------
// // // inline const int TypeSDL_FRect =  RegisterUserObjectType("SDL_FRect");
// // // struct SDL_FRect_Object: public SDL_BaseObject {
// // //     static constexpr uint32_t sSymCount = 4;
// // //     inline static uint32_t sSymList[4];
// // //
// // //     std::unordered_map<uint32_t, Value> mShadows;
// // //
// // //     SDL_FRect_Object() : SDL_BaseObject(TypeSDL_FRect) {
// // //         mAutoCreateDynamicFields = false;
// // //         for (int i = 0 ; i <  sSymCount; i++) {
// // //             mShadows[sSymList[i]] = Value(0.f);
// // //         }
// // //     }
// // //
// // //     Value* onGetFieldPtr(uint32_t fieldSymbolId) override{
// // //         return &mShadows[fieldSymbolId];
// // //     }
// // //
// // //     void Dump() override {
// // //         for (size_t i = 0;  i < sSymCount; i++){
// // //             const Value& val = mShadows[sSymList[i]];
// // //             Tools::printf("%s => %s\n",SymbolTable::getName( sSymList[i]).c_str(), val.toString().c_str()) ;
// // //         }
// // //     }
// // //
// // //     // here i would need my offset marshall !
// // //     void get(SDL_FRect& rect) {
// // //         rect.x = mShadows[sSymList[0]].getFloat();
// // //         rect.y = mShadows[sSymList[1]].getFloat();
// // //         rect.w = mShadows[sSymList[2]].getFloat();
// // //         rect.h = mShadows[sSymList[3]].getFloat();
// // //     }
// // //     void set(const SDL_FRect& rect) {
// // //         mShadows[sSymList[0]] = Value(rect.x);
// // //         mShadows[sSymList[1]] = Value(rect.y);
// // //         mShadows[sSymList[2]] = Value(rect.w);
// // //         mShadows[sSymList[3]] = Value(rect.h);
// // //     }
// // //
// // //     static void RegisterSymbols() {
// // //         std::string fieldnames[4] = {"x","y","w","h"};
// // //         for (int i = 0 ; i <  sSymCount; i++) {
// // //             sSymList[i] = SymbolTable::insert(fieldnames[i]);
// // //             // only for help
// // //             ValueObjectProperty(fieldnames[i], "property " + fieldnames[i], TypeSDL_FRect);
// // //         }
// // //     }
// // //
// // //
// // //     static bool Construct(std::span<Value> args, Value& ret) {
// // //         auto obj = new SDL_FRect_Object();
// // //         ret =  Value(obj);
// // //         for (size_t i = 0; i < args.size() && i < sSymCount; i++){
// // //             obj->mShadows[obj->sSymList[i]] = args[i];
// // //         }
// // //         return true;
// // //     }
// // // };
// -----------------------------------------------------------------------------
VectorValueObject* GetVectorObject(const Value& value, size_t minSize ){
    if (!value.isObjectPointer()
        || value.asPointerObject()->mType != TypeVectorObject)
    return nullptr;
    VectorValueObject* result = static_cast<VectorValueObject*> (value.asPointerObject());
    if (result->elementSize() < minSize) return nullptr;
    return result;
}
// -----------------------------------------------------------------------------
bool MapVectorFRect(const Value& value, SDL_FRect& rect) {
    VectorValueObject* vec = GetVectorObject(value, 4);
    if (vec) {
        const ValueVector& elements = vec->getElements();
        rect.x = elements[0].getFloat();
        rect.y = elements[1].getFloat();
        rect.w = elements[2].getFloat();
        rect.h = elements[3].getFloat();
        if (rect.w == 0.f || rect.h == 0.f) return false;
        return true;
    }
    return false;
}
// -----------------------------------------------------------------------------
bool MapVectorColor(const Value& value, SDL_Color& color) {
    VectorValueObject* vec = GetVectorObject(value, 4);
    if (vec) {
        const ValueVector& elements = vec->getElements();
        color.r =  elements[0].getU8();
        color.g =  elements[1].getU8();
        color.b =  elements[2].getU8();
        color.a =  elements[3].getU8();
        return true;
    }
    return false;
}

// -----------------------------------------------------------------------------
DEFINE_NS_FUNCTION(flux,maxfps,U32,(S32 fps),(-1),"set get max fps") {
    if (fps == 0 || fps > 30) {
        app.getSettings().FpsLimit = fps;
    }
    return app.getSettings().FpsLimit ;
}

// -----------------------------------------------------------------------------
void RegisterBaseFluxFunctions(Environment& env) {
    static bool mSymbolsLoaded = false; if (mSymbolsLoaded) return; mSymbolsLoaded = true;

    // // // // initStructs();
    // // // SDL_FRect_Object::RegisterSymbols();
    // // // FunctionMap::RegisterFunction("flux::rect", [](std::span<Value> args, Value& ret) -> bool {
    // // //     return SDL_FRect_Object::Construct(args,ret);
    // // // }, "return an new SDL_FRect");

    FunctionMap::RegisterFunction("flux::size", [](std::span<Value> args, Value& ret) -> bool {
        int logiX = 0;
        int logiY = 0;

        if (args.size() >= 2) {
            SDL_Point oldSize = app.getSettings().ScreenSize;
            app.getSettings().ScreenSize.x = args[0].getInt();
            app.getSettings().ScreenSize.y = args[1].getInt();
            if (oldSize.x != app.getSettings().ScreenSize.x
                || oldSize.y != app.getSettings().ScreenSize.y) {
                SDL_SetWindowSize(app.getWindow(), app.getSettings().ScreenSize.x , app.getSettings().ScreenSize.y);
            }

            if (args.size() >= 4) {
                logiX = args[2].getInt();
                logiY = args[3].getInt();
                SDL_SetRenderLogicalPresentation(app.getRenderer(), logiX, logiY ,
                                                 SDL_LOGICAL_PRESENTATION_STRETCH);
                                                 // SDL_LOGICAL_PRESENTATION_LETTERBOX);
            }

        }
         SDL_RendererLogicalPresentation mode;
        SDL_GetRenderLogicalPresentation(app.getRenderer(),&logiX, &logiY, &mode);
        auto obj = new VectorValueObject();
        (void)obj->pushElement(Value(app.getSettings().ScreenSize.x));
        (void)obj->pushElement(Value(app.getSettings().ScreenSize.y));
        (void)obj->pushElement(Value(logiX));
        (void)obj->pushElement(Value(logiY));
        ret = Value (obj);

        return true;
    }, "set / get the screen size and logical size");
    // ---------------------------------
    // FunctionMap::RegisterFunction("flux::maxfps", [](std::span<Value> args, Value& ret) -> bool {
    //     S64 cur = &app.getSettings().FpsLimit;
    //     ValueTranslator vsyncer(&app.getSettings().FpsLimit);
    //     // DirectVariableAccessor vsyncer(&app.getSettings().FpsLimit);
    //     if (args.size() == 1) {
    //         vsyncer.loadValue(args[0]);
    //     }
    //     vsyncer.saveValue(ret);
    //     return true;
    // }, "set / get the max fps");
    // ---------------------------------
    FunctionMap::RegisterFunction("flux::Close", [](std::span<Value> args, Value& ret) -> bool {
        app.TerminateApplication(); return true;
    }, "Close the Application");
    // ---------------------------------
//     void DrawDebugText( SDL_Renderer *renderer,
//                         float x, float y, const char* text,
//                         float scale = 1.f, const SDL_Color& color = {100,100,100,255},
//                         bool doShadow = false, const SDL_Color& shadowColor = { 60,60,60,255});
//
    FunctionMap::RegisterFunction("flux::Text", [&env](std::span<Value> args, Value& ret) -> bool {
        if (args.size() < 3 || !args[2].isString()) {
            env.PrintRuntimeError("flux::Text: Missing Parameter");
            return false;
        }
        float x = args[0].getFloat();
        float y = args[1].getFloat();
        const char* text = args[2].getStringChars();

        float scale = 1.f;
        SDL_Color color = {200,200,200,255};
        bool doShadow = false;
        SDL_Color shadowcolor = {60,60,60,255};

        if (args.size() > 3)
            scale = args[3].getFloat();

        if (args.size() > 4)
            MapVectorColor(args[4], color);

        if (args.size() > 5)
            doShadow = args[5].getBool();

        if (args.size() > 6)
            MapVectorColor(args[6], shadowcolor);

        BaseFlux::DrawDebugText(app.getRenderer(),x,y,text, scale, color, doShadow, shadowcolor);

        return true;
    }, "Draw a Text on the Screen. x,y,text optional: scale,color,doShadow,shadowColor");


    // ---------------------------------
    FunctionMap::RegisterFunction("flux::DrawRect", [&env](std::span<Value> args, Value& ret) -> bool {
        if (args.size() < 3 || !args[0].isObjectPointer() || !args[1].isObjectPointer()) {
            env.PrintRuntimeError("flux::DrawRect: Missing Parameter");
            return false;
        }
        SDL_FRect rect;
        if (!MapVectorFRect(args[0], rect)) return false;
        SDL_Color color;
        if  (!MapVectorColor(args[1], color)) return false;

        bool fill = args[2].getBool();

        BaseFlux::DrawRect(app.getRenderer(),rect, color, fill);
        return true;
    }, "Draw Rectangle Vector 4 floats, Vector 4 int, bool fill");
    // ---------------------------------
    FunctionMap::RegisterFunction("flux::BatchRect", [&env](std::span<Value> args, Value& ret) -> bool {
        if (args.size() < 1 || !args[0].isObjectPointer() || args[0].asPointerObject()->mType != TypeVectorObject) {
            env.PrintRuntimeError("flux::BatchRect: Missing Parameter");
            return false;
        }
        VectorValueObject* vec = static_cast<VectorValueObject*>(args[0].asPointerObject());

        SDL_FRect rect;
        SDL_Color color;
        bool fill = false;

        U32 idPoint = SymbolTable::insert("point");
        U32 idColor = SymbolTable::insert("color");
        U32 idFill  = SymbolTable::insert("fill");

        const ValueVector& elements = vec->getElements();
        for(auto item: elements) {
            if (!item.isObjectPointer() || item.asPointerObject()->mType != TypeArrayObject) return false;
            ArrayObject* arr =  static_cast<ArrayObject*>(item.asPointerObject());
            if (!arr) return false;

            Value* rectPtr = arr->onGetArrayByStringSymId(idPoint);
            if (!rectPtr) return false;
            if (!MapVectorFRect(*rectPtr, rect)) return false;

            Value* colorPtr = arr->onGetArrayByStringSymId(idColor);
            if (!colorPtr) return false;
            if  (!MapVectorColor(*colorPtr, color)) return false;

            Value* fillPtr = arr->onGetArrayByStringSymId(idFill);
            if (!fillPtr) return false;
            fill = fillPtr->getBool();
            BaseFlux::DrawRect(app.getRenderer(),rect, color, fill);
        }

        return true;
    }, "Draw Batch Rect array: point:Vector 4, color:Vector 4, fill:bool ");
    // ---------------------------------
    FunctionMap::RegisterFunction("flux::DrawFPS", [](std::span<Value> args, Value& ret) -> bool {
        if (args.size() < 2) return false;

        float x = args[0].getFloat();
        float y = args[1].getFloat();

        float fontSize  = 1.0;
        if (args.size() > 2) fontSize = args[2].getFloat();


        SDL_Color color = GREEN;
        U32 fps =  BaseFlux::getFPS();

        static std::string fps_text = []{
            std::string s;
            s.reserve(32);
            return s;
        }();
        fps_text.clear();
        std::format_to(std::back_inserter(fps_text), "{} fps", fps);


        if (fps < 15) color = RED;
        else if (fps < 30) color = ORANGE;

         BaseFlux::DrawDebugText(app.getRenderer(),x,y,fps_text.c_str(), fontSize, color, true/*, shadowColor*/);
        return true;
    }, "Draw FPS as position x y ");

} // RegisterBaseFluxFunctions
