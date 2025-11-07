#include <gtest/gtest.h>
#include "../include/triangle.h"
#include "../include/square.h"
#include "../include/rectangle.h"
#include "../include/array.h"
#include <memory>
#include <cmath>
// --- Point tests ---
TEST(PointTest, DefaultConstructor) {
    Point<int> p;
    EXPECT_EQ(p.x, 0);
    EXPECT_EQ(p.y, 0);
}

TEST(PointTest, ParameterizedConstructor) {
    Point<int> p(3, -5);
    EXPECT_EQ(p.x, 3);
    EXPECT_EQ(p.y, -5);
}

TEST(PointTest, Equality) {
    Point<int> p1(2, 4), p2(2, 4), p3(2, 5);
    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
}

// --- Triangle tests ---
TEST(TriangleTest, DefaultConstructor) {
    Triangle<int> t;
    EXPECT_DOUBLE_EQ(static_cast<double>(t), 0.0);
}

TEST(TriangleTest, ParameterizedConstructor) {
    Triangle<int> t(4);
    double expected_area = (std::sqrt(3) / 4.0) * 4.0 * 4.0;
    EXPECT_DOUBLE_EQ(static_cast<double>(t), expected_area);
}

TEST(TriangleTest, Centroid) {
    Triangle<int> t(6);
    Point<int> c = t.centroid();
    EXPECT_EQ(c.x, 0);
    EXPECT_EQ(c.y, 0);
}

TEST(TriangleTest, VerticesCount) {
    Triangle<int> t(6);
    size_t count;
    auto verts = t.getVertices(count);
    EXPECT_EQ(count, 3);
}

TEST(TriangleTest, AreaCalculation) {
    Triangle<int> t(2);
    double expected = (std::sqrt(3) / 4.0) * 2.0 * 2.0;
    EXPECT_DOUBLE_EQ(static_cast<double>(t), expected);
}

TEST(TriangleTest, Equality) {
    Triangle<int> t1(5), t2(5), t3(3);
    EXPECT_TRUE(t1 == t2);
    EXPECT_FALSE(t1 == t3);
}

TEST(TriangleTest, Clone) {
    Triangle<int> t(4);
    auto clone = t.clone();
    EXPECT_TRUE(t == *clone);
}

// --- Square tests ---
TEST(SquareTest, DefaultConstructor) {
    Square<int> s;
    EXPECT_DOUBLE_EQ(static_cast<double>(s), 0.0);
}

TEST(SquareTest, ParameterizedConstructor) {
    Square<int> s(4);
    EXPECT_DOUBLE_EQ(static_cast<double>(s), 16.0);
}

TEST(SquareTest, Centroid) {
    Square<int> s(4);
    Point<int> c = s.centroid();
    EXPECT_EQ(c.x, 0);
    EXPECT_EQ(c.y, 0);
}

TEST(SquareTest, Vertices) {
    Square<int> s(4);
    size_t count;
    auto verts = s.getVertices(count);
    
    ASSERT_EQ(count, 4);
    EXPECT_EQ(verts[0]->x, -2); EXPECT_EQ(verts[0]->y, -2);
    EXPECT_EQ(verts[1]->x,  2); EXPECT_EQ(verts[1]->y, -2);
    EXPECT_EQ(verts[2]->x,  2); EXPECT_EQ(verts[2]->y,  2);
    EXPECT_EQ(verts[3]->x, -2); EXPECT_EQ(verts[3]->y,  2);
}

TEST(SquareTest, Equality) {
    Square<int> s1(5), s2(5), s3(3);
    EXPECT_TRUE(s1 == s2);
    EXPECT_FALSE(s1 == s3);
}

// --- Rectangle tests ---
TEST(RectangleTest, DefaultConstructor) {
    Rectangle<int> r;
    EXPECT_DOUBLE_EQ(static_cast<double>(r), 0.0);
}

TEST(RectangleTest, ParameterizedConstructor) {
    Rectangle<int> r(4, 6);
    EXPECT_DOUBLE_EQ(static_cast<double>(r), 24.0);
}

TEST(RectangleTest, Centroid) {
    Rectangle<int> r(10, 8);
    Point<int> c = r.centroid();
    EXPECT_EQ(c.x, 0);
    EXPECT_EQ(c.y, 0);
}

TEST(RectangleTest, Vertices) {
    Rectangle<int> r(4, 6);
    size_t count;
    auto verts = r.getVertices(count);
    
    ASSERT_EQ(count, 4);
    EXPECT_EQ(verts[0]->x, -2); EXPECT_EQ(verts[0]->y, -3);
    EXPECT_EQ(verts[1]->x,  2); EXPECT_EQ(verts[1]->y, -3);
    EXPECT_EQ(verts[2]->x,  2); EXPECT_EQ(verts[2]->y,  3);
    EXPECT_EQ(verts[3]->x, -2); EXPECT_EQ(verts[3]->y,  3);
}

// --- Array tests ---
TEST(ArrayTest, PushBackAndAccess) {
    Array<int> arr;
    arr.push_back(10);
    arr.push_back(20);
    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);
}

TEST(ArrayTest, RemoveMiddle) {
    Array<int> arr;
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    arr.remove(1);
    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 3);
}

// --- Polymorphism tests ---
TEST(PolymorphismTest, MixedFigures) {
    Array<std::shared_ptr<Figure<int>>> figures;
    figures.push_back(std::make_shared<Triangle<int>>(4));
    figures.push_back(std::make_shared<Square<int>>(4));
    figures.push_back(std::make_shared<Rectangle<int>>(4, 6));

    ASSERT_EQ(figures.size(), 3);
    EXPECT_NE(dynamic_cast<Triangle<int>*>(figures[0].get()), nullptr);
    EXPECT_NE(dynamic_cast<Square<int>*>(figures[1].get()), nullptr);
    EXPECT_NE(dynamic_cast<Rectangle<int>*>(figures[2].get()), nullptr);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}