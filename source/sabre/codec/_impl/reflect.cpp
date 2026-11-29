/// Sabre Modules
#include "sabre/member/factory.hpp"

/// Codec Includes
#include "sabre/codec/_inline/reflect.ipp"

//  PUBLIC METHODS  //

Sabre::Value::Any Sabre::Codec::Decode(Runtime::Isolate *isolate, const $::Serde::Array &input) {
  auto values = std::vector<Value::Any>(input.size()); // prepare the values to decode to
  for (const auto &[ii, value] : $::Ranges::Each(input)) values[ii] = Decode(isolate, value);
  return isolate->create<Iterable::List>(values); // construct the resulting list now
}

Sabre::Value::Any Sabre::Codec::Decode(Runtime::Isolate *isolate, const $::Serde::Object &input) {
  // prepare the baseline object instance
  auto object = isolate->create<Object::Instance>();

  // iterate over the available fields now
  for (const auto &[key, value] : input) object.assign(Member::Factory::reference(key, Decode(isolate, value)));

  // finally return the result
  return object;
}

Sabre::Value::Any Sabre::Codec::Decode(Runtime::Isolate *isolate, const $::Serde::Value &input) {
  // prepare a visitor for suitable overloads now
  $::Lambda::Visitor overloads = {
      []($::Serde::Null) -> Value::Any { return Value::Void(); },
      []($::Serde::Boolean state) -> Value::Any { return Value::Boolean(state); },
      []($::Serde::Number value) -> Value::Any { return Number::Tagged(value); },
      [&](const $::Serde::Text &text) -> Value::Any { return String::Any(isolate, text); },
      [&](const $::Serde::Array &array) -> Value::Any { return Decode(isolate, array); },
      [&](const $::Serde::Object &object) -> Value::Any { return Decode(isolate, object); },
  };

  // depending on the incoming type, we convert as necessary
  return input.when(std::move(overloads));
}
