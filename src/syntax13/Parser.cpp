//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Parser: Pratt (top-down operator precedence parser /Precedence Climbing Parser)
//-----------------------------------------------------------------------------
#include "Parser.h"
#include "core/FunctionMap.h"
#include "core/VariableFrame.h"
#include <ScriptLoader.h>
#include <Environment.h>

namespace DreiZehn {


    constexpr int PRECEDENCE_UNARY  = 85; //95;
    constexpr int PRECEDENCE_ASSIGN = 2;

    // ----------------------------------------------------------------------------
    //                  ------ ParserFrame ------
    // ----------------------------------------------------------------------------
    int64_t ParserFrame::findLocalVar(uint32_t symId) const {
        if (!mEnvPtr) {
            Tools::errorf("parserFrame enviroment not set! exit here\n");
            exit(1);
        }
        if (!blockInFunction()) {
            return mEnvPtr->getLocalsRootRegister(symId);
        }
        auto it = std::find(mLocalVariables.back().mVariables.begin()
            , mLocalVariables.back().mVariables.end()
            , symId);
        if (it != mLocalVariables.back().mVariables.end()) {
            return static_cast<int64_t>(std::distance(mLocalVariables.back().mVariables.begin(), it));
        }
        return -1;
    }


    U32 ParserFrame::insertLocalVar(uint32_t symId) {
        if (!mEnvPtr) {
            Tools::errorf("parserFrame enviroment not set! exit here\n");
            exit(1);
        }


        //NOTE if not mBlockInFunction push into base locals
        //      make sure we have space left so the core has it's own space
        //      like 512 or 1024 so console can access them .. :) it also
        //      need a lookup then

        if (!blockInFunction()) {
            return static_cast<U32>(mEnvPtr->reserveRootLocal(symId));
        }

        S64 foundIndex = findLocalVar(symId);
        if (foundIndex >= 0) {
            return static_cast<U32>(foundIndex);
        }


        mLocalVariables.back().mVariables.push_back(symId);
        #ifdef DREIZEHN_DEBUG
        // Tools::printf(" ** INSERT:VAR %s [REG:%d] {block:%d}\n",
        //               SymbolTable::getName(symId).c_str(),
        //               mLocalVariables.back().size() - 1,
        //               mBlockInFunction);
        #endif
        return static_cast<U32>(mLocalVariables.back().mVariables.size() - 1);
    }

    S32 ParserFrame::guessGlobalVar(Environment& env, uint32_t symId) {
        bool foundAGlobal = env.getGlobalRegister(symId) >= 0;
        bool foundLocalVar = findLocalVar(symId) >= 0;
        #ifdef DREIZEHN_DEBUG
        // Tools::printf(" ** CHECK::VAR %s check Global:%d Local:%d {block:%d}\n",
        //               SymbolTable::getName(symId).c_str(), foundAGlobal,foundLocalVar,
        //               mBlockInFunction);
        #endif
        if (!foundAGlobal && !foundLocalVar) return -1;

        if (!blockInFunction()) return (S32)foundAGlobal;
        if (!foundLocalVar && foundAGlobal) return 1;
        return 0;
    }

    void ParserFrame::startFunc(uint32_t funcSymId) {
        #ifdef DREIZEHN_DEBUG
        // Tools::printf("StartFunc %s ......\n", SymbolTable::getName(funcSymId).c_str());
        #endif
        mLocalVariables.push_back({});
    }
    // -------
    bool ParserFrame::blockInFunction() const {
        return mLocalVariables.size() > 1;
    }
    // -------
    void ParserFrame::endFunc(uint32_t funcSymId) {
        #ifdef DREIZEHN_DEBUG
        // Tools::printf("..... EndFunc %s {block:%d} variables: %zu \n"
        //     , SymbolTable::getName(funcSymId).c_str(), mBlockInFunction, mLocalVariables.back().size());
        #endif
        FunctionMap::RegisteredScriptFunctions[funcSymId].localVarCount = mLocalVariables.back().mVariables.size();

        mLocalVariables.pop_back();
        // mBlockInFunction = false;
        // mBlockInFunction = mLocalVariables.size() > 1;
    }

    bool Parser::checkCommaContinue() {
        if (peek().mType == TokenType::Comma) {
            advance();
            return true;
        }
        return false;
    }
    bool Parser::checkSpacelessParenStart() {
        if (peek().mType == TokenType::LParen && !peek().mLeadingSpace) {
            advance();
            return true;
        }
        return false;
    }
    bool Parser::checkSpacelessParenEndError(const bool hadStart)  {
        if (hadStart) {
            if (peek().mType == TokenType::RParen) {
                advance();
                return false;
            } else {
                return true;
            }
        }
        return false;
    }


    // ----------------------------------------------------------------------------
    // -------------------------------------------------------------------------
    // for error message:
    std::string Parser::getLine(int byLine) {
        if (byLine < 1) byLine = (int)lineNumber;
        if (byLine == 0 || !mCurrentCodeStream) {
            return "";
        }
        mCurrentCodeStream->clear();
        mCurrentCodeStream->seekg(0, std::ios::beg);

        for (std::size_t currentLine = 1; currentLine < byLine; ++currentLine) {
            mCurrentCodeStream->ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            if (!mCurrentCodeStream) {
                return "";
            }
        }
        std::string line;
        if (std::getline(*mCurrentCodeStream, line)) {
            return line;
        }
        return "";
    }

    void Parser::PrintParseError(const std::string& message
    , const std::string& p1 ,const std::string& p2 ,const std::string& p3 ) {
        Tools::errorf("[Parser LINE:%d]: %s %s %s %s\n  ==> %s\n",lineNumber
            , message.c_str(),p1.c_str(),p2.c_str(),p3.c_str()
            , getLine().c_str());
        PacMan(); // WE got an error in a line let him eat all current tokens!
    }
    void Parser::PrintParseWarning(const std::string& message
    , const std::string& p1 ,const std::string& p2 ,const std::string& p3 ) {
        Tools::warnf("[Parser LINE:%d]: %s %s %s %s\n==>%s\n",lineNumber
        , message.c_str(),p1.c_str(),p2.c_str(),p3.c_str()
        , getLine().c_str());
    }
    void Parser::PrintParseInfo(const std::string& message
    , const std::string& p1 ,const std::string& p2 ,const std::string& p3 ) {
        Tools::infof("[Parser-INFO LINE:%d]: %s %s %s %s\n==>%s\n",lineNumber
            , message.c_str(),p1.c_str(),p2.c_str(),p3.c_str()
            , getLine().c_str());
    }

    // ----------------------------------------------------------------------------
    //    --- getPrecedence ---
    // ----------------------------------------------------------------------------
    int Parser::getPrecedence(TokenType type) {
        if (isInlineMathType(type)) return 100;

        if (type == TokenType::Minus
            || type == TokenType::Not
            || type == TokenType::Tilde) return PRECEDENCE_UNARY;

        if (type == TokenType::Mul || type == TokenType::Div ||
            type == TokenType::Modulo ) return 90;
        if (type == TokenType::Plus ) return 80;
        if (type == TokenType::SHL || type == TokenType::SHR) return 70;

        if (type == TokenType::Less || type == TokenType::Greater ||
            type == TokenType::LowerEqual || type == TokenType::GreaterEqual) return 60;

        if (type == TokenType::Equal || type == TokenType::NotEqual) return 50;

        if (type == TokenType::BitAnd) return 40;
        if (type == TokenType::BitXOr) return 30;
        if (type == TokenType::BitOr)  return 20;

        if (type == TokenType::And || type == TokenType::Or) return 10;

        if (type == TokenType::Assign) return PRECEDENCE_ASSIGN;
        if (isMathAssignOperatorType(type)) return PRECEDENCE_ASSIGN;
        if (isBitAssignOperatorType(type)) return PRECEDENCE_ASSIGN;

        if (type == TokenType::Question) return 5;
        if (type == TokenType::EqualGreater) return PRECEDENCE_ASSIGN;
        if (type == TokenType::DotDot) return 80; //same as Plus
        if (type == TokenType::DotAssign) return PRECEDENCE_ASSIGN;

        if (type == TokenType::Comma) return 1;

        return -1;
    }

    // ----------------------------------------------------------------------------
    //    --- parsePostFix ---
    // ----------------------------------------------------------------------------
     std::unique_ptr<Expression> Parser::parsePostFix(std::unique_ptr<Expression> currentExpression) {
         // std::unique_ptr<Expression> currentExpression = nullptr;
         while (true) {
             if (peek().mType  == TokenType::Dot && peekNext().mType == TokenType::Identifier ) {
                 advance(); // eat DOT
                 Token fieldToken = advance();
                 uint32_t fieldSymbolId = SymbolTable::insert(fieldToken.mValue);
                 currentExpression = std::make_unique<ObjectFieldExpression>(std::move(currentExpression), fieldSymbolId);
                 currentExpression->mLineNumber = lineNumber;
             }
             else  if (peek().mType  == TokenType::Arrow && peekNext().mType == TokenType::Identifier ) {
                 advance(); // eat ->
                 Token methodToken = advance();
                 uint32_t methodSymbolId = SymbolTable::insert(methodToken.mValue);

                 std::vector<std::unique_ptr<Expression>> args;
                 bool hadParen = checkSpacelessParenStart();
                 while (isContinueToken(peek())) {
                     size_t lastPos = mPos;

                     auto arg = parseMath(PRECEDENCE_ASSIGN);
                     if (arg) {
                         args.push_back(std::move(arg));
                         args.back()->mLineNumber = lineNumber;
                     }
                     if (checkCommaContinue()) continue;

                     if (lastPos == mPos) {
                         PrintParseError("In method call:");
                         return nullptr;
                         // break;
                     }
                 }
                 if (checkSpacelessParenEndError(hadParen)) {
                     PrintParseError("Missing closing bracket in Method call");
                     return nullptr;
                 }
                 currentExpression = std::make_unique<MethodExpression>(std::move(currentExpression), methodSymbolId, std::move(args));
             }
             else if (peek().mType == TokenType::Dot) {
                 PrintParseError("Field expected after  '.'");
                 advance();
                 return nullptr;
                 // break;
             }
             else if (peek().mType == TokenType::Arrow) {
                 PrintParseError("Method expected after '->'");
                 advance(); // eat '->'
                 return nullptr;
                 // break;
             }
             else if (!peek().mLeadingSpace && peek().mType == TokenType::LSquare) {
                 advance(); // eat '['
                 std::unique_ptr<Expression> indexExpr = parseMath();

                 if (peek().mType != TokenType::RSquare) {
                     PrintParseError("expected ']' after array index!");
                     return nullptr;
                     // break;
                 }
                 advance(); // eat ']'
                 currentExpression = std::make_unique<ArrayVariableExpression>(
                     std::move(currentExpression), std::move(indexExpr));

             }
             // Lambda call
             else if (peek().mType == TokenType::LParen && peek().mLeadingSpace == false) {
                 advance(); // eat '()'
                 std::vector<std::unique_ptr<Expression>> args;
                 while (isContinueToken(peek())) {
                     size_t lastPos = mPos;

                     auto arg = parseMath(PRECEDENCE_ASSIGN);
                     if (arg) {
                         args.push_back(std::move(arg));
                         args.back()->mLineNumber = lineNumber;
                     }
                     if (checkCommaContinue()) continue;
                     // else  break; //mandatory when paran ?

                     if (lastPos == mPos) {
                         PrintParseError("In lambda call:");
                         return nullptr;
                     }
                 }

                 if (peek().mType != TokenType::RParen) {
                     PrintParseError("expected ')' after lambda call parameters!");
                     return nullptr;
                 }
                 advance(); // eat ')'
                 currentExpression = std::make_unique<LambdaCallExpression>(
                     std::move(currentExpression), std::move(args));

             }
             else {
                 break;
             }
         } // while true

        return currentExpression;
     }
    // ----------------------------------------------------------------------------
    //      --- parseIdentifier ---
    // ----------------------------------------------------------------------------
    std::unique_ptr<Expression> Parser::parseIdentifier() {
        std::unique_ptr<Expression> currentExpression = nullptr;
        Token nameToken = advance();
        uint32_t nameTokenSymbolId = SymbolTable::insert( nameToken.mValue);
        Value* constansPointer = FunctionMap::getConstants(nameTokenSymbolId);
        if (constansPointer != nullptr) {
            return std::make_unique<ValueExpression>((*constansPointer));
        } else
            if (FunctionMap::IsFunction(nameTokenSymbolId)) {
                std::vector<std::unique_ptr<Expression>> args;
                bool hadParen = checkSpacelessParenStart();
                while (isContinueToken(peek())) {
                    size_t lastPos = mPos;

                    auto arg = parseMath(PRECEDENCE_ASSIGN);
                    if (arg) {
                        args.push_back(std::move(arg));
                        args.back()->mLineNumber = lineNumber;
                    }
                    if (checkCommaContinue()) continue;
                    // else if (hadParen) break; //mandatory when paran ?

                    if (lastPos == mPos) {
                        PrintParseError("In function call:");
                        // break;
                        return nullptr;
                    }
                }
                if (checkSpacelessParenEndError(hadParen)) {
                    PrintParseError("Missing closing bracket in function call");
                    return nullptr;
                }
                return std::make_unique<CallExpression>(nameTokenSymbolId, std::move(args));
            } else {
                bool isGlobal = peekOffset(-2).mType == TokenType::Global;
                if (!isGlobal) {
                    S32 globalRes = parserFrame.guessGlobalVar(*mEnvPtr,nameTokenSymbolId);
                    if (globalRes < 0
                        && peekOffset(0).mType != TokenType::Assign
                        && mAssignActiveCounter <= 0 //used for tuple assign at the moment
                    ) {
                        // // should stop! PrintParseWarning("Unknown Identifier :", nameToken.mValue);
                        // else we have a problem !
                        PrintParseError("Unknown Identifier :", nameToken.mValue);
                        return nullptr;
                    }
                    isGlobal = globalRes > 0;
                }

                size_t varRegister = 0;
                if (isGlobal) {
                    varRegister = mEnvPtr->reserveGlobal(nameTokenSymbolId);
                } else {
                    varRegister = parserFrame.insertLocalVar(nameTokenSymbolId);
                }

                #ifdef DREIZEHN_DEBUG
                // if (!isGlobal) Tools::printf("[PARSER] ADD LOCAL %s  [REG:%2u}\n",nameToken.mValue.c_str(), varRegister );
                #endif
                if (isGlobal) {
                    currentExpression = std::make_unique<GlobalVariableExpression>(varRegister);
                } else {
                    currentExpression = std::make_unique<LocalVariableExpression>(varRegister);
                }
                // currentExpression = std::make_unique<VariableExpression>(varRegister, isGlobal);
            }

            return currentExpression;

    }
    // ----------------------------------------------------------------------------
    //  --- parsePrimary ---
    // ----------------------------------------------------------------------------
    std::unique_ptr< DreiZehn::Expression > Parser::parseFn() {
        advance(); //eat fn


        if (!checkSpacelessParenStart()) {
            PrintParseError("Paren required after fn\n");
            return nullptr;
        }

        sLambdaCounter++;
        std::string funcName = std::string( "___l_a_m_b_d_a_" + std::to_string(sLambdaCounter) + "___");
        // Tools::printf("lamda fake function name: %s\n", funcName.c_str());
        uint32_t funcNameSymbolId = SymbolTable::insert(funcName);
        parserFrame.startFunc(funcNameSymbolId);
        std::vector<std::string> params;

        while (peek().mType == TokenType::Identifier) {
            std::string varName = advance().mValue;
            parserFrame.insertLocalVar(SymbolTable::insert(varName));
            params.push_back(varName);
            if (checkCommaContinue()) continue;
        }
        if (checkSpacelessParenEndError(true)) {
            PrintParseError("Missing closing bracket in Function definition");
            return nullptr;
        }

        // this does not use my nice "show" where a block started
        FunctionMap::RegisteredScriptFunctions[funcNameSymbolId] = { params, {},0,0 };

        // => 1 math expression as return!
        if (peek().mType == TokenType::EqualGreater) {
            advance();
            auto rhs = parseMath(PRECEDENCE_ASSIGN);
            if (!rhs) {
                PrintParseError("fn lambda failed to parse single statement after '=>'");
                return nullptr;
            }
            auto stmt = std::make_unique<ReturnStatement>(std::move(rhs));
            FunctionMap::RegisteredScriptFunctions[funcNameSymbolId].body.push_back(std::move(stmt));

            parserFrame.endFunc(funcNameSymbolId);
            return std::make_unique<FnLambdaExpression>(funcNameSymbolId, false);

        } else {
             parserFrame.mBlockOpenTypes.push_back(TokenType::Fn);

             // auto lamdaStmt = std::make_unique<FnLambdaDefineStartNode>(funcNameSymbolId);
             // lamdaStmt->mLineNumber = lineNumber;
             // statements.push_back(std::move(lamdaStmt));


            return std::make_unique<FnLambdaExpression>(funcNameSymbolId, true);


            // // multiple statements with end:
            // size_t openPeek = parserFrame.mBlockOpenTypes.size();
            // parserFrame.mBlockOpenTypes.push_back(TokenType::Fn);
            // //FIXME endless loop protection!
            // while (peek().mType != TokenType::EOFToken ) {
            //     PrintParseInfo("parse line:", "token:", tokenTypeToString(peek().mType));
            //     auto stmt = parseStatement();
            //     if (stmt) {
            //         stmt->mLineNumber = lineNumber;
            //         FunctionMap::RegisteredScriptFunctions[funcNameSymbolId].body.push_back(std::move(stmt));
            //     } else {
            //     PrintParseInfo("NO STATEMENT!!", "token:", tokenTypeToString(peek().mType));
            //         // PrintParseError("fn lambda failed to parse statement");
            //         // return nullptr;
            //     }
            //     if (!processBlocks()) return nullptr;
            //     if (openPeek == parserFrame.mBlockOpenTypes.size()  ){
            //         break;
            //     }
            // }
            //
            // // if (peek().mType != TokenType::End) {
            // //     PrintParseError("fn lambda missing end");
            // //     return nullptr;
            // // }
            // // advance(); //end
            // parserFrame.endFunc(funcNameSymbolId);
            // return std::make_unique<FnLambdaExpression>(funcNameSymbolId, true);
        }

        return nullptr;
    }

    // ----------------------------------------------------------------------------
    //  --- LookAhead ---
    // ----------------------------------------------------------------------------
    bool Parser::LookAhead(TokenType tokOpen, TokenType tokClose, TokenType tokExpected) {
        int open = 0;
        int iter = 0;
        if (peekOffset(iter).mType == tokOpen) open++;
        else return false;
        TokenType cur;
        while (true)
        {
            iter++;
            cur = peekOffset(iter).mType;
            if (cur == TokenType::EOFToken) return false;
            if (cur == TokenType::EOLToken) return false;
            if (cur == tokOpen) { open++; continue;};
            if (cur == tokClose) {
                open--;
                if (open == 0) {
                    if (peekOffset(iter + 1 ).mType == tokExpected) return true;
                    else return false;
                }
            };
        }
        return false;
    }

    void Parser::PacMan() {
        while (peek().mType != TokenType::EOLToken && peek().mType != TokenType::EOFToken) advance();
    }

    // ----------------------------------------------------------------------------
    //  --- parseTupleAssign  / parseArrayConstructor ---
    // ----------------------------------------------------------------------------
    std::unique_ptr<Expression> Parser::parseTupleAssign(TokenType tokOpen, TokenType tokClose)
    {
        AssignGuard ag(this);

        advance();//open
        std::vector<std::unique_ptr<Expression>> args;

        while(peek().mType == TokenType::Identifier) {
            std::unique_ptr<Expression> expr = parsePostFix(parseIdentifier());
            if (!expr) {
                PrintParseError("In Tuple Assign invalid parameter!");
                return nullptr;
            }
            args.push_back(std::move(expr));
            args.back()->mLineNumber = lineNumber;
            if (checkCommaContinue()) continue;
        }

        if (args.empty()) {
            PrintParseError("In Tuple Assign missing variables.");
            return nullptr;
        }

        if (peek().mType != tokClose) {
            PrintParseError("In Tuple Assign missing closing bracket or invalid variables:", tokenTypeToString(tokClose));
            return nullptr;
        }
        advance(); //tokClose


        // double check Assign
        if (peek().mType != TokenType::Assign) {
            PrintParseError("Assign expected after Tuple Expression");
            return nullptr;
        }
        advance(); //"="

        auto rhs = parseMath(PRECEDENCE_ASSIGN);
        if (!rhs) {
            PrintParseError("Tuple Assignment but no Assign Expression!");
            return nullptr;
        }
        return std::make_unique<TupleAssignStatement>(
            std::move(args), std::move(rhs)
        );
    }
    // -----------------------------
    std::unique_ptr<Expression> Parser::parseArrayConstructor(TokenType tokOpen, TokenType tokClose)
    {

        if (LookAhead(tokOpen, tokClose, TokenType::Assign)) {
            #ifdef DREIZEHN_DEBUG
            // PrintParseInfo("Array Constructor isTupleAssign!");
            #endif
            return parseTupleAssign(tokOpen, tokClose);
        }

        advance();
        std::vector<std::unique_ptr<Expression>> args;
        while (isContinueToken(peek())) {
            size_t lastPos = mPos;
            std::unique_ptr<Expression> expr = parseMath(PRECEDENCE_ASSIGN);
            if (!expr.get()) {
                PrintParseWarning("In Array Constructor: Invalid Expression.");
                advance();
                continue;
            }
            args.push_back(std::move(expr));
            args.back()->mLineNumber = lineNumber;
            if (checkCommaContinue()) continue;

            if (lastPos == mPos) {
                PrintParseError("In Array Constructor - stuck!:");
                // break;
                return nullptr;
            }
        }
        if (peek().mType == tokClose ) {
            advance();
            bool allKeyValue = args.size() > 0;
            for(auto& arg: args) {
                if (arg->mNodeType != NodeType::KeyValueExpression) {
                    allKeyValue = false;
                    break;
                }
            }

            // return std::make_unique<ListExpression>(std::move(args), allKeyValue);
            return parsePostFix(std::make_unique<ListExpression>(std::move(args), allKeyValue));
        } else {
            PrintParseError("In Array Constructor missing closing bracket:", tokenTypeToString(tokClose));
            return nullptr;
        }
        return nullptr;
    }
    // ----------------------------------------------------------------------------
    //  --- parsePrimary ---
    // ----------------------------------------------------------------------------
    std::unique_ptr< Expression > Parser::parsePrimary() {
        Token t = peek();
        TokenType curType = peek().mType;


        switch (curType) {
            // ~~~~~ Fn Lambda ~~~~~
            case TokenType::Fn:
               return  parseFn();

            // ~~~~ LineBreak ~~~~
            case TokenType::EOLToken:
                lineNumber++;
            case TokenType::Semicolon: {
                advance();
                break;
            }
            // ~~~~ UnaryExpression Minus ~~~~
            case TokenType::Minus: {
                advance(); // eat '-'
                auto expr = parseMath(PRECEDENCE_UNARY);
                return std::make_unique<UnaryExpression>(std::move(expr), TokenType::Minus);
                break;
            }
            // ~~~~ UnaryExpression Tilde ~~~~
            case TokenType::Tilde: {
                advance(); // eat '-'
                auto expr = parseMath(PRECEDENCE_UNARY);
                return std::make_unique<UnaryExpression>(std::move(expr), TokenType::Tilde);
                break;
            }
            // ~~~~ LParen ~~~~~~
            case TokenType::LParen: {
                advance();
                auto expr = parseMath();
                if (peek().mType == TokenType::RParen) {
                    advance(); //  ')'
                } else {
                    PrintParseError("Error: Missing closing bracket (parsePrimary)");
                    return nullptr;
                }
                return expr;
            }

            case TokenType::LSquare: {
                return parseArrayConstructor(TokenType::LSquare, TokenType::RSquare);
            }
            case TokenType::LCurly: {
                return parseArrayConstructor(TokenType::LCurly, TokenType::RCurly);
            }

            case TokenType::Not: {
                advance(); //eat Not
                auto expr = parseMath(PRECEDENCE_UNARY);
                return std::make_unique<UnaryExpression>(std::move(expr), TokenType::Not);
            }
            case TokenType::Number: {
                Token t = advance();
                return std::make_unique<LiteralExpression>(t.mType, t.mValue);
            }
            case TokenType::StringLiteral: {
                Token t = advance();
                return parsePostFix(std::make_unique<LiteralExpression>(t.mType, t.mValue));
            }
            case TokenType::BitAnd:  {
                Token t = advance();
                auto expr = parsePrimary();
                if (!expr || (expr.get()->mNodeType != NodeType::LocalVariableExpression
                    && expr.get()->mNodeType != NodeType::GlobalVariableExpression
                    && expr.get()->mNodeType != NodeType::ObjectFieldExpression
                ) ) {
                    PrintParseError("Get by Reference (&) need a Variable!");
                    return nullptr;
                }

                return std::make_unique<ReferenceExpression>(std::move(expr));
            }
            case TokenType::Mul: {
                Token t = advance();
                auto expr = parsePrimary();
                if (!expr || (expr.get()->mNodeType != NodeType::LocalVariableExpression &&
                    expr.get()->mNodeType != NodeType::GlobalVariableExpression &&
                    expr.get()->mNodeType != NodeType::ObjectFieldExpression)
                ) {
                    PrintParseError("Get by Pointer (*) need a Variable!");
                    return nullptr;
                }

                return std::make_unique<PointerExpression>(std::move(expr));
            }
            case  TokenType::Identifier: {
                return parsePostFix( parseIdentifier() ) ;
            } // TokenType::Identifier

            case TokenType::EOFToken:
                return nullptr;
            default:
                #ifdef DREIZEHN_DEBUG
                    // PrintParseWarning("parsePrimary :: Unhandled Token:", tokenTypeToString(curType));
                #endif
                return nullptr;
            break;
        } //switch


        return nullptr;
    }

    // ----------------------------------------------------------------------------
    //      --- parseMath ---
    // ----------------------------------------------------------------------------
    std::unique_ptr< DreiZehn::Expression > Parser::parseMath(int minPrecedence) {

        if (peek().mType ==  TokenType::BackSlash) {
            lineNumber++;
            advance();
        }


        auto left = parsePrimary();
        if (left) left->mLineNumber = lineNumber;

        while (isMathType(peek()) || peek().mType == TokenType::BackSlash) {
            Token op = peek();

            if (op.mType ==  TokenType::BackSlash) {
                lineNumber++;
                advance();
                continue;
            }

            int precedence = getPrecedence(op.mType);

            if (precedence < minPrecedence) {
                break;
            }
            advance();


            if (op.mType == TokenType::Assign) {
                if (!left) {
                    PrintParseError("Assignment but no Variable Expression!");
                    return nullptr;
                }
                auto rhs = parseMath(PRECEDENCE_ASSIGN);
                if (!rhs) {
                    PrintParseError("Assignment but no Assign Expression!");
                    return nullptr;
                }
                left = std::make_unique<AssignStatement>(
                    std::move(left), std::move(rhs)
                );
                continue;
            }
            else  if (isMathAssignOperatorType(op.mType)) {
                if (!left) {
                    PrintParseError("OP Assignment but no Expression!");
                    return nullptr;
                }
                auto rhs = parseMath(PRECEDENCE_ASSIGN);

                if (!rhs) {
                    PrintParseError("OP Assignment but no Assign Expression!");
                    return nullptr;
                }
                left = std::make_unique<AssignOPStatement>(
                    std::move(left),op.mType, std::move(rhs)
                );
                continue;
            }
            else  if (isBitAssignOperatorType(op.mType)) {
                if (!left) {
                    PrintParseError("Bit OP Assignment but no Expression!");
                    return nullptr;
                }
                auto rhs = parseMath(PRECEDENCE_ASSIGN);

                if (!rhs) {
                    PrintParseError("Bit OP Assignment but no Assign Expression!");
                    return nullptr;
                }
                left = std::make_unique<BitAssignOPStatement>(
                    std::move(left),op.mType, std::move(rhs)
                );
                continue;
            }
            else if (op.mType == TokenType::Question) {
                auto trueBranch = parseMath(PRECEDENCE_ASSIGN);

                if (peek().mType != TokenType::Colon) {
                    PrintParseError("Expect ':' after '?'");
                    return nullptr;
                }
                advance();
                auto falseBranch = parseMath(PRECEDENCE_ASSIGN);

                left = std::make_unique<TernaryExpression>(
                    std::move(left), std::move(trueBranch), std::move(falseBranch)
                );
                continue;
            }
            else if (isInlineMathType(op.mType)) {
                if (!left) {
                    // wenn we have no left we maybe have a right! for ++

                    left = parseMath(PRECEDENCE_ASSIGN);

                    if (!left) {
                        PrintParseError("Inline OP but no Expression!");
                        return nullptr;
                    }

                    left = std::make_unique<BinaryInlineExpression>(
                        std::move(left),op.mType, true );

                } else {
                    left = std::make_unique<BinaryInlineExpression>(
                        std::move(left),op.mType, false );

                }
                continue;
            }
            else if (op.mType == TokenType::EqualGreater) {
                if (!left) {
                    PrintParseError("Key Value Assignment but no Key Expression!");
                    return nullptr;
                }

                auto rhs = parseMath(PRECEDENCE_ASSIGN);

                if (!rhs) {
                    PrintParseError("Key Value Assignment but no Value Expression!");
                    return nullptr;
                }

                left = std::make_unique<KeyValueExpression>(
                    std::move(left), std::move(rhs)
                );
                continue;
            }
            else if (op.mType == TokenType::DotDot) {
                if (!left) {
                    PrintParseError("String Concat Dot Dot but no left!");
                    return nullptr;
                }
                auto rhs = parseMath(80);
                if (!rhs) {
                    PrintParseError("String Concat Dot Dot but no right!");
                    return nullptr;
                }

                left = std::make_unique<StringConcatExpression>(
                    std::move(left), std::move(rhs)
                );
                continue;
            }
            else if (op.mType == TokenType::DotAssign) {
                if (!left) {
                    PrintParseError("String Concat Dot Assign but no left!");
                    return nullptr;
                }
                auto rhs = parseMath(PRECEDENCE_ASSIGN);

                if (!rhs) {
                    PrintParseError("String Concat Dot Assign but no right!");
                    return nullptr;
                }

                left = std::make_unique<StringConcatAssignExpression>(
                    std::move(left), std::move(rhs)
                );
                continue;
            }
            else if (op.mType == TokenType::Comma) {
                auto rhs = parseMath(1);
                if (!rhs) return nullptr;
                left = std::make_unique<SequenceExpression>(std::move(left), std::move(rhs));
                continue;
            }

            auto right = parseMath(precedence + 1);

            if (isMathOperatorType(op)) {
                left = std::make_unique<BinaryOpExpression>(std::move(left), op.mType, std::move(right));
            } else if (op.mType == TokenType::And || op.mType == TokenType::Or ) {
                left = std::make_unique<BinaryAndOrExpression>(std::move(left), op.mType, std::move(right));
            } else {
                left = std::make_unique<BinaryExpression>(std::move(left), op.mType, std::move(right));
            }

            if (left) left->mLineNumber = lineNumber;
        }


        if (left) left->mLineNumber = lineNumber;
        return left;
    }
    // ----------------------------------------------------------------------------
    //      --- parseComparison ---
    // ----------------------------------------------------------------------------
    std::unique_ptr< DreiZehn::Expression > Parser::parseComparison() {
        auto left = parseMath();


        while (peek().mType == TokenType::Greater
            || peek().mType == TokenType::Less
            || peek().mType == TokenType::Equal
            || peek().mType == TokenType::NotEqual
            || peek().mType == TokenType::LowerEqual
            || peek().mType == TokenType::GreaterEqual
        ) {
            Token op = advance();
            auto right = parseMath();
            left = std::make_unique<BinaryExpression>(std::move(left), op.mType, std::move(right));
        }
        if (left) left->mLineNumber = lineNumber;
        return left;
    }
    // ----------------------------------------------------------------------------
    //      --- parseStatement ---
    // ----------------------------------------------------------------------------
    std::unique_ptr< DreiZehn::ASTNode > Parser::parseStatement() {


        TokenType tokenType = peek().mType;
        switch (tokenType) {
            case TokenType::Function: {
                advance(); //eat fn

                if (peek().mType != TokenType::Identifier) {
                    PrintParseError("function name required after fn\n");
                    return nullptr;
                }

                std::string funcName = advance().mValue;
                uint32_t funcNameSymbolId = SymbolTable::insert(funcName);
                parserFrame.startFunc(funcNameSymbolId);
                std::vector<std::string> params;
                bool hadParen = checkSpacelessParenStart();
                while (peek().mType == TokenType::Identifier) {
                    std::string varName = advance().mValue;
                    parserFrame.insertLocalVar(SymbolTable::insert(varName));
                    params.push_back(varName);
                    if (checkCommaContinue()) continue;
                }
                if (checkSpacelessParenEndError(hadParen)) {
                    PrintParseError("Missing closing bracket in Function definition");
                    return nullptr;
                }

                FunctionMap::RegisteredScriptFunctions[funcNameSymbolId] = { params, {},0,0 };
                parserFrame.mBlockOpenTypes.push_back(tokenType);
                return std::make_unique<FunctionDefineStartNode>(funcNameSymbolId);
            }
            break;

            case TokenType::forRange: {
                advance(); //eat range

                bool hadParen = checkSpacelessParenStart();

                if (peek().mType != TokenType::Identifier) {
                    PrintParseError("Variable name after range expected");
                    return nullptr;
                }
                std::string varName = advance().mValue;
                checkCommaContinue();
                auto countExpr = parseMath(PRECEDENCE_ASSIGN);
                if (!countExpr) {
                    PrintParseError("forRange invalid count expresssion.");
                    return nullptr;
                }
                if (checkSpacelessParenEndError(hadParen)) {
                    PrintParseError("Missing closing bracket in forRange call");
                    return nullptr;
                }
                parserFrame.mBlockOpenTypes.push_back(tokenType);


                size_t varRegister = parserFrame.insertLocalVar(SymbolTable::insert(varName));
                return std::make_unique<ForRangeStatement>(varRegister, std::move(countExpr));
            }
            break;

            case TokenType::forEach: {
                advance(); //eat
                bool hadParen = checkSpacelessParenStart();

                if (peek().mType != TokenType::Identifier) {
                    PrintParseError("variable name after range expected");
                    return nullptr;
                }
                std::string varName = advance().mValue;
                checkCommaContinue();
                auto varExpr = parseMath(PRECEDENCE_ASSIGN);
                if (!varExpr) {
                    PrintParseError("Invalid variable expression");
                    return nullptr;
                }
                if (checkSpacelessParenEndError(hadParen)) {
                    PrintParseError("Missing closing bracket in for call");
                    return nullptr;
                }
                parserFrame.mBlockOpenTypes.push_back(tokenType);
                size_t varRegister = parserFrame.insertLocalVar(SymbolTable::insert(varName));
                return std::make_unique<ForEachStatement>(varRegister,std::move(varExpr));
            }
            break;

            case TokenType::For: {
                advance();

                bool hadParen = checkSpacelessParenStart();

                if (peek().mType != TokenType::Identifier) {
                    PrintParseError("Variable name after for expected");
                    return nullptr;
                }
                std::string varName = advance().mValue;
                checkCommaContinue();
                auto start = parseMath(PRECEDENCE_ASSIGN);
                checkCommaContinue();
                auto end = parseMath(PRECEDENCE_ASSIGN);
                checkCommaContinue();
                auto step= parseMath(PRECEDENCE_ASSIGN);

                if (!start || !end ){
                    PrintParseError("for invalid  borders:");
                    return nullptr;
                }
                if (checkSpacelessParenEndError(hadParen)) {
                    PrintParseError("Missing closing bracket in for call");
                    return nullptr;
                }

                parserFrame.mBlockOpenTypes.push_back(tokenType);

                size_t varRegister = parserFrame.insertLocalVar(SymbolTable::insert(varName));

                return std::make_unique<ForStatement>(varRegister,
                            std::move(start),
                            std::move(end),
                            std::move(step)
                );
            }
            break;

            case TokenType::While:  {
                advance();
                auto condition = parseComparison();
                parserFrame.mBlockOpenTypes.push_back(tokenType);
                return std::make_unique<WhileStatement>(std::move(condition));
            }
            break;

            case TokenType::End:  {
                advance();

                if (parserFrame.mBlockOpenTypes.size() > 0) {
                    // TokenType startToken = parserFrame.mBlockOpenTypes.back();
                    parserFrame.mBlockOpenTypes.pop_back();
                    return std::make_unique<FunctionDefineEndNode>();
                }
            }
            break;

            case TokenType::If:  {
                advance(); // skip "if"
                auto condition = parseComparison();
                parserFrame.mBlockOpenTypes.push_back(tokenType);
                return std::make_unique<IfStatement>(std::move(condition));
            }
            break;

            case TokenType::ElIf:  {
                advance(); // skip "if"
                auto condition = parseComparison();
                return std::make_unique<ElIfStatement>(std::move(condition));
            }
            break;

            case TokenType::Else:  {
                advance(); // skip "else"
                return std::make_unique<ElseMarkerNode>();
            }
            break;

            case TokenType::Break:  {
                advance(); // eat 'break'
                return std::make_unique<BreakStatement>();
            }
            break;

            case TokenType::Continue: {
                advance(); // eat
                return std::make_unique<ContinueStatement>();
            }
            break;

            case TokenType::Return:  {
                advance(); // eat'return'

                std::unique_ptr<Expression> rhs = nullptr;

                if (peek().mType != TokenType::EOFToken &&
                    peek().mType != TokenType::End &&
                    peek().mType != TokenType::Semicolon &&
                    peek().mType != TokenType::RParen) {
                    rhs = parseComparison();
                    }

                    return std::make_unique<ReturnStatement>(std::move(rhs));
            }
            break;

            // -----------------------------------------------------------------
            case TokenType::Define: {
                advance(); //eat define

                if (peek().mType != TokenType::Identifier) {
                    PrintParseError("variable name after define expected");
                    return nullptr;
                }
                std::string varName = advance().mValue;

                if (peek().mType == TokenType::Assign) advance(); //eat optional "="

                auto expr = parseMath();

                if (!expr) {
                    PrintParseError("Value after define expected");
                    return nullptr;
                }

                if (!mEnvPtr) {
                    PrintParseError("Current enviroment not set!");
                    return nullptr;
                }

                // direct register no token
                Value value = expr->evaluate(*mEnvPtr);
                FunctionMap::RegisterConstants(varName, value);

                return nullptr;
            }
            break;

            case TokenType::Import: {
                advance();

                if (peek().mType != TokenType::Identifier) {
                    PrintParseError("Variable name after import expected");
                    return nullptr;
                }
                std::string modname = advance().mValue;

                if (!mEnvPtr) {
                    PrintParseError("Import: current enviroment not set!");
                    return nullptr;
                }
                if (modname.empty()) {
                    PrintParseError("Import: module name empty.");
                    return nullptr;
                }
                // direct import
                if ( modname == "All") {
                    FunctionMap::ModuleRegistry::LoadAll(*mEnvPtr);
                } else {
                    if (!FunctionMap::ModuleRegistry::Load(modname, *mEnvPtr)) {
                        PrintParseError(("Failed to load Module: " + modname).c_str());
                    }
                }

                return nullptr;
            }
            break;

            // ---- direct include ----
            case TokenType::Include: {
                advance();

                if (peek().mType != TokenType::StringLiteral) {
                    PrintParseError("Filename after include expected");
                    return nullptr;
                }
                std::string filename = advance().mValue;

                if (filename.empty()) {
                    PrintParseError("Include: filename empty.");
                    return nullptr;
                }
                auto noExecCond = parseMath();

                auto script = IncludeScriptFile(*mEnvPtr, filename);
                if (!script) return nullptr;

                return std::make_unique<IncludeStatement>(std::move(script), std::move(noExecCond));
            }

            break;
            // -----------------------------------------------------------------
            case TokenType::Global:  {
                advance(); // skip "
                // return std::make_unique<ElseMarkerNode>();
            }
            break;
            // -----------------------------------------------------------------
            case TokenType::EOLToken:
                lineNumber++;
            case TokenType::Semicolon: {
                advance();
                break;
            }
            // -----------------------------------------------------------------


            default: {
                 return parseComparison();
            }
            break;

        }

        return parseComparison();
    }

    // -------------------------------------------------------------------------
    //      --- processBlocks ---
    // -------------------------------------------------------------------------
    bool Parser::processBlocks()
    {
        if (peekPrev().mType == TokenType::EOLToken || peekPrev().mType == TokenType::End) {
            for (size_t iter = statment_peek; iter < statements.size(); iter++) {
                auto& ast = statements[iter];
                if (!ast) return false;

                // --- fn ---
                if (ast->mNodeType == NodeType::FunctionDefineStartNode) {
                    if (auto* startNode = dynamic_cast<FunctionDefineStartNode*>(ast.get())) {
                        blockStack.push_back({BlockType::Function, startNode->mFnNameSymbolId, startNode, startNode->mLineNumber});
                        mainProgram->mBody.push_back(std::make_shared<FunctionDefineStartNode>(startNode->mFnNameSymbolId)) ;
                        mainProgram->mBody.back()->mLineNumber = lineNumber;
                        continue;
                    }
                }
                if (ast->mNodeType == NodeType::FnLambdaDefineStartNode) {
                    if (auto* startNode = dynamic_cast<FnLambdaDefineStartNode*>(ast.get())) {
                        blockStack.push_back({BlockType::LambdaFunction, startNode->mFnNameSymbolId, startNode, startNode->mLineNumber});
                        continue;
                    }

                }


                bool isIf    = ast->mNodeType == NodeType::IfStatement;
                bool isFor   = ast->mNodeType == NodeType::ForStatement
                || ast->mNodeType == NodeType::RangeStatement
                || ast->mNodeType == NodeType::ForEachStatement;
                bool isWhile = ast->mNodeType == NodeType::WhileStatement;


                if (isFor || isWhile || isIf ) {
                    std::shared_ptr<ASTNode> sharedBase = std::move(ast);
                    std::shared_ptr<BlockStatement> sharedLoop = std::static_pointer_cast<BlockStatement>(sharedBase);

                    BlockType bType = isIf ? BlockType::IfBlock : (isFor ? BlockType::ForLoop : BlockType::WhileLoop);
                    BlockStatement* blockPtr = sharedLoop.get();

                    auto& outerBlock = blockStack.back();
                    if (outerBlock.mType == BlockType::Function || outerBlock.mType == BlockType::LambdaFunction) {
                        FunctionMap::RegisteredScriptFunctions[outerBlock.mFuncNameSymbolId].body.push_back(sharedLoop);

                    } else
                        // ifBlock
                        if (outerBlock.mType == BlockType::IfBlock) {
                            auto* parentIf = dynamic_cast<IfStatement*>(outerBlock.mBlockNodePointer);
                            if (parentIf && parentIf->mElseBranch != nullptr) {
                                parentIf->mElseBranch->mBody.push_back(sharedLoop);
                            } else {
                                outerBlock.mBlockNodePointer->mBody.push_back(sharedLoop);
                            }
                        } else
                            // ForLoop / WhileLoop
                            if (outerBlock.mType == BlockType::ForLoop
                                || outerBlock.mType == BlockType::WhileLoop
                            ) {
                                outerBlock.mBlockNodePointer->mBody.push_back(sharedLoop);
                            }

                            blockStack.push_back({bType, 0, blockPtr, sharedLoop->mLineNumber});
                        continue;
                }
                // ---- end -----
                else if (ast->mNodeType == NodeType::EndNode) {
                    if (blockStack.size() <= 1) {
                        PrintParseError("Syntax-Error: 'end' without starting statement.");
                        return false;
                    }


                    if (blockStack.back().mType == BlockType::Function) {
                        auto* actualFunc = dynamic_cast<FunctionDefineStartNode*>(blockStack.back().mBlockNodePointer);
                        assert(actualFunc && "bockstack is function but function pointer is null!!");
                        parserFrame.endFunc(actualFunc->mFnNameSymbolId);
                    }
                    if (blockStack.back().mType == BlockType::LambdaFunction) {
                        // auto* actualFunc = dynamic_cast<FunctionDefineStartNode*>(blockStack.back().mBlockNodePointer);
                        // assert(actualFunc && "bockstack is function but function pointer is null!!");
                        parserFrame.endFunc(blockStack.back().mFuncNameSymbolId);
                    }

                    blockStack.pop_back();

                    continue;
                }
                else if (ast->mNodeType == NodeType::ElseMarkerNode) {
                    if (blockStack.empty() || blockStack.back().mType != BlockType::IfBlock) {
                        PrintParseError("Syntax-Error: 'else' without matching 'if'.");
                        return false;
                    }
                    auto* actualIf = dynamic_cast<IfStatement*>(blockStack.back().mBlockNodePointer);
                    if (actualIf) {
                        auto elseBlock = std::make_shared<BlockStatement>();
                        actualIf->mElseBranch = elseBlock;
                    }
                    continue;
                }
                else if (ast->mNodeType == NodeType::ElIfStatement) {
                    if (blockStack.empty() || blockStack.back().mType != BlockType::IfBlock) {
                        PrintParseError("Syntax-Error: 'elif' without matching 'if'.");
                        return false;
                    }

                    auto* parentIf = dynamic_cast<IfStatement*>(blockStack.back().mBlockNodePointer);


                    std::shared_ptr<ElIfStatement> elifNode = std::shared_ptr<ElIfStatement>(static_cast<ElIfStatement*>(ast.release()));
                    parentIf->mElseBranch = elifNode;
                    blockStack.back().mBlockNodePointer = elifNode.get();
                    continue;
                }

                // ----------- CURRENT BLOCK -------------
                auto& currentBlock = blockStack.back();
                std::shared_ptr<ASTNode> sharedAst = std::move(ast);

                if (currentBlock.mType == BlockType::Function || currentBlock.mType == BlockType::LambdaFunction) {
                    FunctionMap::RegisteredScriptFunctions[currentBlock.mFuncNameSymbolId].body.push_back(sharedAst);
                } else {
                    auto* actualIf = dynamic_cast<IfStatement*>(currentBlock.mBlockNodePointer);
                    if (currentBlock.mType == BlockType::IfBlock && actualIf && actualIf->mElseBranch != nullptr) {
                        actualIf->mElseBranch->mBody.push_back(sharedAst);
                    } else {
                        currentBlock.mBlockNodePointer->mBody.push_back(sharedAst);
                    }
                }
            } // for statements
            statment_peek = statements.size();
        }

        return true;
    }
    // -------------------------------------------------------------------------
    //      --- parse :: MainEntry ---
    // -------------------------------------------------------------------------
    std::shared_ptr<BlockStatement> Parser::parse() {
        parserFrame.mLocalVariables.push_back({}); //init base path / root locals

        // std::vector<std::unique_ptr<ASTNode>> statements;
        // std::vector<OpenBlock> blockStack;
        // auto mainProgram = std::make_shared<MainBlock>();
        mainProgram = std::make_shared<MainBlock>();


        blockStack.push_back({BlockType::IfBlock, 0, mainProgram.get(), 0});


        lineNumber = 1;
        while (peek().mType != TokenType::EOFToken) {

            #ifdef DREIZEHN_DEBUG
            if (Globals::gDumpStateNodes) {
                Tools::printf("---------- new statement ------ Pos:%d \n", (int)mPos);
                for(size_t i = mPos; i < mTokens.size() ; i++) {
                    Tools::printf("Token %d: %d :: %s\n", i, (int)mTokens[i].mType, tokenTypeToString(mTokens[i].mType));
                }
            }
            #endif

            size_t startIndex = mPos;
            auto stmt = parseStatement();

            #ifdef DREIZEHN_DEBUG
            if (Globals::gDumpStateNodes) {
                Tools::printf("---------- LINE parsed ------ Pos:%d next:%d :: %s\n", (int)mPos, (int)mTokens[mPos].mType, tokenTypeToString(mTokens[mPos].mType));
            }
            #endif





            if (stmt) {
                stmt->mLineNumber = lineNumber;

                // Lambda MultiLine HACK fest
                if (stmt->mNodeType == NodeType::AssignStatement) {
                    AssignStatement* cur = static_cast<AssignStatement*>(stmt.get());
                    statements.push_back(std::move(stmt));

                    if (cur->mRhs && cur->mRhs->mNodeType == NodeType::FnLambdaExpression) {
                        FnLambdaExpression* lambda = static_cast<FnLambdaExpression*>(cur->mRhs.get());
                        if (lambda->mMultiLine) {
                            auto lamdaStmt = std::make_unique<FnLambdaDefineStartNode>(lambda->mFnNameSymbolId);
                            lamdaStmt->mLineNumber = lineNumber;
                            statements.push_back(std::move(lamdaStmt));
                        }

                    }
                } else {
                    // NOTE all other statements ;)

                    statements.push_back(std::move(stmt));
                }
            }

            if (mPos == startIndex) {
                Tools::errorf("Syntax-Error: Unexpected token '%s' (%s:%d)\n"
                , tokenTypeToString(mTokens[mPos].mType),getLine().c_str()
                , lineNumber );
                advance();
            }
            //------------------------------------------------------------------
            // Blocks
            //------------------------------------------------------------------
            if (!processBlocks()) return nullptr;

            // if (peekPrev().mType == TokenType::EOLToken || peekPrev().mType == TokenType::End) {
            //     for (size_t iter = statment_peek; iter < statements.size(); iter++) {
            //         auto& ast = statements[iter];
            //         if (!ast) return nullptr;
            //
            //         // --- fn ---
            //         if (auto* startNode = dynamic_cast<FunctionDefineStartNode*>(ast.get())) {
            //             blockStack.push_back({BlockType::Function, startNode->mFnNameSymbolId, startNode, startNode->mLineNumber});
            //             mainProgram->mBody.push_back(std::make_shared<FunctionDefineStartNode>(startNode->mFnNameSymbolId)) ;
            //             mainProgram->mBody.back()->mLineNumber = lineNumber;
            //             continue;
            //         }
            //
            //
            //         bool isIf    = ast->mNodeType == NodeType::IfStatement;
            //         bool isFor   = ast->mNodeType == NodeType::ForStatement
            //         || ast->mNodeType == NodeType::RangeStatement
            //         || ast->mNodeType == NodeType::ForEachStatement;
            //         bool isWhile = ast->mNodeType == NodeType::WhileStatement;
            //
            //
            //         if (isFor || isWhile || isIf ) {
            //             std::shared_ptr<ASTNode> sharedBase = std::move(ast);
            //             std::shared_ptr<BlockStatement> sharedLoop = std::static_pointer_cast<BlockStatement>(sharedBase);
            //
            //             BlockType bType = isIf ? BlockType::IfBlock : (isFor ? BlockType::ForLoop : BlockType::WhileLoop);
            //             BlockStatement* blockPtr = sharedLoop.get();
            //
            //             auto& outerBlock = blockStack.back();
            //             if (outerBlock.mType == BlockType::Function) {
            //                 FunctionMap::RegisteredScriptFunctions[outerBlock.mFuncNameSymbolId].body.push_back(sharedLoop);
            //
            //             } else
            //                 // ifBlock
            //                 if (outerBlock.mType == BlockType::IfBlock) {
            //                     auto* parentIf = dynamic_cast<IfStatement*>(outerBlock.mBlockNodePointer);
            //                     if (parentIf && parentIf->mElseBranch != nullptr) {
            //                         parentIf->mElseBranch->mBody.push_back(sharedLoop);
            //                     } else {
            //                         outerBlock.mBlockNodePointer->mBody.push_back(sharedLoop);
            //                     }
            //                 } else
            //                     // ForLoop / WhileLoop
            //                     if (outerBlock.mType == BlockType::ForLoop
            //                         || outerBlock.mType == BlockType::WhileLoop
            //                     ) {
            //                         outerBlock.mBlockNodePointer->mBody.push_back(sharedLoop);
            //                     }
            //
            //                     blockStack.push_back({bType, 0, blockPtr, sharedLoop->mLineNumber});
            //                 continue;
            //         }
            //         // ---- end -----
            //         else if (ast->mNodeType == NodeType::EndNode) {
            //             if (blockStack.size() <= 1) {
            //                 PrintParseError("Syntax-Error: 'end' without starting statement.");
            //                 return nullptr;
            //             }
            //
            //
            //             if (blockStack.back().mType == BlockType::Function) {
            //                 auto* actualFunc = dynamic_cast<FunctionDefineStartNode*>(blockStack.back().mBlockNodePointer);
            //                 assert(actualFunc && "bockstack is function but function pointer is null!!");
            //                 parserFrame.endFunc(actualFunc->mFnNameSymbolId);
            //             }
            //
            //             blockStack.pop_back();
            //
            //             continue;
            //         }
            //         else if (ast->mNodeType == NodeType::ElseMarkerNode) {
            //             if (blockStack.empty() || blockStack.back().mType != BlockType::IfBlock) {
            //                 PrintParseError("Syntax-Error: 'else' without matching 'if'.");
            //                 return nullptr;
            //             }
            //             auto* actualIf = dynamic_cast<IfStatement*>(blockStack.back().mBlockNodePointer);
            //             if (actualIf) {
            //                 auto elseBlock = std::make_shared<BlockStatement>();
            //                 actualIf->mElseBranch = elseBlock;
            //             }
            //             continue;
            //         }
            //         else if (ast->mNodeType == NodeType::ElIfStatement) {
            //             if (blockStack.empty() || blockStack.back().mType != BlockType::IfBlock) {
            //                 PrintParseError("Syntax-Error: 'elif' without matching 'if'.");
            //                 return nullptr;
            //             }
            //
            //             auto* parentIf = dynamic_cast<IfStatement*>(blockStack.back().mBlockNodePointer);
            //
            //
            //             std::shared_ptr<ElIfStatement> elifNode = std::shared_ptr<ElIfStatement>(static_cast<ElIfStatement*>(ast.release()));
            //             parentIf->mElseBranch = elifNode;
            //             blockStack.back().mBlockNodePointer = elifNode.get();
            //             continue;
            //         }
            //
            //         // ----------- CURRENT BLOCK -------------
            //         auto& currentBlock = blockStack.back();
            //         std::shared_ptr<ASTNode> sharedAst = std::move(ast);
            //
            //         if (currentBlock.mType == BlockType::Function) {
            //             FunctionMap::RegisteredScriptFunctions[currentBlock.mFuncNameSymbolId].body.push_back(sharedAst);
            //         } else {
            //             auto* actualIf = dynamic_cast<IfStatement*>(currentBlock.mBlockNodePointer);
            //             if (currentBlock.mType == BlockType::IfBlock && actualIf && actualIf->mElseBranch != nullptr) {
            //                 actualIf->mElseBranch->mBody.push_back(sharedAst);
            //             } else {
            //                 currentBlock.mBlockNodePointer->mBody.push_back(sharedAst);
            //             }
            //         }
            //     } // for statements
            //     statment_peek = statements.size();
            // }
            //------------------------------------------------------------------
        }


        if (blockStack.size() > 1) {
            Tools::errorf("Syntax-Error: One or more END statements are missing!\n");
            Tools::printf(" │─────────────────────────────────────────────────────────────────────\n");
            Tools::printf(" │ %d open nodes \n", (int)blockStack.size() - 1);
            Tools::printf(" │─────────────────────────────────────────────────────────────────────\n");
            for (size_t i = 1; i < blockStack.size() ; i++) {
                auto& block = blockStack[i];
                Tools::printf(" │ %04d ├─ %s\n", block.mLineNumber,  getLine(block.mLineNumber).c_str());
            }
            Tools::printf(" │\n");
            return nullptr;
        }

        parserFrame.mLocalVariables.clear();
        return mainProgram;
    }

} // namespace DreiZehn {



