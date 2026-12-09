/**
 * @file Value.h
 * @brief Runtime value wrapper supporting DriveScript's data types.
 */
#ifndef VALUE_H_INCLUDED
#define VALUE_H_INCLUDED

#include <cstdint>
#include <string>

/** @brief The runtime data types supported by DriveScript. */
enum class ValueType {
  Int,    ///< integer type ("car")
  Bool,   ///< boolean type ("bus")
  String  ///< string type ("train")
};

/**
 * @brief Holds a single typed runtime value (car, bus, or train).
 *
 * Replaces raw int64_t across Expression::interpret() and Environment so the
 * interpreter can evaluate integers, booleans, and strings uniformly in C++14.
 */
class Value {
 public:
  /**
   * @brief Creates an integer (car) value.
   * @param v The 64-bit integer value.
   */
  explicit Value(int64_t v);

  /**
   * @brief Creates a boolean (bus) value.
   * @param v The boolean value.
   */
  explicit Value(bool v);

  /**
   * @brief Creates a string (train) value.
   * @param v The string value.
   */
  explicit Value(const std::string& v);

  /**
   * @brief Returns the runtime type of this value.
   * @return The ValueType tag.
   */
  ValueType getType() const;

  /**
   * @brief Extracts the stored integer.
   * @return The 64-bit integer value.
   * @throws DriveError if this value is not an Int.
   */
  int64_t asInt() const;

  /**
   * @brief Extracts the stored boolean.
   * @return The boolean value.
   * @throws DriveError if this value is not a Bool.
   */
  bool asBool() const;

  /**
   * @brief Extracts the stored string.
   * @return Reference to the string value.
   * @throws DriveError if this value is not a String.
   */
  const std::string& asString() const;

  /**
   * @brief Formats this value for output or string concatenation.
   * @return String representation ("green-light"/"red-light" for booleans).
   */
  std::string toString() const;

 private:
  ValueType type;      ///< active runtime type
  int64_t intVal;      ///< integer storage
  bool boolVal;        ///< boolean storage
  std::string strVal;  ///< string storage
};

#endif  // VALUE_H_INCLUDED
