# include "mylib.h"
# include <stdio.h>



/*
This is the implementation of the functions in mylib.h. 
Please read the comments in mylib.h before you start working on this file.
*/
float int_to_float(int input){
    float result = (float)input; // Coverting the input to a float

    return result; // return the converted input
}

int factorial(int input){
    if (input < 0) return -1;               // Handles negative numbers by immediately returning -1
    int product = 1;                         // Init a running product
    for (int i = 1; i <= input; i++)           // iterate from 1 to input
    {
        product *= i;                           // updating product with current i
    }
    return product;
}

int sum(int input){
    int sign = 1;               // Keeping default sign positive
    int total = 0;              // Running total
    if (input < 0)
    {
        sign = -1;              // changing sign to negative since input is negative
        input /= -1;    // making input positive so it is easier to standardize future iteration
    }

    for (int i = 0; i <= input; i++) // iterate from 0 to input
    {
        total += i;              // Update total with current i
    }

    return total * sign;        // multiply total in case input was negative
}

char grade_scale(float score){
    // Invalid scores are outside the range [0, 100]
    if (score < 0 || score > 100) {
        return 'X';             // return X for invalid input
    }

    // If statements to determine the grade based on the score
    if (score >= 90) {
        return 'A';             // 90–100 -> A
    } else if (score >= 80) {
        return 'B';             // 80–89 -> B
    } else if (score >= 70) {
        return 'C';             // 70–79 -> C
    } else if (score >= 60) {
        return 'D';             // 60–69 -> D
    } else {
        return 'F';             // 0–59 -> F
    }
}

bool is_even(int input){
    // An integer is even if it is divisible by 2 with no remainder
    return (input % 2 == 0); // returns true if input is even, false otherwise
}

int num_factors(int input){
    if (input <= 0) return -1; // Return -1 in case input is 0 or negative

    int factor_count = 1; // init number of factors at 1 since every number is
                            // a factor of itself

    for (int i = 1; i < input; i++) // iterate from 1 to input - 1
    {
        if (input % i == 0) factor_count++;  // If a factor, increment counter
    }

    return factor_count;
}

int max_of_three(int a, int b, int c){
    int max = (a > b) ? a : b;          // Max of a and b
    return (max > c) ? max : c;         // Max of prev max and c
}

int days_in_month(int month){
    switch (month){         // return days of month according to month
        case 1:  return 31;
        case 2:  return 28; 
        case 3:  return 31;
        case 4:  return 30;
        case 5:  return 31;
        case 6:  return 30;
        case 7:  return 31;
        case 8:  return 31;
        case 9:  return 30;
        case 10: return 31;
        case 11: return 30;
        case 12: return 31;
        default: return -1;
    }
}

float divide(int a, int b){
    if (b == 0) return -1;          // Return -1 if b is 0
    return (float)a / (float)b;     // Dividing with floats
}
 
char to_uppercase(char input){
    // Check if the input is a lowercase letter using ASCII range
    if (input >= 'a' && input <= 'z') {
        // Convert lowercase to uppercase by shifting ASCII value
        return input - ('a' - 'A');
    }

    // If input is not lowercase, return '0' 
    return '0';
}
