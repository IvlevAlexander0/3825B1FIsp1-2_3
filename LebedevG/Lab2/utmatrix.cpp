#include "utmatrix.h"
#include <stdexcept>
#include <type_traits>

namespace {
    template <class T>
    int checkMatrixSize(int s) {
        if (s < 0 || s > MAX_MATRIX_SIZE) {
            throw std::invalid_argument("Invalid matrix size");
        }
        return s;
    }

    template <class T>
    const TVector<TVector<T>>& checkMatrixCopy(const TVector<TVector<T>>& mt) {
        if (mt.GetSize() < 0 || mt.GetSize() > MAX_MATRIX_SIZE) {
            throw std::invalid_argument("Invalid matrix size");
        }
        return mt;
    }
}

template <class ValType>
TVector<ValType>::TVector(int s, int si) : Size(s), StartIndex(si) {
    if (s < 0 || si < 0 || si > s || (s > 0 && si == s) || s > MAX_VECTOR_SIZE) {
        throw std::invalid_argument("Invalid vector size or start index");
    }
    pVector = new ValType[Size - StartIndex]();
}

template <class ValType>
TVector<ValType>::TVector(const TVector &v) : Size(v.Size), StartIndex(v.StartIndex) {
    pVector = new ValType[Size - StartIndex]();
    for (int i = 0; i < Size - StartIndex; ++i) {
        pVector[i] = v.pVector[i];
    }
}

template <class ValType>
TVector<ValType>::~TVector() {
    delete[] pVector;
}

template <class ValType>
ValType& TVector<ValType>::operator[](int pos) {
    if (pos < StartIndex || pos >= Size) {
        throw std::out_of_range("Index out of range");
    }
    return pVector[pos - StartIndex];
}

template <class ValType>
const ValType& TVector<ValType>::operator[](int pos) const {
    if (pos < StartIndex || pos >= Size) {
        throw std::out_of_range("Index out of range");
    }
    return pVector[pos - StartIndex];
}

template <class ValType>
bool TVector<ValType>::operator==(const TVector &v) const {
    if (Size != v.Size || StartIndex != v.StartIndex) return false;
    for (int i = 0; i < Size - StartIndex; ++i) {
        if (pVector[i] != v.pVector[i]) return false;
    }
    return true;
}

template <class ValType>
bool TVector<ValType>::operator!=(const TVector &v) const {
    return !(*this == v);
}

template <class ValType>
TVector<ValType>& TVector<ValType>::operator=(const TVector &v) {
    if (this == &v) return *this;

    int newLen = v.Size - v.StartIndex;
    ValType* tmp = new ValType[newLen]();
    for (int i = 0; i < newLen; ++i) {
        tmp[i] = v.pVector[i];
    }

    delete[] pVector;
    pVector = tmp;
    Size = v.Size;
    StartIndex = v.StartIndex;
    return *this;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator+(const ValType &val) const {
    TVector<ValType> res(*this);
    for (int i = 0; i < Size - StartIndex; ++i) {
        res.pVector[i] = pVector[i] + val;
    }
    return res;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator-(const ValType &val) const {
    TVector<ValType> res(*this);
    for (int i = 0; i < Size - StartIndex; ++i) {
        res.pVector[i] = pVector[i] - val;
    }
    return res;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator*(const ValType &val) const {
    if constexpr (std::is_arithmetic_v<ValType>) {
        TVector<ValType> res(*this);
        for (int i = 0; i < Size - StartIndex; ++i) {
            res.pVector[i] = pVector[i] * val;
        }
        return res;
    } else {
        return TVector<ValType>(0, 0);
    }
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator+(const TVector &v) const {
    if (Size != v.Size || StartIndex != v.StartIndex) {
        throw std::invalid_argument("Different sizes or start indices");
    }
    TVector<ValType> res(*this);
    for (int i = 0; i < Size - StartIndex; ++i) {
        res.pVector[i] = pVector[i] + v.pVector[i];
    }
    return res;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator-(const TVector &v) const {
    if (Size != v.Size || StartIndex != v.StartIndex) {
        throw std::invalid_argument("Different sizes or start indices");
    }
    TVector<ValType> res(*this);
    for (int i = 0; i < Size - StartIndex; ++i) {
        res.pVector[i] = pVector[i] - v.pVector[i];
    }
    return res;
}

template <class ValType>
ValType TVector<ValType>::operator*(const TVector &v) const {
    if (Size != v.Size || StartIndex != v.StartIndex) {
        throw std::invalid_argument("Different sizes or start indices");
    }
    if constexpr (std::is_arithmetic_v<ValType>) {
        ValType res = 0;
        for (int i = 0; i < Size - StartIndex; ++i) {
            res = res + (pVector[i] * v.pVector[i]);
        }
        return res;
    } else {
        return ValType();
    }
}


template <class ValType>
TMatrix<ValType>::TMatrix(int s) : TVector<TVector<ValType>>(checkMatrixSize<ValType>(s), 0) {
    for (int i = 0; i < s; ++i) {
        this->pVector[i] = TVector<ValType>(s, i);
    }
}

template <class ValType>
TMatrix<ValType>::TMatrix(const TMatrix &mt) : TVector<TVector<ValType>>(mt) {}

template <class ValType>
TMatrix<ValType>::TMatrix(const TVector<TVector<ValType>> &mt)
    : TVector<TVector<ValType>>(checkMatrixCopy<ValType>(mt)) {}

template <class ValType>
bool TMatrix<ValType>::operator==(const TMatrix &mt) const {
    return TVector<TVector<ValType>>::operator==(mt);
}

template <class ValType>
bool TMatrix<ValType>::operator!=(const TMatrix &mt) const {
    return !(*this == mt);
}

template <class ValType>
TMatrix<ValType>& TMatrix<ValType>::operator=(const TMatrix &mt) {
    TVector<TVector<ValType>>::operator=(mt);
    return *this;
}

template <class ValType>
TMatrix<ValType> TMatrix<ValType>::operator+(const TMatrix &mt) const {
    if (this->GetSize() != mt.GetSize()) {
        throw std::invalid_argument("Different matrix sizes");
    }
    TMatrix<ValType> res(*this);
    for (int i = 0; i < this->Size; ++i) {
        res.pVector[i] = this->pVector[i] + mt.pVector[i];
    }
    return res;
}

template <class ValType>
TMatrix<ValType> TMatrix<ValType>::operator-(const TMatrix &mt) const {
    if (this->GetSize() != mt.GetSize()) {
        throw std::invalid_argument("Different matrix sizes");
    }
    TMatrix<ValType> res(*this);
    for (int i = 0; i < this->Size; ++i) {
        res.pVector[i] = this->pVector[i] - mt.pVector[i];
    }
    return res;
}

template class TVector<int>;
template class TVector<TVector<int>>;
template class TMatrix<int>;