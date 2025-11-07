#include "../include/triangle.h"
#include <cmath>
#include <memory>

template <typename T>
Triangle<T>::Triangle() : side(0) {}

template <typename T>
Triangle<T>::Triangle(T side) : side(side) {}

template <typename T>
Point<T> Triangle<T>::centroid() const {
    return Point<T>{T(0), T(0)};
}

template <typename T>
double Triangle<T>::area() const {
    return (std::sqrt(3) / 4.0) * static_cast<double>(side) * static_cast<double>(side);
}

template <typename T>
std::unique_ptr<std::unique_ptr<Point<T>>[]> Triangle<T>::getVertices(size_t& count) const {
    count = 3;
    auto verts = std::make_unique<std::unique_ptr<Point<T>>[]>(count);
    
    // Высота равностороннего треугольника
    double height = (std::sqrt(3) / 2.0) * static_cast<double>(side);
    
    verts[0] = std::make_unique<Point<T>>(T(0), T(height * 2.0 / 3.0)); // верхняя вершина
    verts[1] = std::make_unique<Point<T>>(T(-side / 2), T(-height / 3.0)); // левая нижняя
    verts[2] = std::make_unique<Point<T>>(T(side / 2), T(-height / 3.0)); // правая нижняя
    
    return verts;
}

template <typename T>
bool Triangle<T>::operator==(const Figure<T>& other) const {
    const Triangle<T>* triangle = dynamic_cast<const Triangle<T>*>(&other);
    return triangle && side == triangle->side;
}

template <typename T>
std::unique_ptr<Figure<T>> Triangle<T>::clone() const {
    return std::make_unique<Triangle<T>>(*this);
}

template class Triangle<int>;