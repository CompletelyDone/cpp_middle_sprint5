#include "convex_hull.hpp"
#include "geometry.hpp"
#include "intersections.hpp"
#include "queries.hpp"
#include "shape_utils.hpp"
#include "triangulation.hpp"
#include "visualization.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <format>
#include <optional>
#include <print>
#include <ranges>
#include <span>
#include <utility>
#include <variant>
#include <vector>

using namespace geometry;

namespace rng = std::ranges;
namespace views = std::ranges::views;

void PrintAllIntersections(const Shape &shape, std::span<const Shape> others) {
    std::println("\n=== Intersections ===");

    /*
     * Используйте ranges чтобы оставить только фигуры,
     * поддерживающие возможность находить пересечения между собой
     *
     * Затем примените монадический интерфейс для обработки результатов:
     *     - Пересечение найдено в точке A между фигурами B и C
     *     - Фигуры B и C не пересекаются
     */

    const auto supports_intersection = [](const Shape &figure) {
        return std::holds_alternative<Line>(figure) || std::holds_alternative<Circle>(figure);
    };
    if (!supports_intersection(shape)) {
        return;
    }

    for (const Shape &other : others | views::filter(supports_intersection)) {
        const auto message =
            intersections::GetIntersectPoint(shape, other)
                .transform([&](const Point2D &point) {
                    return std::format("Пересечение найдено в точке {} между фигурами {} и {}", point, shape, other);
                })
                .or_else([&] { return std::optional{std::format("Фигуры {} и {} не пересекаются", shape, other)}; });
        std::println("{}", *message);
    }
}

void PrintDistancesFromPointToShapes(Point2D p, std::span<const Shape> shapes) {
    std::println("\n=== Distance from Point Test ===");

    /*
     * Используйте ranges чтобы выбрать любые 5 фигур из списка.
     * Затем найдите расстояния от заданной точки до всех выбранных фигур.
     * Выведите результат в формате "Расстояние от точки P до фигуры S равно D"
     */

    for (const Shape &shape : shapes | views::take(5)) {
        std::println("Расстояние от точки {} до фигуры {} равно {:.2f}", p, shape, queries::DistanceToPoint(shape, p));
    }
}

void PerformShapeAnalysis(std::span<const Shape> shapes) {
    std::println("\n=== Shape Analysis ===");

    /*
     * Используйте ranges и созданные классы чтобы:
     *     - Найти все пересечения между фигурами используя метод Bounding Box
     *     - Найти самую высокую фигуру (чья высота наибольшая)expected
     *     - Вывести расстояние между любыми двумя фигурами, которые поддерживают данную функциональность
     */
    const auto collisions = utils::FindAllCollisions(shapes);
    std::println("Количество пар с пересекающимися прямоугольниками: {}", collisions.size());
    for (const auto &[first, second] : collisions) {
        std::println("Пересекаются прямоугольники фигур {} и {}", first, second);
    }

    if (const auto highest = utils::FindHighestShape(shapes)) {
        std::println("Самая высокая фигура: {}", shapes[*highest]);
    }

    for (const auto index : views::iota(std::size_t{0}, shapes.size())) {
        const Shape &first = shapes[index];
        for (const Shape &second : shapes | views::drop(index + 1)) {
            if (const auto distance = queries::DistanceBetweenShapes(first, second)) {
                std::println("Расстояние между фигурами {} и {} равно {:.2f}", first, second, *distance);
                return;
            }
        }
    }
    std::println("Нет пары фигур, для которой доступно расстояние");
}

void PerformExtraShapeAnalysis(std::span<const Shape> shapes) {
    std::println("\n=== Shape Extra Analysis ===");

    /*
     * Используйте ranges и созданные классы чтобы:
     *     - Вывести 3 любые фигуры, которые находятся выше 50.0
     *     - Вывести фигуры с наименьшей и с наибольшей высотами
     */
    auto above_limit =
        shapes | views::filter([](const Shape &shape) { return queries::GetHeight(shape) > 50.0; }) | views::take(3);
    if (above_limit.empty()) {
        std::println("Фигур выше 50.0 нет");
    }
    for (const Shape &shape : above_limit) {
        std::println("Фигура {} находится выше 50.0", shape);
    }

    if (!shapes.empty()) {
        const auto [lowest, highest] = rng::minmax_element(shapes, {}, queries::GetHeight);
        std::println("Фигура с наименьшей высотой: {} ({:.2f})", *lowest, queries::GetHeight(*lowest));
        std::println("Фигура с наибольшей высотой: {} ({:.2f})", *highest, queries::GetHeight(*highest));
    }
}

int main() {
    std::vector<Shape> shapes = utils::ParseShapes("circle 0 0 1.5; line 1 2 3 4; polygon 0 0 2 5; triangle 0 0 1 0 "
                                                   "0.5 1; polygon 0 0 1 2; badshape; circle 0 0 -1");
    std::println("Parsed {} shapes", shapes.size());
    if (shapes.empty())
        return 0;

    {
        const std::span<const Shape> figures{shapes};

        // Выведите индекс каждой фигуры и её высоту
        for (const auto index : views::iota(std::size_t{0}, figures.size())) {
            std::println("Фигура {}: высота {:.2f}", index, queries::GetHeight(figures[index]));
        }

        //
        // Вызываем разработанные функции
        //
        PrintAllIntersections(figures.front(), figures.subspan(1));
        PrintDistancesFromPointToShapes({10.0, 10.0}, figures);
        PerformShapeAnalysis(figures);
        PerformExtraShapeAnalysis(figures);
    }

    // Рисуем все фигуры
    //
    // Важно: после изучения графика - нажмите Enter чтобы продолжить выполнение и построить 2ой график
    geometry::visualization::Draw(shapes);

    // Формируем список из вершин всех фигур
    std::vector<Point2D> points;
    for (const Shape &shape : shapes) {
        std::visit(
            [&points](const auto &figure) {
                const auto vertices = figure.Vertices();
                points.insert(points.end(), vertices.begin(), vertices.end());
            },
            shape);
    }

    // Находим список точек, для построения выпуклой оболочки - convex hull - алгоритмом Грэхема
    // Создаём из них объект класса `Polygon` и добавляем его в список shapes
    // Рисуем все фигуры
    if (auto hull = convex_hull::GrahamScan(points); !hull) {
        std::println(stderr, "Ошибка построения выпуклой оболочки: {}", hull.error());
    } else if (hull->size() < 3) {
        std::println(stderr, "Выпуклая оболочка содержит меньше трёх вершин");
    } else {
        shapes.emplace_back(Polygon{std::move(*hull)});
        visualization::Draw(shapes);
    }
    //
    // после изучения графика - нажмите Enter чтобы продолжить выполнение и построить 3ий график
    //

    //
    // Используйте список точек points или свой, чтобы
    // выполнить алгоритм триангуляции Делоне алгоритмом Боуэра-Ватсона
    //
    // После успешного завершения алгоритма - выведите результат для проверки
    // используя geometry::visualization::Draw
    //
    const std::vector<Point2D> triangulation_points{{0, 0}, {10, 0}, {5, 8}, {15, 5}, {2, 12}};
    const auto triangulation_result = triangulation::DelaunayTriangulation(triangulation_points);
    if (!triangulation_result) {
        std::println(stderr, "Ошибка триангуляции Делоне: {}", triangulation_result.error());
        return 1;
    }

    visualization::Draw(*triangulation_result);
}