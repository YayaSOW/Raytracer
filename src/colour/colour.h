#ifndef COLOUR_H
#define COLOUR_H

class Colour {
private:
    double _r;
    double _g;
    double _b;

public:
    Colour(double r, double g, double b);

    double r() const;
    double g() const;
    double b() const;
};

Colour operator*(double scalar, const Colour& colour);

#endif
