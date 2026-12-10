//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// AstNode
//-----------------------------------------------------------------------------
#pragma once

#include <memory>
#include <string>
#include <vector>
#include "core/Token.h"
#include "core/Value.h"



namespace DreiZehn {



class Environment;
struct BytecodeChunk;
class CompilerScope;

enum class FlowSignal {
    None,
    Break,
    Return,
    Continue,
    Error
};

struct FlowStatus {
    FlowSignal signal = FlowSignal::None;
    Value returnValue = NumberNullValue;
};

enum class NodeType {
    BaseNode,
    Expression,
    BlockStatement,
    LiteralExpression,
    ValueExpression,
    LocalVariableExpression,
    GlobalVariableExpression,
    ReferenceExpression,
    PointerExpression,
    ArrayVariableExpression,
    CallExpression,
    LambdaCallExpression,
    TupleAssignStatement,
    MethodExpression,
    AssignStatement,
    BinaryExpression,
    BinaryOpExpression,
    BinaryInlineExpression,
    IfStatement,
    ElseMarkerNode,
    ElIfStatement,
    FunctionDefineStartNode,
    FnLambdaDefineStartNode,
    FnLambdaExpression,
    EndNode,
    ForStatement,
    BreakStatement,
    ContinueStatement,
    ReturnStatement,
    WhileStatement,
    AssignOPStatement,
    BitAssignOPStatement,
    ObjectFieldExpression,
    RangeStatement,
    TernaryExpression
    ,ListExpression
    ,ForEachStatement
    ,IncludeStatement
    ,KeyValueExpression
    ,StringConcatExpression
    ,StringConcatAssignExpression
    ,MainBlock
    ,SequenceExpression
};


constexpr const char* NodeTypeToString(NodeType type) {
    switch (type) {
        case NodeType::BaseNode:                return "BaseNode";
        case NodeType::Expression:              return "Expression";
        case NodeType::BlockStatement:          return "BlockStatement";
        case NodeType::LiteralExpression:       return "LiteralExpression";
        case NodeType::ValueExpression:         return "ValueExpression";
        case NodeType::LocalVariableExpression:      return "LocalVariableExpression";
        case NodeType::GlobalVariableExpression:      return "GlobalVariableExpression";
        case NodeType::ReferenceExpression:      return "ReferenceExpression (&)";
        case NodeType::PointerExpression:        return "PointerExpression (*)";
        case NodeType::ArrayVariableExpression:   return "ArrayVariableExpression";
        case NodeType::CallExpression:          return "CallExpression";
        case NodeType::FnLambdaDefineStartNode:  return "FnLambdaDefineStartNode";
        case NodeType::LambdaCallExpression:    return "LambdaCallExpression";
        case NodeType::FnLambdaExpression:    return "FnLambdaExpression";
        case NodeType::MethodExpression:        return "MethodExpression";
        case NodeType::TupleAssignStatement:        return "TupleAssignStatement";
        case NodeType::AssignStatement:         return "AssignStatement";
        case NodeType::BinaryExpression:        return "BinaryExpression";
        case NodeType::BinaryOpExpression:      return "BinaryOpExpression";
        case NodeType::BinaryInlineExpression:  return "BinaryInlineExpression";
        case NodeType::IfStatement:             return "IfStatement";
        case NodeType::ElseMarkerNode:          return "ElseMarkerNode";
        case NodeType::ElIfStatement:           return "ElIfStatement";

        case NodeType::FunctionDefineStartNode: return "FunctionDefineStartNode";
        case NodeType::EndNode:                 return "EndNode";
        case NodeType::ForStatement:            return "ForStatement";
        case NodeType::BreakStatement:          return "BreakStatement";
        case NodeType::ContinueStatement:       return "ContinueStatement";
        case NodeType::ReturnStatement:         return "ReturnStatement";
        case NodeType::WhileStatement:          return "WhileStatement";
        case NodeType::AssignOPStatement:       return "AssignOPStatement";
        case NodeType::BitAssignOPStatement:    return "BitAssignOPStatement";
        case NodeType::ObjectFieldExpression:   return "ObjectFieldExpression";
        case NodeType::RangeStatement:          return "RangeStatement";
        case NodeType::TernaryExpression:       return "TernaryExpression";
        case NodeType::ListExpression:          return "ListExpression";
        case NodeType::ForEachStatement:        return "ForEachStatement";
        case NodeType::IncludeStatement:        return "IncludeStatement";
        case NodeType::KeyValueExpression:      return "KeyValueExpression";
        case NodeType::StringConcatExpression:       return "StringConcatExpression";
        case NodeType::StringConcatAssignExpression:       return "StringConcatAssignExpression";
        case NodeType::MainBlock:       return "Main Programm Block";
        case NodeType::SequenceExpression:       return "Comma separated Sequence";
    }
    return "UnknownNodeType";
}


// base node -------------------------------------------------------------------
struct Expression;

enum NodeFlags {
    NodeFlag_Flow        = 0x01,
    NodeFlag_Expression  = 0x02,
    NodeFlag_Block       = 0x04
};

struct ASTNode {
    NodeType mNodeType = NodeType::BaseNode;
    // linenumber is set in Parser.
    uint32_t mLineNumber = 0;
    uint32_t mFlags = 0; //node flags

    virtual ~ASTNode() = default;

    virtual bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) {
        return false;
    }

    #ifdef DREIZEHN_DEBUG
    virtual void print(const std::string& prefix = "", bool isLast = true) const {
        printHeader(prefix, isLast);
        Tools::printf("\n");
    }

    protected:
    void printHeader(const std::string& prefix, bool isLast, const char* extraInfo = nullptr) const {
        Tools::printf("%s%s%s [L:%u]",
                      prefix.c_str(),
                      isLast ? "+-- " : "|-- ",
                      NodeTypeToString(mNodeType),
                      mLineNumber
        );
        if (extraInfo && extraInfo[0] != '\0') {
            Tools::printf(" (%s)", extraInfo);
        }
    }

    static std::string nextPrefix(const std::string& prefix, bool isLast) {
        return prefix + (isLast ? "    " : "|   ");
    }
    #endif

};

// base expression -------------------------------------------------------------
struct Expression : public ASTNode {
    Expression() {
        mNodeType  = NodeType::Expression;
        mFlags |= NodeFlag_Expression;
    }
    virtual Value evaluate(Environment& env) = 0;
    // fetch a Ptr to a value instead of a value
    virtual Value* evaluatePtr(Environment& env) {
        return nullptr;
    }

    // push a pointer to the stack!
    virtual bool compilePtr(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType);

    virtual bool compileAssignment(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType);

};


// FlowBaseStatement --------------------------------------------------------
struct FlowBaseStatement: public ASTNode {
    FlowBaseStatement() {
        mFlags |= NodeFlags::NodeFlag_Flow;
    }
    virtual FlowStatus execute(Environment& env) = 0;
};


// block statement --------------------------------------------------------------
struct BlockStatement : public FlowBaseStatement {
    std::vector<std::shared_ptr<ASTNode>> mBody;
    BlockStatement() {
        mNodeType = NodeType::BlockStatement;
        mFlags |= NodeFlag_Block;
    }
    FlowStatus execute(Environment& env) override;

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

    #ifdef DREIZEHN_DEBUG
    inline void print(const std::string& prefix = "", bool isLast = true) const override {
        printHeader(prefix, isLast);
        Tools::printf(" (%zu items)\n", mBody.size());

        std::string childPrefix = nextPrefix(prefix, isLast);
        for (size_t i = 0; i < mBody.size(); ++i) {
            if (mBody[i]) {
                mBody[i]->print(childPrefix, i == mBody.size() - 1);
            }
        }
    }
    #endif
};

struct MainBlock : public BlockStatement {
    MainBlock() {
        mNodeType  = NodeType::MainBlock;
    }
};

// constants -------------------------------------------------------------------
struct LiteralExpression : public Expression {
    TokenType mType;
    std::string mRawValue;

    bool  mEvaluated = false;
    Value mEvaluatedValue;

    LiteralExpression(TokenType t, std::string val)
        : mType(t), mRawValue(std::move(val)) {
            mNodeType  = NodeType::LiteralExpression;
        }

    Value evaluate(Environment& env) override;

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
};

// Values directly pushed in (ConstantsMap)-------------------------------------------------------------------
struct ValueExpression : public Expression {
    Value mValue;

    ValueExpression(const Value& value ) : mValue(value) {
        mNodeType  = NodeType::ValueExpression;
    }

    inline Value evaluate(Environment& env) override {
        return mValue;
    }
    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
};

// Variables -------------------------------------------------------------------

// // struct VariableExpression : public Expression {
// //
// //     // uint32_t mVariableNameSymbolId = 0;
// //
// //     size_t mVariableRegister = 0;
// //     bool mGlobalVariable = false;
// //
// //     uint32_t mCacheFrameID = 0;
// //     Value* mCacheValue = nullptr;
// //
// //     VariableExpression(size_t varRegister , bool isGlobal) : mVariableRegister(varRegister),mGlobalVariable(isGlobal)  {
// //         mNodeType  = NodeType::VariableExpression;
// //     }
// //     Value evaluate(Environment& env) override;
// //     Value* evaluatePtr(Environment& env) override;
// //
// //     bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
// //     bool compileAssignment(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
// //     bool compilePtr(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
// //
// //
// // };

struct LocalVariableExpression : public Expression {
    size_t mVariableRegister = 0;

    LocalVariableExpression(size_t varRegister ) : mVariableRegister(varRegister)  {
        mNodeType  = NodeType::LocalVariableExpression;
    }
    Value evaluate(Environment& env) override;
    Value* evaluatePtr(Environment& env) override;

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
    bool compileAssignment(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
    bool compilePtr(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
};

struct GlobalVariableExpression : public Expression {
    size_t mVariableRegister = 0;

    GlobalVariableExpression(size_t varRegister ) : mVariableRegister(varRegister) {
        mNodeType  = NodeType::GlobalVariableExpression;
    }
    Value evaluate(Environment& env) override;
    Value* evaluatePtr(Environment& env) override;

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
    bool compileAssignment(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
    bool compilePtr(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
};


// eferenceExpression  (&foo)----------------------------------------------------------
struct ReferenceExpression : public Expression {
     std::unique_ptr<Expression> mVarExpr;

    ReferenceExpression(std::unique_ptr<Expression> varExpr)
    : mVarExpr(std::move(varExpr)) {
        mNodeType  = NodeType::ReferenceExpression;
    }
    Value evaluate(Environment& env) override;
    Value* evaluatePtr(Environment& env) override;

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
    bool compilePtr(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
    bool compileAssignment(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};

// PointerExpression  (*fooptr)----------------------------------------------------------
struct PointerExpression : public Expression {
    std::unique_ptr<Expression> mVarExpr;

    Value* mCachedPtr = nullptr;

    PointerExpression(std::unique_ptr<Expression> varExpr)
    : mVarExpr(std::move(varExpr)) {
        mNodeType  = NodeType::PointerExpression;
    }
    Value evaluate(Environment& env) override;
    Value* evaluatePtr(Environment& env) override;
    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
    bool compilePtr(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
    bool compileAssignment(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};

// ArrayVariableExpression --------------------------------------------------------------
struct ArrayVariableExpression : public Expression {
    std::unique_ptr<Expression> mVarExpr; //left variable expression
    std::unique_ptr<Expression> mIndexExpr;

    ArrayVariableExpression(std::unique_ptr<Expression> varExpr, std::unique_ptr<Expression>  idxExpr) :
        mVarExpr(std::move(varExpr)),mIndexExpr(std::move(idxExpr)) {
        mNodeType  = NodeType::ArrayVariableExpression;
    }
    Value evaluate(Environment& env) override;
    Value* evaluatePtr(Environment& env) override;

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
    bool compilePtr(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
    bool compileAssignment(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};

// ObjectFieldExpression --------------------------------------------------------------
struct ObjectFieldExpression : public Expression {
    std::unique_ptr<Expression> mVarExpr; //left variable expression

    Value* mCachedFieldValue = nullptr;
    ValueObject* mCachedObject = nullptr;

    uint32_t mFieldSymbolId = 0;
    ObjectFieldExpression(std::unique_ptr<Expression> varExpr, uint32_t fieldId)
        : mVarExpr(std::move(varExpr)), mFieldSymbolId(fieldId)
    {
        mNodeType  = NodeType::ObjectFieldExpression;
    }
    Value evaluate(Environment& env) override;
    Value* evaluatePtr(Environment& env) override;

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
    bool compilePtr(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
    bool compileAssignment(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};
// function calls --------------------------------------------------------------
struct CallExpression : public Expression {
    uint32_t mFuncSymbolId = 0;
    std::vector<std::unique_ptr<Expression>> arguments;


    FunctionMap::CallBack* cbCache = nullptr;
    FunctionMap::ScriptFunction* sfCache = nullptr;


    CallExpression(uint32_t funcSymbolID, std::vector<std::unique_ptr<Expression>> args)
    : mFuncSymbolId(funcSymbolID), arguments(std::move(args)) {
        mNodeType  = NodeType::CallExpression;
    }

    Value evaluate(Environment& env) override;

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};
// function calls --------------------------------------------------------------
struct LambdaCallExpression : public Expression {
    std::unique_ptr<Expression> mCallerExpression;
    std::vector<std::unique_ptr<Expression>> arguments;


    // cache maybe later
    // FunctionMap::ScriptFunction* sfCache = nullptr;


    LambdaCallExpression(std::unique_ptr<Expression> callerExpressione, std::vector<std::unique_ptr<Expression>> args)
    : mCallerExpression(std::move(callerExpressione)), arguments(std::move(args)) {
        mNodeType  = NodeType::LambdaCallExpression;
    }

    Value evaluate(Environment& env) override;
    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};
// method/field on Pointer  calls --------------------------------------------------------------
struct TupleAssignStatement : public Expression {

    std::vector<std::unique_ptr<Expression>> mVarExprList;
    std::unique_ptr<Expression> mRhs; // Right-Hand Side

    TupleAssignStatement(std::vector<std::unique_ptr<Expression>> varExprList
        ,  std::unique_ptr<Expression> rightExpr)
        :mVarExprList(std::move(varExprList))
        ,mRhs(std::move(rightExpr))
    {
        mNodeType  = NodeType::TupleAssignStatement;
    }

    Value evaluate(Environment& env) override;
    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};



// method/field on Pointer  calls --------------------------------------------------------------
struct MethodExpression : public Expression {
    std::unique_ptr<Expression> mVarExpr; //left variable expression
    uint32_t mMethodNameSymbolId;

    std::vector<std::unique_ptr<Expression>> mArguments;

    MethodExpression(std::unique_ptr<Expression> varExpr, uint32_t methodNameSymId,
        std::vector<std::unique_ptr<Expression>> args)
        :mVarExpr(std::move(varExpr)), mMethodNameSymbolId(methodNameSymId), mArguments(std::move(args))
    {
        mNodeType  = NodeType::MethodExpression;
    }

    Value evaluate(Environment& env) override;
    Value* evaluatePtr(Environment& env) override;

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
    bool compilePtr(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
    bool compileAssignment(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};

// Assingment ------------------------------------------------------------------

// struct AssignStatement : public AssignBaseStatement {
struct AssignStatement : public Expression {
    std::unique_ptr<Expression> mVarExpr; //left variable expression
    std::unique_ptr<Expression> mRhs; // Right-Hand Side

    AssignStatement( std::unique_ptr<Expression> varExpr, std::unique_ptr<Expression> rightExpr)
    : mVarExpr(std::move(varExpr)), mRhs(std::move(rightExpr)) {
        mNodeType  = NodeType::AssignStatement;
    }

    Value evaluate(Environment& env) override;

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;


};
// Binary ----------------------------------------------------------------------
struct BinaryExpression : public Expression {

    std::unique_ptr<Expression> mLeft;
    TokenType mOp;
    std::unique_ptr<Expression> mRight;

    BinaryExpression(std::unique_ptr<Expression> l, TokenType o, std::unique_ptr<Expression> r)
    : mLeft(std::move(l)), mOp(o), mRight(std::move(r)) {
        mNodeType  = NodeType::BinaryExpression;
    }

    Value evaluate(Environment& env) override;

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};
struct BinaryAndOrExpression : public Expression {

    std::unique_ptr<Expression> mLeft;
    TokenType mOp;
    std::unique_ptr<Expression> mRight;

    BinaryAndOrExpression(std::unique_ptr<Expression> l, TokenType o, std::unique_ptr<Expression> r)
    : mLeft(std::move(l)), mOp(o), mRight(std::move(r)) {
        mNodeType  = NodeType::BinaryExpression;
    }

    Value evaluate(Environment& env) override;
    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};
// BinarySingleRightOpExpression  ----------------------------------------------
// used for Not
// struct BinarySingleRightOpExpression : public Expression {
//
//     TokenType mOp;
//     std::unique_ptr<Expression> mRight;
//
//     BinarySingleRightOpExpression( TokenType o, std::unique_ptr<Expression> r)
//     :  mOp(o), mRight(std::move(r)) {
//         mNodeType  = NodeType::BinaryExpression;
//     }
//
//     Value evaluate(Environment& env) override;
//     bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
//
// };
// BinaryOP --------------------------------------------------------------------
struct BinaryOpExpression : public Expression {
    std::unique_ptr<Expression> mLeft;
    TokenType mOp;
    std::unique_ptr<Expression> mRight;

    BinaryOpExpression(std::unique_ptr<Expression> l, TokenType o, std::unique_ptr<Expression> r)
    : mLeft(std::move(l)), mOp(o), mRight(std::move(r)) {
        mNodeType  = NodeType::BinaryOpExpression;
    }

    Value evaluate(Environment& env) override;
    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};
// BinaryInline ----------------------------------------------------------------------
struct BinaryInlineExpression : public Expression {
    std::unique_ptr<Expression> mExpr;
    TokenType mOp;
    bool mIsUnary;

    BinaryInlineExpression(std::unique_ptr<Expression> expr, TokenType o , bool isUnary)
    :  mExpr(std::move(expr)), mOp(o), mIsUnary(isUnary) {
        mNodeType  = NodeType::BinaryInlineExpression;
    }
    Value evaluate(Environment& env) override;
    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};

// AssingmentOP ------------------------------------------------------------------
struct AssignOPStatement : public Expression {
    std::unique_ptr<Expression> mVarExpr;
    TokenType mOp;
    std::unique_ptr<Expression> mRhs; // Right-Hand Side


    AssignOPStatement( std::unique_ptr<Expression> varExpr, TokenType op, std::unique_ptr<Expression> rightExpr)
    : mVarExpr(std::move(varExpr)), mOp(op),mRhs(std::move(rightExpr)) {
        mNodeType  = NodeType::AssignOPStatement;
    }

     Value evaluate(Environment& env) override;
     bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};
// BitAssignOPStatement ------------------------------------------------------------------
// also modulo inside - i added this here because for these type i did not want the stuff
// to compile different types like i did in AssignOPStatement
struct BitAssignOPStatement : public Expression {
    std::unique_ptr<Expression> mVarExpr;
    TokenType mOp;
    std::unique_ptr<Expression> mRhs; // Right-Hand Side


    BitAssignOPStatement( std::unique_ptr<Expression> varExpr, TokenType op, std::unique_ptr<Expression> rightExpr)
    : mVarExpr(std::move(varExpr)), mOp(op),mRhs(std::move(rightExpr)) {
        mNodeType  = NodeType::BitAssignOPStatement;
    }

    Value evaluate(Environment& env) override;
    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};
// short if => ? : ---------------------------------------------------------------
struct TernaryExpression : public Expression {
    std::unique_ptr<Expression> mCondition;
    std::unique_ptr<Expression> mTrueBranch;
    std::unique_ptr<Expression> mFalseBranch;

    TernaryExpression(
        std::unique_ptr<Expression> cond,
        std::unique_ptr<Expression> trueBranch,
        std::unique_ptr<Expression> falseBranch
    ) : mCondition(std::move(cond)),
    mTrueBranch(std::move(trueBranch)),
    mFalseBranch(std::move(falseBranch))
    {
        mNodeType = NodeType::TernaryExpression;
    }

    inline Value evaluate(Environment& env) override {
        if (!mCondition || !mTrueBranch || ! mFalseBranch) return Value(0);
        auto condVal = mCondition->evaluate(env);
        if (condVal.getBool() ) {
            return mTrueBranch->evaluate(env);
        } else {
            return mFalseBranch->evaluate(env);
        }
    }

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};
// UnaryExpression -----------------------------------------------------------
struct UnaryExpression : public Expression {
    TokenType mUnaryOp;
    std::unique_ptr<Expression> mExpr;

    UnaryExpression( std::unique_ptr<Expression> expr, const TokenType op) : mExpr(std::move(expr)), mUnaryOp(op) { }

    Value evaluate(Environment& env) override;

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};

// If -------------------------------------------------------------------------
struct IfStatement : public BlockStatement {
    std::unique_ptr<Expression> mCondition;
    // NOTE: body is defined in BlockStatement

    std::shared_ptr<BlockStatement> mElseBranch = nullptr;

    IfStatement(std::unique_ptr<Expression> cond) : mCondition(std::move(cond)) {
        mNodeType  = NodeType::IfStatement;
    }

    FlowStatus execute(Environment& env) override;

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;


};
struct ElseMarkerNode: public ASTNode {
    ElseMarkerNode() {
        mNodeType = NodeType::ElseMarkerNode;
    }
};
struct ElIfStatement: public IfStatement {
    ElIfStatement(std::unique_ptr<Expression> cond): IfStatement(std::move(cond)) {
        mNodeType = NodeType::ElIfStatement;
    }

};
// function --------------------------------------------------------------------------
struct FunctionDefineStartNode : public BlockStatement {
    uint32_t mFnNameSymbolId;
    FunctionDefineStartNode(uint32_t symId) : mFnNameSymbolId(symId) {
        mNodeType  = NodeType::FunctionDefineStartNode;
    }

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
};
// fn --------------------------------------------------------------------------
struct FnLambdaDefineStartNode : public BlockStatement {
    uint32_t mFnNameSymbolId;
    FnLambdaDefineStartNode(uint32_t symId) : mFnNameSymbolId(symId)
    {
        mNodeType  = NodeType::FnLambdaDefineStartNode;
    }
};

struct FnLambdaExpression : public Expression {
    uint32_t mFnNameSymbolId;
    bool mMultiLine = false;
    FnLambdaExpression(uint32_t symId, bool multiline)
        : mFnNameSymbolId(symId), mMultiLine(multiline)
    {
        mNodeType  = NodeType::FnLambdaExpression;
    }
    Value evaluate(Environment& env) override;
    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
};

// end -------------------------------------------------------------------------
struct FunctionDefineEndNode : public ASTNode {
   FunctionDefineEndNode() {
        mNodeType  = NodeType::EndNode;
  }
};
// for -------------------------------------------------------------------------
struct ForStatement : public BlockStatement {
    // uint32_t mIteratorVarNameSymbolId = 0;
    size_t mIteratorRegister = 0;
    std::unique_ptr<Expression> mStartExpr;
    std::unique_ptr<Expression> mEndExpr;

    std::unique_ptr<Expression> mStepExpr;


    ForStatement(size_t varRegister, std::unique_ptr<Expression> start,
                    std::unique_ptr<Expression> end,
                    std::unique_ptr<Expression> step)
    : mIteratorRegister(varRegister)
    , mStartExpr(std::move(start))
    , mEndExpr(std::move(end))
    , mStepExpr(std::move(step))
    {
            mNodeType  = NodeType::ForStatement;
    }

    FlowStatus execute(Environment& env) override;

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};
// forRange -------------------------------------------------------------------------
struct ForRangeStatement : public BlockStatement {
    // uint32_t mIteratorVarNameSymbolId = 0;
    size_t mIteratorRegister = 0;
    std::unique_ptr<Expression> mCountExpr;

    ForRangeStatement(size_t varRegister, std::unique_ptr<Expression> count)
    : mIteratorRegister(varRegister), mCountExpr(std::move(count)) {
        mNodeType  = NodeType::RangeStatement;
    }

    FlowStatus execute(Environment& env) override;

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};

// forEach -------------------------------------------------------------------------
struct ForEachStatement : public BlockStatement {
    // uint32_t mIteratorVarNameSymbolId = 0;
    size_t mIteratorRegister = 0;
    std::unique_ptr<Expression> mVarExpr;

    ForEachStatement(size_t varRegister, std::unique_ptr<Expression> varExpr)
    : mIteratorRegister(varRegister), mVarExpr(std::move(varExpr)) {
        mNodeType  = NodeType::ForEachStatement;
    }

    FlowStatus execute(Environment& env) override;

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};

// break -------------------------------------------------------------------------
struct BreakStatement : public FlowBaseStatement {
    BreakStatement() {
        mNodeType  = NodeType::BreakStatement;
    }
    inline FlowStatus execute(Environment& env) override {
        return FlowStatus (FlowSignal::Break);
    };
    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};
// continue  -------------------------------------------------------------------------
struct ContinueStatement : public FlowBaseStatement {
    ContinueStatement() {
        mNodeType  = NodeType::ContinueStatement;
    }
    inline FlowStatus execute(Environment& env) override {
        return FlowStatus (FlowSignal::Continue);
    };
    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};
// return -------------------------------------------------------------------------
struct ReturnStatement : public FlowBaseStatement {
    std::unique_ptr<Expression> mExpression;
    ReturnStatement(std::unique_ptr<Expression> expr) : mExpression(std::move(expr)) {
        mNodeType  = NodeType::ReturnStatement;
    }
    FlowStatus execute(Environment& env) override;
    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};
// While -------------------------------------------------------------------------
struct WhileStatement : public BlockStatement {
    std::unique_ptr<Expression> mCondition;
    WhileStatement(std::unique_ptr<Expression> cond) : mCondition(std::move(cond)) {
        mNodeType  = NodeType::WhileStatement;
    }
    FlowStatus execute(Environment& env) override;
    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};

// Include -------------------------------------------------------------------------
struct IncludeStatement : public FlowBaseStatement {
    std::shared_ptr<BlockStatement> mBody;
     std::unique_ptr<Expression> mNoExecCondition;

    IncludeStatement(std::shared_ptr<BlockStatement> b, std::unique_ptr<Expression> cond)
        : mBody(std::move(b)), mNoExecCondition(std::move(cond))
    {
        mNodeType = NodeType::IncludeStatement;
    }

    FlowStatus execute(Environment& env) override;

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};
// lists {} --------------------------------------------------------------
struct ListExpression : public Expression {
    std::vector<std::unique_ptr<Expression>> mArguments;
    bool mAllKeyValue = false;

    ListExpression( std::vector<std::unique_ptr<Expression>> args, bool allKeyValue)
    :  mArguments(std::move(args)), mAllKeyValue(allKeyValue) {
        mNodeType  = NodeType::ListExpression;
    }

    Value evaluate(Environment& env) override;

    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;

};

// KeyValueExpression ----------------------------------------------------------------------
struct KeyValueExpression : public Expression {
    std::unique_ptr<Expression> mKeyExpr;
    std::unique_ptr<Expression> mValueExpr;

    KeyValueExpression(std::unique_ptr<Expression> key, std::unique_ptr<Expression> value)
    :  mKeyExpr(std::move(key)), mValueExpr(std::move(value)) {
        mNodeType  = NodeType::KeyValueExpression;
    }
    Value evaluate(Environment& env) override;
    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;


};
// StringConcatExpression ----------------------------------------------------------------------
struct StringConcatExpression : public Expression {
    std::unique_ptr<Expression> mLeft;
    std::unique_ptr<Expression> mRight;

    StringConcatExpression(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)
    :  mLeft(std::move(left)), mRight(std::move(right)) {
        mNodeType  = NodeType::StringConcatExpression;
    }
    Value evaluate(Environment& env) override;
    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
};

struct StringConcatAssignExpression : public Expression {
    std::unique_ptr<Expression> mLeft;
    std::unique_ptr<Expression> mRight;

    StringConcatAssignExpression(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)
    :  mLeft(std::move(left)), mRight(std::move(right)) {
        mNodeType  = NodeType::StringConcatAssignExpression;
    }
    Value evaluate(Environment& env) override;
    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
};
// SequenceExpression  ----------------------------------------------------------------------
struct SequenceExpression : public Expression {
    std::unique_ptr<Expression> mLeft;
    std::unique_ptr<Expression> mRight;

    SequenceExpression(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)
    :  mLeft(std::move(left)), mRight(std::move(right)) {
        mNodeType  = NodeType::SequenceExpression;
    }
    Value evaluate(Environment& env) override;
    bool compile(Environment& env, BytecodeChunk& chunk, CompilerScope& scope, ValueType requestType) override;
};

// -----------------------------------------------------------------------------------------------------
// FastPath
// -----------------------------------------------------------------------------------------------------
// less is more!
inline Value evaluateFastPath(Expression* node, Environment& env) {
    if (!node) [[unlikely]] return NumberNullValue;
    return node->evaluate(env);
    // // switch (node->mNodeType) {
    // //     case NodeType::LocalVariableExpression: return static_cast<LocalVariableExpression*>(node)->evaluate(env);
    // //     case NodeType::GlobalVariableExpression: return static_cast<GlobalVariableExpression*>(node)->evaluate(env);
    // //     case NodeType::LiteralExpression: return static_cast<LiteralExpression*>(node)->evaluate(env);
    // //     // case NodeType::ObjectFieldExpression: return static_cast<ObjectFieldExpression*>(node)->evaluate(env);
    // //     // case NodeType::ArrayVariableExpression: return static_cast<ArrayVariableExpression*>(node)->evaluate(env);
    // //     // case NodeType::CallExpression: return static_cast<CallExpression*>(node)->evaluate(env);
    // //     // case NodeType::MethodExpression: return static_cast<MethodExpression*>(node)->evaluate(env);
    // //     default: return node->evaluate(env);
    // // }
    // // return NumberNullValue;
}

// inline Value* evaluatePtrFastPath(Expression* node, Environment& env) {
//     if (!node) [[unlikely]] return nullptr;
//     switch (node->mNodeType) {
//         case NodeType::VariableExpression: return static_cast<VariableExpression*>(node)->evaluatePtr(env);
//         case NodeType::ObjectFieldExpression: return static_cast<ObjectFieldExpression*>(node)->evaluatePtr(env);
//         case NodeType::ArrayVariableExpression: return static_cast<ArrayVariableExpression*>(node)->evaluatePtr(env);
//         case NodeType::MethodExpression: return static_cast<MethodExpression*>(node)->evaluatePtr(env);
//         default: return node->evaluatePtr(env);
//     }
//     return nullptr;
// }

} //namespace
