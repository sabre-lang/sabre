#ifndef _SABRE_CODEC_REFLECT_IPP
#define _SABRE_CODEC_REFLECT_IPP

/// Vendor Includes
#include <glaze/glaze.hpp>

/// Serde Includes
#include <xtdlib/serde/_inline/reflect.ipp>

/// Sabre Includes
#include "sabre/runtime/isolate.hpp"

/// Value Includes
#include "sabre/value/_inline/value.ipp"

/// Forward Declarations
$_FWD(Sabre::Codec, Value::Any Decode(Runtime::Isolate *, const $::Serde::Value &))
$_FWD(Sabre::Codec, Value::Any Decode(Runtime::Isolate *, const $::Serde::Array &))
$_FWD(Sabre::Codec, Value::Any Decode(Runtime::Isolate *, const $::Serde::Object &))

//  MACROS  //

/// @brief Helper for serializing values to required formats.
#define MM_TO(V, ...) glz::serialize<F>::template op<O>(V, __VA_ARGS__)

//  NAMESPACES  //

namespace Sabre::Codec {

/// @brief Prepare a specialized context for encoding/decoding.
struct Context : glz::context {
  Runtime::Isolate *isolate;
};

template <auto O> static inline constexpr $::String::View Label() {
  switch (O.format) {
  default: $_FALLTHROUGH;
  case glz::JSON: return "JSON";
  case glz::TOML: return "TOML";
  case glz::YAML: return "YAML";
  }
}

template <auto O> static inline Sabre::Value::Any Encode(Runtime::Isolate *isolate, const Value::Any &input) {
  // prepare the result buffer and context
  $::String::Buffer buffer = {};
  Context context = {.isolate = isolate};

  auto ec = glz::write<O>(input, buffer, context); // attempt writing our value as JSON now
  return ec ? isolate->panic(6001100, Label<O>(), glz::format_error(ec)) : String::Any(isolate, buffer);
}

template <auto O> static inline Sabre::Value::Any Decode(Runtime::Isolate *isolate, const $::String::View &input) {
  // prepare an initially decoded value
  $::Serde::Value decoded = $::Serde::Null();
  auto ec = glz::read<O>(decoded, input);
  if (!ec) return Decode(isolate, decoded);

  // stop if there was a failure of some kind
  return isolate->panic(6001101, Label<O>(), glz::format_error(ec, input));
}

} // namespace Sabre::Codec

//  SPECIALIZATIONS  //

template <uint32_t F> struct glz::to<F, Sabre::Value::Any> {
  template <auto O> static void op(const Sabre::Value::Any &value, is_context auto &&ctx, auto &&...args) {
    // expose access to Sabre internals
    using namespace Sabre;

    // convert as necessary to the required encoding
    switch (value.pointer().shape()) {
    case Shape::Lookup<String::Any>(): MM_TO(value.as<String::Any>().clone(), ctx, args...); break;
    case Shape::Lookup<Value::Boolean>(): MM_TO(value.as<Value::Boolean>().state(), ctx, args...); break;
    case Shape::Lookup<Number::Tagged>(): MM_TO(value.as<Number::Tagged>().value(), ctx, args...); break;
    case Shape::Lookup<Iterable::List>(): MM_TO(value.as<Iterable::List>().values(), ctx, args...); break;

    // for now we will only handle simple object conversion as necessary
    case Shape::Lookup<Object::Instance>(): {
      auto elements = $::Map::Dict<Value::Any>();
      const auto &fields = value.as<Object::Instance>().fields();
      for (const auto &field : fields.values() | std::views::values) elements[field->key()] = field->value();
      MM_TO(elements, ctx, args...); // can simply delegate further as necessary
    } break;

    // some values are not able to be converted, so we consider them "null"
    default: MM_TO(nullptr, ctx, args...); break;
    }
  }
};

#endif
