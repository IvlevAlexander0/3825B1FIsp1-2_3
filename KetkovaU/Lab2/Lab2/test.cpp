
#include "umatrix1.h"

#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>

TEST(TVectorTests, ConstructionAndValidation)
{
    EXPECT_NO_THROW((TVector<int>(10, 3)));
    EXPECT_THROW((TVector<int>(-1, 0)), std::invalid_argument);
    EXPECT_THROW((TVector<int>(10, -1)), std::invalid_argument);
    EXPECT_THROW((TVector<int>(10, 11)), std::invalid_argument);
    EXPECT_THROW(
        (TVector<int>(MAX_VECTOR_SIZE + 1, 0)),
        std::invalid_argument);

    TVector<int> empty(0, 0);

    EXPECT_EQ(empty.GetSize(), 0);
    EXPECT_EQ(empty.GetStartIndex(), 0);
}

TEST(TVectorTests, IndexingUsesLogicalIndices)
{
    TVector<int> v(8, 3);

    EXPECT_EQ(v.GetSize(), 8);
    EXPECT_EQ(v.GetStartIndex(), 3);

    v[3] = 10;
    v[7] = 20;

    EXPECT_EQ(v[3], 10);
    EXPECT_EQ(v[7], 20);

    EXPECT_THROW(v[2], std::out_of_range);
    EXPECT_THROW(v[8], std::out_of_range);
    EXPECT_THROW(v[-1], std::out_of_range);
}

TEST(TVectorTests, ConstIndexing)
{
    TVector<int> v(5, 2);
    v[2] = 10;
    v[4] = 20;

    const TVector<int>& cv = v;

    EXPECT_EQ(cv[2], 10);
    EXPECT_EQ(cv[4], 20);

    EXPECT_THROW(cv[1], std::out_of_range);
    EXPECT_THROW(cv[5], std::out_of_range);
}

TEST(TVectorTests, CopyIsDeep)
{
    TVector<int> a(5, 2);

    a[2] = 12;
    a[4] = 99;

    TVector<int> b(a);

    EXPECT_TRUE(a == b);

    b[2] = -1;

    EXPECT_EQ(a[2], 12);
    EXPECT_EQ(b[2], -1);
}

TEST(TVectorTests, AssignmentAndSelfAssignment)
{
    TVector<int> a(3, 0);
    TVector<int> b(8, 4);

    b[4] = 41;
    b[7] = 77;

    a = b;

    EXPECT_EQ(a.GetSize(), 8);
    EXPECT_EQ(a.GetStartIndex(), 4);
    EXPECT_EQ(a[4], 41);
    EXPECT_EQ(a[7], 77);

    a = a;

    EXPECT_EQ(a[4], 41);
    EXPECT_EQ(a[7], 77);
}

TEST(TVectorTests, EqualityAndInequality)
{
    TVector<int> a(5, 2);
    TVector<int> b(5, 2);
    TVector<int> c(5, 1);

    a[2] = 10;
    b[2] = 10;
    c[2] = 10;

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);

    EXPECT_FALSE(a == c);
    EXPECT_TRUE(a != c);

    b[3] = 15;

    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
}

TEST(TVectorTests, ScalarOperations)
{
    TVector<int> v(5, 2);

    v[2] = 1;
    v[3] = 2;
    v[4] = 3;

    TVector<int> plus = v + 4;
    TVector<int> minus = v - 1;
    TVector<int> multiply = v * 3;

    EXPECT_EQ(plus[2], 5);
    EXPECT_EQ(plus[4], 7);

    EXPECT_EQ(minus[2], 0);
    EXPECT_EQ(minus[3], 1);
    EXPECT_EQ(minus[4], 2);

    EXPECT_EQ(multiply[2], 3);
    EXPECT_EQ(multiply[4], 9);

    EXPECT_EQ(plus.GetSize(), 5);
    EXPECT_EQ(plus.GetStartIndex(), 2);
}

TEST(TVectorTests, VectorAdditionAndSubtraction)
{
    TVector<int> a(5, 2);
    TVector<int> b(5, 2);

    a[2] = 1;
    a[3] = 2;
    a[4] = 3;

    b[2] = 10;
    b[3] = 20;
    b[4] = 30;

    TVector<int> sum = a + b;
    TVector<int> difference = b - a;

    EXPECT_EQ(sum[2], 11);
    EXPECT_EQ(sum[3], 22);
    EXPECT_EQ(sum[4], 33);

    EXPECT_EQ(difference[2], 9);
    EXPECT_EQ(difference[3], 18);
    EXPECT_EQ(difference[4], 27);
}

TEST(TVectorTests, ScalarProduct)
{
    TVector<int> a(4, 1);
    TVector<int> b(4, 1);

    a[1] = 2;
    a[2] = 3;
    a[3] = 4;

    b[1] = 5;
    b[2] = 6;
    b[3] = 7;

    int result = a * b;

    EXPECT_EQ(result, 56);
}

TEST(TVectorTests, IncompatibleVectorsThrowExceptions)
{
    TVector<int> a(5, 0);
    TVector<int> b(3, 0);
    TVector<int> c(5, 2);

    EXPECT_THROW(a + b, std::invalid_argument);
    EXPECT_THROW(a - b, std::invalid_argument);
    EXPECT_THROW(a * b, std::invalid_argument);

    EXPECT_THROW(a + c, std::invalid_argument);
    EXPECT_THROW(a - c, std::invalid_argument);
    EXPECT_THROW(a * c, std::invalid_argument);
}

TEST(TVectorTests, InputAndOutput)
{
    TVector<int> v(5, 2);

    std::stringstream input("10 20 30");
    input >> v;

    EXPECT_EQ(v[2], 10);
    EXPECT_EQ(v[3], 20);
    EXPECT_EQ(v[4], 30);

    std::stringstream output;
    output << v;

    EXPECT_EQ(output.str(), "0 0 10 20 30");
}

TEST(TVectorTests, FailedInputDoesNotChangeVector)
{
    TVector<int> v(4, 1);

    v[1] = 10;
    v[2] = 20;
    v[3] = 30;

    std::stringstream input("100 invalid 300");
    input >> v;

    EXPECT_TRUE(input.fail());

    EXPECT_EQ(v[1], 10);
    EXPECT_EQ(v[2], 20);
    EXPECT_EQ(v[3], 30);
}

TEST(TMatrixTests, ConstructionAndValidation)
{
    EXPECT_NO_THROW((TMatrix<int>(4)));
    EXPECT_NO_THROW((TMatrix<int>(0)));

    EXPECT_THROW((TMatrix<int>(-1)), std::invalid_argument);

    EXPECT_THROW(
        (TMatrix<int>(MAX_MATRIX_SIZE + 1)),
        std::invalid_argument);
}

TEST(TMatrixTests, UpperTriangularStructure)
{
    TMatrix<int> m(4);

    EXPECT_EQ(m.GetSize(), 4);
    EXPECT_EQ(m.GetStartIndex(), 0);

    for (int i = 0; i < 4; ++i) {
        EXPECT_EQ(m[i].GetSize(), 4);
        EXPECT_EQ(m[i].GetStartIndex(), i);

        for (int j = i; j < 4; ++j) {
            EXPECT_EQ(m[i][j], 0);
        }

        if (i > 0) {
            EXPECT_THROW(m[i][i - 1], std::out_of_range);
        }
    }
}

TEST(TMatrixTests, CopyConstructorMakesIndependentMatrix)
{
    TMatrix<int> a(3);

    a[0][0] = 1;
    a[0][2] = 3;
    a[1][2] = 5;

    TMatrix<int> b(a);

    EXPECT_TRUE(a == b);

    b[0][0] = 100;

    EXPECT_EQ(a[0][0], 1);
    EXPECT_EQ(b[0][0], 100);
}

TEST(TMatrixTests, AssignmentAndSelfAssignment)
{
    TMatrix<int> a(2);
    TMatrix<int> b(3);

    b[0][0] = 10;
    b[0][1] = 20;
    b[0][2] = 30;
    b[1][1] = 40;
    b[1][2] = 50;
    b[2][2] = 60;

    a = b;

    EXPECT_EQ(a.GetSize(), 3);
    EXPECT_EQ(a[0][0], 10);
    EXPECT_EQ(a[1][1], 40);
    EXPECT_EQ(a[2][2], 60);

    a = a;

    EXPECT_EQ(a.GetSize(), 3);
    EXPECT_EQ(a[0][0], 10);
    EXPECT_EQ(a[0][2], 30);
    EXPECT_EQ(a[1][2], 50);
    EXPECT_EQ(a[2][2], 60);
}

TEST(TMatrixTests, EqualityAndInequality)
{
    TMatrix<int> a(2);
    TMatrix<int> b(2);
    TMatrix<int> c(3);

    a[0][0] = 10;
    b[0][0] = 10;

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);

    EXPECT_FALSE(a == c);
    EXPECT_TRUE(a != c);

    b[1][1] = 20;

    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
}

TEST(TMatrixTests, MatrixAddition)
{
    TMatrix<int> a(3);
    TMatrix<int> b(3);

    a[0][0] = 1;
    a[0][1] = 2;
    a[0][2] = 3;
    a[1][1] = 4;
    a[1][2] = 5;
    a[2][2] = 6;

    b[0][0] = 10;
    b[0][1] = 20;
    b[0][2] = 30;
    b[1][1] = 40;
    b[1][2] = 50;
    b[2][2] = 60;

    TMatrix<int> result = a + b;

    EXPECT_EQ(result[0][0], 11);
    EXPECT_EQ(result[0][1], 22);
    EXPECT_EQ(result[0][2], 33);
    EXPECT_EQ(result[1][1], 44);
    EXPECT_EQ(result[1][2], 55);
    EXPECT_EQ(result[2][2], 66);
}

TEST(TMatrixTests, MatrixSubtraction)
{
    TMatrix<int> a(2);
    TMatrix<int> b(2);

    a[0][0] = 10;
    a[0][1] = 20;
    a[1][1] = 30;

    b[0][0] = 3;
    b[0][1] = 5;
    b[1][1] = 10;

    TMatrix<int> result = a - b;

    EXPECT_EQ(result[0][0], 7);
    EXPECT_EQ(result[0][1], 15);
    EXPECT_EQ(result[1][1], 20);
}

TEST(TMatrixTests, AddingMatricesOfDifferentSizesThrows)
{
    TMatrix<int> a(3);
    TMatrix<int> b(4);

    EXPECT_THROW(a + b, std::invalid_argument);
    EXPECT_THROW(a - b, std::invalid_argument);
}

TEST(TMatrixTests, ConversionFromVector)
{
    TVector<TVector<int>> source(3, 0);

    source[0] = TVector<int>(3, 0);
    source[1] = TVector<int>(3, 1);
    source[2] = TVector<int>(3, 2);

    source[0][0] = 10;
    source[0][1] = 20;
    source[1][1] = 30;
    source[2][2] = 40;

    TMatrix<int> result(source);

    EXPECT_EQ(result.GetSize(), 3);
    EXPECT_EQ(result[0][0], 10);
    EXPECT_EQ(result[0][1], 20);
    EXPECT_EQ(result[1][1], 30);
    EXPECT_EQ(result[2][2], 40);
}

TEST(TMatrixTests, InvalidConversionThrows)
{
    TVector<TVector<int>> source(2, 0);

    source[0] = TVector<int>(2, 0);
    source[1] = TVector<int>(2, 0);

    EXPECT_THROW(
        (TMatrix<int>(source)),
        std::invalid_argument);
}

TEST(TMatrixTests, MatrixInputAndOutput)
{
    TMatrix<int> m(2);

    std::stringstream input("1 2 3 4");

    input >> m;

    EXPECT_EQ(m[0][0], 1);
    EXPECT_EQ(m[0][1], 2);
    EXPECT_EQ(m[1][1], 3);

    std::stringstream output;
    output << m;

    EXPECT_EQ(output.str(), "1 2\n0 3");
}
