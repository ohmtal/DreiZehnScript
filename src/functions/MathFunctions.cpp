//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Math
//-----------------------------------------------------------------------------
#include <ctime>
#include <cmath>
#include "core/FunctionMap.h"
#include "ScriptLoader.h"
#include "toolbox/FastRgn.h"

namespace DreiZehn {
    void RegisterMathFunctions(Environment& env) {
         static bool registered = false; if (registered) return; registered = true;

        // std::srand(std::time(nullptr)); // setup random seed

        using namespace FunctionMap;

        // ---------------------------------------------------------------------
        constexpr double PI      = 3.14159265358979323846;
        constexpr double TAU     = PI * 2.0;
        constexpr double HALF_PI = PI * 0.5;

        constexpr double DEG2RAD = PI / 180.0;        // 0.017453292519943295
        constexpr double RAD2DEG = 180.0 / PI;        // 57.29577951308232

        constexpr double E       = 2.71828182845904523536;
        constexpr double LN2     = 0.69314718055994530942;
        constexpr double LN10    = 2.30258509299404568402;

        constexpr double SQRT2   = 1.41421356237309504880;
        constexpr double SQRT1_2 = 0.70710678118654752440; // 1 / sqrt(2) (z.B. -3dB Panning!)

        RegisterConstants("math::pi",      Value(PI));
        RegisterConstants("math::tau",     Value(TAU));
        RegisterConstants("math::half_pi", Value(HALF_PI));
        RegisterConstants("math::deg2rad", Value(DEG2RAD));
        RegisterConstants("math::rad2deg", Value(RAD2DEG));
        RegisterConstants("math::e",       Value(E));
        RegisterConstants("math::ln2",     Value(LN2));
        RegisterConstants("math::ln10",    Value(LN10));
        RegisterConstants("math::sqrt2",   Value(SQRT2));
        RegisterConstants("math::sqrt1_2", Value(SQRT1_2));

        // ---------------------------------------------------------------------
        RegisterFunction("math::randomf", [](ValueSpan args, Value& ret) -> bool {
            ret = Value(rng.next_double());
            return true;
        }, "Return a random float value.");

        // ---------------------------------------------------------------------
        RegisterFunction("math::random", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 2) {
                Tools::errorf("usage: math::random min max\n");
                return false;
            }
            int min = args[0].getInt();
            int max = args[1].getInt();
            if (min > max) std::swap(min, max); // Compiles to branchless cmov

            ret = Value(rng.next_int(min, max));
            return true;
        }, "integer random number between value1 and value2");

        // ---------------------------------------------------------------------
        RegisterFunction("math::rand", [](ValueSpan args, Value& ret) -> bool {
            ret = Value(rng.next_rand());
            return true;
        }, "integer random number without a parameter like c std::rand");

        // // ---------------------------------------------------------------------
        // RegisterFunction("math::randomf", [](ValueSpan args, Value& ret) -> bool {
        //     ret = Value(static_cast<double>(std::rand()) / static_cast<double>(RAND_MAX));
        //     return true;
        // }, "Return a random float value.");
        //
        // // ---------------------------------------------------------------------
        // RegisterFunction("math::random", [](ValueSpan args, Value& ret) -> bool {
        //     if (args.size() != 2) {
        //         Tools::errorf("usage: math::random min max\n");
        //         return false;
        //     }
        //     int min = args[0].getInt();
        //     int max = args[1].getInt();
        //     if (min > max) std::swap(min, max);
        //
        //     int range = max - min + 1;
        //     ret = Value((min + (std::rand() % range)));
        //     return true;
        // }, "integer random number between value1 and value2");
        // // ---------------------------------------------------------------------
        // RegisterFunction("math::rand", [](ValueSpan args, Value& ret) -> bool {
        //     ret = Value(std::rand());
        //     return true;
        // }, "integer random number without a parameter like c std::rand");
        // ---------------------------------------------------------------------
        RegisterFunction("math::sin", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            ret = Value(std::sin(args[0].getDouble()));
            return true;
        }, "Return sine of value using std::sin");
        // ---------------------------------------------------------------------
        RegisterFunction("math::asin", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            ret = Value(std::asin(args[0].getDouble()));
            return true;
        }, "Return arcus sine of value using std::sin");

        // ---------------------------------------------------------------------
        RegisterFunction("math::cos", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            ret = Value(std::cos(args[0].getDouble()));
            return true;
        }, "Return cosine of value using std::cos");

        // ---------------------------------------------------------------------
        RegisterFunction("math::tan", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            ret = Value(std::tan(args[0].getDouble()));
            return true;
        }, "Return tangent of the radian value using std::tan");

        // ---------------------------------------------------------------------
        RegisterFunction("math::rad", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;

            ret = Value(args[0].getDouble() * (PI / 180.0));
            return true;
        }, "Return the radian of an angle");

        // ---------------------------------------------------------------------
        RegisterFunction("math::deg", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;

            ret = Value(args[0].getDouble() * (180.0 / PI));
            return true;
        }, "Return the angle of a radian value");

        // ---------------------------------------------------------------------
        RegisterFunction("math::clamp", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 3) {
                Tools::errorf("usage: math::clamp val min max\n");
                return false;
            }
            double val = args[0].getDouble();
            double min = args[1].getDouble();
            double max = args[2].getDouble();

            ret = Value(std::clamp(val, min, max));
            return true;
        },"Return the given value if in range of min and max. If it's lower than min, return min. Otherwise return max.");

        // ---------------------------------------------------------------------
        RegisterFunction("math::abs", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            ret = Value(std::abs(args[0].getDouble()));
            return true;
        }, "Return the absolute number of a value.");

        // ---------------------------------------------------------------------
        RegisterFunction("math::floor", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            ret = Value(std::floor(args[0].getDouble()));
            return true;
        }, "Return the next lowest full number.");

        // ---------------------------------------------------------------------
        RegisterFunction("math::ceil", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            ret = Value(std::ceil(args[0].getDouble()));
            return true;
        }, "Return the next highest full number.");
        // ---------------------------------------------------------------------
        RegisterFunction("math::sqrt", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            double val = args[0].getDouble();
            if (val < 0) {
                Tools::errorf("math::sqrt: Cannot calculate square root of a negative number.\n");
                return false;
            }
            ret = Value(std::sqrt(val));
            return true;
        }, "Return the square root of value");
        // ---------------------------------------------------------------------
        RegisterFunction("math::cbrt", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            double val = args[0].getDouble();
            if (val < 0) {
                Tools::errorf("math::cbrt: Cannot calculate cube root of a negative number.\n");
                return false;
            }
            ret = Value(std::cbrt(val));
            return true;
        }, "Return the cube root of value");
        // ---------------------------------------------------------------------
        RegisterFunction("math::lerp", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 3) return false;
            // a + t * (b - a);
            ret = Value(std::lerp(args[0].getDouble(),args[1].getDouble(),args[2].getDouble()));
            return true;
        }, "Return linear interpolation between two values based on a given fraction");
        // ---------------------------------------------------------------------
        RegisterFunction("math::pow", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 2) return false;
            double i1 = args[0].getDouble();
            double i2 = args[1].getDouble();
            double res = std::pow(i1, i2);
            if (std::isnan(res)) {
                Tools::errorf("Error: pow(%f, %f) produced NaN.\n", i1,i2);
                return false;
            }
            ret = Value(res);
            return true;
        }, "Return the value of a base raised to a specified exponent");
        // ---------------------------------------------------------------------
        RegisterFunction("math::fmod", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 2) return false;

            ret = Value(std::fmod(args[0].getDouble(),args[1].getDouble()));
            return true;
        }, "Return the float modulo of two values.");
        // ---------------------------------------------------------------------
        RegisterFunction("math::min", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 2) return false;

            ret = Value(std::min(args[0].getDouble(),args[1].getDouble()));
            return true;
        }, "Return the smaller of two values or the first element in case of equality.");
        // ---------------------------------------------------------------------
        RegisterFunction("math::max", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 2) return false;

            ret = Value(std::max(args[0].getDouble(),args[1].getDouble()));
            return true;
        }, "Return the higher of two values or the first element in case of equality.");
        // ---------------------------------------------------------------------
        RegisterFunction("math::tanh", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            ret = Value(std::tanh(args[0].getDouble()));
            return true;
        }, "Return the hyperbolic tangent of a value using std::tanh");

        // ---------------------------------------------------------------------
        RegisterFunction("math::sign", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            double v = args[0].getDouble();
            int32_t s = (v > 0.0) ? 1 : ((v < 0.0) ? -1 : 0);
            ret = Value(s);
            return true;
        }, "Return the sign of a number (-1, 0, or 1)");

        // ---------------------------------------------------------------------
        RegisterFunction("math::exp", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            ret = Value(std::exp(args[0].getDouble()));
            return true;
        }, "Return e raised to the power of the given value using std::exp");

        RegisterFunction("math::log", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            ret = Value(std::log(args[0].getDouble()));
            return true;
        }, "Return the natural logarithm (base e) of a value using std::log");

        RegisterFunction("math::log2", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            ret = Value(std::log2(args[0].getDouble()));
            return true;
        }, "Return the base-2 logarithm of a value using std::log2");

        RegisterFunction("math::log10", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            ret = Value(std::log10(args[0].getDouble()));
            return true;
        }, "Return the base-10 logarithm of a value using std::log10");

        // ---------------------------------------------------------------------
        RegisterFunction("math::round", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            ret = Value(std::round(args[0].getDouble()));
            return true;
        }, "Return the nearest integer value using std::round");

        RegisterFunction("math::trunc", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            ret = Value(std::trunc(args[0].getDouble()));
            return true;
        }, "Truncate decimal digits and return the integer part using std::trunc");

        RegisterFunction("math::fract", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            double v = args[0].getDouble();
            ret = Value(v - std::floor(v));
            return true;
        }, "Return the fractional part of a value (x - floor(x))");

        // ---------------------------------------------------------------------
        RegisterFunction("math::atan", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 1) return false;
            ret = Value(std::atan(args[0].getDouble()));
            return true;
        }, "Return the arc tangent of a value using std::atan");

        RegisterFunction("math::atan2", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 2) return false;
            ret = Value(std::atan2(args[0].getDouble(), args[1].getDouble()));
            return true;
        }, "Return the arc tangent of y/x using the signs of both arguments");

        RegisterFunction("math::hypot", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 2) return false;
            ret = Value(std::hypot(args[0].getDouble(), args[1].getDouble()));
            return true;
        }, "Return the square root of the sum of squares of two values");

        RegisterFunction("math::smoothstep", [](ValueSpan args, Value& ret) -> bool {
            if (args.size() != 3) return false;
            double edge0 = args[0].getDouble();
            double edge1 = args[1].getDouble();
            double x = args[2].getDouble();
            if (edge0 == edge1) {
                ret = Value(x < edge0 ? 0.0 : 1.0);
                return true;
            }
            double t = std::clamp((x - edge0) / (edge1 - edge0), 0.0, 1.0);
            ret = Value(t * t * (3.0 - 2.0 * t));
            return true;
        }, "Return smooth Hermite interpolation between 0 and 1 when edge0 < x < edge1");

    }

} //namespace
