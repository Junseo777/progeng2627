/*
 * 12th October drop-in additional tasks — Problem 1: Valid Triangle
 * (progeng/12_oct)
 *
 * Write a C++ program that reads three positive numbers a, b and c,
 * representing the lengths of three sides, and determines whether they can
 * form a valid triangle.
 *
 * The triangle inequality states that the sum of any two sides of a triangle
 * must be greater than the third side. Therefore, for a valid triangle, all
 * three conditions must hold:
 *     a + b > c
 *     a + c > b
 *     b + c > a
 *
 * If the sides form a valid triangle, your program should also:
 *   - Determine whether the triangle is equilateral (all three sides equal),
 *     isosceles (exactly two sides equal), or scalene (all three sides
 *     different), and display its type.
 *   - Calculate and display its perimeter.
 *   - Calculate and display its area using Heron's formula. You can use
 *     std::sqrt() from the <cmath> library to calculate the square root.
 *
 * Complete the program and test it with different side lengths, including
 * some that do not form valid triangles.
 */

#include <iostream>
#include <cmath>

int main(){
    double a, b, c;

    std::cout << "Enter three side lengths: ";
    std::cin >> a >> b >> c;

    // Check whether the sides form a valid triangle

    // If valid:
    //   Determine and display the type of triangle
    //   Calculate and display the perimeter
    //   Calculate and display the area using Heron's formula

    // Otherwise:
    //   Display a message saying the triangle is invalid

    if(a+b>c && a+c>b && b+c>a){
        if(a==b && b==c){
            std::cout<<"This triangle is equilateral!"<<'\n';
        }
        else if(a==b || b==c || a==c){
            std::cout<<"This triangle is isosceles!"<<'\n';
        }
        else{
            std::cout<<"This triangle is scalene!"<<'\n';
        }

        double p{a+b+c};
        std::cout<<"The perimeter is: " << p <<" !"<<'\n';

        double s{p/2};
        std::cout<<"The area is: " << sqrt(s*(s-a)*(s-b)*(s-c)) <<" !"<<'\n';
        
    }

}

