
#pragma once

#include <iostream>
#include <stdexcept>

const int MAX_VECTOR_SIZE = 100000000;
const int MAX_MATRIX_SIZE = 10000;

namespace utmatrix_detail {

    inline int checkedVectorLength(int size, int startIndex)
    {
        if (size < 0 || size > MAX_VECTOR_SIZE) {
            throw std::invalid_argument("Invalid vector size");
        }

        if (startIndex < 0 || startIndex > size) {
            throw std::invalid_argument("Invalid vector start index");
        }

        return size - startIndex;
    }

    inline int checkedMatrixSize(int size)
    {
        if (size < 0 || size > MAX_MATRIX_SIZE) {
            throw std::invalid_argument("Invalid matrix size");
        }

        return size;
    }

    template <class T>
    const TVector<TVector<T>>& checkedTriangularMatrix(
        const TVector<TVector<T>>& matrix);
}

template <class ValType>
class TVector
{
protected:
    int Size;
    int StartIndex;
    ValType* pVector;

public:
    TVector(int s = 10, int si = 0);
    TVector(const TVector& v);
    ~TVector();

    int GetSize() const { return Size; }
    int GetStartIndex() const { return StartIndex; }

    ValType& operator[](int pos);
    const ValType& operator[](int pos) const;

    bool operator==(const TVector& v) const;
    bool operator!=(const TVector& v) const;

    TVector& operator=(const TVector& v);

    TVector operator+(const ValType& val) const;
    TVector operator-(const ValType& val) const;
    TVector operator*(const ValType& val) const;

    TVector operator+(const TVector& v) const;
    TVector operator-(const TVector& v) const;
    ValType operator*(const TVector& v) const;

    friend std::istream& operator>>(std::istream& in, TVector& v)
    {
        TVector tmp(v.Size, v.StartIndex);

        for (int i = v.StartIndex; i < v.Size; ++i) {
            in >> tmp[i];
        }

        if (!in.fail()) {
            v = tmp;
        }

        return in;
    }

    friend std::ostream& operator<<(std::ostream& out, const TVector& v)
    {
        for (int i = 0; i < v.Size; ++i) {
            if (i > 0) {
                out << ' ';
            }

            if (i < v.StartIndex) {
                out << ValType{};
            }
            else {
                out << v[i];
            }
        }

        return out;
    }
};

template <class ValType>
class TMatrix : public TVector<TVector<ValType>>
{
public:
    TMatrix(int s = 10);
    TMatrix(const TMatrix& mt);
    TMatrix(const TVector<TVector<ValType>>& mt);

    bool operator==(const TMatrix& mt) const;
    bool operator!=(const TMatrix& mt) const;

    TMatrix& operator=(const TMatrix& mt);

    TMatrix operator+(const TMatrix& mt) const;
    TMatrix operator-(const TMatrix& mt) const;

    friend std::istream& operator>>(std::istream& in, TMatrix& mt)
    {
        TMatrix tmp(mt.GetSize());

        for (int i = 0; i < mt.GetSize(); ++i) {
            in >> tmp[i];
        }

        if (!in.fail()) {
            mt = tmp;
        }

        return in;
    }

    friend std::ostream& operator<<(std::ostream& out, const TMatrix& mt)
    {
        for (int i = 0; i < mt.GetSize(); ++i) {
            if (i > 0) {
                out << '\n';
            }

            out << mt[i];
        }

        return out;
    }
};

// Проверка структуры матрицы
namespace utmatrix_detail {

    template <class T>
    const TVector<TVector<T>>& checkedTriangularMatrix(
        const TVector<TVector<T>>& matrix)
    {
        const int n = matrix.GetSize();

        if (matrix.GetStartIndex() != 0) {
            throw std::invalid_argument("Matrix must start at index zero");
        }

        if (n < 0 || n > MAX_MATRIX_SIZE) {
            throw std::invalid_argument("Invalid matrix size");
        }

        for (int i = 0; i < n; ++i) {
            if (matrix[i].GetSize() != n ||
                matrix[i].GetStartIndex() != i) {
                throw std::invalid_argument(
                    "Input does not have upper-triangular structure");
            }
        }

        return matrix;
    }
}

template <class ValType>
TVector<ValType>::TVector(int s, int si)
    : Size(s),
      StartIndex(si),
      pVector(new ValType[
          utmatrix_detail::checkedVectorLength(s, si)]{})
{
}

template <class ValType>
TVector<ValType>::TVector(const TVector& v)
    : Size(v.Size),
      StartIndex(v.StartIndex),
      pVector(new ValType[Size - StartIndex]{})
{
    for (int i = 0; i < Size - StartIndex; ++i) {
        pVector[i] = v.pVector[i];
    }
}

template <class ValType>
TVector<ValType>::~TVector()
{
    delete[] pVector;
}

template <class ValType>
ValType& TVector<ValType>::operator[](int pos)
{
    if (pos < StartIndex || pos >= Size) {
        throw std::out_of_range("Vector index is out of range");
    }

    return pVector[pos - StartIndex];
}

template <class ValType>
const ValType& TVector<ValType>::operator[](int pos) const
{
    if (pos < StartIndex || pos >= Size) {
        throw std::out_of_range("Vector index is out of range");
    }

    return pVector[pos - StartIndex];
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator*(
    const ValType& val) const
{
    TVector result(*this);

    for (int i = 0; i < Size - StartIndex; ++i) {
        result.pVector[i] = pVector[i] * val;
    }

    return result;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator+(
    const ValType& val) const
{
    TVector result(*this);

    for (int i = 0; i < Size - StartIndex; ++i) {
        result.pVector[i] = pVector[i] + val;
    }

    return result;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator-(
    const ValType& val) const
{
    TVector result(*this);

    for (int i = 0; i < Size - StartIndex; ++i) {
        result.pVector[i] = pVector[i] - val;
    }

    return result;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator+(
    const TVector& v) const
{
    if (Size != v.Size || StartIndex != v.StartIndex) {
        throw std::invalid_argument(
            "Vectors must have equal size and start index");
    }

    TVector result(Size, StartIndex);

    for (int i = 0; i < Size - StartIndex; ++i) {
        result.pVector[i] = pVector[i] + v.pVector[i];
    }

    return result;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator-(
    const TVector& v) const
{
    if (Size != v.Size || StartIndex != v.StartIndex) {
        throw std::invalid_argument(
            "Vectors must have equal size and start index");
    }

    TVector result(Size, StartIndex);

    for (int i = 0; i < Size - StartIndex; ++i) {
        result.pVector[i] = pVector[i] - v.pVector[i];
    }

    return result;
}

template <class ValType>
ValType TVector<ValType>::operator*(
    const TVector& v) const
{
    if (Size != v.Size || StartIndex != v.StartIndex) {
        throw std::invalid_argument(
            "Vectors must have equal size and start index");
    }

    ValType result{};

    for (int i = 0; i < Size - StartIndex; ++i) {
        result = result + pVector[i] * v.pVector[i];
    }

    return result;
}

template <class ValType>
bool TVector<ValType>::operator==(const TVector& v) const
{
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

template <class ValType>
bool TVector<ValType>::operator!=(const TVector& v) const
{
    return !(*this == v);
}

template <class ValType>
TVector<ValType>& TVector<ValType>::operator=(
    const TVector& v)
{
    if (this == &v) {
        return *this;
    }

    ValType* newVector = new ValType[
        v.Size - v.StartIndex]{};

    try {
        for (int i = 0; i < v.Size - v.StartIndex; ++i) {
            newVector[i] = v.pVector[i];
        }
    }
    catch (...) {
        delete[] newVector;
        throw;
    }

    delete[] pVector;

    Size = v.Size;
    StartIndex = v.StartIndex;
    pVector = newVector;

    return *this;
}

template <class ValType>
TMatrix<ValType>::TMatrix(int s)
    : TVector<TVector<ValType>>(
        utmatrix_detail::checkedMatrixSize(s), 0)
{
    for (int i = 0; i < s; ++i) {
        (*this)[i] = TVector<ValType>(s, i);
    }
}

template <class ValType>
TMatrix<ValType>::TMatrix(const TMatrix& mt)
    : TVector<TVector<ValType>>(mt)
{
}

template <class ValType>
TMatrix<ValType>::TMatrix(
    const TVector<TVector<ValType>>& mt)
    : TVector<TVector<ValType>>(
        utmatrix_detail::checkedTriangularMatrix(mt))
{
}

template <class ValType>
bool TMatrix<ValType>::operator==(const TMatrix& mt) const
{
    return TVector<TVector<ValType>>::operator==(mt);
}

template <class ValType>
bool TMatrix<ValType>::operator!=(const TMatrix& mt) const
{
    return !(*this == mt);
}

template <class ValType>
TMatrix<ValType>& TMatrix<ValType>::operator=(
    const TMatrix& mt)
{
    TVector<TVector<ValType>>::operator=(mt);
    return *this;
}

template <class ValType>
TMatrix<ValType> TMatrix<ValType>::operator+(
    const TMatrix& mt) const
{
    const TVector<TVector<ValType>>& left = *this;
    const TVector<TVector<ValType>>& right = mt;

    return TMatrix(left + right);
}

template <class ValType>
TMatrix<ValType> TMatrix<ValType>::operator-(
    const TMatrix& mt) const
{
    const TVector<TVector<ValType>>& left = *this;
    const TVector<TVector<ValType>>& right = mt;

    return TMatrix(left - right);
}
