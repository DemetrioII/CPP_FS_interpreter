#include "../include/AST.hpp"
#include <map>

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

            int l = *std::get_if<int>(&left.val);
            int r = *std::get_if<int>(&right.val);
            switch (bin->op) {
            case Binary::Add:
              return Value::make_int(l + r);
            default:
              return Value::make_int(0);
            }
            //}
          },
          [&](const std::shared_ptr<Lambda> &lam) -> Value {
            return Value::make_closure(lam->param, lam->body,
                                       std::make_shared<Environment>(env));
          },
          [&](const std::shared_ptr<App> &app) {
            Value func_val = eval(app->func, env);
            Value arg_val = eval(app->arg, env);

            return Value::make_int(0);
          },
          [&](const std::shared_ptr<If> &iff) {
            Value cond = eval(iff->condition, env);

            return Value::make_int(0);
          },
          [&](const std::shared_ptr<Let> &let) { return Value::make_int(0); },
          [&](const std::shared_ptr<Tuple> &tuple) {
            return Value::make_int(0);
          }},
      e);
}
