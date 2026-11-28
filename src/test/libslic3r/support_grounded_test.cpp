#include <gtest/gtest.h>

#include <vector>

#include "ClipperUtils.hpp"
#include "ExPolygon.hpp"
#include "Support/Grounded.hpp"

using namespace Slic3r;

namespace {

Point at(double x, double y) { return Point::new_scale(x, y); }

Polygons square(double x, double y, double side) {
    return Polygons {Polygon({at(x, y), at(x + side, y), at(x + side, y + side), at(x, y + side)})};
}

double area(const Polygons &polygons) {
    double sum {0};
    for (const ExPolygon &part : union_ex(polygons)) sum += part.area();
    return sum * SCALING_FACTOR * SCALING_FACTOR;  // mm²
}

} // namespace

TEST(Grounded, KeepsWhatStandsOnThePlateAndRemovesWhatDoesNot) {
    // one column from the first layer up, and one that starts on the third
    std::vector<Polygons> base(6, square(0, 0, 2)), roof(6);
    for (size_t i = 2; i < 6; ++i) append_to(base[i], square(10, 0, 2));
    Support::keep_grounded(base, roof, 3);
    for (size_t i = 0; i < 6; ++i) EXPECT_NEAR(area(base[i]), 4, 0.01) << "layer " << i;
}

TEST(Grounded, FollowsALeaningColumn) {
    std::vector<Polygons> base, roof(10);
    for (int i = 0; i < 10; ++i) base.push_back(square(i * 0.8, 0, 2));
    Support::keep_grounded(base, roof, 3);
    EXPECT_NEAR(area(base.back()), 4, 0.01);
}

TEST(Grounded, NothingStandsOnAPieceThatWasRemoved) {
    std::vector<Polygons> base(5), roof(5);
    for (size_t i = 2; i < 5; ++i) base[i] = square(0, 0, 2);
    Support::keep_grounded(base, roof, 3);
    for (size_t i = 0; i < 5; ++i) EXPECT_TRUE(base[i].empty()) << "layer " << i;
}

TEST(Grounded, KeepsRoofWithinReachOfTheBaseUnderIt) {
    // a 2 mm column under one corner of a wide roof, two layers of it
    std::vector<Polygons> base {square(0, 0, 2), {}, {}}, roof {{}, square(0, 0, 20), square(0, 0, 20)};
    Support::keep_grounded(base, roof, 3);
    EXPECT_GT(area(roof[1]), 20);
    EXPECT_LT(area(roof[1]), 40);
    // the next roof layer rests on that, with next to nothing more
    EXPECT_GT(area(roof[2]), area(roof[1]));
    EXPECT_LT(area(roof[2]), area(roof[1]) + 15);
}

TEST(Grounded, AColumnBesideARoofDoesNotHoldIt) {
    // 2 mm between them, as across a wall of the model
    std::vector<Polygons> base {square(0, 0, 2), {}}, roof {{}, square(4, 0, 5)};
    Support::keep_grounded(base, roof, 3);
    EXPECT_TRUE(roof[1].empty());
}
