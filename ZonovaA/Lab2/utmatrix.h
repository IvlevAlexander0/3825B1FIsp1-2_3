#pragma once
#include <stdexcept>
#include <utility>
#include <iostream>

const int MAX_VECTOR_SIZE = 100000000;
const int MAX_MATRIX_SIZE = 10000;

// Шаблон вектора
template <class ValType>
class TVector
{
protected:
  int Size;       // размер вектора
  int StartIndex; // индекс первого элемента вектора
  ValType* pVector;
public:
  TVector(int s = 10, int si = 0);
  TVector(const TVector &v);                // конструктор копирования
  ~TVector();
  int GetSize() const { return Size; }             // размер вектора
  int GetStartIndex() const { return StartIndex; } // индекс первого элемента
  ValType& operator[](int pos);             // доступ
  const ValType& operator[](int pos) const; // доступ
  bool operator==(const TVector &v) const;  // сравнение
  bool operator!=(const TVector &v) const;  // сравнение
  TVector& operator=(const TVector &v);     // присваивание

  // скалярные операции
  TVector  operator+(const ValType &val) const;   // прибавить скаляр
  TVector  operator-(const ValType &val) const;   // вычесть скаляр
  TVector  operator*(const ValType &val) const;   // умножить на скаляр

  // векторные операции
  TVector  operator+(const TVector &v) const;     // сложение
  TVector  operator-(const TVector &v) const;     // вычитание
  ValType  operator*(const TVector &v) const;     // скалярное произведение

  // ввод-вывод

  friend std::istream& operator>>(std::istream& in, TVector& v) {
      int size = v.GetSize();
      int startIndex = v.GetStartIndex();
      TVector tmp(size, startIndex);
      for (int i = startIndex; i < size; ++i) {
          in >> tmp[i];
      }

      if (!in.fail()) {
          v = tmp;
      }
      return in;
  }

  friend std::ostream& operator<<(std::ostream& out, const TVector& v) {
      for (int i = 0; i < v.GetSize(); ++i) {
          if (i > 0) {
              out << ' ';
          }
          if (i < v.GetStartIndex()) {
              out << ValType{};
          }
          else {
              out << v[i];
          }
      }
      return out;
  }
};

// Верхнетреугольная матрица
template <class ValType>
class TMatrix : public TVector<TVector<ValType>>
{
public:
  TMatrix(int s = 10);                           
  TMatrix(const TMatrix &mt);                    // копирование
  TMatrix(const TVector<TVector<ValType>> &mt);  // преобразование типа
  bool operator==(const TMatrix &mt) const;      // сравнение
  bool operator!=(const TMatrix &mt) const;      // сравнение
  TMatrix& operator= (const TMatrix &mt);        // присваивание
  TMatrix  operator+ (const TMatrix &mt) const;        // сложение
  TMatrix  operator- (const TMatrix &mt) const;        // вычитание

  // ввод / вывод
  friend std::istream& operator>>(std::istream& in, TMatrix& mt) {
      int size = mt.GetSize();
      TMatrix tmp(size);
      for (int i = 0; i < size; ++i) {
          in >> tmp[i];
      }

      if (!in.fail()) {
          mt = tmp;
      }
      return in;
  }

  friend std::ostream& operator<<(std::ostream& out, const TMatrix& mt) {
      for (int i = 0; i < mt.GetSize(); ++i) {
          if (i > 0) {
              out << '\n';
          }
          out << mt[i];
      }
      return out;
  }
};


template <class ValType>
//конструктор с параметрами
TVector<ValType>::TVector(int s, int si) {
    if (s < 0 || s > MAX_VECTOR_SIZE) {
        throw std::out_of_range("Invalid vector size");
    }
    if (si < 0 || si > s) {
        throw std::out_of_range("Invalid start index");
    }
    Size = s;
    StartIndex = si;
    pVector = new ValType[Size - StartIndex]{};
}

//конструктор копирования (принимает константную ссылку на другой вектор)
template <class ValType>
TVector<ValType>::TVector(const TVector& v) {
    Size = v.Size;
    StartIndex = v.StartIndex;
    pVector = new ValType[Size - StartIndex];
    try {
        for (int i = 0; i < Size - StartIndex; ++i) {
            pVector[i] = v.pVector[i];
        }
    }
    catch (...) {
        delete[] pVector;
        throw;
    }
}

//деструктор 
template <class ValType>
TVector<ValType>::~TVector() {
    delete[] pVector;
    pVector = nullptr;
}

//оператор доступа []
template <class ValType>
ValType& TVector<ValType>::operator[](int pos) {
    if (pos < StartIndex || pos >= Size) {
        throw std::out_of_range("Index out of range");
    }

    return pVector[pos - StartIndex];
}

//оператор доступа [] только для чтения 
template <class ValType>
const ValType& TVector<ValType>::operator[](int pos) const {
    if (pos < StartIndex || pos >= Size) {
        throw std::out_of_range("Index out of range");
    }

    return pVector[pos - StartIndex];
}

//оператор сравнения на равенство ==
template <class ValType>
bool TVector<ValType>::operator==(const TVector& v) const {
    if (this == &v) {
        return true;
    }
    if (Size != v.Size || StartIndex != v.StartIndex) {
        return false;
    }
    for (int i = 0; i < Size - StartIndex; ++i) {
        if (pVector[i] != v.pVector[i]) {
            return false;
        }
    }
    return true;
}

//оператор сравнения на неравенство !=
template <class ValType>
bool TVector<ValType>::operator!=(const TVector& v) const {
    return !(*this == v);
}

//оператор присваивания =
template <class ValType>
TVector<ValType>& TVector<ValType>::operator=(const TVector& v) {
    if (this != &v) {
        TVector tmp(v);
        std::swap(Size, tmp.Size);
        std::swap(StartIndex, tmp.StartIndex);
        std::swap(pVector, tmp.pVector);
    }
    return *this;
}

//скалярное сложение (вектор + число)
template <class ValType>
TVector<ValType> TVector<ValType>::operator+(const ValType& val) const {
    TVector<ValType> res(*this);
    for (int i = 0; i < Size - StartIndex; ++i) {
        res.pVector[i] = res.pVector[i] + val;
    }
    return res;
}

//скалярного вычитание (вектор - число)
template <class ValType>
TVector<ValType> TVector<ValType>::operator-(const ValType& val) const {
    TVector<ValType> res(*this);
    for (int i = 0; i < Size - StartIndex; ++i) {
        res.pVector[i] = res.pVector[i] - val;
    }
    return res;
}

//скалярное умножение (вектор * число)
template <class ValType>
TVector<ValType> TVector<ValType>::operator*(const ValType& val) const {
    TVector<ValType> res(*this);
    for (int i = 0; i < Size - StartIndex; ++i) {
        res.pVector[i] = res.pVector[i] * val;
    }
    return res;
}

//векторное сложение (вектор + вектор)
template <class ValType>
TVector<ValType> TVector<ValType>::operator+(const TVector& v) const {
    if (Size != v.Size || StartIndex != v.StartIndex) {
        throw std::invalid_argument("Vectors have different sizes"); //складывать можно только векторы одинакового размера и с одинаковым нач индексом
    }
    TVector<ValType> res(*this);
    for (int i = 0; i < Size - StartIndex; ++i) {
        res.pVector[i] = res.pVector[i] + v.pVector[i];
    }
    return res;
}

//векторное вычитание (вектор - вектор)
template <class ValType>
TVector<ValType> TVector<ValType>::operator-(const TVector& v) const {
    if (Size != v.Size || StartIndex != v.StartIndex) {
        throw std::invalid_argument("Vectors have different sizes");
    }
    TVector<ValType> res(*this);
    for (int i = 0; i < Size - StartIndex; ++i) {
        res.pVector[i] = res.pVector[i] - v.pVector[i];
    }
    return res;
}

//скалярное произведение (вектор * вектор)
template <class ValType>
ValType TVector<ValType>::operator*(const TVector& v) const {
    if (Size != v.Size || StartIndex != v.StartIndex) {
        throw std::invalid_argument("Vectors have different sizes");
    }
    ValType result = ValType{};
    for (int i = 0; i < Size - StartIndex; ++i) {
        result = result + (pVector[i] * v.pVector[i]);
    }
    return result; //возвращаем скаляр
}

//конструктор матрицы
template <class ValType>
TMatrix<ValType>::TMatrix(int s) : TVector<TVector<ValType>>((s < 0 || s > MAX_MATRIX_SIZE) ? throw std::out_of_range("size matrix ne dopustim") : s, 0) {
    for (int i = 0; i < s; ++i) {
        this->pVector[i] = TVector<ValType>(s, i); // this-> обязателен, так как pVector унаследован от шаблонного базового класса.
    }
}

//конструктор копирования матрицы
template <class ValType>
TMatrix<ValType>::TMatrix(const TMatrix& mt) : TVector<TVector<ValType>>(mt) {}

//конструктор преобразования типа (из обычного вектора векторов в матрицу)
template <class ValType>
TMatrix<ValType>::TMatrix(const TVector<TVector<ValType>>& mt) : TVector<TVector<ValType>>(mt) {
    const int n = this->GetSize();
    for (int i = 0; i < n; ++i) {
        const TVector<ValType>& row = mt[i];
        if (row.GetSize() != n) {
            throw std::invalid_argument("Invaild lenght");
        }
        if (row.GetStartIndex() != i) {
            throw std::invalid_argument("Invaild index");
        }
    }
}

//оператор присваивания матрицы
template <class ValType>
TMatrix<ValType>& TMatrix<ValType>::operator=(const TMatrix& mt) {
    if (this != &mt) {     //проверяем на самоприсваивание
        TVector<TVector<ValType>>::operator=(mt);
    }
    return *this;
}

//оператор сравнения матриц на равенство ==
template <class ValType>
bool TMatrix<ValType>::operator==(const TMatrix& mt) const {
    return TVector<TVector<ValType>>::operator==(mt);
}

//оператор сравнения матриц на неравенство !=
template <class ValType>
bool TMatrix<ValType>::operator!=(const TMatrix& mt) const {
    return !(*this == mt);
}

//оператор сложения матриц
template <class ValType>
TMatrix<ValType> TMatrix<ValType>::operator+(const TMatrix& mt) const {
    return TVector<TVector<ValType>>::operator+(mt);
}

//оператор вычитания матриц
template <class ValType>
TMatrix<ValType> TMatrix<ValType>::operator-(const TMatrix& mt) const {
    return TVector<TVector<ValType>>::operator-(mt);
}
