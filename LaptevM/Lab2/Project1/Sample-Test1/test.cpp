#include "pch.h"
#include <gtest/gtest.h>
#include <stdexcept>
#include "..\..\..\..\includes\Lab2\utmatrix.h" 
#include "..\..\Project1\Project1\utmatrix_impl.h" 

TEST(TVectorTest, ConstructorAndGetters) {
    TVector<int> v(5, 2);
    EXPECT_EQ(v.GetSize(), 5);
    EXPECT_EQ(v.GetStartIndex(), 2);
}

TEST(TVectorTest, ZeroSizeVector) {
    TVector<int> v(0, 0);
    EXPECT_EQ(v.GetSize(), 0);
    EXPECT_THROW(v[0], std::out_of_range);
}

TEST(TVectorTest, StartIndexEqualsSize) {
    TVector<int> v(5, 5);
    EXPECT_EQ(v.GetSize(), 5);
    EXPECT_EQ(v.GetStartIndex(), 5);
    EXPECT_THROW(v[4], std::out_of_range);
}

TEST(TVectorTest, AccessOperator) {
    TVector<int> v(3, 1);
    v[1] = 10;
    v[2] = 20;
    EXPECT_EQ(v[1], 10);
    EXPECT_EQ(v[2], 20);
    EXPECT_THROW(v[0], std::out_of_range);
    EXPECT_THROW(v[3], std::out_of_range);
}

TEST(TVectorTest, CopyConstructor) {
    TVector<int> v1(3, 1);
    v1[1] = -1; v1[2] = -2;
    TVector<int> v2(v1);
    EXPECT_EQ(v1, v2);

    v2[1] = 99;
    EXPECT_NE(v1, v2);
}

TEST(TVectorTest, SelfAssignment) {
    TVector<int> v(3, 0);
    v[0] = 5; v[1] = 6; v[2] = 7;
    v = v;
    EXPECT_EQ(v[0], 5);
    EXPECT_EQ(v[2], 7);
}

TEST(TVectorTest, AssignmentDifferentSizes) {
    TVector<int> v1(3, 0);
    v1[0] = 1; v1[1] = 2; v1[2] = 3;
    TVector<int> v2(5, 1);
    v2 = v1;
    EXPECT_EQ(v2.GetSize(), 3);
    EXPECT_EQ(v2.GetStartIndex(), 0);
    EXPECT_EQ(v1, v2);
}

TEST(TVectorTest, ComparisonOperators) {
    TVector<int> v1(3, 0);
    TVector<int> v2(3, 0);
    EXPECT_TRUE(v1 == v2);
    EXPECT_FALSE(v1 != v2);

    v1[0] = 99;
    EXPECT_FALSE(v1 == v2);
    EXPECT_TRUE(v1 != v2);

    TVector<int> v3(3, 1);
    EXPECT_FALSE(v1 == v3);
}

TEST(TVectorTest, ScalarOperations) {
    TVector<double> v(3, 1);
    v[1] = 1.5; v[2] = 2.5;

    TVector<double> v_add = v + 1.0;
    EXPECT_DOUBLE_EQ(v_add[1], 2.5);

    TVector<double> v_sub = v - 0.5;
    EXPECT_DOUBLE_EQ(v_sub[1], 1.0);

    TVector<double> v_mul = v * 2.0;
    EXPECT_DOUBLE_EQ(v_mul[1], 3.0);
}

TEST(TVectorTest, VectorArithmetic) {
    TVector<int> v1(3, 0); v1[0] = 1; v1[1] = 2; v1[2] = 3;
    TVector<int> v2(3, 0); v2[0] = 4; v2[1] = 5; v2[2] = 6;

    TVector<int> res = v1 + v2;
    EXPECT_EQ(res[0], 5); EXPECT_EQ(res[1], 7); EXPECT_EQ(res[2], 9);

    EXPECT_EQ(v1 * v2, 32);
}

TEST(TVectorTest, ArithmeticExceptions) {
    TVector<int> v1(3, 0);
    TVector<int> v2(4, 0);
    TVector<int> v3(3, 1);

    EXPECT_THROW(v1 + v2, std::invalid_argument);
    EXPECT_THROW(v1 - v3, std::invalid_argument);
    EXPECT_THROW(v1 * v2, std::invalid_argument);
}

TEST(TMatrixTest, ConstructorAndStorage) {
    TMatrix<int> m(3);
    EXPECT_EQ(m.GetSize(), 3);
    EXPECT_EQ(m.GetStartIndex(), 0);

    EXPECT_EQ(m[0].GetStartIndex(), 0);
    EXPECT_EQ(m[1].GetStartIndex(), 1);
    EXPECT_EQ(m[2].GetStartIndex(), 2);
}

TEST(TMatrixTest, OneByOneMatrix) {
    TMatrix<int> m(1);
    EXPECT_EQ(m.GetSize(), 1);
    m[0][0] = 42;
    EXPECT_EQ(m[0][0], 42);
    EXPECT_THROW(m[0][1], std::out_of_range);
    EXPECT_THROW(m[1][0], std::out_of_range);
}

TEST(TMatrixTest, MatrixAccess) {
    TMatrix<int> m(3);
    m[0][0] = 1; m[0][2] = 3;
    m[1][1] = 4;
    m[2][2] = -6;

    EXPECT_EQ(m[0][0], 1);
    EXPECT_EQ(m[0][2], 3);
    EXPECT_EQ(m[1][1], 4);
    EXPECT_EQ(m[2][2], -6);
}

TEST(TMatrixTest, MatrixCopyAndAssign) {
    TMatrix<int> m1(2);
    m1[0][1] = 77;

    TMatrix<int> m2(m1);
    EXPECT_TRUE(m1 == m2);

    TMatrix<int> m3(3);
    m3 = m1;
    EXPECT_TRUE(m1 == m3);
    EXPECT_EQ(m3.GetSize(), 2);
    EXPECT_EQ(m3[0].GetStartIndex(), 0);
    EXPECT_EQ(m3[1].GetStartIndex(), 1);
}

TEST(TMatrixTest, SelfAssignmentMatrix) {
    TMatrix<int> m(2);
    m[0][1] = 5;
    m = m;
    EXPECT_EQ(m[0][1], 5);
    EXPECT_EQ(m[1].GetStartIndex(), 1);
}

TEST(TMatrixTest, MatrixArithmetic) {
    TMatrix<int> m1(2);
    TMatrix<int> m2(2);
    m1[0][0] = 1; m1[1][1] = 2;
    m2[0][0] = 10; m2[1][1] = 20;

    TMatrix<int> sum = m1 + m2;
    EXPECT_EQ(sum[0][0], 11);
    EXPECT_EQ(sum[1][1], 22);

    TMatrix<int> diff = m2 - m1;
    EXPECT_EQ(diff[0][0], 9);
    EXPECT_EQ(diff[1][1], 18);
}

TEST(TMatrixTest, MatrixSizeMismatchExceptions) {
    TMatrix<int> m1(2);
    TMatrix<int> m2(3);

    EXPECT_THROW(m1 + m2, std::invalid_argument);
    EXPECT_THROW(m1 - m2, std::invalid_argument);
}

TEST(TMatrixTest, StartIndexChain) {
    TMatrix<double> m1(3);
    m1[0][0] = 1.5;
    m1[1][1] = 2.5;
    m1[2][2] = 3.5;

    TMatrix<double> m2(m1);
    m2 = m2;
    TMatrix<double> m3(5);
    m3 = m1;

    EXPECT_DOUBLE_EQ(m3[0][0], 1.5);
    EXPECT_DOUBLE_EQ(m3[1][1], 2.5);
    EXPECT_DOUBLE_EQ(m3[2][2], 3.5);

    EXPECT_EQ(m3[0].GetStartIndex(), 0);
    EXPECT_EQ(m3[1].GetStartIndex(), 1);
    EXPECT_EQ(m3[2].GetStartIndex(), 2);
}
TEST(TMatrixTest, RejectsInvalidStructure) {
    // Неверный StartIndex
    {
        TVector<TVector<int>> bad(2);
        bad[0] = TVector<int>(2, 0);
        bad[1] = TVector<int>(2, 0); 
        EXPECT_THROW(TMatrix<int> m(bad), std::invalid_argument);    }
    {
        TVector<TVector<int>> bad(2);
        bad[0] = TVector<int>(3, 0); 
        bad[1] = TVector<int>(2, 1);
        EXPECT_THROW(TMatrix<int> m(bad), std::invalid_argument);    }
    {
        TVector<TVector<int>> bad(3);
        bad[0] = TVector<int>(3, 0);
        bad[1] = TVector<int>(2, 1); 
        bad[2] = TVector<int>(3, 2);
        EXPECT_THROW(TMatrix<int> m(bad), std::invalid_argument);    }
    {
        TVector<TVector<int>> good(3);
        good[0] = TVector<int>(3, 0);
        good[1] = TVector<int>(3, 1);
        good[2] = TVector<int>(3, 2);
        EXPECT_NO_THROW(TMatrix<int> m(good));
    }
}