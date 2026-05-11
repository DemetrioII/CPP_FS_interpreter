#include "../include/AST.hpp"
#include <map>
#include <typeinfo>

template <class... Ts> struct overloaded : Ts... {
  using Ts::operator()...;
};

Value eval(const Expr &e, Environment &env) {
  return std::visit(
      overloaded{
          [&](const Int &i) -> Value { return Value::make_int(i.value); },
          [&](const Bool &b) -> Value { return Value::make_bool(b.value); },
          [&](const Var &v) { return env.lookup(v.name); },
          [&](const std::shared_ptr<Binary> &bin) {
            Value left = eval(bin->left, env);
            Value right = eval(bin->right, env);

            if (left.is_int() && right.is_int()) {
              int l = left.as_int(), r = right.as_int();

              switch (bin->op) {
              case Binary::Add:
                return Value::make_int(l + r);
              case Binary::Eq:
                return Value::make_bool(l == r);
              case Binary::Sub:
                return Value::make_int(l - r);
              case Binary::Div:
                return Value::make_int(l / r);
              case Binary::Lt:
                return Value::make_bool(l < r);
              case Binary::Mul:
                return Value::make_int(l * r);
              case Binary::Gt:
                return Value::make_bool(l > r);
              case Binary::Or:
                return Value::make_bool(l || r);
              case Binary::And:
                return Value::make_bool(l && r);
              }
            }

            throw std::runtime_error("binary op requires ints or bools");
          },
          [&](const std::shared_ptr<Lambda> &lam) -> Value {
            return Value::make_closure(lam->param, lam->body,
                                       std::make_shared<Environment>(env));
          },
          [&](const std::shared_ptr<App> &app) {
            Value func_val = eval(app->func, env);
            Value arg_val = eval(app->arg, env);

            if (!func_val.is_closure())
              throw std::runtime_error("applying non-function");

            Environment call_env(*func_val.as_closure().env);
            call_env.bind(func_val.as_closure().param, arg_val);

            return eval(func_val.as_closure().body, call_env);
          },
          [&](const std::shared_ptr<If> &iff) {
            Value cond = eval(iff->condition, env);

            if (!cond.is_bool())
              throw std::runtime_error("condition must be bool");

            return cond.as_bool() ? eval(iff->then_branch, env)
                                  : eval(iff->else_branch, env);
          },
          [&](const std::shared_ptr<Let> &let) {
            Value val = eval(let->value, env);
            Environment new_env(env);
            new_env.bind(let->name, val);
            return eval(let->body, new_env);
          },
          [&](const std::shared_ptr<Tuple> &tuple) {
            std::vector<Value> elements;

            for (const auto &expr : tuple->elements)
              elements.push_back(eval(expr, env));

            return Value::make_tuple(std::move(elements));
          }},
      e);
}
