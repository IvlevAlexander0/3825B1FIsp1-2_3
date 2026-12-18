#include "pch.h"
#include "rutmatrix.h"

TEST(MyVec, BasicCtor) {
    EXPECT_NO_THROW(TVector<int> a(6));
    EXPECT_NO_THROW(TVector<int> b(0));
}

TEST(MyVec, BadCtor) {
    EXPECT_THROW(TVector<int>(MAX_VECTOR_SIZE + 1), std::out_of_range);
    EXPECT_THROW(TVector<int>(-3), std::out_of_range);
    EXPECT_THROW(TVector<int>(6, -1), std::out_of_range);
    EXPECT_THROW(TVector<int>(6, 6), std::out_of_range);
}

TEST(MyVec, DeepCopy) {
    TVector<int> a(4, 1);
    a[1] = 7; a[2] = 8; a[3] = 9;
    TVector<int> b(a);
    EXPECT_EQ(a, b);
    b[1] = 70;
    EXPECT_NE(a, b);
    EXPECT_EQ(7, a[1]);
}

TEST(MyVec, BoundsCheck) {
    TVector<int> v(5, 2);
    EXPECT_THROW(v[1] = 0, std::out_of_range);
    EXPECT_THROW(v[5] = 0, std::out_of_range);
}

TEST(MyVec, AssignWorks) {
    TVector<int> a(3), b(7);
    a[0] = 1; a[1] = 2; a[2] = 3;
    b = a;
    EXPECT_EQ(3, b.GetSize());
    EXPECT_EQ(a, b);
}

TEST(MyVec, CompareSizes) {
    TVector<int> a(4), b(4), c(4, 1);
    EXPECT_TRUE(a == b);
    EXPECT_TRUE(a != c);
}

TEST(MyVec, ScalarMath) {
    TVector<int> v(3);
    v[0] = 2; v[1] = 4; v[2] = 6;

    TVector<int> s = v + 3;
    EXPECT_EQ(5, s[0]);
    EXPECT_EQ(9, s[2]);

    TVector<int> d = v - 1;
    EXPECT_EQ(1, d[0]);
    EXPECT_EQ(5, d[2]);

    TVector<int> m = v * 2;
    EXPECT_EQ(4, m[0]);
    EXPECT_EQ(12, m[2]);
}

TEST(MyVec, VectorMath) {
    TVector<int> a(3), b(3), c(4);
    a[0] = 1; a[1] = 1; a[2] = 1;
    b[0] = 2; b[1] = 3; b[2] = 4;

    TVector<int> s = a + b;
    EXPECT_EQ(3, s[0]);
    EXPECT_EQ(5, s[2]);

    TVector<int> d = b - a;
    EXPECT_EQ(1, d[0]);
    EXPECT_EQ(3, d[2]);

    EXPECT_EQ(9, a * b);

    EXPECT_THROW(a + c, std::invalid_argument);
    EXPECT_THROW(a * c, std::invalid_argument);
}

//TMatrix

TEST(MyMat, BasicCtor) {
    EXPECT_NO_THROW(TMatrix<int> m(3));
    EXPECT_NO_THROW(TMatrix<int> z(0));
}

TEST(MyMat, BadCtor) {
    EXPECT_THROW(TMatrix<int>(MAX_MATRIX_SIZE + 1), std::out_of_range);
    EXPECT_THROW(TMatrix<int>(-2), std::out_of_range);
}

TEST(MyMat, CopyIsDeep) {
    TMatrix<int> m(3);
    m[0][1] = 5;
    m[2][2] = 6;
    TMatrix<int> c(m);
    EXPECT_EQ(m, c);
    c[0][1] = 55;
    EXPECT_NE(m, c);
    EXPECT_EQ(5, m[0][1]);
}

TEST(MyMat, AccessRules) {
    TMatrix<int> m(4);
    m[1][2] = 42;
    EXPECT_EQ(42, m[1][2]);
    EXPECT_THROW(m[2][1] = 0, std::out_of_range);
    EXPECT_THROW(m[4][4] = 0, std::out_of_range);
}

TEST(MyMat, AssignResizes) {
    TMatrix<int> a(3), b(5);
    a[0][0] = 9;
    b = a;
    EXPECT_EQ(3, b.GetSize());
    EXPECT_EQ(9, b[0][0]);
    EXPECT_EQ(a, b);
}

TEST(MyMat, Compare) {
    TMatrix<int> a(3), b(3), c(4);
    EXPECT_TRUE(a == b);
    EXPECT_TRUE(a != c);
    a[0][0] = 1;
    EXPECT_TRUE(a != b);
}

TEST(MyMat, SumAndDiff) {
    TMatrix<int> x(3), y(3), z(4);
    x[0][0] = 2; x[2][2] = 5;
    y[0][0] = 3; y[2][2] = 1;

    TMatrix<int> s = x + y;
    EXPECT_EQ(5, s[0][0]);
    EXPECT_EQ(6, s[2][2]);

    TMatrix<int> d = x - y;
    EXPECT_EQ(-1, d[0][0]);
    EXPECT_EQ(4, d[2][2]);

    EXPECT_THROW(x + z, std::invalid_argument);
    EXPECT_THROW(x - z, std::invalid_argument);
}


