#include <iostream>
#include <fstream>
#include <chrono>
#include <cstdlib>
#include "Lexer.h"
#include "Parser.h"
#include "CodeGen.h"

using namespace std;

int main() {
    auto start = std::chrono::high_resolution_clock::now();
    setlocale(LC_ALL, "Russian");
    std::string text;

    {
        ifstream file("example.i", ios::binary | ios::ate);
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);
        if (!file.is_open()) {
            cout << "File is not found\n";
            return 0;
        }

        std::streamsize size = file.tellg();
        file.seekg(0, std::ios::beg);
        if (size > 0) {
            text.resize(size);
            file.read(text.data(), size);
        }
    }

    Lexer lexer;
    lexer.SetText(text);

    Parser parser(lexer.tokenize());
    parser.parse_program(); // 1. Строим AST

    CodeGen codegen;
    codegen.generate(parser.AST, "output.ll"); // 2. Генерируем LLVM IR

    auto end = std::chrono::high_resolution_clock::now();
    std::cout << "Время компиляции фронтенда: "
        << std::chrono::duration_cast<std::chrono::microseconds>(end - start).count()
        << " микросекунд\n";

    // 3. Собираем нативный .exe через Clang (если установлен в системе)
    int res = std::system("clang output.ll -o app.exe");
    if (res == 0) {
        std::cout << "Сборка app.exe завершена успешно!\n";
        system("app.exe");
    }

    return 0;
}
