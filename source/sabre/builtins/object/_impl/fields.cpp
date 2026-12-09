/// Builtin Includes
#include "sabre/builtins/_inline/assert.ipp"

//  PRIVATE METHODS  //

Sabre::Member::View Sabre::Builtins::Wrapper<Sabre::Object::Instance>::m_attribute(
    const Object::Instance &self, const Value::Symbol &symbol
) {
  // prepare the available fields to search through
  const auto &fields = self.fields();

  // resolve if we found a suitable result
  auto iter = fields.find(symbol), cend = fields.cend();
  return iter == cend ? nullptr : iter->second.get();
}
