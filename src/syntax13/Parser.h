//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Parser
//-----------------------------------------------------------------------------
#pragma once

#include <string>
#include <vector>
#include <cctype>
#include <algorithm>

#include "Lexer.h"
#include "core/AstNode.h"

namespace DreiZehn{


// save Capture by Value ! if you want it hard!
// struct CaptureInfo {
//     uint32_t symId;
//     uint32_t parentSlot;
//     bool isFromParentCapture;
// };

struct ParserLocalsList {
    std::vector<uint32_t> mVariables;
    bool mCaptureParent = false; //<< prepared for lamda but capture is tricky
};

inline U32 sLambdaCounter = 0;

struct ParserFrame {
    Environment* mEnvPtr = nullptr;
    // -- Function Vars ---------------
    std::vector<ParserLocalsList> mLocalVariables;
    std::vector<TokenType> mBlockOpenTypes;
    // -------------------------------------------------------------------------
    int64_t findLocalVar(uint32_t symId) const;
    U32 insertLocalVar(uint32_t symId);
    S32 guessGlobalVar(Environment& env, uint32_t symId);
    void startFunc(uint32_t funcSymId);
    void endFunc(uint32_t funcSymId);
    bool blockInFunction() const;
}; // ParserFrame

enum class BlockType : U8 {
    Function
    , ForLoop
    , WhileLoop
    , IfBlock
    , MainBlock
    , LambdaFunction
};

struct OpenBlock {
    BlockType mType;
    uint32_t mFuncNameSymbolId;
    BlockStatement* mBlockNodePointer;
    U32 mLineNumber;
};



class Parser {
private:
    TokenVector mTokens;
    size_t mPos = 0;
    Environment* mEnvPtr;

    bool mFatalError = false;

    ParserFrame parserFrame;

    int mAssignActiveCounter = 0;

    // ------------------------------
    struct AssignGuard {
        Parser* mParser;
        AssignGuard(Parser* p) {mParser=p;  mParser->mAssignActiveCounter++;}
        ~AssignGuard() { mParser->mAssignActiveCounter--;}
    };

    // ------------------------------

    Token peek(int offset = 0) {
        S64 checkOffset = (S64)mPos + offset;
        if (checkOffset < 0) return Token(TokenType::NoToken);
        if (checkOffset >= mTokens.size()) return Token(TokenType::EOFToken);
        return mTokens[(size_t) checkOffset];
    }

    // Token peekNext() { if (mPos + 1 < mTokens.size()) return mTokens[mPos+1]; else return Token(TokenType::EOFToken); }
    Token peekNext() { return peek(1); }
    // Token peekNextNext() { if (mPos + 2 < mTokens.size()) return mTokens[mPos+2]; else return Token(TokenType::EOFToken); }
    Token peekNextNext() { return peek(2); }
    Token peekOffset(int32_t offset) { return peek(offset); }
    // Token peekPrev() { if (mPos > 1) return mTokens[mPos-1]; else return Token(TokenType::NoToken); }
    Token peekPrev() { return peek(-1); }
    Token advance() { if (mPos + 1 < mTokens.size()) return mTokens[mPos++]; else return Token(TokenType::EOFToken);}

    bool LookAhead(TokenType tokOpen, TokenType tokClose, TokenType tokExpected);
    void PacMan(); // for fatal errors eat until EOL or EOF!
    // -------------------------------------------------------------------------

    int getPrecedence(TokenType type);

    // -------------------------------------------------------------------------
    std::unique_ptr<Expression> parsePrimary();

    std::unique_ptr<Expression> parseFn();
    std::unique_ptr<Expression> parseArrayConstructor(TokenType tokOpen, TokenType tokClose);
    std::unique_ptr<Expression> parseTupleAssign(TokenType tokOpen, TokenType tokClose);

    // -------------------------------------------------------------------------
    std::unique_ptr<Expression> parseMath(int minPrecedence = 0);

    std::unique_ptr<Expression> parseComparison();
    //obsolete! std::unique_ptr<Expression> parseExpression();
    std::unique_ptr<Expression> parseIdentifier();
    std::unique_ptr<Expression> parsePostFix(std::unique_ptr<Expression> currentExpression); // [] -> .

    std::unique_ptr<Expression> parsePostFixField(std::unique_ptr<Expression> currentExpression);
    std::unique_ptr<Expression> parsePostFixMethod(std::unique_ptr<Expression> currentExpression);

    std::istream* mCurrentCodeStream;

    bool checkCommaContinue();
    bool checkParenStart();
    bool checkSpacelessParenStart();
    bool checkParenEnd(const bool hadStart);

    //------ from local parse -----
    std::vector<std::unique_ptr<ASTNode>> statements;
    std::vector<OpenBlock> blockStack;
    std::shared_ptr<MainBlock> mainProgram; //std::make_shared<MainBlock>();

    size_t statment_peek = 0;
    // <<< --------------------------
public:
    U32 lineNumber = 0;

    Parser(Environment& env, TokenVector t, std::istream* in) : mTokens(std::move(t)) {
        mCurrentCodeStream = in;
        mEnvPtr = &env;
        parserFrame.mEnvPtr = mEnvPtr;

    }

    // std::vector<std::unique_ptr<ASTNode>> parse();
    std::shared_ptr<BlockStatement> parse();
    bool processBlocks();
    std::unique_ptr<ASTNode> parseStatement();


    std::string getLine(int byLine = -1);
    void PrintParseError(const std::string& message
    , const std::string& p1 = "",const std::string& p2 = "",const std::string& p3 = "");
    void PrintParseWarning(const std::string& message
    , const std::string& p1 = "",const std::string& p2 = "",const std::string& p3 = "");
    void PrintParseInfo(const std::string& message
    , const std::string& p1 = "",const std::string& p2 = "",const std::string& p3 = "");
};
} //namespace
