#include "pch.h"
#include "../Lab2/utmatrix.h"

// Тесты для TVector

TEST(TVectorTest, DefaultConstructor) {
    TVector<int> v;
    EXPECT_EQ(v.GetSize(), 10);
    EXPECT_EQ(v.GetStartIndex(), 0);
    for (int i = 0; i < 10; ++i) EXPECT_EQ(v[i], 0);
}

TEST(TVectorTest, CustomConstructorAndAccess) {
    TVector<int> v(5, 2);
    EXPECT_EQ(v.GetSize(), 5);
    EXPECT_EQ(v.GetStartIndex(), 2);
    EXPECT_THROW(v[0], std::out_of_range);
    EXPECT_THROW(v[1], std::out_of_range);
    v[2] = 10;
    v[4] = 60;
    EXPECT_EQ(v[2], 10);
    EXPECT_EQ(v[3], 0);
    EXPECT_EQ(v[4], 60);
    EXPECT_THROW(v[5], std::out_of_range);
}

TEST(TVectorTest, EmptyStoredPart) {
    TVector<int> v(4, 4);
    EXPECT_EQ(v.GetSize(), 4);
    EXPECT_EQ(v.GetStartIndex(), 4);
}

TEST(TVectorTest, InvalidConstructorArguments) {
    EXPECT_THROW((TVector<int>(-1, 0)), std::invalid_argument);
    EXPECT_THROW((TVector<int>(MAX_VECTOR_SIZE + 1, 0)), std::invalid_argument);
    EXPECT_THROW((TVector<int>(3, -1)), std::invalid_argument);
    EXPECT_THROW((TVector<int>(3, 4)), std::invalid_argument);
}

TEST(TVectorTest, CopyConstructorAndAssignment) {
    TVector<int> v1(3, 0);
    v1[0] = 1; v1[1] = 2; v1[2] = 3;
    TVector<int> v2(v1);
    EXPECT_TRUE(v1 == v2);
    TVector<int> v3(1);
    v3 = v1;
    EXPECT_TRUE(v3 == v1);
    v3[0] = 99;
    EXPECT_EQ(v1[0], 1);
}

TEST(TVectorTest, AdditionAndSubtraction) {
    TVector<int> v1(3);
    v1[0] = 1; v1[1] = 2; v1[2] = 3;
    TVector<int> v2(3);
    v2[0] = 10; v2[1] = 20; v2[2] = 30;
    TVector<int> sum = v1 + v2;
    EXPECT_EQ(sum[0], 11); EXPECT_EQ(sum[1], 22); EXPECT_EQ(sum[2], 33);
    TVector<int> diff = v2 - v1;
    EXPECT_EQ(diff[0], 9); EXPECT_EQ(diff[1], 18); EXPECT_EQ(diff[2], 27);
}

TEST(TVectorTest, ScalarOperations) {
    TVector<int> v(3);
    v[0] = 1; v[1] = 2; v[2] = 3;
    EXPECT_EQ((v + 10)[0], 11);
    EXPECT_EQ((v - 1)[0], 0);
    EXPECT_EQ((v * 2)[2], 6);
}

TEST(TVectorTest, DotProduct) {
    TVector<int> v1(3), v2(3);
    v1[0] = 1; v1[1] = 2; v1[2] = 3;
    v2[0] = 4; v2[1] = 5; v2[2] = 6;
    EXPECT_EQ(v1 * v2, 32);
}

TEST(TVectorTest, IndexOutOfBounds) {
    TVector<int> v(5, 0);
    EXPECT_THROW(v[-1], std::out_of_range);
    EXPECT_THROW(v[5], std::out_of_range);
}

TEST(TVectorTest, DifferentSizesAndStartIndicesThrow) {
    TVector<int> v1(3, 0), v2(4, 0), v3(3, 2);
    EXPECT_THROW(v1 + v2, std::invalid_argument);
    EXPECT_THROW(v1 - v2, std::invalid_argument);
    EXPECT_THROW(v1 * v2, std::invalid_argument);
    EXPECT_THROW(v1 + v3, std::invalid_argument);
    EXPECT_THROW(v1 - v3, std::invalid_argument);
    EXPECT_THROW(v1 * v3, std::invalid_argument);
}

TEST(TVectorTest, EqualityAndInequality) {
    TVector<int> a(4, 2), b(4, 2), c(4, 1);
    a[2] = b[2] = 7;
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    EXPECT_TRUE(a != c);
}

// Тесты для TMatrix

TEST(TMatrixTest, ConstructorAndStructure) {
    TMatrix<int> m(3);
    EXPECT_EQ(m.GetSize(), 3);
    EXPECT_EQ(m[0].GetSize(), 3); EXPECT_EQ(m[0].GetStartIndex(), 0);
    EXPECT_EQ(m[1].GetSize(), 3); EXPECT_EQ(m[1].GetStartIndex(), 1);
    EXPECT_EQ(m[2].GetSize(), 3); EXPECT_EQ(m[2].GetStartIndex(), 2);
    EXPECT_THROW(m[1][0], std::out_of_range);
}

TEST(TMatrixTest, SetAndGetElements) {
    TMatrix<int> m(3);
    m[0][0] = 1; m[0][1] = 2; m[0][2] = 3;
    m[1][1] = 5; m[1][2] = 6; m[2][2] = 9;
    EXPECT_EQ(m[0][0], 1);
    EXPECT_EQ(m[1][2], 6);
    EXPECT_EQ(m[2][2], 9);
    EXPECT_EQ(m.GetElement(1, 0), 0);
    EXPECT_EQ(m.GetElement(2, 1), 0);
    EXPECT_THROW(m.SetElement(1, 0, 5), std::out_of_range);
    EXPECT_THROW(m.SetElement(3, 3, 5), std::out_of_range);
}

TEST(TMatrixTest, AdditionAndSubtraction) {
    TMatrix<int> m1(2), m2(2);
    m1[0][0] = 1; m1[0][1] = 2; m1[1][1] = 3;
    m2[0][0] = 10; m2[0][1] = 20; m2[1][1] = 30;
    TMatrix<int> sum = m1 + m2;
    EXPECT_EQ(sum[0][0], 11); EXPECT_EQ(sum[0][1], 22); EXPECT_EQ(sum[1][1], 33);
    TMatrix<int> diff = m2 - m1;
    EXPECT_EQ(diff[0][0], 9); EXPECT_EQ(diff[0][1], 18); EXPECT_EQ(diff[1][1], 27);
}

TEST(TMatrixTest, CopyAssignAndCompare) {
    TMatrix<int> m1(2);
    m1[0][0] = 1; m1[0][1] = 2; m1[1][1] = 3;
    TMatrix<int> m2(m1);
    EXPECT_TRUE(m1 == m2);
    EXPECT_FALSE(m1 != m2);
    TMatrix<int> m3(1);
    m3 = m1;
    EXPECT_TRUE(m3 == m1);
    m3[0][0] = 99;
    EXPECT_TRUE(m3 != m1);
}

TEST(TMatrixTest, DifferentSizesThrow) {
    TMatrix<int> m1(2), m2(3);
    EXPECT_THROW(m1 + m2, std::invalid_argument);
    EXPECT_THROW(m1 - m2, std::invalid_argument);
}

TEST(TMatrixTest, InvalidSizes) {
    EXPECT_THROW((TMatrix<int>(-1)), std::invalid_argument);
    EXPECT_THROW((TMatrix<int>(0)), std::invalid_argument);
    EXPECT_THROW((TMatrix<int>(MAX_MATRIX_SIZE + 1)), std::invalid_argument);
    EXPECT_NO_THROW((TMatrix<int>(1)));
}

TEST(TMatrixTest, ConversionFromFullSquareVector) {
    TVector<TVector<int>> source(3);
    for (int i = 0; i < 3; ++i) {
        source[i] = TVector<int>(3, 0);
        for (int j = 0; j < 3; ++j) source[i][j] = 10 * i + j;
    }
    TMatrix<int> m(source);
    EXPECT_EQ(m[0][2], 2);
    EXPECT_EQ(m[1][2], 12);
    EXPECT_EQ(m[2][2], 22);
}

TEST(TMatrixTest, ConversionRejectsWrongRowSize) {
    TVector<TVector<int>> source(3);
    source[0] = TVector<int>(3, 0);
    source[1] = TVector<int>(2, 0);
    source[2] = TVector<int>(3, 0);
    EXPECT_THROW((TMatrix<int>(source)), std::invalid_argument);
}

TEST(TMatrixTest, ConversionRejectsWrongRowStartIndex) {
    TVector<TVector<int>> source(2);
    source[0] = TVector<int>(2, 0);
    source[1] = TVector<int>(2, 1);
    EXPECT_THROW((TMatrix<int>(source)), std::invalid_argument);
}

TEST(TMatrixTest, ConversionRejectsWrongOuterStartIndex) {
    TVector<TVector<int>> source(3, 1);
    EXPECT_THROW((TMatrix<int>(source)), std::invalid_argument);
}
