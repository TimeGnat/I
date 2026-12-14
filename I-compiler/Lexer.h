#pragma once
#include <string>
#include <string_view>
#include <vector>
#include "Token.h"
#include "Split.h"

class Lexer
{
    std::string text;
    Token token;

public:
    void SetText(std::string src)
    {
        text = std::move(src);
    }

    Token tokenize()
    {
        token.clear_tokens();
        token.reserve();
        pars_all(text);
        return std::move(token);
    }

private:
    void pars_all(std::string_view src)
    {
        size_t i = 0;
        while (i < src.size())
        {
            char c = src[i];

            // 1. Пробельные символы и переносы строк
            if (c == ' ' || c == '\n' || c == '\r' || c == '\t')
            {
                ++i;
                continue;
            }

            // 2. Строковые литералы "..."
            if (c == '"')
            {
                size_t start = i++;
                while (i < src.size() && src[i] != '"')
                {
                    ++i;
                }
                if (i < src.size() && src[i] == '"')
                {
                    ++i; // включаем закрывающую кавычку
                }
                toker(src.substr(start, i - start));
                continue;
            }

            // 3. Операторы (двойные и одиночные)
            if (c == '=' || c == '+' || c == '-' || c == '*' || c == '/' ||
                c == '>' || c == '<' || c == '!' || c == '&' || c == '|')
            {
                if (i + 1 < src.size())
                {
                    char next = src[i + 1];
                    if ((c == '>' && next == '>') || (c == '<' && next == '<') ||
                        (c == '=' && next == '=') || (c == '!' && next == '=') ||
                        (c == '<' && next == '=') || (c == '>' && next == '=') ||
                        (c == '&' && next == '&') || (c == '|' && next == '|'))
                    {
                        toker(src.substr(i, 2));
                        i += 2;
                        continue;
                    }
                }
                toker(src.substr(i, 1));
                ++i;
                continue;
            }

            // 4. Разделители и скобки
            if (c == '.' || c == '(' || c == ')' || c == ';' || c == ',' ||
                c == '{' || c == '}' || c == '[' || c == ']')
            {
                toker(src.substr(i, 1));
                ++i;
                continue;
            }

            // 5. Слова, ключевые слова и числа
            size_t start = i;
            while (i < src.size())
            {
                char ch = src[i];
                if (ch == ' ' || ch == '\n' || ch == '\r' || ch == '\t' ||
                    ch == '"' || ch == '=' || ch == '+' || ch == '-' || ch == '*' || ch == '/' ||
                    ch == '>' || ch == '<' || ch == '!' || ch == '&' || ch == '|' ||
                    ch == '.' || ch == '(' || ch == ')' || ch == ';' || ch == ',' ||
                    ch == '{' || ch == '}' || ch == '[' || ch == ']')
                {
                    break;
                }
                ++i;
            }
            toker(src.substr(start, i - start));
        }
    }

    void toker(std::string_view tok)
    {
        if (tok == "cout" || tok == "coutln" || tok == "cin" || tok == "if" || tok == "while")
            token.SaveToken(TokenType::KEYWORD, tok);
        else if (tok == "(" || tok == ")" || tok == "{" || tok == "}" || tok == "[" || tok == "]")
            token.SaveToken(TokenType::BRACKET, tok);
        else if (!tok.empty() && tok.front() == '"' && tok.back() == '"')
            token.SaveToken(TokenType::LITERAL_STRING, tok);
        else if (tok == ";")
            token.SaveToken(TokenType::END_STR, tok);
        else if (tok == ".")
            token.SaveToken(TokenType::POINT, tok);
        else if (tok == "int" || tok == "bool" || tok == "char" || tok == "float" || tok == "double")
            token.SaveToken(TokenType::TYPE_NAME, tok);
        else if (tok == "=" || tok == "-" || tok == "+" || tok == "*" || tok == "/" || tok == ">>" || tok == "<<")
            token.SaveToken(TokenType::OPERATOR, tok);
        else if (tok == "true" || tok == "false")
            token.SaveToken(TokenType::LITERAL_BOOL, tok);
        else if (tok == "==" || tok == "!=" || tok == "<" || tok == ">" || tok == "<=" || tok == ">=")
            token.SaveToken(TokenType::COMPARISON, tok);
        else if (tok == "!" || tok == "&&" || tok == "||")
            token.SaveToken(TokenType::LOGICAL, tok);
        else if (is_number(tok))
            token.SaveToken(TokenType::NUMBER, tok);
        else
            token.SaveToken(TokenType::IDENTIFIER, tok);
    }
};
