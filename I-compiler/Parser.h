#pragma once
#include "Token.h"
#include "AST.h"
#include "Split.h"
class Parser
{
	size_t pos = 0;
	Token tokens;

public:
	vector<unique_ptr<Node>> AST;
	Parser(Token tokens) : tokens(std::move(tokens)){}
	void parse_program()
	{
		while (!is_at_end())
		{
			if (current_val() == "cout" || current_val() == "coutln")
				AST.push_back(pars_print());
			else
			{
				throw std::runtime_error("Синтаксическая ошибка возле: " + string(current_val()));
			}
		}
	}


private:
	bool is_at_end(int n = 0) const
	{
		return pos+n >= tokens.values.size();
	}
	const string_view current_val() const {

		if (is_at_end()) return "";
		return tokens.values[pos];

	}
	TokenType const current_type() const{
		if (is_at_end())return TokenType::END_STR;
		return tokens.types[pos];

	}
	void advance()
	{
		if (!is_at_end()) pos++;
	}
	void expect(TokenType expected_type, const std::string& expected_val = "") {
		if (is_at_end() || current_type() != expected_type ||
			(!expected_val.empty() && current_val() != expected_val)) {
			throw std::runtime_error("Синтаксическая ошибка возле: " +string(current_val()));
		}
		advance();
	}
	const string_view peek_next() const {
		if (is_at_end(1)) return "";
		return tokens.values[pos+1];
	}
	unique_ptr<Node> pars_print()
	{
		string_view key = current_val();
		advance();
		expect(TokenType::BRACKET, "(");
		unique_ptr<Node> arg;

		switch (current_type())
		{
		case TokenType::LITERAL_STRING:
			arg = make_unique<Argument <string_view>>(current_val());
			advance();
		case TokenType::LITERAL_INT:
		    arg = make_unique<Argument<int>>(to_int(current_val()));
			advance();
				break;
        case TokenType::LITERAL_BOOL:
            arg = make_unique<Argument<int>>(current_val() == "true"? 1:0);
			advance();
				break;


		default:
		throw std::runtime_error("Синтаксическая ошибка возле: " + string(current_val()));
			break;

		}
		expect(TokenType::BRACKET, ")");
		expect(TokenType::END_STR, ";");
		return make_unique<OUTPUT>(key, move(arg));

	}

};

