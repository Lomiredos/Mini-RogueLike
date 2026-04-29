#include "vector2D.h"
#include <cmath>

Vector2D::Vector2D() : x(0.f), y(0.f) {}
Vector2D::Vector2D(float x, float y) : x(x), y(y) {}

// Assignation
Vector2D& Vector2D::operator+=(const Vector2D& vec) { x += vec.x; y += vec.y; return *this; }
Vector2D& Vector2D::operator-=(const Vector2D& vec) { x -= vec.x; y -= vec.y; return *this; }
Vector2D& Vector2D::operator*=(const Vector2D& vec) { x *= vec.x; y *= vec.y; return *this; }
Vector2D& Vector2D::operator/=(const Vector2D& vec) { x /= vec.x; y /= vec.y; return *this; }
Vector2D& Vector2D::operator*=(float scalar) { x *= scalar; y *= scalar; return *this; }
Vector2D& Vector2D::operator/=(float scalar) { x /= scalar; y /= scalar; return *this; }

// Unaire
Vector2D Vector2D::operator-() const { return Vector2D(-x, -y); }

// Binaires (nouveaux objets, rien modifié)
Vector2D operator+(const Vector2D& v1, const Vector2D& v2) { return Vector2D(v1.x + v2.x, v1.y + v2.y); }
Vector2D operator-(const Vector2D& v1, const Vector2D& v2) { return Vector2D(v1.x - v2.x, v1.y - v2.y); }
Vector2D operator*(const Vector2D& v1, const Vector2D& v2) { return Vector2D(v1.x * v2.x, v1.y * v2.y); }
Vector2D operator/(const Vector2D& v1, const Vector2D& v2) { return Vector2D(v1.x / v2.x, v1.y / v2.y); }
Vector2D operator*(const Vector2D& v, float scalar) { return Vector2D(v.x * scalar, v.y * scalar); }
Vector2D operator*(float scalar, const Vector2D& v) { return Vector2D(v.x * scalar, v.y * scalar); }
Vector2D operator/(const Vector2D& v, float scalar) { return Vector2D(v.x / scalar, v.y / scalar); }

// Utilitaires
float Vector2D::Length() const {
    return std::sqrt(x * x + y * y);
}

float Vector2D::Distance(const Vector2D& vec) const {
    return (*this - vec).Length(); 
}

float Vector2D::Angle() const
{
    return atan2(y, x) * (180.f / 3.1415);
}

Vector2D Vector2D::Normalized() const {
    float len = Length();
    if (len == 0.f) return Vector2D(0.f, 0.f);
    return *this / len;
}

Vector2D& Vector2D::Zero() {
    x = 0.f; y = 0.f;
    return *this;
}

std::ostream& operator<<(std::ostream& stream, const Vector2D& vec) {
    stream << "(" << vec.x << "," << vec.y << ")";
    return stream;
}