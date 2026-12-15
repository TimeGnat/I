#pragma once
#include <fstream>
#include <string>
#include <string_view>
#include <vector>
#include <memory>
#include "AST.h"
#include "Split.h"
class CodeGen {
    std::vector<std::string> global_strings;
    std::string body_ir;

    // Очищаем строку от внешних кавычек лексера и заменяем перенос строки на LLVM-код \0A
    std::string format_string(std::string_view raw, bool add_newline, size_t& byte_len) {
        if (raw.size() >= 2 && raw.front() == '"' && raw.back() == '"') {
            raw.remove_prefix(1);
            raw.remove_suffix(1);
        }

        std::string res;
        byte_len = 0;

        for (char c : raw) {
            if (c == '\\') {
                res += "\\5C";
                byte_len++;
            }
            else if (c == '"') {
                res += "\\22";
                byte_len++;
            }
            else {
                res += c;
                byte_len++;
            }
        }

        if (add_newline) {
            res += "\\0A";
            byte_len++;
        }

        res += "\\00"; // Обязательный нуль-терминатор для C-функции printf
        byte_len++;
        return res;
    }

public:
    void generate(const std::vector<std::unique_ptr<Node>>& ast, const std::string& filename) {
        global_strings.clear();
        body_ir.clear();

        for (const auto& node : ast) {
            // Проверяем, является ли узел командой вывода OUTPUT
            if (auto* out = dynamic_cast<const OUTPUT*>(node.get())) {
                // Достаём строковый аргумент внутри OUTPUT
                if (auto* str_arg = dynamic_cast<const Argument<std::string_view>*>(out->arguments.get())) {
                    size_t len = 0;
                    std::string formatted = format_string(str_arg->value, out->ln, len);
                    size_t str_id = global_strings.size();

                    // Объявляем глобальную константу строки в LLVM IR
                    global_strings.push_back(
                        "@.str." + std::to_string(str_id) + " = private unnamed_addr constant [" +
                        std::to_string(len) + " x i8] c\"" + formatted + "\", align 1"
                    );

                    // Генерируем вызов printf внутри main
                    body_ir += "  call i32 (ptr, ...) @printf(ptr @.str." + std::to_string(str_id) + ")\n";
                }
                else if (auto* int_arg = dynamic_cast<const Argument<int>*>(out->arguments.get()))
                {
                    size_t str_id = global_strings.size();

                    // Формат "%d\n\0" (4 байта) для coutln или "%d\0" (3 байта) для cout
                    if (out->ln) {
                        global_strings.push_back(
                        "@.str." + std::to_string(str_id) + " = private unnamed_addr constant [4 x i8] c\"%d\\0A\\00\", align 1"
                        );
                    } else {
                        global_strings.push_back(
                        "@.str." + std::to_string(str_id) + " = private unnamed_addr constant [3 x i8] c\"%d\\00\", align 1"
                            );
                    }// Передаём шаблон формата первым аргументом и само число (int_arg->value) вторым
                body_ir += "  call i32 (ptr, ...) @printf(ptr @.str." + std::to_string(str_id) +
               ", i32 " + std::to_string(int_arg->value) + ")\n";
                }
            }
        }

        // Записываем итоговый LLVM IR в файл
        std::ofstream out_file(filename);
        out_file << "; Сгенерировано компилятором I\n";
        out_file << "declare i32 @printf(ptr, ...)\n\n";

        for (const auto& g : global_strings) {
            out_file << g << "\n";
        }

        out_file << "\ndefine i32 @main() {\n";
        out_file << "entry:\n";
        out_file << body_ir;
        out_file << "  ret i32 0\n";
        out_file << "}\n";
    }
};
