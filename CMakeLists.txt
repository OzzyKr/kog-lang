cmake_minimum_required(VERSION 4.1)
project(kog_lang)

set(CMAKE_CXX_STANDARD 20)

add_executable(kog src/main.cpp
        src/TokenType.h
        src/Token.h
        src/Scanner.cpp
        src/Scanner.h
        src/ErrorRep.cpp
        src/ErrorRep.h
        src/AstPrinter.h
        src/Parser.cpp
        src/Parser.h
        src/Interpreter.cpp
        src/Interpreter.h
        src/Environment.h
        src/Stringify.h
        src/Callable.h
        src/KogFunc.h
        src/UserFunc.h
        src/ReturnException.h
        src/Resolver.cpp
        src/Resolver.h
        src/KogClass.cpp
        src/KogClass.h
        src/KogInstance.cpp
        src/KogInstance.h
)

add_executable(kog_tests tests/ScannerTest.cpp
        src/TokenType.h
        src/Token.h
        src/Scanner.cpp
        src/Scanner.h
        src/ErrorRep.cpp
        src/ErrorRep.h
        src/Stringify.h
)

add_executable(generate_syntax_tree src/tools/SyntaxTreeMeta.cpp)