
#include "geometry.h"
#include <math.h>

//Computes the distance between two points.
double point_distance(Point a, Point b) {
    double dx = b.x - a.x;
    double dy = b.y - a.y;

    return hypot(dx, dy);
}

int point_is_valid(Point p) {
    return isfinite(p.x) && isfinite(p.y);
}

int circle_is_valid(Circle c) {
    return point_is_valid(c.center) &&
           isfinite(c.radius) &&
           c.radius > 0.0;
}

CircleIntersection circle_intersection(Circle c1, Circle c2) {
    CircleIntersection result = {
        .type = CIRCLE_INTERSECTION_INVALID,
        .p1 = {0.0, 0.0},
        .p2 = {0.0, 0.0}
    };

    if (!circle_is_valid(c1) || !circle_is_valid(c2)) {
        return result;
    }

    double dx = c2.center.x - c1.center.x;
    double dy = c2.center.y - c1.center.y;
    double d = hypot(dx, dy);

    if (!isfinite(d)) {
        return result;
    }

    double r1 = c1.radius;
    double r2 = c2.radius;

    double scale = fmax(d, fmax(r1, r2));
    double eps = 1e-12 * scale;

    if (d <= eps) {
        result.type = (fabs(r1 - r2) <= eps)
            ? CIRCLE_INTERSECTION_COINCIDENT
            : CIRCLE_INTERSECTION_NONE;
        return result;
    }

    if (d > r1 + r2 + eps ||
        d < fabs(r1 - r2) - eps) {
        result.type = CIRCLE_INTERSECTION_NONE;
        return result;
    }

    double a = (r1*r1 - r2*r2 + d*d) / (2.0*d);
    double h2 = r1*r1 - a*a;

    if (!isfinite(a) || !isfinite(h2)) {
        return result;
    }

    if (h2 < -eps * scale) {
        result.type = CIRCLE_INTERSECTION_NONE;
        return result;
    }

    double h = sqrt(fmax(0.0, h2));

    double xm = c1.center.x + a * dx / d;
    double ym = c1.center.y + a * dy / d;

    double rx = -dy * h / d;
    double ry = dx * h / d;

    result.p1 = (Point){xm + rx, ym + ry};
    result.p2 = (Point){xm - rx, ym - ry};

    if (!point_is_valid(result.p1) ||
        !point_is_valid(result.p2)) {
        result.type = CIRCLE_INTERSECTION_INVALID;
        return result;
    }

    result.type = (h2 <= eps * scale)
        ? CIRCLE_INTERSECTION_TANGENT
        : CIRCLE_INTERSECTION_TWO;

    return result;
}

