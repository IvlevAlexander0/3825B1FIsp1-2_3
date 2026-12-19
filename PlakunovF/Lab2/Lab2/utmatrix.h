#pragma once
#include <iostream>
#include <stdexcept>
#include <utility>

const int MAX_VECTOR_SIZE = 100000000;
const int MAX_MATRIX_SIZE = 10000;

// Шаблон вектора
template <class ValType>
class TVector
{
protected:
    int Size;
    int StartIndex;
    ValType* pVector;

    int StoredSize() const { return Size - StartIndex; }

    int PhysicalIndex(int pos) const {
        if (pos < StartIndex || pos >= Size)
            throw std::out_of_range("Не верная позиция вектора");
        return pos - StartIndex;
    }

    void Swap(TVector& v) noexcept {
        std::swap(Size, v.Size);
        std::swap(StartIndex, v.StartIndex);
        std::swap(pVector, v.pVector);
    }

public:
    TVector(int s = 10, int si = 0)
        : Size(s), StartIndex(si), pVector(nullptr) {
        if (Size < 0 || Size > MAX_VECTOR_SIZE)
            throw std::invalid_argument("Недопустимый размер вектора");
        if (StartIndex < 0 || StartIndex > Size)
            throw std::invalid_argument("Начальный индекс не может быть больше размера");
        pVector = new ValType[StoredSize()]();
    }

    TVector(const TVector& v)
        : Size(v.Size), StartIndex(v.StartIndex),
          pVector(new ValType[v.StoredSize()]()) {
        for (int i = 0; i < StoredSize(); ++i)
            pVector[i] = v.pVector[i];
    }

    ~TVector() { delete[] pVector; }

    int GetSize() const { return Size; }
    int GetStartIndex() const { return StartIndex; }

    ValType& operator[](int pos) {
        return pVector[PhysicalIndex(pos)];
    }

    const ValType& operator[](int pos) const {
        return pVector[PhysicalIndex(pos)];
    }

    bool operator==(const TVector& v) const {
        if (Size != v.Size || StartIndex != v.StartIndex)
            return false;
        for (int i = 0; i < StoredSize(); ++i)
            if (pVector[i] != v.pVector[i])
                return false;
        return true;
    }

    bool operator!=(const TVector& v) const { return !(*this == v); }

    TVector& operator=(const TVector& v) {
        if (this != &v) {
            TVector tmp(v);
            Swap(tmp);
        }
        return *this;
    }

    // скалярные операции
    TVector operator+(const ValType& val) const {
        TVector v(*this);
        for (int i = 0; i < StoredSize(); ++i)
            v.pVector[i] += val;
        return v;
    }

    TVector operator-(const ValType& val) const {
        TVector v(*this);
        for (int i = 0; i < StoredSize(); ++i)
            v.pVector[i] -= val;
        return v;
    }

    TVector operator*(const ValType& val) const {
        TVector v(*this);
        for (int i = 0; i < StoredSize(); ++i)
            v.pVector[i] *= val;
        return v;
    }

    // векторные операции
    TVector operator+(const TVector& v) const {
        if (Size != v.Size || StartIndex != v.StartIndex)
            throw std::invalid_argument("Размеры или индексы не совпадают");
        TVector result(Size, StartIndex);
        for (int i = 0; i < StoredSize(); ++i)
            result.pVector[i] = pVector[i] + v.pVector[i];
        return result;
    }

    TVector operator-(const TVector& v) const {
        if (Size != v.Size || StartIndex != v.StartIndex)
            throw std::invalid_argument("Размеры или индексы не совпадают");
        TVector result(Size, StartIndex);
        for (int i = 0; i < StoredSize(); ++i)
            result.pVector[i] = pVector[i] - v.pVector[i];
        return result;
    }

    ValType operator*(const TVector& v) const {
        if (Size != v.Size || StartIndex != v.StartIndex)
            throw std::invalid_argument("Размеры или индексы не совпадают");
        ValType result = ValType{};
        for (int i = 0; i < StoredSize(); ++i)
            result += pVector[i] * v.pVector[i];
        return result;
    }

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
    using Base = TVector<TVector<ValType>>;

private:
    static int CheckMatrixSize(int s) {
        if (s <= 0 || s > MAX_MATRIX_SIZE)
            throw std::invalid_argument("Недопустимый размер матрицы.");
        return s;
    }

    static int CheckSource(const Base& mt) {
        const int n = CheckMatrixSize(mt.GetSize());

        if (mt.GetStartIndex() != 0)
            throw std::invalid_argument("Внешний вектор строк должен начинаться с индекса 0");

        for (int i = 0; i < n; ++i) {
            const TVector<ValType>& row = mt[i];
            if (row.GetSize() != n || row.GetStartIndex() != 0)
                throw std::invalid_argument("Все строки исходной матрицы должны иметь размер N и StartIndex = 0");
        }
        return n;
    }

public:
    TMatrix(int s = 10) : Base(CheckMatrixSize(s)) {
        for (int i = 0; i < s; ++i)
            this->pVector[i] = TVector<ValType>(s, i);
    }

    TMatrix(const TMatrix& mt) : Base(static_cast<const Base&>(mt)) {}

    TMatrix(const Base& mt) : Base(CheckSource(mt)) {
        const int n = mt.GetSize();
        for (int i = 0; i < n; ++i) {
            this->pVector[i] = TVector<ValType>(n, i);
            for (int j = i; j < n; ++j)
                this->pVector[i][j] = mt[i][j];
        }
    }

    void SetElement(int row, int col, const ValType& val) {
        if (row < 0 || row >= this->Size || col < 0 || col >= this->Size)
            throw std::out_of_range("Индекс вне диапазона");
        if (col < row)
            throw std::out_of_range("Нельзя изменять элементы ниже главной диагонали");
        this->pVector[row][col] = val;
    }

    ValType GetElement(int row, int col) const {
        if (row < 0 || row >= this->Size || col < 0 || col >= this->Size)
            throw std::out_of_range("Индекс вне диапазона");
        if (col < row)
            return ValType{};
        return this->pVector[row][col];
    }

    bool operator==(const TMatrix& mt) const {
        return Base::operator==(static_cast<const Base&>(mt));
    }

    bool operator!=(const TMatrix& mt) const { return !(*this == mt); }

    TMatrix& operator=(const TMatrix& mt) {
        Base::operator=(static_cast<const Base&>(mt));
        return *this;
    }

    TMatrix operator+(const TMatrix& mt) const {
        if (this->Size != mt.Size)
            throw std::invalid_argument("Размеры");
        TMatrix result(*this);
        for (int i = 0; i < this->Size; ++i)
            result.pVector[i] = this->pVector[i] + mt.pVector[i];
        return result;
    }

    TMatrix operator-(const TMatrix& mt) const {
        if (this->Size != mt.Size)
            throw std::invalid_argument("Размеры");
        TMatrix result(*this);
        for (int i = 0; i < this->Size; ++i)
            result.pVector[i] = this->pVector[i] - mt.pVector[i];
        return result;
    }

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
