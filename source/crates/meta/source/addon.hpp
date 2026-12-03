#ifndef _CRATES_PACKAGE_ENV_HPP
#define _CRATES_PACKAGE_ENV_HPP

/// Addon Includes
#include <sabre/dylib/_inline/dylib.ipp>

//  X-MACROS  //

#define CRATE_XX_ENV_METHODS(X) \
  X(get)                        \
  X(set)                        \
  X(drop)                       \
  X(cwd)                        \
  X(argv)

//  NAMESPACES  //

namespace Sabre::Package {

/// @brief Environ Package Addon.
struct Environ : public Dylib::Mixin<"env"> {
  //  CONSTRUCTORS  //

  /**
   * @brief Constructs a "env" library.
   * @param isolate               Runtime isolate.
   * @param exports               Addon exports.
   */
  explicit Environ(Runtime::Isolate *isolate, Dylib::Exports &exports);

private:
  //  PRIVATE METHODS  //

  CRATE_XX_ENV_METHODS(SABRE_MM_DYLIB_DEFINE)
};

} // namespace Sabre::Package

#endif

#ifndef _CRATES_PACKAGE_META_HPP
#define _CRATES_PACKAGE_META_HPP

/// Addon Includes
#include <sabre/dylib/_inline/dylib.ipp>

//  X-MACROS  //

#define CRATE_XX_META_METHODS(X) \
  X(entry)                       \
  X(testing)                     \
  X(resolve)                     \
  X(dirname)                     \
  X(filename)

//  NAMESPACES  //

namespace Sabre::Package {

/// @brief Metadata Package Addon.
struct Metadata : public Dylib::Mixin<"meta"> {
  //  CONSTRUCTORS  //

  /**
   * @brief Constructs a "meta" library.
   * @param isolate               Runtime isolate.
   * @param exports               Addon exports.
   */
  explicit Metadata(Runtime::Isolate *isolate, Dylib::Exports &exports);

private:
  //  PRIVATE METHODS  //

  CRATE_XX_META_METHODS(SABRE_MM_DYLIB_DEFINE)
};

} // namespace Sabre::Package

#endif
