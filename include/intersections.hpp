#pragma once
#include "geometry.hpp"
#include <algorithm>
#include <cmath>
#include <optional>
#include <stdexcept>
#include <variant>

namespace geometry::intersections {

/*
 * Класс для поиска пересечений между двумя фигурами
 *
 * Требуется организовать возможность нахождения пересечений только для следующих комбинаций фигур:
 *    - Line   & Line
 *    - Line   & Circle
 *    - Circle & Circle
 *
 * Для всех остальных требуется выбросить исключение std::logic_error
 */
class IntersectionVisitor {
public:
    std::optional<Point2D> operator()(const Line &line1, const Line &line2) const {
        auto first_direction = line1.end - line1.start;
        const auto second_direction = line2.end - line2.start;
        const double denominator = first_direction.Cross(second_direction);

        if (std::abs(denominator) < EPSILON) {
            const auto contains_point = [](const Line &line, const Point2D &point) {
                const auto bounds = line.BoundBox();
                // clang-format off
                return std::abs((line.end - line.start).Cross(point - line.start)) < EPSILON &&
                       bounds.min_x <= point.x && point.x <= bounds.max_x &&
                       bounds.min_y <= point.y && point.y <= bounds.max_y;
                // clang-format on
            };
            for (const auto &point : line1.Vertices()) {
                if (contains_point(line2, point)) {
                    return point;
                }
            }
            for (const auto &point : line2.Vertices()) {
                if (contains_point(line1, point)) {
                    return point;
                }
            }
            return std::nullopt;
        }

        auto start_offset = line2.start - line1.start;
        const double t = start_offset.Cross(second_direction) / denominator;
        const double u = start_offset.Cross(first_direction) / denominator;

        if (0.0 <= t && t <= 1.0 && 0.0 <= u && u <= 1.0) {
            return line1.start + first_direction * t;
        }
        return std::nullopt;
    }
    std::optional<Point2D> operator()(const Line &line, const Circle &circle) const {
        Point2D direction = line.end - line.start;
        Point2D offset = line.start - circle.center_p;

        const double a = direction.Dot(direction);
        const double b = 2.0 * offset.Dot(direction);
        const double c = offset.Dot(offset) - circle.radius * circle.radius;
        if (std::abs(a) < EPSILON) {
            if (std::abs(c) < EPSILON)
                return line.start;
            return std::nullopt;
        }

        const double discriminant = b * b - 4.0 * a * c;
        if (discriminant < 0.0) {
            return std::nullopt;
        }

        const double sqrt_discriminant = std::sqrt(discriminant);
        const double denominator = 2.0 * a;
        const double t1 = (-b - sqrt_discriminant) / denominator;
        const double t2 = (-b + sqrt_discriminant) / denominator;

        if (0.0 <= t1 && t1 <= 1.0) {
            return line.start + direction * t1;
        }
        if (0.0 <= t2 && t2 <= 1.0) {
            return line.start + direction * t2;
        }
        return std::nullopt;
    }
    std::optional<Point2D> operator()(const Circle &circle, const Line &line) const { return (*this)(line, circle); }
    std::optional<Point2D> operator()(const Circle &circle1, const Circle &circle2) const {
        auto offset = circle2.center_p - circle1.center_p;
        const double d = std::hypot(offset.x, offset.y);
        const double r1 = circle1.radius;
        const double r2 = circle2.radius;

        if (d > r1 + r2 || d < std::abs(r1 - r2))
            return std::nullopt;

        if (std::abs(d) < EPSILON)
            return circle1.center_p + Point2D{r1, 0.0};

        const double a = (r1 * r1 - r2 * r2 + d * d) / (2.0 * d);
        const double h = std::sqrt(std::max(0.0, r1 * r1 - a * a));

        auto direction = offset / d;
        Point2D perpendicular{-direction.y, direction.x};

        return circle1.center_p + direction * a + perpendicular * h;
    }
    std::optional<Point2D> operator()(const auto &item1, const auto &item2) const {
        throw std::logic_error("Пересечения реализованы только для: line-line, line-circle, circle-circle");
    }
};

inline std::optional<Point2D> GetIntersectPoint(const Shape &shape1, const Shape &shape2) {
    return std::visit(IntersectionVisitor{}, shape1, shape2);
}

}  // namespace geometry::intersections
