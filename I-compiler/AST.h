#pragma once
#include <iostream>
#include "Token.h"
#include <vector>
#include <string>
using namespace std;
#include <cctype>
#include <stdexcept>
class Node {
public:
    virtual ~Node() = default;
};

class OUTPUT :public Node
{
   
public:
    bool ln;
    unique_ptr<Node> arguments;
    OUTPUT(string_view key, unique_ptr<Node> arg)
    {
        ln = key == "coutln"sv;
        arguments = move(arg);
    }
    
};

template <typename T> 
class Argument : public Node
{
public:
    T value;
     Argument(T value)
    {
         this->value = value;
    }
};