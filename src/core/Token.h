//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Token
//-----------------------------------------------------------------------------
#pragma once


#include <string>
#include "core/Types.h"

namespace DreiZehn{

    enum class TokenType {
        Identifier
        , NumberLiteral
        , Assign
        , StringLiteral
        , LParen
        , RParen
        , LSquare, RSquare
        , LCurly, RCurly
        // math
        , Plus , Minus , Mul , Div

        , PlusPlus, MinusMinus

        , AssignPlus, AssignMinus, AssignMul, AssignDiv
        , AssignBitOr, AssignBitAnd , AssignBitXOr,  AssignSHL, AssignSHR, AssignModulo
        // if ...
        , If,  Else , ElIf

        , Greater, Less, Equal, NotEqual
        // fn functions
        , Fn, Function, End


        // for iter
        ,For

        // break, return
        , Break, Return
        , Continue

        , Semicolon

        , While
        , Or, And
        , BitOr, BitAnd , BitXOr,  SHL, SHR
        , LowerEqual, GreaterEqual

        , Arrow, Dot

        , forRange, forEach
        , Not
        , Modulo

        , Question, Colon //short if then

        , Define, Import, Include

        , Global, Local

        , Comma
        , Tilde

        , DotDot
        , DotAssign

        , EqualGreater // KeyValue  =>

        , At
        , BackSlash

        , EOLToken

        , NoToken // for peekPrev pos < 1
        , EOFToken
    };

    const char* tokenTypeToString(TokenType type);

    struct Token {
        TokenType mType;
        std::string mValue;
        bool mLeadingSpace = false;
        U32 mLineNumber = 0; // for future use
        U32 mColumn = 0;     // for future use
    };

    bool isMathOperatorType(const Token& op);
    bool isMathAssignOperatorType(TokenType tokenType);
    bool isBitAssignOperatorType(TokenType tokenType);
    bool isInlineMathType(const TokenType tokenType);
    bool isMathType(const Token& op);
    bool isContinueToken(const Token& op);

}//namespace
