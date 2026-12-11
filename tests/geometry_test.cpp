#include "geometry.hpp"
#include <cstddef>
#include <gtest/gtest.h>
#include <initializer_list>
#include <span>

namespace {

using geometry::BoundingBox;
using geometry::Point2D;

void ExpectPoint(const Point2D &actual, const Point2D &expected) {
    constexpr double tolerance = 1e-10;
    EXPECT_NEAR(actual.x, expected.x, tolerance);
    EXPECT_NEAR(actual.y, expected.y, tolerance);
}

void ExpectBounds(const BoundingBox &actual, const BoundingBox &expected) {
    ExpectPoint({actual.min_x, actual.min_y}, {expected.min_x, expected.min_y});
    ExpectPoint({actual.max_x, actual.max_y}, {expected.max_x, expected.max_y});
}

void ExpectVertices(std::span<const Point2D> actual, std::initializer_list<Point2D> expected) {
    ASSERT_EQ(actual.size(), expected.size());
    for (std::size_t index = 0; index < actual.size(); ++index) {
        SCOPED_TRACE(index);
        ExpectPoint(actual[index], expected.begin()[index]);
    }
}

template <typename Outline>
void ExpectOutline(const Outline &actual, std::initializer_list<Point2D> expected) {
    ASSERT_EQ(actual.x.size(), expected.size());
    ASSERT_EQ(actual.y.size(), expected.size());
    for (std::size_t index = 0; index < expected.size(); ++index) {
        SCOPED_TRACE(index);
        ExpectPoint({actual.x[index], actual.y[index]}, expected.begin()[index]);
    }
}

TEST(GeometryTest, Line) {
    geometry::Line line{{3, 4}, {0, 0}};

    EXPECT_DOUBLE_EQ(line.Length(), 5);
    ExpectPoint(line.Direction(), {-0.6, -0.8});
    ExpectBounds(line.BoundBox(), {0, 0, 3, 4});
    EXPECT_DOUBLE_EQ(line.Height(), 4);
    ExpectPoint(line.Center(), {1.5, 2});
    ExpectVertices(line.Vertices(), {{3, 4}, {0, 0}});
    ExpectOutline(line.Lines(), {{3, 4}, {0, 0}});
}

TEST(GeometryTest, Triangle) {
    const geometry::Triangle triangle{{-1, 1}, {3, 1}, {-1, 4}};

    EXPECT_DOUBLE_EQ(triangle.Area(), 6);
    ExpectBounds(triangle.BoundBox(), {-1, 1, 3, 4});
    EXPECT_DOUBLE_EQ(triangle.Height(), 4);
    ExpectPoint(triangle.Center(), {1.0 / 3, 2});
    ExpectVertices(triangle.Vertices(), {{-1, 1}, {3, 1}, {-1, 4}});
    ExpectOutline(triangle.Lines(), {{-1, 1}, {3, 1}, {-1, 4}, {-1, 1}});
}

TEST(GeometryTest, Rectangle) {
    geometry::Rectangle rectangle{{1, -2}, 4, 3};

    ExpectPoint(rectangle.TopRight(), {5, 1});
    ExpectBounds(rectangle.BoundBox(), {1, -2, 5, 1});
    EXPECT_DOUBLE_EQ(rectangle.Height(), 1);
    ExpectPoint(rectangle.Center(), {3, -0.5});
    ExpectVertices(rectangle.Vertices(), {{1, -2}, {5, -2}, {5, 1}, {1, 1}});
    ExpectOutline(rectangle.Lines(), {{1, -2}, {1, 1}, {5, 1}, {5, -2}, {1, -2}});
}

TEST(GeometryTest, RegularPolygon) {
    geometry::RegularPolygon polygon{{1, 2}, 2, 4};

    ExpectBounds(polygon.BoundBox(), {-1, 0, 3, 4});
    EXPECT_DOUBLE_EQ(polygon.Height(), 4);
    ExpectPoint(polygon.Center(), {1, 2});
    ExpectVertices(polygon.Vertices(), {{3, 2}, {1, 4}, {-1, 2}, {1, 0}});
    ExpectOutline(polygon.Lines(), {{3, 2}, {1, 4}, {-1, 2}, {1, 0}, {3, 2}});
}

TEST(GeometryTest, Circle) {
    const geometry::Circle circle{{-2, 3}, 1};

    ExpectBounds(circle.BoundBox(), {-3, 2, -1, 4});
    EXPECT_DOUBLE_EQ(circle.Height(), 4);
    ExpectPoint(circle.Center(), {-2, 3});
    ExpectVertices(circle.Vertices(4), {{-1, 3}, {-2, 4}, {-3, 3}, {-2, 2}});
    ExpectOutline(circle.Lines(4), {{-1, 3}, {-2, 4}, {-3, 3}, {-2, 2}, {-1, 3}});
}

TEST(GeometryTest, Polygon) {
    const geometry::Polygon polygon{{{2, 0}, {6, 0}, {5, 3}, {3, 2}}};

    ExpectBounds(polygon.BoundBox(), {2, 0, 6, 3});
    EXPECT_DOUBLE_EQ(polygon.Height(), 3);
    ExpectPoint(polygon.Center(), {4, 1.5});
    ExpectVertices(polygon.Vertices(), {{2, 0}, {6, 0}, {5, 3}, {3, 2}});
    ExpectOutline(polygon.Lines(), {{2, 0}, {6, 0}, {5, 3}, {3, 2}, {2, 0}});
}

}  // namespace
