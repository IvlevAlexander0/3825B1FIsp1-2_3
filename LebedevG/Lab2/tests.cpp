#include <gtest/gtest.h>
#include <stdexcept>
#include "utmatrix.h"


TEST(TVectorTest, CreateAndAccess) {
    TVector<int> v(5, 2);
    v[2] = 10;
    v[4] = 20;
    EXPECT_EQ(v[2], 10);
    EXPECT_EQ(v[4], 20);
    EXPECT_THROW(v[1], std::out_of_range);
    EXPECT_THROW(v[5], std::out_of_range);
}

TEST(TVectorTest, ElementsInitializedToZero) {
    TVector<int> v(5, 1);
    for (int i = 1; i < 5; ++i) {
        EXPECT_EQ(v[i], 0);
    }
}

TEST(TVectorTest, InvalidConstructorArgs) {
    EXPECT_THROW(TVector<int>(-1, 0), std::invalid_argument);
    EXPECT_THROW(TVector<int>(5, -1), std::invalid_argument);
    EXPECT_THROW(TVector<int>(5, 6), std::invalid_argument);
    EXPECT_THROW(TVector<int>(5, 5), std::invalid_argument); 
    EXPECT_THROW(TVector<int>(MAX_VECTOR_SIZE + 1, 0), std::invalid_argument);

    EXPECT_NO_THROW(TVector<int>(0, 0)); 
}

TEST(TVectorTest, CopyAndEquality) {
    TVector<int> v1(5, 0);
    v1[0] = 1; v1[1] = 2;
    TVector<int> v2(v1);
    EXPECT_TRUE(v1 == v2);
    v2[0] = 99;
    EXPECT_TRUE(v1 != v2);
}

TEST(TVectorTest, AssignmentAndSelfAssignment) {
    TVector<int> v1(5, 2);
    v1[2] = 7; v1[4] = 9;

    TVector<int> v2(3, 0);
    v2 = v1;
    EXPECT_EQ(v2.GetSize(), 5);
    EXPECT_EQ(v2[2], 7);
    EXPECT_EQ(v2[4], 9);
    EXPECT_TRUE(v1 == v2);

    TVector<int>& ref = v1;
    v1 = ref;
    EXPECT_EQ(v1[2], 7);
    EXPECT_EQ(v1[4], 9);
}

TEST(TVectorTest, ScalarOperations) {
    TVector<int> v(3, 0);
    v[0] = 1; v[1] = 2; v[2] = 3;

    TVector<int> resMul = v * 2;
    EXPECT_EQ(resMul[0], 2);
    EXPECT_EQ(resMul[1], 4);
    EXPECT_EQ(resMul[2], 6);

    TVector<int> resAdd = v + 10;
    EXPECT_EQ(resAdd[0], 11);
    EXPECT_EQ(resAdd[1], 12);
    EXPECT_EQ(resAdd[2], 13);

    TVector<int> resSub = v - 2;
    EXPECT_EQ(resSub[0], -1);
    EXPECT_EQ(resSub[1], 0);
    EXPECT_EQ(resSub[2], 1);
}

TEST(TVectorTest, VectorAddSub) {
    TVector<int> v1(3, 0), v2(3, 0);
    v1[0] = 1; v1[1] = 2;
    v2[0] = 10; v2[1] = 20;

    TVector<int> resAdd = v1 + v2;
    EXPECT_EQ(resAdd[0], 11);
    EXPECT_EQ(resAdd[1], 22);

    TVector<int> resSub = v1 - v2;
    EXPECT_EQ(resSub[0], -9);
    EXPECT_EQ(resSub[1], -18);
}

TEST(TVectorTest, DifferentSizesOperationsThrow) {
    TVector<int> v1(3, 0);
    TVector<int> v2(4, 0);
    TVector<int> v3(3, 1);

    EXPECT_THROW(v1 + v2, std::invalid_argument);
    EXPECT_THROW(v1 - v2, std::invalid_argument);
    EXPECT_THROW(v1 * v2, std::invalid_argument);

    EXPECT_THROW(v1 + v3, std::invalid_argument);
    EXPECT_THROW(v1 - v3, std::invalid_argument);
    EXPECT_THROW(v1 * v3, std::invalid_argument);
}

TEST(TVectorTest, DotProduct) {
    TVector<int> v1(3, 0), v2(3, 0);
    v1[0] = 1; v1[1] = 2; v1[2] = 3;
    v2[0] = 4; v2[1] = 5; v2[2] = 6;
    EXPECT_EQ(v1 * v2, 32);
}


TEST(TMatrixTest, CreateMatrix) {
    TMatrix<int> m(3);
    EXPECT_EQ(m.GetSize(), 3);
    m[0][0] = 1;
    m[0][2] = 5;
    m[1][1] = 3;
    EXPECT_EQ(m[0][0], 1);
    EXPECT_EQ(m[0][2], 5);
    EXPECT_EQ(m[1][1], 3);
    EXPECT_EQ(m[0][1], 0); 
}

TEST(TMatrixTest, InvalidMatrixArgsAndBounds) {
    EXPECT_THROW(TMatrix<int>(-1), std::invalid_argument);
    EXPECT_THROW(TMatrix<int>(MAX_MATRIX_SIZE + 1), std::invalid_argument);

    TMatrix<int> m(3);
    EXPECT_THROW(m[1][0], std::out_of_range);
    EXPECT_THROW(m[0][3], std::out_of_range);
    EXPECT_THROW(m[3][0], std::out_of_range);
}

TEST(TMatrixTest, CopyAndEquality) {
    TMatrix<int> m1(3);
    m1[0][0] = 1; m1[1][1] = 2;
    TMatrix<int> m2(m1);
    EXPECT_TRUE(m1 == m2);
    m2[0][0] = 99;
    EXPECT_TRUE(m1 != m2);
}

TEST(TMatrixTest, MatrixAddition) {
    TMatrix<int> m1(2), m2(2);
    m1[0][0] = 1; m1[0][1] = 2;
    m2[0][0] = 10; m2[0][1] = 20;

    TMatrix<int> res = m1 + m2;
    EXPECT_EQ(res[0][0], 11);
    EXPECT_EQ(res[0][1], 22);
}

TEST(TMatrixTest, MatrixSubtraction) {
    TMatrix<int> m1(2), m2(2);
    m1[0][0] = 10; m1[1][1] = 10;
    m2[0][0] = 2; m2[1][1] = 3;

    TMatrix<int> res = m1 - m2;
    EXPECT_EQ(res[0][0], 8);
    EXPECT_EQ(res[1][1], 7);
}

TEST(TMatrixTest, DifferentSizesOperationsThrow) {
    TMatrix<int> m1(2), m2(3);
    EXPECT_THROW(m1 + m2, std::invalid_argument);
    EXPECT_THROW(m1 - m2, std::invalid_argument);
}

TEST(TMatrixTest, Assignment) {
    TMatrix<int> m1(2), m2(3);
    m1[0][0] = 5;
    m2 = m1;
    EXPECT_EQ(m2.GetSize(), 2);
    EXPECT_EQ(m2[0][0], 5);
    EXPECT_TRUE(m1 == m2);
}