/**
 * @file s21_matrix_oop.h
 * @brief Заголовочный файл с основным классом S21Matrix.
 * @author Давид lubeemka Вартанян
 */

/**
 * @mainpage Библиотека для работы с матрицами S21Matrix
 *
 * @section intro Введение
 * Данная библиотека предоставляет класс `S21Matrix` для выполнения операций над
 * матрицами.
 *
 * @section features Возможности
 * - Сложение, вычитание, умножение матриц
 * - Умножение на число
 * - Транспонирование
 * - Вычисление определителя, обратной матрицы, матрицы алгебраических
 * дополнений
 * - Сравнение матриц с заданной точностью
 * - Удобный доступ к элементам через оператор `()`
 *
 * @section example Пример использования
 * @code
 * S21Matrix a(2, 2);
 * 
 * a.Fill(2.0);
 * 
 * S21Matrix b(2, 2);
 * 
 * b.Fill(3.0);
 * 
 * S21Matrix c = a + b;
 * 
 * c.Print();
 * @endcode
 *
 * Класс S21Matrix предоставляет широкий набор операций над матрицами.
 *
 * ## Содержание
 * - @ref S21Matrix "Документация класса S21Matrix" (полное описание)
 *
 * ### Конструкторы и деструктор
 * - S21Matrix::S21Matrix() - конструктор по умолчанию (2×2)
 * - S21Matrix::S21Matrix(int rows, int cols) - конструктор с заданными размерами
 * - S21Matrix::S21Matrix(const S21Matrix& other) - копирующий конструктор
 * - S21Matrix::S21Matrix(S21Matrix&& other) - перемещающий конструктор
 * - S21Matrix::~S21Matrix() - деструктор
 *
 * ### Основные операции
 * - S21Matrix::EqMatrix(const S21Matrix& other) const - сравнение матриц
 * - S21Matrix::SumMatrix(const S21Matrix& other) - сложение
 * - S21Matrix::SubMatrix(const S21Matrix& other) - вычитание
 * - S21Matrix::MulNumber(double num) - умножение на число
 * - S21Matrix::MulMatrix(const S21Matrix& other) - матричное умножение
 * - S21Matrix::Transpose() - транспонирование
 * - S21Matrix::CalcComplements() - матрица алгебраических дополнений
 * - S21Matrix::Determinant() - определитель
 * - S21Matrix::InverseMatrix() - обратная матрица
 * - S21Matrix::MinorMatrix(const int row, const int column) const - минорная матрица
 *
 * ### Перегруженные операторы
 * - S21Matrix::operator+, S21Matrix::operator-, S21Matrix::operator*, S21Matrix::operator==
 * - S21Matrix::operator+=, S21Matrix::operator-=, S21Matrix::operator*=
 * - S21Matrix::operator= (копирующий и перемещающий)
 * - S21Matrix::operator()(int row, int col) const - доступ к элементу
 * - S21Matrix::operator*(const S21Matrix&, double)
 *
 * ### Геттеры и сеттеры
 * - S21Matrix::getRows() / S21Matrix::getCols() - получение размеров
 * - S21Matrix::setRows(int rows) / S21Matrix::setCols(int cols) - изменение размеров
 * - S21Matrix::setSize(int rows, int cols) / S21Matrix::setSize(int size) - изменение размера
 *
 * ### Дополнительные методы
 * - S21Matrix::Fill(double num) - заполнение матрицы числом
 * - S21Matrix::Input() - ввод с клавиатуры
 * - S21Matrix::Print() - вывод в консоль
 *
 * Подробную информацию о каждом методе можно найти в соответствующих разделах документации класса.
 * 
 * @section authors Авторы
 * Давид lubeemka Вартанян
 */

#ifndef S21_MATRIX_OOP_H
#define S21_MATRIX_OOP_H

#include <gtest/gtest.h>

#include <cmath>
#include <iostream>

#include "s21_matrix_exception.h"

/**
 * @class S21Matrix
 * @brief Класс для работы с матрицами.
 * @details Этот класс предоставляет набор методов
 *          для выполнения стандартных математических операций
 *          с матрицами и методов ввода-вывода значений матриц.
 *
 * @see "s21_matrix_exception.h"
 */
class S21Matrix {
  static constexpr double kEpsilon =
      1e-7;  ///< Точность сравнения чисел с плавающей точкой.

 private:
  int rows_, cols_;  ///< Количество рядов и столбцов матрицы.
  double** matrix_;  ///< Указатель на матрицу.

 public:
  // constructors destructors

  /**
   * @brief Конструктор по умолчанию.
   * @details Выделяет память под матрицу 2x2 и инициализирует элементы нулями.
   */
  S21Matrix() noexcept;

  /**
   * @brief Конструктор с заданными размерами.
   * @param rows Количество строк.
   * @param cols Количество столбцов.
   * @throw S21MatrixException если rows или cols < 1.
   * @details Выделяет память под матрицу заданного размера и инициализирует
   * элементы нулями.
   */
  S21Matrix(int rows, int cols);

  /**
   * @brief Конструктор перемещения.
   * @param other Другая матрица.
   * @details Перемещает матрицу.
   * @note std::move конструктор
   */
  S21Matrix(const S21Matrix& other) noexcept;

  /**
   * @brief Конструктор копирования.
   * @param other Другая матрица.
   * @details Копирует матрицу.
   */
  S21Matrix(S21Matrix&& other) noexcept;

  /**
   * @brief Стандартный деструктор.
   * @details Очищает матрицу.
   */
  ~S21Matrix() noexcept;

  // core funcs

  /**
   * @brief Сравнивает текущую матрицу с другой на поэлементное равенство.
   * @param other Ссылка на другую матрицу для сравнения.
   * @return true, если матрицы имеют одинаковые размеры и каждый элемент
   *         отличается не более чем на kEpsilon (точность сравнения).
   * @details Сравнение выполняется с учётом погрешности вычислений с плавающей
   * точкой. Если размеры матриц не совпадают, сразу возвращается false.
   * Исключений не выбрасывает.
   * @see S21Matrix::kEpsilon
   */
  bool EqMatrix(const S21Matrix& other) const noexcept;

  /**
   * @brief Прибавляет к текущей матрице другую матрицу (поэлементное сложение).
   * @param other Ссылка на матрицу, которую нужно прибавить.
   * @throw S21MatrixDifferSize Если размеры текущей матрицы и матрицы other не
   * совпадают.
   * @details Выполняется поэлементное сложение: каждый элемент текущей матрицы
   *          увеличивается на соответствующий элемент матрицы other.
   *          Текущая матрица изменяется.
   * @see SubMatrix, operator+=
   */
  void SumMatrix(const S21Matrix& other);

  /**
   * @brief Вычитает из текущей матрицы другую матрицу (поэлементное вычитание).
   * @param other Матрица, которую нужно вычесть.
   * @throw S21MatrixDifferSize Если размеры текущей матрицы и матрицы other не
   * совпадают.
   * @details Каждый элемент текущей матрицы уменьшается на соответствующий
   * элемент матрицы other. Текущая матрица изменяется.
   * @see SumMatrix, operator-=
   */
  void SubMatrix(const S21Matrix& other);

  /**
   * @brief Умножает текущую матрицу на скаляр.
   * @param num Число, на которое умножается каждый элемент матрицы.
   * @details Каждый элемент текущей матрицы умножается на заданное число.
   *          Текущая матрица изменяется. Исключений не выбрасывает.
   * @see operator*=
   */
  void MulNumber(const double num);

  /**
   * @brief Умножает текущую матрицу на другую матрицу (матричное произведение).
   * @param other Матрица, на которую умножаем.
   * @throw S21MatrixCalcError Если количество столбцов текущей матрицы не равно
   * количеству строк матрицы other.
   * @details Вычисляется произведение матриц по правилу "строка на столбец".
   *          Результат сохраняется в текущей матрице (через перемещение).
   * @see operator*=
   */
  void MulMatrix(const S21Matrix& other);

  /**
   * @brief Возвращает транспонированную копию текущей матрицы.
   * @return Новая матрица, являющаяся транспонированной версией исходной.
   * @details Транспонирование выполняется путём замены строк на столбцы.
   *          Исходная матрица не изменяется. Исключений не выбрасывает.
   */
  S21Matrix Transpose() const noexcept;

  /**
   * @brief Вычисляет матрицу алгебраических дополнений.
   * @return Новая матрица алгебраических дополнений.
   * @throw S21MatrixNotSquare Если матрица не является квадратной.
   * @details Для каждого элемента (i, j) вычисляется минор и умножается на
   * (-1)^(i+j). Для матрицы размера 1 возвращается матрица с единственным
   * элементом 1.
   * @see MinorMatrix, Determinant
   */
  S21Matrix CalcComplements() const;

  /**
   * @brief Вычисляет определитель матрицы.
   * @return Значение определителя.
   * @throw S21MatrixNotSquare Если матрица не является квадратной.
   * @details Использует рекурсивный алгоритм разложения по первой строке для
   * больших матриц, а для размеров 1–3 применяются оптимизированные формулы.
   * @see DeterminantRecursiveHelper, DeterminantSize2, DeterminantSize3,
   * DeterminantSizeLarge
   */
  double Determinant() const;

  /**
   * @brief Вычисляет обратную матрицу.
   * @return Новая матрица, обратная к текущей.
   * @throw S21MatrixNotSquare Если матрица не является квадратной.
   * @throw S21MatrixCalcError Если определитель матрицы равен нулю (матрица
   * вырождена).
   * @details Обратная матрица вычисляется по формуле:
   *          A⁻¹ = (1 / det(A)) * (A^C)ᵀ,
   *          где A^C — матрица алгебраических дополнений.
   *          Исходная матрица не изменяется.
   * @see Determinant, CalcComplements, Transpose, MulNumber
   */
  S21Matrix InverseMatrix() const;

  /**
   * @brief Возвращает минорную матрицу для заданного элемента.
   * @param row Номер строки элемента (отсчёт с 1).
   * @param col Номер столбца элемента (отсчёт с 1).
   * @return Новая матрица, полученная удалением указанной строки и столбца.
   * @throw S21MatrixCalcError Если матрица не квадратная,
   *        размер меньше 2, или индексы выходят за пределы [1, rows_] / [1,
   * cols_].
   * @details Минорная матрица используется при вычислении определителей и
   *          алгебраических дополнений. Исходная матрица не изменяется.
   * @see MinorCalcHelper, Determinant, CalcComplements
   */
  S21Matrix MinorMatrix(const int row, const int column) const;

  // operators

  /**
   * @brief Оператор копирующего присваивания.
   * @param other Ссылка на другую матрицу.
   * @return Ссылка на текущую матрицу.
   * @details Если адрес other совпадает с текущим объектом, ничего не делает.
   *          Освобождает текущую память, копирует размеры и элементы из other.
   *          Не выбрасывает исключений (noexcept).
   */
  S21Matrix& operator=(const S21Matrix& other) noexcept;

  /**
   * @brief Оператор перемещающего присваивания.
   * @param other rvalue-ссылка на другую матрицу.
   * @return Ссылка на текущую матрицу.
   * @details Перемещает ресурсы из other в текущий объект, после чего other
   *          становится пустой матрицей (0x0, nullptr). Не выбрасывает
   * исключений.
   */
  S21Matrix& operator=(S21Matrix&& other) noexcept;  // std::move()

  /**
   * @brief Оператор сложения двух матриц.
   * @param other Матрица, которую нужно прибавить.
   * @return Новая матрица, являющаяся поэлементной суммой текущей и other.
   * @throw S21MatrixDifferSize Если размеры матриц не совпадают.
   * @see SumMatrix, operator+=
   */
  S21Matrix operator+(const S21Matrix& other) const;

  /**
   * @brief Оператор вычитания двух матриц.
   * @param other Матрица, которую нужно вычесть.
   * @return Новая матрица, являющаяся поэлементной разностью текущей и other.
   * @throw S21MatrixDifferSize Если размеры матриц не совпадают.
   * @see SubMatrix, operator-=
   */
  S21Matrix operator-(const S21Matrix& other) const;

  /**
   * @brief Оператор сравнения матриц на равенство.
   * @param other Матрица для сравнения.
   * @return true, если матрицы равны (с учётом kEpsilon), иначе false.
   * @details Сравнение выполняется поэлементно с точностью kEpsilon.
   *          Не выбрасывает исключений.
   * @see EqMatrix, kEpsilon
   */
  bool operator==(const S21Matrix& other) const noexcept;

  /**
   * @brief Оператор умножения двух матриц (матричное произведение).
   * @param other Матрица, на которую умножаем.
   * @return Новая матрица, результат произведения.
   * @throw S21MatrixCalcError Если количество столбцов текущей матрицы
   *        не равно количеству строк other.
   * @see MulMatrix, operator*=
   */
  S21Matrix operator*(const S21Matrix& other) const;

  /**
   * @brief Оператор умножения матрицы на число (дружественная функция).
   * @param m Матрица.
   * @param num Число.
   * @return Новая матрица, каждый элемент которой умножен на num.
   * @details Не выбрасывает исключений.
   * @see MulNumber, operator*=
   */
  friend S21Matrix operator*(const S21Matrix& matrix,
                             const double num) noexcept;

  /**
   * @overload
   */
  friend S21Matrix operator*(const double num,
                             const S21Matrix& matrix) noexcept;

  /**
   * @brief Составной оператор сложения с присваиванием.
   * @param other Матрица, которую нужно прибавить.
   * @return Ссылка на текущую матрицу после сложения.
   * @throw S21MatrixDifferSize Если размеры матриц не совпадают.
   * @see SumMatrix, operator+
   */
  S21Matrix& operator+=(const S21Matrix& other);

  /**
   * @brief Составной оператор вычитания с присваиванием.
   * @param other Матрица, которую нужно вычесть.
   * @return Ссылка на текущую матрицу после вычитания.
   * @throw S21MatrixDifferSize Если размеры матриц не совпадают.
   * @see SubMatrix, operator-
   */
  S21Matrix& operator-=(const S21Matrix& other);

  /**
   * @brief Составной оператор умножения на матрицу с присваиванием.
   * @param other Матрица, на которую умножаем.
   * @return Ссылка на текущую матрицу после умножения.
   * @throw S21MatrixCalcError Если количество столбцов текущей матрицы
   *        не равно количеству строк other.
   * @details Результат вычисляется во временной матрице, затем перемещается в
   * *this.
   * @see MulMatrix, operator*
   */
  S21Matrix& operator*=(const S21Matrix& other);

  /**
   * @brief Составной оператор умножения на число с присваиванием.
   * @param num Число.
   * @return Ссылка на текущую матрицу после умножения.
   * @details Не выбрасывает исключений.
   * @see MulNumber, operator*
   */
  S21Matrix& operator*=(const double num) noexcept;

  /**
   * @brief Оператор доступа к элементу матрицы (с поддержкой отрицательных
   * индексов).
   * @param row Индекс строки.
   * @param col Индекс столбца.
   * @return Ссылка на элемент.
   * @throw std::out_of_range Если индекс выходит за пределы [-rows_, rows_-1]
   *        или [-cols_, cols_-1].
   * @details Поддерживает отрицательную индексацию: -1 соответствует последнему
   * элементу. Например, ( -1, -1 ) обращается к правому нижнему элементу.
   * @note Оператор объявлен как const, но возвращает неконстантную ссылку,
   *       что позволяет изменять элементы даже у константных объектов. Это
   * особенность текущей реализации; будьте внимательны при использовании.
   */
  double& operator()(const int row, const int col) const;

  // accessors and mutators (getters and setters)

  /**
   * @brief Возвращает количество строк матрицы.
   * @return Количество строк.
   * @note Функция не выбрасывает исключений (noexcept).
   */
  int getRows() const noexcept { return rows_; }

  /**
   * @brief Возвращает количество столбцов матрицы.
   * @return Количество столбцов.
   * @note Функция не выбрасывает исключений (noexcept).
   */
  int getCols() const noexcept { return cols_; }

  /**
   * @brief Устанавливает новое количество строк.
   * @param rows Новое количество строк (должно быть ≥ 1).
   * @throw S21MatrixNonPositiveSize Если rows < 1.
   * @details При изменении размера существующие данные сохраняются:
   *          - если новая матрица больше, дополнительные элементы заполняются
   * нулями;
   *          - если новая матрица меньше, лишние элементы отбрасываются.
   *          Если новое количество строк совпадает с текущим, метод ничего не
   * делает.
   * @see setCols, setSize
   */
  void setRows(const int rows);

  /**
   * @brief Устанавливает новое количество столбцов.
   * @param cols Новое количество столбцов (должно быть ≥ 1).
   * @throw S21MatrixNonPositiveSize Если cols < 1.
   * @details Аналогично setRows, но для столбцов. Сохраняет данные по
   * возможности.
   * @see setRows, setSize
   */
  void setCols(const int cols);

  /**
   * @brief Устанавливает новый размер матрицы (количество строк и столбцов).
   * @param rows Новое количество строк.
   * @param cols Новое количество столбцов.
   * @throw S21MatrixNonPositiveSize Если rows < 1 или cols < 1.
   * @details Изменяет размер матрицы, сохраняя существующие данные.
   *          Если новый размер совпадает с текущим, метод ничего не делает.
   * @overload
   * @see setRows, setCols
   */
  void setSize(const int rows, const int cols);

  /**
   * @brief Устанавливает новый размер квадратной матрицы (size x size).
   * @param size Новый размер (и строк, и столбцов).
   * @throw S21MatrixNonPositiveSize Если size < 1.
   * @details Удобная перегрузка для квадратных матриц. Сохраняет данные.
   * @overload
   * @see setSize(const int, const int)
   */
  void setSize(const int size);

  // addon funcs

  /**
   * @brief Заполняет все элементы матрицы заданным числом.
   * @param num Число, которым заполняется матрица.
   * @details Каждый элемент матрицы устанавливается равным num.
   *          Исключений не выбрасывает.
   */
  void Fill(const double num) noexcept;

  /**
   * @brief Ввод элементов матрицы с клавиатуры.
   * @details Последовательно запрашивает ввод для каждого элемента матрицы.
   *          При некорректном вводе (не число) выводит сообщение об ошибке
   *          и повторяет запрос до получения правильного значения.
   *          Использует вспомогательный метод ValidInputHelper.
   * @see ValidInputHelper
   */
  void Input() noexcept;

  /**
   * @brief Выводит матрицу в консоль.
   * @details Элементы выводятся построчно, числа разделяются пробелами.
   *          После каждой строки — перевод строки.
   *          Исключений не выбрасывает.
   */
  void Print() const noexcept;

 private:
  // helpers

  /**
   * @brief Выделяет память под матрицу заданного размера.
   * @details Инициализирует двумерный динамический массив размером rows_ x
   * cols_. После выделения все элементы обнуляются (благодаря `()` в операторе
   * new). Предполагается, что rows_ и cols_ уже установлены.
   * @note Не выбрасывает исключений (noexcept). В случае ошибки выделения
   * памяти будет выброшено стандартное исключение std::bad_alloc, так как new
   *       по умолчанию бросает исключения при неудаче.
   * @see FreeMatrix
   */
  void AllocMatrix() noexcept;

  /**
   * @brief Освобождает память, занятую матрицей.
   * @details Если указатель matrix_ не равен nullptr, последовательно удаляет
   *          все строки (массивы double) и затем сам массив указателей.
   * @note Не выбрасывает исключений (noexcept).
   * @see ~S21Matrix, operator=, AllocMatrix
   */
  void FreeMatrix() noexcept;

  /**
   * @brief Вспомогательная функция для безопасного ввода числа.
   * @return Введённое число типа double.
   * @details Считывает число из стандартного ввода. Если ввод некорректен
   *          (не число), очищает поток, выводит сообщение и повторяет попытку.
   *          Используется в методе Input.
   * @see Input
   */
  double ValidInputHelper() const noexcept;

  /**
   * @brief Вспомогательная функция для вычисления минорной матрицы.
   * @param row Номер строки (1‑индексация).
   * @param col Номер столбца (1‑индексация).
   * @return Новая минорная матрица.
   * @details Предполагает, что входные данные корректны (проверка выполняется в
   * MinorMatrix). Используется для избежания дублирования кода. Не выбрасывает
   * исключений.
   * @see MinorMatrix
   */
  S21Matrix MinorCalcHelper(const int row, const int col) const noexcept;

  /**
   * @brief Рекурсивный вспомогательный метод для вычисления определителя.
   * @return Определитель матрицы.
   * @details Вызывает специализированные методы в зависимости от размера.
   *          Используется внутри Determinant().
   * @see DeterminantSize2, DeterminantSize3, DeterminantSizeLarge
   */
  double DeterminantRecursiveHelper() const noexcept;

  /**
   * @brief Вычисляет определитель для матрицы 2×2.
   * @return Определитель по формуле ad - bc.
   */
  double DeterminantSize2() const noexcept;

  /**
   * @brief Вычисляет определитель для матрицы 3×3.
   * @return Определитель по формуле Саррюса.
   */

  double DeterminantSize3() const noexcept;

  /**
   * @brief Вычисляет определитель для матрицы размера больше 3.
   * @param matrix_size Размер матрицы (должен быть ≥ 4).
   * @return Определитель.
   * @details Использует разложение по первой строке с рекурсивным вызовом
   *          DeterminantRecursiveHelper для миноров.
   */
  double DeterminantSizeLarge(const int matrix_size) const noexcept;

  /**
   * @brief Копирует данные из текущей матрицы в другую матрицу other.
   * @param other Матрица, в которую производится копирование (должна быть уже
   * выделена).
   * @details Копирование происходит поэлементно, только в пределах пересечения
   * размеров: если размеры other меньше, копируются только элементы,
   * помещающиеся в other; если other больше, остальные элементы не изменяются.
   *          Используется в методах setRows, setCols, setSize.
   * @note Не выбрасывает исключений (noexcept).
   */
  void ExportTo(const S21Matrix& other) noexcept;

  // friend tests
  FRIEND_TEST(MainTests, ConstructorsMove);
  FRIEND_TEST(MainTests, Determinant1);
  FRIEND_TEST(MainTests, Determinant2);
  FRIEND_TEST(MainTests, DeterminantSize1);
  FRIEND_TEST(MainTests, DeterminantSize2);
  FRIEND_TEST(MainTests, MutatorsSetRows);
  FRIEND_TEST(MainTests, MutatorsSetCols);
  FRIEND_TEST(MainTests, MutatorsSetSize1);
  FRIEND_TEST(MainTests, MutatorsSetSize2);
  FRIEND_TEST(MainTests, MutatorsSetSameRows);
  FRIEND_TEST(MainTests, MutatorsSetSameCols);
  FRIEND_TEST(MainTests, MutatorsSetSameSize1);
  FRIEND_TEST(MainTests, MutatorsSetSameSize2);
  FRIEND_TEST(MainTests, MutatorsSetRowsError);
  FRIEND_TEST(MainTests, MutatorsSetColsError);
  FRIEND_TEST(MainTests, MutatorsSetSize1Error);
  FRIEND_TEST(MainTests, MutatorsSetSize2Error);
  FRIEND_TEST(MainTests, OperatorMove);
  FRIEND_TEST(MainTests, OperatorMove2);
};

#endif
