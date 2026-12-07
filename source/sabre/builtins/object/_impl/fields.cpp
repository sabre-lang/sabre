/// Builtin Includes
#include "sabre/builtins/_inline/assert.ipp"

//  PRIVATE METHODS  //

Sabre::Member::View Sabre::Builtins::Wrapper<Sabre::Object::Instance>::m_attribute(
    const Object::Instance &self, const Value::Symbol &symbol
) {
  // attempt searching for the field
  auto &fields = self.fields();
  auto iter = fields.find(symbol);

  // resolve if we found a suitable result
  if (iter != fields.end()) return iter->second.get();

  /// TODO: check for frozen objects

  // we want to create a new object field
  auto &&reference = Member::Factory::reference();
  iter = fields.emplace(symbol, std::move(reference)).first;

  // and resolve as necessary again
  return iter->second.get();
}
