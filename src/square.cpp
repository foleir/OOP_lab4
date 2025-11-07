#include "../include/square.h"
#include <memory>

template <typename T>
Square<T>::Square() : side(0) {}

template <typename T>
Square<T>::Square(T side) : side(side) {}

template <typename T>
Point<T> Square<T>::centroid() const {
    return Point<T>{T(0), T(0)};
}

template <typename T>
double Square<T>::area() const {
    return static_cast<double>(side) * static_cast<double>(side);
}

template <typename T>
std::unique_ptr<std::unique_ptr<Point<T>>[]> Square<T>::getVertices(size_t& count) const {
    count = 4;
    T halfSide = side / 2;
    auto verts = std::make_unique<std::unique_ptr<Point<T>>[]>(count);
    verts[0] = std::make_unique<Point<T>>(-halfSide, -halfSide);
    verts[1] = std::make_unique<Point<T>>( halfSide, -halfSide);
    verts[2] = std::make_unique<Point<T>>( halfSide,  halfSide);
    verts[3] = std::make_unique<Point<T>>(-halfSide,  halfSide);
    return verts;
}

template <typename T>
bool Square<T>::operator==(const Figure<T>& other) const {
    const Square<T>* square = dynamic_cast<const Square<T>*>(&other);
    return square && side == square->side;
}

template <typename T>
std::unique_ptr<Figure<T>> Square<T>::clone() const {
    return std::make_unique<Square<T>>(*this);
}

template class Square<int>;