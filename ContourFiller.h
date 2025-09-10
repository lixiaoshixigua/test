#ifndef CONTOURFILLER_H
#define CONTOURFILLER_H

#include <vector>
#include <string>
#include "ContourBuilder.h"

class ContourFiller {
public:
    ContourFiller(float initialFillAngle, float angleIncrement, float fillSpacing, int contourCount,
        float controlBoard, float contourPower, float contourSpeed);
    void fillLayer(const std::vector<Polyline>& contours, int layerNumber);
    void writeCommands(const std::string& filename) const;
    void writeLayerSeparator(const std::string& filename, int layerNumber) const;

private:
    float initialFillAngle;
    float angleIncrement;
    float fillSpacing;
    int contourCount;
    float controlBoard;
    float contourPower;
    float contourSpeed;
    std::vector<std::string> commands;

    void generateFillLines(const std::vector<Polyline>& contours, float currentFillAngle);
    // 其余方法保持不变
    void addCommand(const std::string& command);
    std::string formatPoint(const Point& point);
    std::vector<Point> findIntersections(const Point& start, const Point& end, const std::vector<Polyline>& contours);
    void drawContours(const std::vector<Polyline>& contours);
    bool lineIntersection(const Point& p1, const Point& p2, const Point& p3, const Point& p4, Point& intersection);
    Point rotatePoint(const Point& p, float angle) const;
    Point unrotatePoint(const Point& p, float angle) const;
    std::tuple<float, float, float, float> getBoundingBox(const std::vector<Polyline>& contours) const;
    bool isPointInsideContours(const Point& p, const std::vector<Polyline>& contours) const;
};

#endif // CONTOURFILLER_H