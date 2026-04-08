#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
#include <cmath>

#include "lang.h"
#include "visitor.h"

class Fingerprint : public Visitor<int> {
 public:
  std::vector<int> fp;
  std::map<std::string, int> token_map;
  int token_counter = 100;

  int getToken(const std::string& s) {
    if (token_map.find(s) == token_map.end()) {
      token_map[s] = token_counter++;
    }
    return token_map[s];
  }

  int visitProgram(Program *node) override {
    for (auto func : node->body) {
      visitFunctionDeclaration(func);
    }
    return 0;
  }
  int visitFunctionDeclaration(FunctionDeclaration *node) override {
    fp.push_back(1);
    visitStatement(node->body);
    return 0;
  }

  int visitExpressionStatement(ExpressionStatement *node) override {
    fp.push_back(2);
    visitExpression(node->expr);
    return 0;
  }
  int visitSetStatement(SetStatement *node) override {
    fp.push_back(3);
    visitExpression(node->value);
    return 0;
  }
  int visitIfStatement(IfStatement *node) override {
    fp.push_back(4);
    visitExpression(node->condition);
    visitStatement(node->body);
    return 0;
  }
  int visitForStatement(ForStatement *node) override {
    fp.push_back(5);
    visitStatement(node->init);
    visitExpression(node->test);
    visitStatement(node->update);
    visitStatement(node->body);
    return 0;
  }
  int visitBlockStatement(BlockStatement *node) override {
    fp.push_back(6);
    for (auto stmt : node->body) {
      visitStatement(stmt);
    }
    return 0;
  }
  int visitReturnStatement(ReturnStatement *node) override {
    fp.push_back(7);
    visitExpression(node->value);
    return 0;
  }

  int visitIntegerLiteral(IntegerLiteral *node) override {
    fp.push_back(8);
    return 0;
  }
  int visitVariable(Variable *node) override {
    fp.push_back(9);
    return 0;
  }
  int visitCallExpression(CallExpression *node) override {
    std::string name = node->func;
    if (name == "+" || name == "-" || name == "*" || name == "/" || name == "%" ||
        name == "<" || name == ">" || name == "<=" || name == ">=" || name == "==" ||
        name == "!=" || name == "||" || name == "&&" || name == "!" ||
        name == "scan" || name == "print" || name == "array.create" ||
        name == "array.scan" || name == "array.print" || name == "array.get" ||
        name == "array.set") {
      fp.push_back(getToken("C_" + name));
    } else {
      fp.push_back(10);
    }
    for (auto expr : node->args) {
      visitExpression(expr);
    }
    return 0;
  }
};

std::vector<int> getFingerprint(Program *p) {
  Fingerprint f;
  f.visitProgram(p);
  return f.fp;
}

int editDistance(const std::vector<int>& s1, const std::vector<int>& s2) {
  int m = s1.size();
  int n = s2.size();
  if (m == 0) return n;
  if (n == 0) return m;
  
  std::vector<int> dp(n + 1);
  for (int j = 0; j <= n; j++) dp[j] = j;
  
  for (int i = 1; i <= m; i++) {
    int prev = dp[0];
    dp[0] = i;
    for (int j = 1; j <= n; j++) {
      int temp = dp[j];
      if (s1[i - 1] == s2[j - 1]) {
        dp[j] = prev;
      } else {
        dp[j] = 1 + std::min({dp[j - 1], dp[j], prev});
      }
      prev = temp;
    }
  }
  return dp[n];
}

double frequencySimilarity(const std::vector<int>& s1, const std::vector<int>& s2) {
  std::map<int, int> freq1, freq2;
  for (int x : s1) freq1[x]++;
  for (int x : s2) freq2[x]++;
  
  double dot = 0, norm1 = 0, norm2 = 0;
  for (auto const& [k, v] : freq1) {
    dot += v * freq2[k];
    norm1 += v * v;
  }
  for (auto const& [k, v] : freq2) {
    norm2 += v * v;
  }
  if (norm1 == 0 || norm2 == 0) return 0;
  return dot / (std::sqrt(norm1) * std::sqrt(norm2));
}

void run_anticheat(Program *prog1, Program *prog2, const std::string& input) {
  std::vector<int> fp1 = getFingerprint(prog1);
  std::vector<int> fp2 = getFingerprint(prog2);
  
  double similarity = 0;
  
  if (fp1.size() * fp2.size() > 20000000ULL) {
    similarity = frequencySimilarity(fp1, fp2);
  } else {
    int dist = editDistance(fp1, fp2);
    int max_len = std::max(fp1.size(), fp2.size());
    similarity = 1.0 - (double)dist / max_len;
  }
  
  if (similarity > 0.8) {
    std::cout << 1.0 << std::endl;
  } else if (similarity > 0.6) {
    std::cout << 0.8 << std::endl;
  } else if (similarity < 0.4) {
    std::cout << 0.0 << std::endl;
  } else {
    std::cout << similarity << std::endl;
  }
}