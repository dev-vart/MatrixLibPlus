/**
 * @file s21_matrix_exception.h
 * @brief Определение иерархии классов исключений для библиотеки работы с
 * матрицами.
 * @author Давид lubeemka Вартанян
 * @details Содержит определения классов:
 *          - S21MatrixException (базовый класс);
 *          - S21MatrixInvalidError (ошибки некорректных параметров);
 *          - S21MatrixNonPositiveSize (неположительный размер);
 *          - S21MatrixCalcError (ошибки вычислений);
 *          - S21MatrixDifferSize (несовпадение размеров);
 *          - S21MatrixNotSquare (неквадратная матрица);
 *          - S21MatrixBadAlloc (ошибки выделения памяти).
 */

#ifndef S21_MATRIX_EXCEPTION
#define S21_MATRIX_EXCEPTION

#include <exception>
#include <string>

/**
 * @class S21MatrixException
 * @brief Базовый класс для всех исключений библиотеки.
 */
class S21MatrixException : public std::exception {
 protected:
  std::string message;

 public:
  explicit S21MatrixException(const std::string& msg = "") : message(msg) {}
  virtual const char* what() const noexcept override { return message.c_str(); }
};

/**
 * @class S21MatrixInvalidError
 * @brief Исключение для ошибок, связанных с некорректными параметрами
 * конструкторов или размеров.
 */
class S21MatrixInvalidError : public S21MatrixException {
 public:
  explicit S21MatrixInvalidError(const std::string& msg = "")
      : S21MatrixException(msg) {}
};

/**
 * @class S21MatrixNonPositiveSize
 * @brief Исключение, выбрасываемое при попытке создать матрицу с
 * неположительным размером.
 */
class S21MatrixNonPositiveSize : public S21MatrixInvalidError {
 public:
  explicit S21MatrixNonPositiveSize(const std::string& msg = "")
      : S21MatrixInvalidError(msg) {}
};

/**
 * @class S21MatrixCalcError
 * @brief Базовый класс для исключений, возникающих при выполнении операций над
 * матрицами.
 */
class S21MatrixCalcError : public S21MatrixException {
 public:
  explicit S21MatrixCalcError(const std::string& msg = "")
      : S21MatrixException(msg) {}
};

/**
 * @class S21MatrixDifferSize
 * @brief Исключение, выбрасываемое при попытке выполнить операцию с матрицами
 * разных размеров.
 */
class S21MatrixDifferSize : public S21MatrixCalcError {
 public:
  explicit S21MatrixDifferSize(const std::string& msg = "")
      : S21MatrixCalcError(msg) {}
};

/**
 * @class S21MatrixNotSquare
 * @brief Исключение, выбрасываемое при попытке выполнить операцию, требующую
 * квадратную матрицу.
 */
class S21MatrixNotSquare : public S21MatrixCalcError {
 public:
  explicit S21MatrixNotSquare(const std::string& msg = "")
      : S21MatrixCalcError(msg) {}
};

/**
 * @class S21MatrixBadAlloc
 * @brief Исключение для ошибок выделения памяти.
 */
class S21MatrixBadAlloc : public S21MatrixException {
 public:
  explicit S21MatrixBadAlloc(const std::string& msg = "")
      : S21MatrixException(msg) {}
};

#endif