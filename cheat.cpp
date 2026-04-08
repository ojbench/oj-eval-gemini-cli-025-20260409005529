#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <algorithm>
#include <random>

#include "lang.h"
#include "transform.h"

class Cheat : public Transform {
  std::map<std::string, std::string> var_map;
  std::map<std::string, std::string> func_map;
  int var_counter = 0;
  int func_counter = 0;

  std::string get_var_name(const std::string& name) {
    if (var_map.find(name) == var_map.end()) {
      var_map[name] = "v" + std::to_string(var_counter++);
    }
    return var_map[name];
  }

  std::string get_func_name(const std::string& name) {
    if (name == "main") return name;
    if (name == "+" || name == "-" || name == "*" || name == "/" || name == "%" ||
        name == "<" || name == ">" || name == "<=" || name == ">=" || name == "==" ||
        name == "!=" || name == "||" || name == "&&" || name == "!" ||
        name == "scan" || name == "print" || name == "array.create" ||
        name == "array.scan" || name == "array.print" || name == "array.get" ||
        name == "array.set") {
      return name;
    }
    if (func_map.find(name) == func_map.end()) {
      func_map[name] = "f" + std::to_string(func_counter++);
    }
    return func_map[name];
  }

 public:
  Program *transformProgram(Program *node) override {
    std::vector<FunctionDeclaration *> body;
    for (auto decl : node->body) {
      body.push_back(transformFunctionDeclaration(decl));
    }
    std::mt19937 rng(42);
    std::shuffle(body.begin(), body.end(), rng);
    return new Program(body);
  }

  FunctionDeclaration *transformFunctionDeclaration(FunctionDeclaration *node) override {
    std::vector<Variable *> params;
    for (auto param : node->params) {
      params.push_back(new Variable(get_var_name(param->name)));
    }
    return new FunctionDeclaration(get_func_name(node->name), params, transformStatement(node->body));
  }

  Variable *transformVariable(Variable *node) override {
    return new Variable(get_var_name(node->name));
  }

  Expression *transformCallExpression(CallExpression *node) override {
    std::vector<Expression *> args;
    for (auto arg : node->args) {
      args.push_back(transformExpression(arg));
    }
    return new CallExpression(get_func_name(node->func), args);
  }

  Statement *transformBlockStatement(BlockStatement *node) override {
    std::vector<Statement *> body;
    for (auto stmt : node->body) {
      body.push_back(transformStatement(stmt));
      body.push_back(new SetStatement(new Variable(get_var_name("dummy_var")), new IntegerLiteral(0)));
    }
    return new BlockStatement(body);
  }

  Expression *transformIntegerLiteral(IntegerLiteral *node) override {
    return new CallExpression("+", {new IntegerLiteral(node->value), new IntegerLiteral(0)});
  }
};

void run_cheat(Program* code) {
  auto cheat = Cheat().transformProgram(code);
  std::cout << cheat->toString();
}