#ifndef FIGURE
#define FIGURE

#include <memory>
#include "StringConvertible.hpp"

class Figure : public String_Convertible {
    public:
        virtual std::unique_ptr<Figure> clone() const = 0;
        virtual double perimeter() const = 0;
        virtual ~Figure() = default;
};

#endif