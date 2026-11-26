#pragma once

#include <cmath>
#include <iostream>


class Complex {
private:
    double re_ = 0.0;
    double im_ = 0.0;

public:
    Complex() = default;
    Complex(double re, double im = 0.0);
    Complex(const Complex& other) = default;
    Complex& operator=(const Complex& other) = default;

    double Real() const;
    double Imag() const;
    double Abs() const;

    void Real(double re);
    void Imag(double im);

    Complex operator+() const;
    Complex operator-() const;

    Complex& operator+=(const Complex& rhs);
    Complex& operator-=(const Complex& rhs);
    Complex& operator/=(const Complex& rhs);
    Complex& operator*=(const Complex& rhs);
};

Complex operator+(Complex lhs, const Complex& rhs);
Complex operator-(Complex lhs, const Complex& rhs);
Complex operator/(Complex lhs, const Complex& rhs);
Complex operator*(Complex lhs, const Complex& rhs);

bool operator==(const Complex& lhs, const Complex& rhs);
bool operator!=(const Complex& lhs, const Complex& rhs);

std::istream& operator>>(std::istream& in, Complex& z);
std::ostream& operator<<(std::ostream& out, const Complex& z);