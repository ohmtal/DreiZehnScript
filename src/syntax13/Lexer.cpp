//-----------------------------------------------------------------------------
// Copyright (c) 2026 Thomas Hühn (XXTH)
// SPDX-License-Identifier: MIT
//-----------------------------------------------------------------------------
// Lexer / Traditional Tokenizer
//-----------------------------------------------------------------------------
#include "Lexer.h"

namespace DreiZehn {

// =============================================================================
TokenVector Lexer::tokenize() {
    TokenVector tokens;
    bool gotWhiteSpace = false;
    size_t countNeedle = 0;
    size_t linenumber = 1; // starting at 1

    auto addLineBreak = [&linenumber, &tokens]() {
        tokens.push_back({TokenType::EOLToken, "LINEBREAK",false});
        linenumber++;
    };

    while (peek() != '\0') {
        // ----------------------------------------------------------------
        if (peek() == '\\') {
            advance();
            while (peek() != '\n') advance(); //everything until line break
            advance(); // not the linebreak
            tokens.push_back({TokenType::BackSlash, "Backslash"});
        }

        if (peek() == '\n') { advance(); addLineBreak(); continue; }

        if (tokens.size() > 0) {
            tokens.back().mLineNumber = linenumber;
        }

        if (tokens.size() > countNeedle) {
            tokens.back().mLeadingSpace = gotWhiteSpace;
            gotWhiteSpace = false;
            countNeedle = tokens.size();
        }

        if (std::isspace(peek())) { advance(); gotWhiteSpace = true; continue; }

        // ----------------------------------------------------------------
        // ---------- Comment --------------- !isContinueToken ?! ---------
        if (tokens.size() == 0  ||  !isContinueToken(tokens.back()) ) {
            if (peek() == '-' && peekNext() == '-' ) {
                advance();advance(); //eat 2
                while ( peek() != '\0') {
                    if (peek() == '\n' ) {
                        advance();
                        addLineBreak();
                        break; //end of line
                    }
                    advance();
                }
                continue;
            }
        }
        if ( (peek() == '/' && peekNext() == '/' ) ) {
            advance();advance(); //eat 2
            while ( peek() != '\0') {
                if (peek() == '\n' ) {
                    advance();
                    addLineBreak();
                    break; //end of line
                }
                advance();
            }
            continue;
        }
        // ----------------------------------------------------------------
        if (peek() == '.' && peekNext() == '.') { advance();advance(); tokens.push_back({TokenType::DotDot, ".."}); continue; }
        if (peek() == '.' && peekNext() == '=') { advance();advance(); tokens.push_back({TokenType::DotAssign, ".="}); continue; }
        if (peek() == '=' && peekNext() == '>') { advance();advance(); tokens.push_back({TokenType::EqualGreater, "=>"}); continue; }
        if (peek() == '>' && peekNext() == '=') { advance();advance(); tokens.push_back({TokenType::GreaterEqual, ">="}); continue; }
        if (peek() == '<' && peekNext() == '=') { advance();advance(); tokens.push_back({TokenType::LowerEqual, "<="}); continue; }

        if (peek() == '+' && peekNext() == '=') { advance();advance(); tokens.push_back({TokenType::AssignPlus, "+="}); continue; }
        if (peek() == '-' && peekNext() == '=') { advance();advance(); tokens.push_back({TokenType::AssignMinus, "-="}); continue; }
        if (peek() == '*' && peekNext() == '=') { advance();advance(); tokens.push_back({TokenType::AssignMul, "*="}); continue; }
        if (peek() == '/' && peekNext() == '=') { advance();advance(); tokens.push_back({TokenType::AssignDiv, "/="}); continue; }


        if (peek() == '|' && peekNext() == '=') { advance();advance(); tokens.push_back({TokenType::AssignBitOr, "|="}); continue; }
        if (peek() == '^' && peekNext() == '=') { advance();advance(); tokens.push_back({TokenType::AssignBitXOr, "^="}); continue; }
        if (peek() == '&' && peekNext() == '=') { advance();advance(); tokens.push_back({TokenType::AssignBitAnd, "&="}); continue; }
        if (peek() == '<' && peekNext() == '<' && peekOffset(2) == '=') { advance();advance();advance(); tokens.push_back({TokenType::AssignSHL, "<<="}); continue; }
        if (peek() == '>' && peekNext() == '>' && peekOffset(2) == '=') { advance();advance();advance(); tokens.push_back({TokenType::AssignSHR, ">>="}); continue; }
        if (peek() == '%' && peekNext() == '=') { advance();advance(); tokens.push_back({TokenType::AssignModulo, "%="}); continue; }


        if (peek() == '=') {
            advance();
            if (peek() == '=') { // "=="
                advance();
                tokens.push_back({TokenType::Equal, "=="});
            } else {
                tokens.push_back({TokenType::Assign, "="});
            }
            continue;
        }
        if (peek() == '!' && peekNext() == '=') {
            advance();
            tokens.push_back({TokenType::NotEqual, "!="});
        }

        if (peek() == '+' && peekNext() == '+') { advance();advance(); tokens.push_back({TokenType::PlusPlus, "++"}); continue; }
        if (peek() == '-' && peekNext() == '-') { advance();advance(); tokens.push_back({TokenType::MinusMinus, "--"}); continue; }

        if (peek() == '(') { advance(); tokens.push_back({TokenType::LParen, "("}); continue; }
        if (peek() == ')') { advance(); tokens.push_back({TokenType::RParen, ")"}); continue; }
        if (peek() == '+') { advance(); tokens.push_back({TokenType::Plus, "+"}); continue; }
        if (peek() == '*') { advance(); tokens.push_back({TokenType::Mul,   "*"}); continue; }
        if (peek() == '/') { advance(); tokens.push_back({TokenType::Div,   "/"}); continue; }

        if (peek() == '!') { advance(); tokens.push_back({TokenType::Not,   "!"}); continue; }
        if (peek() == '%') { advance(); tokens.push_back({TokenType::Modulo,"%"}); continue; }

        if (peek() == '[') { advance(); tokens.push_back({TokenType::LSquare,"["}); continue; }
        if (peek() == ']') { advance(); tokens.push_back({TokenType::RSquare,"]"}); continue; }


        if (peek() == '{') { advance(); tokens.push_back({TokenType::LCurly,"{"}); continue; }
        if (peek() == '}') { advance(); tokens.push_back({TokenType::RCurly,"}"}); continue; }

        // ----------------------------------------------------------------
        if (peek() == '-' && peekNext() == '>') {
            advance();advance();
            tokens.push_back({TokenType::Arrow, "->"});
            continue;
        }

        if (peek() == '>' && peekNext() == '>') { advance();advance(); tokens.push_back({TokenType::SHR, ">>"}); continue; }
        if (peek() == '<' && peekNext() == '<') { advance();advance(); tokens.push_back({TokenType::SHL, "<<"}); continue; }

        if (peek() == '>') { advance(); tokens.push_back({TokenType::Greater, ">"}); continue; }
        if (peek() == '<') { advance(); tokens.push_back({TokenType::Less, "<"}); continue; }
        // ----------------------------------------------------------------

        if (peek() == '^' ) { advance(); tokens.push_back({TokenType::BitXOr, "^"}); continue; }
        if (peek() == '|' && peekNext() != '|') { advance(); tokens.push_back({TokenType::BitOr, "|"}); continue; }
        if (peek() == '&' && peekNext() != '&') { advance(); tokens.push_back({TokenType::BitAnd, "&"}); continue; }

        if (peek() == '|' && peekNext() == '|') { advance();advance(); tokens.push_back({TokenType::Or, "||"}); continue; }
        if (peek() == '&' && peekNext() == '&') { advance();advance(); tokens.push_back({TokenType::And, "&&"}); continue; }

        // ----------------------------------------------------------------
        // Numbers
        //  - hex numbers  ( 0xFFFFFF / 0x1a2b)
        if (peek() == '0' && (peekNext() == 'x' || peekNext() == 'X') && std::isxdigit(peekOffset(+2)) ) {
            std::string hexNum;
            hexNum += advance(); hexNum += advance();
            while (std::isxdigit(peek())) { hexNum += advance(); }
            unsigned long long rawValue = std::stoull(hexNum, nullptr, 16);
            double numVal = static_cast<double>(rawValue);
            tokens.push_back({TokenType::NumberLiteral, std::to_string(numVal)});
            // int32_t intVal = static_cast<int32_t>(rawValue);
            // tokens.push_back({TokenType::Number, std::to_string(intVal)});
            continue;
        }

        // --- Normal number
        if ( std::isdigit(peek()) || (peek() == '.' && std::isdigit(peekNext()))
            // || (peek() == '-' && std::isdigit(peekNext()))
        ) {
            std::string num;
            bool hasDot = false;
            bool hasExponent = false;
            // uint32_t needle = 0;

            while (peek() != '\0') {
                char c = peek();

                if (std::isdigit(c)) {
                    num += advance();
                }
                else if (c == '.' && !hasDot && !hasExponent) {
                    hasDot = true;
                    num += advance();
                }
                else if (c == 'f' && hasDot && !hasExponent) {
                    advance();
                }
                // else if (c == '-' && needle == 0) {
                //     num += advance();
                // }
                else if ((c == 'e' || c == 'E') && !hasExponent) {
                    hasExponent = true;
                    num += advance();
                    if (peek() == '+' || peek() == '-') {
                        num += advance();
                    }
                }
                else {
                    break;
                }
                // needle++;
            }
            tokens.push_back({TokenType::NumberLiteral, num});
            continue;
        }


        //do not move this again !!!
        if (peek() == '-') { advance(); tokens.push_back({TokenType::Minus, "-"}); continue; }
        if (peek() == '.') { advance(); tokens.push_back({TokenType::Dot, "."}); continue; }

        // ----------------------------------------------------------------
        // Identifier and Keywords scan
        if (std::isalpha(peek()) || peek() == '_' ) {
            std::string id;


            while (std::isalnum(peek()) || peek() == '_' ||  peek() == ':') {

                if ( peek() == ':' ) {
                    if (peekNext() == ':' ) {
                        id += advance();
                        id += advance();
                        continue;
                    } else {
                        break;
                    }
                }

                id += advance();
            }

            // early out to enable fields and methods with the registered names
            TokenType prevType = tokens.size() > 0 ? tokens.back().mType : TokenType::NoToken;
            if (prevType == TokenType::Dot || prevType == TokenType::Arrow)
            {
                tokens.push_back({TokenType::Identifier, id});
                continue;
            }

            if (id == "if") { tokens.push_back({TokenType::If, "if"}); }
            else if (id == "else") { tokens.push_back({TokenType::Else, "else"}); }
            else if (id == "elif") { tokens.push_back({TokenType::ElIf, "elif"});  }
            else if (id == "fn") { tokens.push_back({TokenType::Fn, "fn"});  }
            else if (id == "function") { tokens.push_back({TokenType::Function, "function"});  }
            else if (id == "end") { tokens.push_back({TokenType::End, "end"}); }
            else if (id == "for") { tokens.push_back({TokenType::For, "for"});  }
            else if (id == "break") { tokens.push_back({TokenType::Break, "break"});  }
            else if (id == "return") { tokens.push_back({TokenType::Return, "return"});  }
            else if (id == "continue") { tokens.push_back({TokenType::Continue, "continue"});  }
            else if (id == "while") { tokens.push_back({TokenType::While, "while"});  }
            else if (id == "forRange") { tokens.push_back({TokenType::forRange, "forRange"});  }
            else if (id == "forrange") { tokens.push_back({TokenType::forRange, "forrange"});  }
            else if (id == "forEach") { tokens.push_back({TokenType::forEach, "forEach"});  }
            else if (id == "foreach") { tokens.push_back({TokenType::forEach, "foreach"});  }
            else if (id == "not") { tokens.push_back({TokenType::Not, "not"});  }
            else if (id == "and") { tokens.push_back({TokenType::And, "and"});  }
            else if (id == "or") { tokens.push_back({TokenType::Or, "or"});  }
            else if (id == "import") { tokens.push_back({TokenType::Import, "import"});  }
            else if (id == "include") { tokens.push_back({TokenType::Include, "include"});  }
            else if (id == "define") { tokens.push_back({TokenType::Define, "define"});  }
            else if (id == "global") { tokens.push_back({TokenType::Global, "global"});  }
            else if (id == "local") { tokens.push_back({TokenType::Local, "local"});  }
            else {
                tokens.push_back({TokenType::Identifier, id});
            }
            continue;
        }

        if (peek() == '?') { advance(); tokens.push_back({TokenType::Question, "?"}); continue; }
        if (peek() == ':') { advance(); tokens.push_back({TokenType::Colon, ":"}); continue; }
        if (peek() == ',') { advance(); tokens.push_back({TokenType::Comma, ","}); continue; }
        if (peek() == '~') { advance(); tokens.push_back({TokenType::Tilde, "~"}); continue; }
        if (peek() == '@') { advance(); tokens.push_back({TokenType::At, "@"}); continue; }

        // ----------------------------------------------------------------
        // StringLiteral
        if (peek() == '"') {
            advance(); // eat '"'
            std::string strValue;

            while (peek() != '"' && peek() != '\0') {
                if (peek() == '\\') {
                    advance(); // eat '\\'

                    if (peek() == '\0') break;

                    if (peek() == 'n')      { strValue += '\n'; advance(); }
                    else if (peek() == 't') { strValue += '\t'; advance(); } // \t
                    else if (peek() == 'r') { strValue += '\r'; advance(); } // \r
                    else if (peek() == '"') { strValue += '"';  advance(); }
                    else if (peek() == '\\'){ strValue += '\\'; advance(); } // Backslash-Escaping
                    else {
                        strValue += advance();
                    }
                } else {
                    strValue += advance();
                }
            }

            if (peek() == '"') {
                advance(); // eat '"'
            } else {
                Tools::errorf("[Lexer-ERROR] String not closed!\n");
                tokens.clear();
                return tokens;
            }

            tokens.push_back({TokenType::StringLiteral, strValue});
            continue;
        }
        // StringLiteral 2
        if (peek() == '\'') {
            advance(); // eat
            std::string strValue;

            while (peek() != '\'' && peek() != '\0') {
                if (peek() == '\\') {
                    advance(); // eat '\\'

                    if (peek() == '\0') break;

                    if (peek() == 'n')      { strValue += '\n'; advance(); }
                    else if (peek() == 't') { strValue += '\t'; advance(); } // \t
                    else if (peek() == 'r') { strValue += '\r'; advance(); } // \r
                    else if (peek() == '"') { strValue += '"';  advance(); }
                    else if (peek() == '\'') { strValue += '\'';  advance(); }
                    else if (peek() == '\\'){ strValue += '\\'; advance(); } // Backslash-Escaping
                    else {
                        strValue += advance();
                    }
                } else {
                    strValue += advance();
                }
            }

            if (peek() == '\'') {
                advance(); // eat
            } else {
                Tools::errorf("[Lexer-ERROR] String not closed!\n");
                tokens.clear();
                return tokens;
            }

            tokens.push_back({TokenType::StringLiteral, strValue});
            continue;
        }

        // ---------- Comment ---------------
        if (peek() == '#') {
            advance(); // eat '#'
            while ( peek() != '\0') {
                if (peek() == '\n' ) {
                    advance();
                    addLineBreak();
                    break; //end of line
                }
                advance();
            }
            continue;
        }



        if (peek() == ';' && peekNext() == ';') { advance();/* NOT! advance();*/ tokens.push_back({TokenType::End, ";;"}); continue; }
        if (peek() == ';') { advance(); tokens.push_back({TokenType::Semicolon, ";"}); continue; }




        advance(); // skip unknown
    }
    // new loader need a EOLToken !!
    if (tokens.size() > 0 && tokens.back().mType != TokenType::EOLToken) {
        addLineBreak();
    }
    tokens.push_back({TokenType::EOFToken, ""});
    return tokens;
}









} //namespace DreiZehn
