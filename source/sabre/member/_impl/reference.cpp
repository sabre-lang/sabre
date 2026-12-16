/// Sabre Includes
#include "sabre/member/reference.hpp"
#include "sabre/object/guard.hpp"

//  PUBLIC METHODS  //

Sabre::Value::Any Sabre::Member::Reference::getter(Runtime::Isolate *, const Value::Any &) const { return m_reference; }
Sabre::Value::Any Sabre::Member::Reference::setter(Runtime::Isolate *, const Value::Any &, const Value::Any &value) {
  if (!readonly()) return m_reference = value;
  return Value::Void(Value::Feedback::FIELD_IMMUTABLE);
}
