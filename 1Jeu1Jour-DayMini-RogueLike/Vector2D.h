#pragma once
#include <ostream>

class Vector2D {
public:
    float x;
    float y;

    Vector2D();
    Vector2D(float x, float y);

    // Opérateurs d'assignation (modifient this)
    Vector2D& operator+=(const Vector2D& vec);
    Vector2D& operator-=(const Vector2D& vec);
    Vector2D& operator*=(const Vector2D& vec);
    Vector2D& operator/=(const Vector2D& vec);
    Vector2D& operator*=(float scalar);
    Vector2D& operator/=(float scalar);

    // Opérateur unaire
    Vector2D operator-() const;

    // Opérateurs binaires (retournent un nouvel objet, ne modifient rien)
    friend Vector2D operator+(const Vector2D& v1, const Vector2D& v2);
    friend Vector2D operator-(const Vector2D& v1, const Vector2D& v2);
    friend Vector2D operator*(const Vector2D& v1, const Vector2D& v2);
    friend Vector2D operator/(const Vector2D& v1, const Vector2D& v2);
    friend Vector2D operator*(const Vector2D& v, float scalar);
    friend Vector2D operator*(float scalar, const Vector2D& v);
    friend Vector2D operator/(const Vector2D& v, float scalar);

    // Utilitaires
    float Length() const;
    float Distance(const Vector2D& vec) const;
    float Angle() const;
    Vector2D Normalized() const;
    Vector2D& Zero();

    friend std::ostream& operator<<(std::ostream& stream, const Vector2D& vec);
};