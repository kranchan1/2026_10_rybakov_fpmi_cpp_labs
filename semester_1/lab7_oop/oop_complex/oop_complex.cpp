#include "oop_complex.h"

Complex::Complex(double re, double im) : re_(re), im_(im) {}



double Complex::Real() const {
    return re_;
}

double Complex::Imag() const {
    return im_;
}

double Complex::Abs() const {
    return std::hypot(re_, im_);
}



void Complex::Real(double re) {
    re_ = re;
}

void Complex::Imag(double im) {
    im_ = im;
}



Complex Complex::operator+() const{
    return *this;
}

Complex Complex::operator-() const{
    return Complex(-re_, -im_);
}



Complex& Complex::operator+=(const Complex& rhs) {
    re_ += rhs.re_;
    im_ += rhs.im_;
    return *this;
} 

Complex& Complex::operator-=(const Complex& rhs) {
    re_ -= rhs.re_;
    im_ -= rhs.im_;
    return *this;
}

Complex& Complex::operator/=(const Complex& rhs) {
    double a = re_, b = im_, h = rhs.re_ * rhs.re_ + rhs.im_ * rhs.im_;
    re_ = a / h * rhs.re_ + b / h * rhs.im_;
    im_ = b / h * rhs.re_ - a / h * rhs.im_;
    return *this;
}

Complex& Complex::operator*=(const Complex& rhs) {
    double a = re_, b = im_;
    re_ = a * rhs.re_ - b * rhs.im_;
    im_ = b * rhs.re_ + a * rhs.im_;
    return *this;
}



Complex operator+(Complex lhs, const Complex& rhs) {
    lhs += rhs;
    return lhs;
}

Complex operator-(Complex lhs, const Complex& rhs) {
    lhs -= rhs;
    return lhs;
}

Complex operator/(Complex lhs, const Complex& rhs) {
    lhs /= rhs;
    return lhs;
}

Complex operator*(Complex lhs, const Complex& rhs) {
    lhs *= rhs;
    return lhs;
}



bool operator==(const Complex& lhs, const Complex& rhs) {
    return ((lhs.Real() == rhs.Real()) && (lhs.Imag() == rhs.Imag()));
}

bool operator!=(const Complex& lhs, const Complex& rhs) {
    return !(lhs == rhs);
}

std::istream& operator>>(std::istream& in, Complex& z) {
    double re = 0.0, im = 0.0;
    if (in >> re >> im) {
        z.Real(re);
        z.Imag(im);
        if (in.peek() == 'i')
            in.get();
    }
    return in;
}

std::ostream& operator<<(std::ostream & out, const Complex& z) {
    out << z.Real() << std::showpos << z.Imag() << 'i' << std::noshowpos;
    return out;
}