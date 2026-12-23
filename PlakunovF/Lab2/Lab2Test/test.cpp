#include "pch.h"
#include <gtest/gtest.h>
#include "utmatrix.h"
#include <sstream>

// ---------------- TVector ----------------

TEST(TVectorTest, DefaultConstructor) {
    TVector<int> v;
    EXPECT_EQ(v.GetSize(), 10);
    EXPECT_EQ(v.GetStartIndex(), 0);
    for (int i = 0; i < 10; ++i) EXPECT_EQ(v[i], 0);
}

TEST(TVectorTest, CompactStorageAndOffsetAccess) {
    TVector<int> v(6, 2);
    EXPECT_EQ(v.GetSize(), 6);
    EXPECT_EQ(v.GetStartIndex(), 2);
    EXPECT_THROW(v[0], std::out_of_range);
    EXPECT_THROW(v[1], std::out_of_range);
    v[2] = 10; v[5] = 40;
    EXPECT_EQ(v[2], 10);
    EXPECT_EQ(v[5], 40);
    EXPECT_THROW(v[6], std::out_of_range);
}

TEST(TVectorTest, EmptyStoredPart) {
    TVector<int> v(4, 4);
    EXPECT_EQ(v.GetSize(), 4);
    EXPECT_EQ(v.GetStartIndex(), 4);
    std::ostringstream out;
    out << v;
    EXPECT_EQ(out.str(), "0 0 0 0");
}

TEST(TVectorTest, InvalidConstructorArguments) {
    EXPECT_THROW((TVector<int>(-1, 0)), std::invalid_argument);
    EXPECT_THROW((TVector<int>(3, -1)), std::invalid_argument);
    EXPECT_THROW((TVector<int>(3, 4)), std::invalid_argument);
    EXPECT_THROW((TVector<int>(MAX_VECTOR_SIZE + 1, 0)), std::invalid_argument);
}

TEST(TVectorTest, CopyConstructorAndAssignment) {
    TVector<int> a(5, 2);
    a[2] = 7; a[4] = 9;
    TVector<int> b(a);
    EXPECT_TRUE(a == b);
    TVector<int> c;
    c = a;
    EXPECT_TRUE(a == c);
    c[2] = 100;
    EXPECT_EQ(a[2], 7);
}

TEST(TVectorTest, ArithmeticOperations) {
    TVector<int> a(5, 2), b(5, 2);
    a[2] = 1; a[3] = 2; a[4] = 3;
    b[2] = 4; b[3] = 5; b[4] = 6;
    auto sum = a + b;
    auto diff = b - a;
    EXPECT_EQ(sum[2], 5); EXPECT_EQ(sum[4], 9);
    EXPECT_EQ(diff[2], 3); EXPECT_EQ(diff[4], 3);
    EXPECT_EQ(a * b, 32);
    EXPECT_EQ((a + 2)[3], 4);
    EXPECT_EQ((a - 1)[4], 2);
    EXPECT_EQ((a * 3)[2], 3);
}

TEST(TVectorTest, IncompatibleVectorsThrow) {
    TVector<int> a(3, 0), b(4, 0), c(3, 1);
    EXPECT_THROW(a + b, std::invalid_argument);
    EXPECT_THROW(a - b, std::invalid_argument);
    EXPECT_THROW(a * b, std::invalid_argument);
    EXPECT_THROW(a + c, std::invalid_argument);
}

TEST(TVectorTest, EqualityAndInequality) {
    TVector<int> a(3, 1), b(3, 1), c(3, 0);
    a[1] = b[1] = 5;
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    EXPECT_TRUE(a != c);
}

TEST(TVectorTest, StreamInputOutput) {
    TVector<int> v(5, 2);
    std::istringstream input("11 22 33");
    input >> v;
    EXPECT_TRUE(input.good() || input.eof());
    EXPECT_EQ(v[2], 11); EXPECT_EQ(v[4], 33);
    std::ostringstream output;
    output << v;
    EXPECT_EQ(output.str(), "0 0 11 22 33");
}

TEST(TVectorTest, FailedInputDoesNotChangeObject) {
    TVector<int> v(3, 1);
    v[1] = 8; v[2] = 9;
    std::istringstream input("100 bad");
    input >> v;
    EXPECT_EQ(v[1], 8);
    EXPECT_EQ(v[2], 9);
}

// ---------------- TMatrix ----------------

TEST(TMatrixTest, ConstructorAndCompactRows) {
    TMatrix<int> m(3);
    EXPECT_EQ(m.GetSize(), 3);
    EXPECT_EQ(m[0].GetSize(), 3); EXPECT_EQ(m[0].GetStartIndex(), 0);
    EXPECT_EQ(m[1].GetSize(), 3); EXPECT_EQ(m[1].GetStartIndex(), 1);
    EXPECT_EQ(m[2].GetSize(), 3); EXPECT_EQ(m[2].GetStartIndex(), 2);
    EXPECT_THROW(m[1][0], std::out_of_range);
}

TEST(TMatrixTest, SetGetAndLowerTriangle) {
    TMatrix<int> m(3);
    m[0][0] = 1; m[0][2] = 3;
    m[1][1] = 5; m[2][2] = 9;
    EXPECT_EQ(m[0][0], 1);
    EXPECT_EQ(m[0][2], 3);
    EXPECT_THROW(m[2][1] = 7, std::out_of_range);
    EXPECT_THROW(m[3][3] = 7, std::out_of_range);
    EXPECT_THROW(m[-1][0], std::out_of_range);
}

TEST(TMatrixTest, AdditionSubtractionAndSizeMismatch) {
    TMatrix<int> a(2), b(2), c(3);
    a[0][0] = 1; a[0][1] = 2; a[1][1] = 3;
    b[0][0] = 10; b[0][1] = 20; b[1][1] = 30;
    auto sum = a + b;
    auto diff = b - a;
    EXPECT_EQ(sum[0][1], 22);
    EXPECT_EQ(sum[1][1], 33);
    EXPECT_EQ(diff[0][0], 9);
    EXPECT_THROW(a + c, std::invalid_argument);
    EXPECT_THROW(a - c, std::invalid_argument);
}

TEST(TMatrixTest, CopyAssignmentAndComparison) {
    TMatrix<int> a(2);
    a[0][1] = 12;
    TMatrix<int> b(a);
    EXPECT_TRUE(a == b);
    TMatrix<int> c;
    c = a;
    EXPECT_TRUE(c == a);
    c[0][1] = 99;
    EXPECT_TRUE(c != a);
}

TEST(TMatrixTest, InvalidSizes) {
    EXPECT_THROW((TMatrix<int>(0)), std::invalid_argument);
    EXPECT_THROW((TMatrix<int>(-1)), std::invalid_argument);
    EXPECT_THROW((TMatrix<int>(MAX_MATRIX_SIZE + 1)), std::invalid_argument);
    EXPECT_NO_THROW((TMatrix<int>(1)));
}

TEST(TMatrixTest, ConversionFromFullSquareVector) {
    TVector<TVector<int>> source(3);
    for (int i = 0; i < 3; ++i) {
        source[i] = TVector<int>(3, i);
        for (int j = i; j < 3; ++j) source[i][j] = 10 * i + j;
    }
    TMatrix<int> m(source);
    EXPECT_EQ(m[0][2], 2);
    EXPECT_EQ(m[1][2], 12);
    EXPECT_EQ(m[2][2], 22);
}

TEST(TMatrixTest, ConversionRejectsWrongRowSize) {
    TVector<TVector<int>> source(3);
    source[0] = TVector<int>(3, 0);
    source[1] = TVector<int>(2, 1);
    source[2] = TVector<int>(3, 2);
    EXPECT_THROW((TMatrix<int>(source)), std::invalid_argument);
}

TEST(TMatrixTest, ConversionRejectsWrongRowStartIndex) {
    TVector<TVector<int>> source(2);
    source[0] = TVector<int>(2, 0);
    source[1] = TVector<int>(2, 0);
    EXPECT_THROW((TMatrix<int>(source)), std::invalid_argument);
}

TEST(TMatrixTest, ConversionRejectsNonzeroOuterStartIndex) {
    TVector<TVector<int>> source(3, 1);
    EXPECT_THROW((TMatrix<int>(source)), std::invalid_argument);
}

TEST(TMatrixTest, MatrixStreamInputOutput) {
    TMatrix<int> m(2);
    std::istringstream input("1 2 3");
    input >> m;
    EXPECT_EQ(m[0][0], 1);
    EXPECT_EQ(m[0][1], 2);
    EXPECT_EQ(m[1][1], 3);
    std::ostringstream output;
    output << m;
    EXPECT_EQ(output.str(), "1 2\n0 3");
}

TEST(TMatrixTest, FailedMatrixInputDoesNotChangeObject) {
    TMatrix<int> m(2);
    m[0][0] = 7;
    m[0][1] = 8;
    m[1][1] = 9;
    std::istringstream input("1 invalid");
    input >> m;
    EXPECT_EQ(m[0][0], 7);
    EXPECT_EQ(m[1][1], 9);
}
