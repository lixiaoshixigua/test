#include "ContourFiller.h"
#include <cmath>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <limits>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

ContourFiller::ContourFiller(float initialFillAngle, float angleIncrement, float fillSpacing, int contourCount,
    float controlBoard, float contourPower, float contourSpeed)
    : initialFillAngle(initialFillAngle* static_cast<float>(M_PI) / 180.0f),
    angleIncrement(angleIncrement* static_cast<float>(M_PI) / 180.0f),
    fillSpacing(fillSpacing),
    contourCount(contourCount),
    controlBoard(controlBoard),
    contourPower(contourPower),
    contourSpeed(contourSpeed) {
}

void ContourFiller::fillLayer(const std::vector<Polyline>& contours, int layerNumber) {
    commands.clear();

    float currentFillAngle = initialFillAngle + layerNumber * angleIncrement;

    generateFillLines(contours, currentFillAngle);//填充线
    drawContours(contours);//轮廓扫描
}


void ContourFiller::drawContours(const std::vector<Polyline>& contours) {
    for (int i = 0; i < contourCount; ++i) {
        addCommand("write_da_x_list(" + std::to_string(controlBoard) + "," + std::to_string(contourPower) + ")");
        addCommand("set_mark_speed(" + std::to_string(contourSpeed * 0.1862156) + ")");
        for (const auto& contour : contours) {
            if (!contour.points.empty()) {
                addCommand("jump_abs(" + formatPoint(contour.points[0]) + ")");
                for (size_t j = 1; j < contour.points.size(); ++j) {
                    addCommand("mark_abs(" + formatPoint(contour.points[j]) + ")");
                }
                if (contour.isClosed()) {
                    addCommand("mark_abs(" + formatPoint(contour.points[0]) + ")");
                }
            }
        }
    }
}


void ContourFiller::generateFillLines(const std::vector<Polyline>& contours, float currentFillAngle) {
    if (contours.empty()) return;

    auto [minX, minY, maxX, maxY] = getBoundingBox(contours);

    float width = maxX - minX;
    float height = maxY - minY;

    // 计算旋转后的边界框
    float cos_a = std::cos(currentFillAngle);
    float sin_a = std::sin(currentFillAngle);
    float rotatedWidth = std::abs(width * cos_a) + std::abs(height * sin_a);
    float rotatedHeight = std::abs(width * sin_a) + std::abs(height * cos_a);

    // 生成填充线
    std::vector<std::pair<Point, Point>> fillLines;
    float startX = -rotatedWidth / 2;
    float endX = rotatedWidth / 2;
    bool isLeftToRight = true;

    for (float y = -rotatedHeight / 2; y <= rotatedHeight / 2; y += fillSpacing) {
        Point start = unrotatePoint({ startX, y, 0 }, currentFillAngle);
        Point end = unrotatePoint({ endX, y, 0 }, currentFillAngle);

        if (!isLeftToRight) {
            std::swap(start, end);
        }

        start.x += (minX + maxX) / 2;
        start.y += (minY + maxY) / 2;
        end.x += (minX + maxX) / 2;
        end.y += (minY + maxY) / 2;

        fillLines.push_back({ start, end });
        isLeftToRight = !isLeftToRight;
    }

    // 处理每条填充线
    for (const auto& [start, end] : fillLines) {
        std::vector<Point> intersections = findIntersections(start, end, contours);

        if (intersections.size() >= 2) {
            for (size_t i = 0; i < intersections.size() - 1; i += 2) {
                addCommand("jump_abs(" + formatPoint(intersections[i]) + ")");
                addCommand("mark_abs(" + formatPoint(intersections[i + 1]) + ")");
            }
        }
    }
}
std::vector<Point> ContourFiller::findIntersections(const Point& start, const Point& end, const std::vector<Polyline>& contours) {
    std::vector<Point> intersections;

    for (const auto& contour : contours) {
        for (size_t i = 0; i < contour.points.size(); ++i) {
            const Point& p1 = contour.points[i];
            const Point& p2 = contour.points[(i + 1) % contour.points.size()];

            Point intersection;
            if (lineIntersection(start, end, p1, p2, intersection)) {
                intersections.push_back(intersection);
            }
        }
    }

    // 排序交点
    std::sort(intersections.begin(), intersections.end(),
        [&start](const Point& a, const Point& b) {
            return (a.x - start.x) * (a.x - start.x) + (a.y - start.y) * (a.y - start.y) <
                (b.x - start.x) * (b.x - start.x) + (b.y - start.y) * (b.y - start.y);
        });

    return intersections;
}

bool ContourFiller::lineIntersection(const Point& p1, const Point& p2, const Point& p3, const Point& p4, Point& intersection) {
    float x1 = p1.x, y1 = p1.y;
    float x2 = p2.x, y2 = p2.y;
    float x3 = p3.x, y3 = p3.y;
    float x4 = p4.x, y4 = p4.y;

    float denom = (y4 - y3) * (x2 - x1) - (x4 - x3) * (y2 - y1);
    if (std::abs(denom) < 1e-6) return false;  // 平行或重合

    float ua = ((x4 - x3) * (y1 - y3) - (y4 - y3) * (x1 - x3)) / denom;
    float ub = ((x2 - x1) * (y1 - y3) - (y2 - y1) * (x1 - x3)) / denom;

    if (ua < 0 || ua > 1 || ub < 0 || ub > 1) return false;  // 交点不在线段上
    intersection.x = x1 + ua * (x2 - x1);
    intersection.y = y1 + ua * (y2 - y1);
    intersection.z = 0;

    return true;
}

void ContourFiller::addCommand(const std::string& command) {
    commands.push_back(command);
}

std::string ContourFiller::formatPoint(const Point& point) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(6) << point.x << "," << point.y;
    return oss.str();
}

void ContourFiller::writeCommands(const std::string& filename) const {
    std::ofstream outFile(filename, std::ios::app);
    if (!outFile) {
        throw std::runtime_error("Unable to open file: " + filename);
    }
    for (const auto& command : commands) {
        outFile << command << ";" << std::endl;
    }
}

void ContourFiller::writeLayerSeparator(const std::string& filename, int layerNumber) const {
    std::ofstream outFile(filename, std::ios::app);
    if (!outFile) {
        throw std::runtime_error("Unable to open file: " + filename);
    }
    outFile << "\n//;Layer " << layerNumber << " Fill Commands\n";
}

Point ContourFiller::rotatePoint(const Point& p, float angle) const {
    float cos_a = std::cos(angle);
    float sin_a = std::sin(angle);
    return {
        p.x * cos_a - p.y * sin_a,
        p.x * sin_a + p.y * cos_a,
        p.z
    };
}

Point ContourFiller::unrotatePoint(const Point& p, float angle) const {
    float cos_a = std::cos(-angle);
    float sin_a = std::sin(-angle);
    return {
        p.x * cos_a - p.y * sin_a,
        p.x * sin_a + p.y * cos_a,
        p.z
    };
}

std::tuple<float, float, float, float> ContourFiller::getBoundingBox(const std::vector<Polyline>& contours) const {
    float minX = std::numeric_limits<float>::max();
    float minY = std::numeric_limits<float>::max();
    float maxX = std::numeric_limits<float>::lowest();
    float maxY = std::numeric_limits<float>::lowest();

    for (const auto& contour : contours) {
        for (const auto& point : contour.points) {
            minX = std::min(minX, point.x);
            minY = std::min(minY, point.y);
            maxX = std::max(maxX, point.x);
            maxY = std::max(maxY, point.y);
        }
    }

    return std::make_tuple(minX, minY, maxX, maxY);
}

bool ContourFiller::isPointInsideContours(const Point& p, const std::vector<Polyline>& contours) const {
    int intersectionCount = 0;
    for (const auto& contour : contours) {
        for (size_t i = 0; i < contour.points.size(); ++i) {
            const Point& p1 = contour.points[i];
            const Point& p2 = contour.points[(i + 1) % contour.points.size()];

            if (((p1.y > p.y) != (p2.y > p.y)) &&
                (p.x < (p2.x - p1.x) * (p.y - p1.y) / (p2.y - p1.y) + p1.x)) {
                intersectionCount++;
            }
        }
    }
    return intersectionCount % 2 == 1;
}


