/// Sabre Includes
#include "sabre/engine/dispatch.hpp"

/// Builtin Includes
#include "sabre/builtins/_inline/assert.ipp"

//  TYPEDEFS  //

#define SABRE_XX_STATICS_DEFINE(N, ...) $_FWD(Sabre::Builtins::Static, static Value::Any N(Isolate *, const Args &))
#include "sabre/builtins/object/_defines/statics.def"

//  PUBLIC METHODS  //

Sabre::Value::Any Sabre::Builtins::Static::get(Isolate *isolate, const Args &args) {
  // ensure correct input conditions
  SABRE_MM_ASSERT_ARGC(isolate, args.size(), 2);
  SABRE_MM_ASSERT_TYPEOF(isolate, String::Any, args[1]);

  // get the associated values now
  auto self = args[0];
  auto key = args.at<String::Any>(1);

  // pre-ensure that we return nothing if the key is missing
  if (self.is<Object::Instance>()) {
    auto &fields = self.as<Object::Instance>().fields();
    if (!fields.contains(key.symbol())) return Value::Void();
  }

  // attempt getting the required value now
  return Engine::Dispatch::getter(isolate, self, key.symbol());
}

Sabre::Value::Any Sabre::Builtins::Static::set(Isolate *isolate, const Args &args) {
  // ensure correct input conditions
  SABRE_MM_ASSERT_ARGC(isolate, args.size(), 3);
  SABRE_MM_ASSERT_TYPEOF(isolate, String::Any, args[1]);

  // get the associated values now
  auto self = args[0], value = args[2];
  auto key = args.at<String::Any>(1);

  // pre-ensure that we can assign a value if missing
  if (self.is<Object::Instance>()) {
    auto &fields = self.as<Object::Instance>().fields();
    if (!fields.contains(key.symbol())) {
      auto &&reference = Member::Factory::reference(key.view(), value);
      return (fields.emplace(key.symbol(), std::move(reference)), value);
    }
  }

  // attempt getting the required value now
  return Engine::Dispatch::setter(isolate, self, value, key.symbol());
}

Sabre::Value::Any Sabre::Builtins::Static::has(Isolate *isolate, const Args &args) {
  // ensure correct input conditions
  SABRE_MM_ASSERT_ARGC(isolate, args.size(), 2);
  SABRE_MM_ASSERT_TYPEOF(isolate, Object::Instance, args[0]);
  SABRE_MM_ASSERT_TYPEOF(isolate, String::Any, args[1]);

  // get the associated values now
  auto self = args.at<Object::Instance>(0);
  auto key = args.at<String::Any>(1);

  // determine if the key actually exists now
  return Value::Boolean(self.fields().contains(key.symbol()));
}

Sabre::Value::Any Sabre::Builtins::Static::drop(Isolate *isolate, const Args &args) {
  // ensure correct input conditions
  SABRE_MM_ASSERT_ARGC(isolate, args.size(), 2);
  SABRE_MM_ASSERT_TYPEOF(isolate, Object::Instance, args[0]);
  SABRE_MM_ASSERT_TYPEOF(isolate, String::Any, args[1]);

  // get the associated values now
  auto self = args.at<Object::Instance>(0);
  auto key = args.at<String::Any>(1);

  // attempt removing the key from this value now
  return Value::Boolean(self.fields().erase(key.symbol()));
}

Sabre::Value::Any Sabre::Builtins::Static::keys(Isolate *isolate, const Args &args) {
  // ensure correct input conditions
  SABRE_MM_ASSERT_ARGC(isolate, args.size(), 1);
  SABRE_MM_ASSERT_TYPEOF(isolate, Object::Instance, args[0]);

  // get the associated values now
  auto self = args.at<Object::Instance>(0);

  // split into a simple iterable view
  auto predicate = [&](auto &&reference) -> Value::Any { return String::Any(isolate, reference->key()); };
  auto keys = $::Ranges::To(self.fields() | std::views::values | std::views::transform(predicate));

  // and convert into a suitable list result now
  return isolate->create<Iterable::List>(keys);
}

//  PRIVATE METHODS  //

Sabre::Value::Any
Sabre::Builtins::Wrapper<Sabre::Object::Instance>::m_globals(Isolate *isolate, const Object::Class &self) {
#define SABRE_XX_STATICS_DEFINE(N, ...)                                                \
  self.statics().emplace(#N, Member::Factory::native(isolate, Static::N, name(), #N));
#include "sabre/builtins/object/_defines/statics.def"

  // and return the resulting instance
  return self;
}
