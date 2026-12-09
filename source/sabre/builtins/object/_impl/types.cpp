/// Builtin Includes
#include "sabre/builtins/_inline/builtins.ipp"

/// Type Includes
#include "sabre/type/_inline/type.ipp"

/// Forward Definitions
$_FWD(Sabre::Builtins, using TN = Type::New)

//  TYPEDEFS  //

#define SABRE_XX_STATICS_DEFINE(N, ...) $_FWD(Sabre::Builtins::Static, static Type::Entity N())
#include "sabre/builtins/object/_defines/statics.def"

//  PUBLIC METHODS  //

$::Shared::Pointer<Sabre::Type::Prototype> Sabre::Builtins::Wrapper<Sabre::Object::Instance>::typeclass() {
  return m_typeclass([](const auto &) {});
}

Sabre::Type::Entity Sabre::Builtins::Static::get() {
  auto T = TN::constraint("T"); // prepare the constraint
  auto signature = TN::function(T, TN::any(), TN::string());
  return TN::generic(signature, T); // and merge details together
}

Sabre::Type::Entity Sabre::Builtins::Static::set() {
  auto T = TN::constraint("T"); // prepare the constraint
  auto signature = TN::function(T, TN::any(), TN::string(), T);
  return TN::generic(signature, T); // and merge details together
}

Sabre::Type::Entity Sabre::Builtins::Static::has() { return TN::function(TN::boolean(), TN::any(), TN::string()); }
Sabre::Type::Entity Sabre::Builtins::Static::drop() { return TN::function(TN::boolean(), TN::any(), TN::string()); }
Sabre::Type::Entity Sabre::Builtins::Static::keys() { return TN::function(TN::list(TN::string()), TN::any()); }

//  PRIVATE METHODS  //

void Sabre::Builtins::Wrapper<Sabre::Object::Instance>::m_typedefs(Type::World *globals) {
  // get the underlying prototype instance
  auto prototype = typeclass();
  auto &statics = prototype->statics();

  // define the statics for symbols
#define SABRE_XX_STATICS_DEFINE(N, ...) statics.emplace(#N, Static::N());
#include "sabre/builtins/object/_defines/statics.def"

  // prepare the baseline typing to be used
  globals->values().declare(name(), prototype);
  globals->types().declare(name(), TN::object());
}
