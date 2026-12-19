#include <clang-c/Index.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

char* escape_json_string(const char* input) {
    if (!input) return NULL;

    size_t len = strlen(input);
    char *escaped = malloc(len * 2 + 1);
    if (!escaped) return NULL;

    char *dst = escaped;
    while (*input) {
        if (*input == '"') {
            *dst++ = '\\';
            *dst++ = '"';
        } else if (*input == '\\') {
            *dst++ = '\\';
            *dst++ = '\\';
        } else if (*input == '\n') {
            *dst++ = '\\';
            *dst++ = 'n';
        } else if (*input == '\r') {
            *dst++ = '\\';
            *dst++ = 'r';
        } else if (*input == '\t') {
            *dst++ = '\\';
            *dst++ = 't';
        } else {
            *dst++ = *input;
        }
        input++;
    }
    *dst = '\0';
    return escaped;
}

typedef struct {
    const char* file;
    const char* structName;
} StructVisitData;

enum CXChildVisitResult visit_struct_field(CXCursor fieldCursor, CXCursor parent, CXClientData client_data) {
    if (clang_getCursorKind(fieldCursor) == CXCursor_FieldDecl) {
        StructVisitData* info = (StructVisitData*)client_data;

        CXString fieldNameStr = clang_getCursorSpelling(fieldCursor);
        CXString fieldTypeStr = clang_getTypeSpelling(clang_getCursorType(fieldCursor));

        printf("{\"file\":\"%s\",\"kind\":\"struct_field\",\"struct\":\"%s\",\"field\":\"%s\",\"type\":\"%s\"}\n",
               info->file,
               info->structName,
               clang_getCString(fieldNameStr),
               clang_getCString(fieldTypeStr));

        clang_disposeString(fieldNameStr);
        clang_disposeString(fieldTypeStr);
    }
    return CXChildVisit_Continue;
}



static enum CXChildVisitResult visit(
    CXCursor cursor, CXCursor parent, CXClientData data)
{
    enum CXCursorKind kind = clang_getCursorKind(cursor);
    enum CXCursorKind parentKind = clang_getCursorKind(parent);

    CXSourceLocation loc = clang_getCursorLocation(cursor);
    CXFile file = NULL;
    clang_getFileLocation(loc, &file, NULL, NULL, NULL);

    if (file) {
        CXString path = clang_getFileName(file);
        const char *filename = clang_getCString(path);

        if (filename && strstr(filename, "SDL3")) {

            // ** Filenames **
            const char *short_filename = strrchr(filename, '/');
            short_filename = short_filename ? short_filename + 1 : filename;

            CXString nameStr = clang_getCursorSpelling(cursor);
            const char *name = clang_getCString(nameStr);

            // ** functions **
            if (kind == CXCursor_FunctionDecl) {
                CXType funcType = clang_getCursorType(cursor);
                CXType returnType = clang_getResultType(funcType);
                CXString retTypeStr = clang_getTypeSpelling(returnType);

                int num_args = clang_Cursor_getNumArguments(cursor);

                printf("{\"file\":\"%s\",\"kind\":\"function\",\"name\":\"%s\",\"return_type\":\"%s\",\"params\":[",
                       short_filename, name, clang_getCString(retTypeStr));

                for (int i = 0; i < num_args; i++) {
                    CXCursor param_cursor = clang_Cursor_getArgument(cursor, i);
                    CXString param_name_str = clang_getCursorSpelling(param_cursor);
                    CXString param_type_str = clang_getTypeSpelling(clang_getCursorType(param_cursor));

                    printf("{\"name\":\"%s\",\"type\":\"%s\"}",
                           clang_getCString(param_name_str), clang_getCString(param_type_str));

                    if (i < num_args - 1) {
                        printf(",");
                    }

                    clang_disposeString(param_name_str);
                    clang_disposeString(param_type_str);
                }

                printf("]}\n");

                clang_disposeString(retTypeStr);
            }


            // ** function params **
            else if (kind == CXCursor_ParmDecl && parentKind == CXCursor_FunctionDecl) {
                CXString parentNameStr = clang_getCursorSpelling(parent);
                CXString paramTypeStr = clang_getTypeSpelling(clang_getCursorType(cursor));

                printf("{\"file\":\"%s\",\"kind\":\"param\",\"function\":\"%s\",\"name\":\"%s\",\"type\":\"%s\"}\n",
                       short_filename, clang_getCString(parentNameStr), name, clang_getCString(paramTypeStr));
                clang_disposeString(parentNameStr);
                clang_disposeString(paramTypeStr);
            }

            // ** struct fields **
            else if (kind == CXCursor_StructDecl && clang_isCursorDefinition(cursor)) {
                printf("{\"file\":\"%s\",\"kind\":\"struct\",\"name\":\"%s\"}\n", short_filename, name);

                StructVisitData data = { short_filename, name };
                clang_visitChildren(cursor, visit_struct_field, &data);
            }

            // // // else if (kind == CXCursor_StructDecl && clang_isCursorDefinition(cursor)) {
            // // //     printf("{\"file\":\"%s\",\"kind\":\"struct\",\"name\":\"%s\"}\n", short_filename, name);
            // // // }
            // // // else if (kind == CXCursor_FieldDecl && parentKind == CXCursor_StructDecl) {
            // // //     CXString parentNameStr = clang_getCursorSpelling(parent);
            // // //     CXString fieldTypeStr = clang_getTypeSpelling(clang_getCursorType(cursor));
            // // //
            // // //     printf("{\"file\":\"%s\",\"kind\":\"struct_field\",\"struct\":\"%s\",\"field\":\"%s\",\"type\":\"%s\"}\n",
            // // //            short_filename, clang_getCString(parentNameStr), name, clang_getCString(fieldTypeStr));
            // // //
            // // //     clang_disposeString(parentNameStr);
            // // //     clang_disposeString(fieldTypeStr);
            // // // }


            else if (kind == CXCursor_EnumConstantDecl && parentKind == CXCursor_EnumDecl) {
                CXString parentNameStr = clang_getCursorSpelling(parent);
                long long enumValue = clang_getEnumConstantDeclValue(cursor);

                printf("{\"file\":\"%s\",\"kind\":\"enum_constant\",\"enum\":\"%s\",\"name\":\"%s\",\"value\":\"%lld\"}\n",
                       short_filename, clang_getCString(parentNameStr), name, enumValue);

                clang_disposeString(parentNameStr);
            }

            // *** macros ***
            else if (kind == CXCursor_MacroDefinition) {
                if (clang_Cursor_isMacroBuiltin(cursor)) {
                    clang_disposeString(nameStr);
                    clang_disposeString(path);
                    return CXChildVisit_Continue;
                }

                // Function Macros (#define SDL_WINDOWPOS_CENTERED_DISPLAY(X) ...)
                if (clang_Cursor_isMacroFunctionLike(cursor)) {
                    CXTranslationUnit tu = clang_Cursor_getTranslationUnit(cursor);
                    CXSourceRange range = clang_getCursorExtent(cursor);

                    CXToken *tokens = NULL;
                    unsigned numTokens = 0;
                    clang_tokenize(tu, range, &tokens, &numTokens);

                    if (numTokens >= 3) {
                        printf("{\"file\":\"%s\",\"kind\":\"function_macro\",\"name\":\"%s\",\"params\":[",
                               short_filename, name);

                        unsigned i = 1;
                        int firstParam = 1;

                        CXString openParen = clang_getTokenSpelling(tu, tokens[i]);
                        if (strcmp(clang_getCString(openParen), "(") == 0) {
                            i++;
                            while (i < numTokens) {
                                CXString tokStr = clang_getTokenSpelling(tu, tokens[i]);
                                const char *t = clang_getCString(tokStr);

                                if (strcmp(t, ")") == 0) {
                                    clang_disposeString(tokStr);
                                    i++;
                                    break;
                                }
                                if (strcmp(t, ",") != 0) {
                                    if (!firstParam) printf(",");
                                    printf("\"%s\"", t);
                                    firstParam = 0;
                                }
                                clang_disposeString(tokStr);
                                i++;
                            }
                        }
                        clang_disposeString(openParen);

                        printf("],\"body\":\"");

                        // other tokens
                        for (; i < numTokens; i++) {
                            CXString tokStr = clang_getTokenSpelling(tu, tokens[i]);
                            char *safe_tok = escape_json_string(clang_getCString(tokStr));
                            if (safe_tok) {
                                printf("%s", safe_tok);
                                free(safe_tok);
                            }
                            if (i < numTokens - 1) {
                                printf(" ");
                            }
                            clang_disposeString(tokStr);
                        }

                        printf("\"}\n");
                    }

                    clang_disposeTokens(tu, tokens, numTokens);
                }
                // const macros =>  #define SDL_INIT_VIDEO 0x20u)
                else {
                    CXSourceRange range = clang_getCursorExtent(cursor);
                    CXSourceLocation startLoc = clang_getRangeStart(range);
                    CXSourceLocation endLoc = clang_getRangeEnd(range);
                    unsigned startOffset = 0, endOffset = 0;

                    clang_getFileLocation(startLoc, &file, NULL, NULL, &startOffset);
                    clang_getFileLocation(endLoc, &file, NULL, NULL, &endOffset);

                    if (endOffset > startOffset) {
                        FILE *f = fopen(filename, "r");
                        if (f) {
                            unsigned length = endOffset - startOffset;
                            char *buffer = malloc(length + 1);
                            if (buffer) {
                                fseek(f, startOffset, SEEK_SET);
                                if (fread(buffer, 1, length, f) == length) {
                                    buffer[length] = '\0';
                                    char *ptr = buffer;
                                    if (strncmp(ptr, "#define", 7) == 0) ptr += 7;
                                    while (*ptr == ' ' || *ptr == '\t') ptr++;
                                    if (strncmp(ptr, name, strlen(name)) == 0) ptr += strlen(name);
                                    while (*ptr == ' ' || *ptr == '\t') ptr++;

                                    char *end = ptr + strlen(ptr) - 1;
                                    while (end >= ptr && (*end == '\n' || *end == '\r' || *end == ' ' || *end == '\t')) {
                                        *end = '\0';
                                        end--;
                                    }

                                    if (strlen(ptr) > 0) {
                                        char *safe_value = escape_json_string(ptr);
                                        printf("{\"file\":\"%s\",\"kind\":\"constant_macro\",\"name\":\"%s\",\"value\":\"%s\"}\n",
                                               short_filename, name, safe_value ? safe_value : "");
                                        if (safe_value) free(safe_value);
                                    }
                                }
                                free(buffer);
                            }
                            fclose(f);
                        }
                    }
                }
            }

            // else if (kind == CXCursor_MacroDefinition) {
            //
            //     if (clang_Cursor_isMacroFunctionLike(cursor)) {
            //         return CXChildVisit_Continue;
            //     }
            //
            //     CXSourceRange range = clang_getCursorExtent(cursor);
            //     CXSourceLocation startLoc = clang_getRangeStart(range);
            //     CXSourceLocation endLoc = clang_getRangeEnd(range);
            //     unsigned startOffset = 0, endOffset = 0;
            //
            //     clang_getFileLocation(startLoc, &file, NULL, NULL, &startOffset);
            //     clang_getFileLocation(endLoc, &file, NULL, NULL, &endOffset);
            //
            //     if (endOffset > startOffset) {
            //         FILE *f = fopen(filename, "r");
            //         if (f) {
            //             unsigned length = endOffset - startOffset;
            //             char *buffer = malloc(length + 1);
            //             if (buffer) {
            //                 fseek(f, startOffset, SEEK_SET);
            //                 if (fread(buffer, 1, length, f) == length) {
            //                     buffer[length] = '\0';
            //                     char *ptr = buffer;
            //                     if (strncmp(ptr, "#define", 7) == 0) ptr += 7;
            //                     while (*ptr == ' ' || *ptr == '\t') ptr++;
            //                     if (strncmp(ptr, name, strlen(name)) == 0) ptr += strlen(name);
            //                     while (*ptr == ' ' || *ptr == '\t') ptr++;
            //
            //                     char *end = ptr + strlen(ptr) - 1;
            //                     while (end >= ptr && (*end == '\n' || *end == '\r' || *end == ' ' || *end == '\t')) {
            //                         *end = '\0';
            //                         end--;
            //                     }
            //
            //                     if (strlen(ptr) > 0) {
            //                          char *safe_value = escape_json_string(ptr);
            //                         printf("{\"file\":\"%s\",\"kind\":\"constant_macro\",\"name\":\"%s\",\"value\":\"%s\"}\n",
            //                                short_filename, name, safe_value ? safe_value : "");
            //
            //                         // printf("{\"file\":\"%s\",\"kind\":\"constant_macro\",\"name\":\"%s\",\"value\":\"%s\"}\n",
            //                                // short_filename, name, ptr);
            //                     }
            //                 }
            //                 free(buffer);
            //             }
            //             fclose(f);
            //         }
            //     }
            // }
            // ** Opaque Struct Handles (typedef struct SDL_Window SDL_Window;) **
            else if (kind == CXCursor_StructDecl && !clang_isCursorDefinition(cursor)) {
                // Prüfen, ob in der gesamten Translation Unit irgendwo eine Definition existiert
                CXCursor def = clang_getCursorDefinition(cursor);
                if (clang_Cursor_isNull(def) && name && strlen(name) > 0) {
                    printf("{\"file\":\"%s\",\"kind\":\"handle\",\"subkind\":\"opaque_struct\",\"name\":\"%s\"}\n",
                           short_filename, name);
                }
            }

            // **  Typedef Handles (typedef void *SDL_GLContext; oder ID-Handles) **
            else if (kind == CXCursor_TypedefDecl) {
                CXType underlying = clang_getTypedefDeclUnderlyingType(cursor);
                CXType canonical = clang_getCanonicalType(underlying);

                // Fall A: Pointer-Handles wie SDL_GLContext (typedef void *SDL_GLContext;)
                // if (canonical.kind == CXType_Pointer) {
                //     CXType pointee = clang_getPointeeType(canonical);
                //     // Nur void* abfangen (Funktionspointer-Typedefs wie SDL_AudioCallback ausschließen!)
                //     if (pointee.kind == CXType_Void) {
                //         printf("{\"file\":\"%s\",\"kind\":\"handle\",\"subkind\":\"pointer\",\"name\":\"%s\"}\n",
                //                short_filename, name);
                //     }
                // }
                if (canonical.kind == CXType_Pointer) {
                    CXType pointee = clang_getPointeeType(canonical);

                    // A: Void-Pointer Handle (wie SDL_GLContext)
                    if (pointee.kind == CXType_Void) {
                        printf("{\"file\":\"%s\",\"kind\":\"handle\",\"subkind\":\"pointer\",\"name\":\"%s\"}\n",
                               short_filename, name);
                    }
                    // B: Callback / Functionspointer (SDL_HintCallback)
                    else if (pointee.kind == CXType_FunctionProto) {
                        CXType returnType = clang_getResultType(pointee);
                        CXString retTypeStr = clang_getTypeSpelling(returnType);
                        int num_args = clang_getNumArgTypes(pointee);

                        printf("{\"file\":\"%s\",\"kind\":\"callback\",\"name\":\"%s\",\"return_type\":\"%s\",\"params\":[",
                               short_filename, name, clang_getCString(retTypeStr));

                        for (int i = 0; i < num_args; i++) {
                            CXType argType = clang_getArgType(pointee, i);
                            CXString argTypeStr = clang_getTypeSpelling(argType);

                            printf("{\"index\":%d,\"type\":\"%s\"}", i, clang_getCString(argTypeStr));
                            if (i < num_args - 1) {
                                printf(",");
                            }
                            clang_disposeString(argTypeStr);
                        }

                        printf("]}\n");
                        clang_disposeString(retTypeStr);
                    }
                }

                // ID-Handles like SDL_WindowID, SDL_JoystickID, SDL_AudioDeviceID
                else if (canonical.kind == CXType_UInt || canonical.kind == CXType_ULong || canonical.kind == CXType_ULongLong) {
                    size_t len = strlen(name);
                    if (len > 2 && strcmp(name + len - 2, "ID") == 0) {
                        CXString typeStr = clang_getTypeSpelling(underlying);
                        printf("{\"file\":\"%s\",\"kind\":\"handle\",\"subkind\":\"id\",\"name\":\"%s\",\"type\":\"%s\"}\n",
                               short_filename, name, clang_getCString(typeStr));
                        clang_disposeString(typeStr);
                    }
                }

            }
            // ** unions & union fields **
            else if (kind == CXCursor_UnionDecl && clang_isCursorDefinition(cursor)) {
                printf("{\"file\":\"%s\",\"kind\":\"union\",\"name\":\"%s\"}\n", short_filename, name);
            }
            else if (kind == CXCursor_FieldDecl && parentKind == CXCursor_UnionDecl) {
                CXString parentNameStr = clang_getCursorSpelling(parent);
                CXString fieldTypeStr = clang_getTypeSpelling(clang_getCursorType(cursor));

                printf("{\"file\":\"%s\",\"kind\":\"union_field\",\"union\":\"%s\",\"field\":\"%s\",\"type\":\"%s\"}\n",
                       short_filename, clang_getCString(parentNameStr), name, clang_getCString(fieldTypeStr));

                clang_disposeString(parentNameStr);
                clang_disposeString(fieldTypeStr);
            }


            clang_disposeString(nameStr);
        }

        clang_disposeString(path);
    }

    return CXChildVisit_Recurse;
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <SDL3_header_name.h>\n", argv[0]);
        fprintf(stderr, "Example:   %s SDL_keycode.h\n", argv[0]);
        return 1;
    }

    const char *header_to_include = argv[1];

    const char *args[] = {
        "-x", "c",
        "-std=c11",
        "-I/usr/include/SDL3"
    };

    char source_code[256];
    snprintf(source_code, sizeof(source_code), "#include <%s>\n", header_to_include);

    CXIndex index = clang_createIndex(0, 0);

    struct CXUnsavedFile unsaved_file;
    unsaved_file.Filename = "virtual_main.c";
    unsaved_file.Contents = source_code;
    unsaved_file.Length = strlen(source_code);

    CXTranslationUnit tu = clang_parseTranslationUnit(
        index,
        "virtual_main.c",
        args, sizeof(args) / sizeof(args[0]),
            &unsaved_file, 1,
            CXTranslationUnit_DetailedPreprocessingRecord);

    if (!tu) {
        fprintf(stderr, "Translation error!\n");
        clang_disposeIndex(index);
        return 1;
    }

    unsigned num_diagnostics = clang_getNumDiagnostics(tu);
    if (num_diagnostics > 0) {
        fprintf(stderr, "--- Clang Parser-Warnings/Errors ---\n");
        for (unsigned i = 0; i < num_diagnostics; ++i) {
            CXDiagnostic diag = clang_getDiagnostic(tu, i);
            CXString string = clang_formatDiagnostic(diag, clang_defaultDiagnosticDisplayOptions());
            fprintf(stderr, "%s\n", clang_getCString(string));
            clang_disposeString(string);
            clang_disposeDiagnostic(diag);
        }
        fprintf(stderr, "-------------------------------------\n");
    }

    // run AST
    clang_visitChildren(
        clang_getTranslationUnitCursor(tu), visit, NULL);

    clang_disposeTranslationUnit(tu);
    clang_disposeIndex(index);
    return 0;
}
