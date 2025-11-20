#pragma once

template <typename T> // Allows to be re-used as any type
class Vec2
{
public:
    T x;
    T y;
};

template <typename T>
class Vec4
{
public:
    T x;
    T y;
    T z;
    T w;
};

template <typename T>
class Vec3
{
public:
    T x;
    T y;
    T z;

    friend Vec3<T> operator-(const Vec3<T> &a)
    {
        return {-a.x, -a.y, -a.z};
    }

    friend Vec3<T> operator+(const Vec3<T> &a, const Vec3<T> b)
    {
        return {a.x + b.x, a.y + b.y, a.z + b.z};
    }

    friend Vec3<T> operator-(const Vec3<T> &a, const Vec3<T> &b)
    {
        return {a.x - b.x, a.y - b.y, a.z - b.z};
    }

    friend Vec3<T> operator*(T a, const Vec3<T> &b)
    {
        return {a * b.x, a * b.y, a * b.z};
    }

    /*
    friend float compute_dot_product(const Vec3<T>& v1, const Vec4<T>& v2)
    {
        return (v1.x * v2.x) + (v1.y * v2.y) + (v1.z * v2.z);
    }
    */

    friend Vec3<T> operator/(const Vec3<T> &a, T b)
    {
        return {a.x / b, a.y / b, a.z / b};
    }
};

using Vec2i = Vec2<int>;
using Vec2f = Vec2<float>;
using Vec3i = Vec3<int>;
using Vec3f = Vec3<float>;
using Vec4i = Vec4<int>;
using Vec4f = Vec4<float>;