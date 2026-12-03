/// Sabre Includes
#include <sabre/testing/service.hpp>

/// Crate Includes
#include "crates/meta/source/addon.hpp"

//  PROPERTIES  //

/// @brief The underlying Metadata addon installer.
SABRE_MM_DYLIB_ADDON(Metadata, CRATE_XX_META_METHODS)

//  ADDON METHODS  //

SABRE_MM_DYLIB_METHOD(Metadata, entry, isolate, ) {
  // get the basic entry-point from our input options
  auto entry = isolate->options()->script.entry;

  // directly convert to string (program is running so expect resolution to never fail)
  return String::Any(isolate, isolate->resolve(entry)->body());
}

SABRE_MM_DYLIB_METHOD(Metadata, testing, isolate, ) { return Value::Boolean(Testing::Enabled(isolate)); }

SABRE_MM_DYLIB_METHOD(Metadata, resolve, isolate, args) {
  auto resource = isolate->frame(1)->resource();
  $_ASSERT(resource.scheme() == $::URI::Scheme::FILE);
  auto result = $::Path::dirname(resource.body());

  // append each of the incoming arguments
  for (size_t ii = 0; ii < args.size(); ++ii) {
    SABRE_MM_ASSERT_TYPEOF(isolate, String::Any, args[ii]);
    result = $::Path::join(result, args.at<String::Any>(ii).clone());
  }

  // return the final result normalized as needed now
  return String::Any(isolate, result.lexically_normal().string());
}

SABRE_MM_DYLIB_METHOD(Metadata, dirname, isolate, ) {
  auto resource = isolate->frame(1)->resource();
  $_ASSERT(resource.scheme() == $::URI::Scheme::FILE);
  auto dirname = $::Path::dirname(resource.body());
  return String::Any(isolate, dirname.string());
}

SABRE_MM_DYLIB_METHOD(Metadata, filename, isolate, ) {
  auto resource = isolate->frame(1)->resource();
  $_ASSERT(resource.scheme() == $::URI::Scheme::FILE);
  return String::Any(isolate, resource.body());
}
