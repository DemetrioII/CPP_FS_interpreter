#include <map>
#include <memory>
#include <string>
#include <variant>
#include <vector>

struct Let;
struct Lambda;
struct Binary;
struct App;
struct Environment;
struct If;
struct Tuple;

struct Int {
  int value;

  Int(int i) : value(i) {}
};
struct Bool {
  bool value;

  Bool(bool b) : value(b) {}
};
struct Var {
  std::string name;

  Var(const std::string &s) : name(s) {}
};

using Expr =
    std::variant<Int, Bool, Var, std::shared_ptr<Binary>, std::shared_ptr<If>,
                 std::shared_ptr<Lambda>, std::shared_ptr<App>,
                 std::shared_ptr<Let>, std::shared_ptr<Tuple>>;

struct Value {
  enum class Kind { Int, Bool, Closure, Tuple, Unit };

  struct Closure {
    std::string param;
    Expr body;
    std::shared_ptr<Environment> env;
  };

  std::vector<Value> tuple_val;

  Kind kind;

  std::variant<int, bool, Closure> val;

  static Value make_int(int v) { return {.val = v}; }

  static Value make_bool(bool v) { return {.val = v}; }

  static Value make_closure(const std::string &param, Expr body,
                            std::shared_ptr<Environment> env) {
    return Value{.val = Closure{.param = param, .body = body, .env = env}};
  }

  static Value make_tuple(std::vector<Value> &&tuple) {
    return {.tuple_val = std::move(tuple)};
  }

  int as_int() { return *std::get_if<int>(&val); }

  bool as_bool() { return *std::get_if<bool>(&val); }

  Closure as_closure() { return *std::get_if<Closure>(&val); }

  bool is_int() {
    if (auto *v = std::get_if<int>(&val)) {
      return true;
    }
    return false;
  }

  bool is_bool() {
    if (auto *v = std::get_if<int>(&val)) {
      return true;
    }
    return false;
  }

  bool is_closure() {
    if (auto *v = std::get_if<Closure>(&val)) {
      return true;
    }
    return false;
  }
};

struct Binary {
  enum Op { Add, Sub, Mul, Div, Eq, Lt, Gt, And, Or } op;
  Expr left;
  Expr right;

  Binary(char o, Expr &l, Expr &r) : left(l), right(r) {
    switch (o) {
    case '+':
      op = Add;
      break;

    default:
      return;
    }
  }
};

struct Environment {
  std::map<std::string, Value> env;
  Environment *parent;

  Value lookup(const std::string &s) { return env[s]; }

  void bind(const std::string &s, Value &arg_val) { env[s] = arg_val; }
};

struct If {
  Expr condition;
  Expr then_branch;
  Expr else_branch;
};

struct Lambda {
  std::string param;
  Expr body;
};

struct App {
  Expr func;
  Expr arg;
};

struct Let {
  std::string name;
  Expr value;
  Expr body;
};

struct Tuple {
  std::vector<Expr> elements;
};
