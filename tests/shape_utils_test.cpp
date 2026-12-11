#include "geometry.hpp"
#include "shape_utils.hpp"
#include <gtest/gtest.h>

namespace {

using namespace geometry;
using namespace geometry::utils;

TEST(FindAllCollisions, EmptyInput) { EXPECT_TRUE(FindAllCollisions({}).empty()); }
TEST(FindAllCollisions, SingleInput) { EXPECT_TRUE(FindAllCollisions({Circle{{0, 0}, 1}}).empty()); }

TEST(FindAllCollisions, NoCollisions) {
    const std::array<Shape, 2> shapes{Circle{{0, 0}, 1}, Rectangle{{4, 3}, 2, 2}};

    EXPECT_TRUE(FindAllCollisions(shapes).empty());
}

TEST(FindAllCollisions, OneCollision) {
    const std::array<Shape, 2> shapes = {Circle{{0, 0}, 2}, Circle{{1, 0}, 2}};
    auto collisions = FindAllCollisions(shapes);
    EXPECT_EQ(collisions.size(), 1);
}

TEST(FindAllCollisions, MultipleCollisions) {
    const std::array<Shape, 3> shapes = {
        Circle{{0, 0}, 15},
        Circle{{1, 1}, 15},
        Circle{{2, 2}, 15},
    };
    auto collisions = FindAllCollisions(shapes);
    EXPECT_EQ(collisions.size(), 3);
}

}  // namespace
