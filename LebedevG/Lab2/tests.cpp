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
}

TEST(TVectorTest, CopyAndEquality) {
    TVector<int> v1(5, 0);
    v1[0] = 1; v1[1] = 2;
    TVector<int> v2(v1);
    EXPECT_TRUE(v1 == v2);
    v2[0] = 99;
    EXPECT_TRUE(v1 != v2);
}

TEST(TVectorTest, ScalarOperations) {
    TVector<int> v(3, 0);
    v[0] = 1; v[1] = 2; v[2] = 3;
    TVector<int> res = v * 2;
    EXPECT_EQ(res[0], 2);
    EXPECT_EQ(res[1], 4);
    EXPECT_EQ(res[2], 6);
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

TEST(TMatrixTest, Assignment) {
    TMatrix<int> m1(2), m2(3);
    m1[0][0] = 5;
    m2 = m1;
    EXPECT_EQ(m2.GetSize(), 2);
    EXPECT_EQ(m2[0][0], 5);
    EXPECT_TRUE(m1 == m2);
}