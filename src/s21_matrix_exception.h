#ifndef S21_MATRIX_EXCEPTION
#define S21_MATRIX_EXCEPTION

#include <exception>
#include <string>

class S21MatrixException : public std::exception {
 protected:
  std::string message;

 public:
  explicit S21MatrixException(const std::string& msg = "") : message(msg) {}
  virtual const char* what() const noexcept override { return message.c_str(); }
};

class S21MatrixInvalidError : public S21MatrixException {
 public:
  explicit S21MatrixInvalidError(const std::string& msg = "")
      : S21MatrixException(msg) {}
};

class S21MatrixNonPositiveSize : public S21MatrixInvalidError {
 public:
  explicit S21MatrixNonPositiveSize(const std::string& msg = "")
      : S21MatrixInvalidError(msg) {}
};

class S21MatrixCalcError : public S21MatrixException {
 public:
  explicit S21MatrixCalcError(const std::string& msg = "")
      : S21MatrixException(msg) {}
};

class S21MatrixDifferSize : public S21MatrixCalcError {
 public:
  explicit S21MatrixDifferSize(const std::string& msg = "")
      : S21MatrixCalcError(msg) {}
};

class S21MatrixNotSquare : public S21MatrixCalcError {
 public:
  explicit S21MatrixNotSquare(const std::string& msg = "")
      : S21MatrixCalcError(msg) {}
};

class S21MatrixBadAlloc : public S21MatrixException {
 public:
  explicit S21MatrixBadAlloc(const std::string& msg = "")
      : S21MatrixException(msg) {}
};

#endif