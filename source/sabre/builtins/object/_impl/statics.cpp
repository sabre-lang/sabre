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
  auto key = args.at<String::Any>(1);

  // attempt getting the required value now
  return Engine::Dispatch::getter(isolate, args[0], key.symbol());
}

//  PUBLIC METHODS  //

Sabre::Value::Any Sabre::Builtins::Static::set(Isolate *isolate, const Args &args) {
  // ensure correct input conditions
  SABRE_MM_ASSERT_ARGC(isolate, args.size(), 3);
  SABRE_MM_ASSERT_TYPEOF(isolate, String::Any, args[1]);

  // get the associated values now
  auto key = args.at<String::Any>(1);

  // attempt getting the required value now
  return Engine::Dispatch::setter(isolate, args[0], args[2], key.symbol());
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
