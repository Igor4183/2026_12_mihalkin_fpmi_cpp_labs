#pragma once

#include <iosfwd>

class Complex {
    double re = 0;
    double im = 0;

public:
    Complex();
    Complex(double re, double im = 0.0);
    Complex(const Complex& other);

    Complex& operator=(Complex other) &;

    bool operator==(const Complex& other) const;
    bool operator!=(const Complex& other) const;

    Complex operator+() const;
    Complex operator-() const;

    Complex operator+(const Complex& other) const;
    Complex operator-(const Complex& other) const;
    Complex operator*(const Complex& other) const;
    Complex operator/(const Complex& other) const;

    Complex operator+(double scalar) const;
    Complex operator-(double scalar) const;
    Complex operator*(double scalar) const;
    Complex operator/(double scalar) const;

    friend Complex operator+(double scalar, const Complex& value);
    friend Complex operator-(double scalar, const Complex& value);
    friend Complex operator*(double scalar, const Complex& value);
    friend Complex operator/(double scalar, const Complex& value);

    Complex& operator+=(const Complex& other) &;
    Complex& operator-=(const Complex& other) &;
    Complex& operator*=(const Complex& other) &;
    Complex& operator/=(const Complex& other) &;

    Complex& operator+=(double scalar) &;
    Complex& operator-=(double scalar) &;
    Complex& operator*=(double scalar) &;
    Complex& operator/=(double scalar) &;

    friend std::istream& operator>>(std::istream& in, Complex& value);
    friend std::ostream& operator<<(std::ostream& out, const Complex& value);

    void Swap(Complex& other);
    double Real() const;
    double Imag() const;
    double Abs() const;

    double Real(double re);
    double Imag(double im);
};