/// Sabre Includes
#include "sabre/codec/json.hpp"
#include "sabre/runtime/isolate.hpp"

/// Codec Inludes
#include "sabre/codec/_inline/reflect.ipp"

//  PUBLIC METHODS  //

Sabre::Value::Any Sabre::Codec::JSON::encode(Runtime::Isolate *isolate, const Value::Any &input) {
  return Codec::Encode<glz::opts{.format = glz::JSON}>(isolate, input);
}

Sabre::Value::Any Sabre::Codec::JSON::decode(Runtime::Isolate *isolate, const String::Any &input) {
  return decode(isolate, input.view());
}

Sabre::Value::Any Sabre::Codec::JSON::decode(Runtime::Isolate *isolate, const $::String::View &input) {
  return Codec::Decode<glz::opts{.format = glz::JSON}>(isolate, input);
}
