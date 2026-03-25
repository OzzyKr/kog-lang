//
// ScannerTest.cpp
// Run this to verify your scanner is working correctly
//

#include <iostream>
#include <string>
#include <vector>
#include "../src/Scanner.h"

// ---- tiny test harness ------------------------------------------------------

static int passed = 0;
static int failed = 0;

void expect(const std::string& label, bool condition) {
    if (condition) {
        std::cout << "  [PASS] " << label << "\n";
        passed++;
    } else {
        std::cout << "  [FAIL] " << label << "\n";
        failed++;
    }
}

void summary() {
    std::cout << "\n" << passed << " passed, " << failed << " failed.\n";
}

// ---- helpers ----------------------------------------------------------------

std::vector<Token> scan(const std::string& source) {
    Scanner s(source);
    return s.scanTokens();
}

TokenType typeAt(const std::vector<Token>& tokens, int i) {
    return tokens[i].type;
}

std::string lexemeAt(const std::vector<Token>& tokens, int i) {
    return tokens[i].lexeme;
}

// ---- tests ------------------------------------------------------------------

void testSingleCharTokens() {
    std::cout << "\n--- Single character tokens ---\n";
    auto tokens = scan("+-*/(){},.");

    expect("PLUS",        typeAt(tokens, 0) == TokenType::PLUS);
    expect("MINUS",       typeAt(tokens, 1) == TokenType::MINUS);
    expect("STAR",        typeAt(tokens, 2) == TokenType::STAR);
    expect("SLASH",       typeAt(tokens, 3) == TokenType::SLASH);
    expect("LEFT_PAREN",  typeAt(tokens, 4) == TokenType::LEFT_PAREN);
    expect("RIGHT_PAREN", typeAt(tokens, 5) == TokenType::RIGHT_PAREN);
    expect("LEFT_BRACE",  typeAt(tokens, 6) == TokenType::LEFT_BRACE);
    expect("RIGHT_BRACE", typeAt(tokens, 7) == TokenType::RIGHT_BRACE);
    expect("COMMA",       typeAt(tokens, 8) == TokenType::COMMA);
    expect("DOT",         typeAt(tokens, 9) == TokenType::DOT);
    expect("EOF at end",  typeAt(tokens, 10) == TokenType::END_OF_FILE);
}

void testTwoCharTokens() {
    std::cout << "\n--- Two character tokens ---\n";
    auto tokens = scan("! != = == < <= > >=");

    expect("BANG",            typeAt(tokens, 0) == TokenType::BANG);
    expect("BANG_EQUAL",      typeAt(tokens, 1) == TokenType::BANG_EQUAL);
    expect("EQUAL",           typeAt(tokens, 2) == TokenType::EQUAL);
    expect("EQUAL_EQUAL",     typeAt(tokens, 3) == TokenType::EQUAL_EQUAL);
    expect("LESS",            typeAt(tokens, 4) == TokenType::LESS);
    expect("LESS_EQUAL",      typeAt(tokens, 5) == TokenType::LESS_EQUAL);
    expect("GREATER",         typeAt(tokens, 6) == TokenType::GREATER);
    expect("GREATER_EQUAL",   typeAt(tokens, 7) == TokenType::GREATER_EQUAL);
}

void testStrings() {
    std::cout << "\n--- Strings ---\n";
    auto tokens = scan("\"hello\"");

    expect("STRING type",   typeAt(tokens, 0) == TokenType::STRING);
    expect("STRING value",  std::get<std::string>(tokens[0].literal) == "hello");
    expect("STRING lexeme", lexemeAt(tokens, 0) == "\"hello\"");
}

void testNumbers() {
    std::cout << "\n--- Numbers ---\n";
    auto intTokens = scan("42");
    auto floatTokens = scan("3.14");

    expect("integer type",  typeAt(intTokens, 0)   == TokenType::NUMBER);
    expect("integer value", std::get<double>(intTokens[0].literal) == 42.0);
    expect("float type",    typeAt(floatTokens, 0) == TokenType::NUMBER);
    expect("float value",   std::get<double>(floatTokens[0].literal) == 3.14);
}

void testKeywords() {
    std::cout << "\n--- Keywords ---\n";
    auto tokens = scan("and class if while true false nil var for fun");

    expect("and",   typeAt(tokens, 0) == TokenType::AND);
    expect("class", typeAt(tokens, 1) == TokenType::CLASS);
    expect("if",    typeAt(tokens, 2) == TokenType::IF);
    expect("while", typeAt(tokens, 3) == TokenType::WHILE);
    expect("true",  typeAt(tokens, 4) == TokenType::TRUE);
    expect("false", typeAt(tokens, 5) == TokenType::FALSE);
    expect("nil",   typeAt(tokens, 6) == TokenType::NIL);
    expect("var",   typeAt(tokens, 7) == TokenType::VAR);
    expect("for",   typeAt(tokens, 8) == TokenType::FOR);
    expect("function",   typeAt(tokens, 9) == TokenType::FUNCTION);
}

void testIdentifiers() {
    std::cout << "\n--- Identifiers ---\n";
    auto tokens = scan("foo _bar myVar123");

    expect("foo type",      typeAt(tokens, 0) == TokenType::IDENTIFIER);
    expect("foo lexeme",    lexemeAt(tokens, 0) == "foo");
    expect("_bar type",     typeAt(tokens, 1) == TokenType::IDENTIFIER);
    expect("myVar123 type", typeAt(tokens, 2) == TokenType::IDENTIFIER);
}

void testComments() {
    std::cout << "\n--- Comments ---\n";
    auto tokens = scan("+ // this is ignored\n-");

    expect("PLUS before comment", typeAt(tokens, 0) == TokenType::PLUS);
    expect("MINUS after comment", typeAt(tokens, 1) == TokenType::MINUS);
    expect("only 3 tokens",       tokens.size() == 3); // PLUS, MINUS, EOF
}

void testWhitespace() {
    std::cout << "\n--- Whitespace ---\n";
    auto tokens = scan("  +   -  ");

    expect("whitespace ignored", tokens.size() == 3); // PLUS, MINUS, EOF
}

void testLineTracking() {
    std::cout << "\n--- Line tracking ---\n";
    auto tokens = scan("+\n+\n+");

    expect("line 1", tokens[0].line == 1);
    expect("line 2", tokens[1].line == 2);
    expect("line 3", tokens[2].line == 3);
}

void testMultilineString() {
    std::cout << "\n--- Multiline string ---\n";
    auto tokens = scan("\"hello\nworld\"");

    expect("multiline STRING type",  typeAt(tokens, 0) == TokenType::STRING);
    expect("multiline STRING value", std::get<std::string>(tokens[0].literal) == "hello\nworld");
}

void testExpression() {
    std::cout << "\n--- Full expression ---\n";
    auto tokens = scan("var x = 10 + 2.5;");

    expect("var",    typeAt(tokens, 0) == TokenType::VAR);
    expect("x",      typeAt(tokens, 1) == TokenType::IDENTIFIER);
    expect("=",      typeAt(tokens, 2) == TokenType::EQUAL);
    expect("10",     typeAt(tokens, 3) == TokenType::NUMBER);
    expect("+",      typeAt(tokens, 4) == TokenType::PLUS);
    expect("2.5",    typeAt(tokens, 5) == TokenType::NUMBER);
    expect(";",      typeAt(tokens, 6) == TokenType::SEMICOLON);
    expect("EOF",    typeAt(tokens, 7) == TokenType::END_OF_FILE);
}

// ---- entry ------------------------------------------------------------------

int main() {
    std::cout << "=== Scanner Tests ===\n";

    testSingleCharTokens();
    testTwoCharTokens();
    testStrings();
    testNumbers();
    testKeywords();
    testIdentifiers();
    testComments();
    testWhitespace();
    testLineTracking();
    testMultilineString();
    testExpression();

    summary();
    return failed > 0 ? 1 : 0;
}//
// Created by Ozan Kranda on 04.03.2026.
//