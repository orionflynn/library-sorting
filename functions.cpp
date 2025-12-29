#include "functions.h"
#include <iostream>

// Gets a number and a position. Output the one digit at that position
// The right most digit will be at position 0
// For example:
// (9876, 0) = 6
// (9876, 1) = 7
// (9876, 2) = 8
// (9876, 3) = 9
// (9876, 4) = 0
int get_digit(int number, int position){
	//std::cout << "in the get digit function" << std::endl; //<-------------TEST
	int digit;
	int length = number_of_digits(number);
	if (position >= length) {
		digit = 0;
	}
	if (position == 0) {
		//std::cout << "triggered pos = 0 doing number % 10=" << number%10 <<std::endl; //<-------------TEST
		digit = number % 10;
	}
	else if (position == 1) {
		digit = (number / 10) % 10;
	}
	else if (position == 2) {
		digit = (number / 100) % 10;
	}
	else if (position == 3) {
		digit = (number / 1000) % 10;
	}
	else if (position == 4) {
		digit = (number / 10000) % 10;
	}
	else if (position == 5) {
		digit = (number / 100000) % 10;
	}
	else if (position == 6) {
		digit = (number / 1000000) % 10;
	}
	else if (position == 7) {
		digit = (number / 10000000) % 10;
	}
	else if (position == 8) {
		digit = (number / 100000000) % 10;
	}
	else if (position == 9) {
		digit = (number / 1000000000) % 10;
	}
	else if (position == 10) {
		digit = (number / 10000000000) % 10;
	}
	return digit;
}


// Gets a number and outputs the number in reversed.
// For example:
// (9271) -> (1729)
int reverse_number(int number){
	int digit;
	int length;
	int i;
	length = number_of_digits(number);
	int rev_number_array[20];
	for (i = 0; i < length; ++i) {
		digit = get_digit(number, i);
		rev_number_array[i] = digit;
	}
	int rev_number = 0;
	for (int i = 0; i < length; ++i) {
    	int num = rev_number_array[i];
    	if (num != 0) {
        	while (num > 0) {
            	rev_number *= 10;
            	num /= 10;
        	}
        	rev_number += rev_number_array[i];
    	} else {
        	rev_number *= 10;
    	}	
	}
	return rev_number;
}


// Gets a number and outputs the number of digits it has.
// For example:
// (794358) -> 6
int number_of_digits(int number){
	int length = 0;
	while (number != 0) {

		//std::cout << "iteration: " << length << std::endl; //<------------ test
		number /= 10;
		//std::cout << "number " << number << std::endl; //<------------ test
		length++;
	}
	return length;
}


// checks to see if the input number is between 1 to 10000000 (10 millions)
// outputs true or false
bool is_book_number_valid(int number){
	if ((number >= 1) && (number <= 10000000)) {
		return true;
	}
	else {
		return false;
	}
}

// Add the digits of a number together
// (1234) -> 10
int sum_of_digits(int number){
	int digit;
	int length;
	int i;
	length = number_of_digits(number);
	//std::cout << "length" << length; // TEST <----------------------------------------
	int sum = 0;
	for (i = 0; i < length; ++i) {
		digit = get_digit(number, i);
		sum += digit;
	}
	return sum;
}

// checks to see if the number is divisible by 3
// YOU CANNOT USE % OPERATOR IN THE IMPLEMENTATION
bool is_divisible_by_three(int num){
	int x = 0;
	while (num >= 10) {
		x = x+1; 
		//std::cout << x << std::endl; // TEST TEST TEST <----------------------------------
		//std::cout << " sum: " << sum_of_digits(num);
		num = sum_of_digits(num);
	}
	if (num == 3 || num == 6 || num == 9) {
		return true;
	}
	else {
		return false;
	}
}

// checks if the number is divisble by 5
// YOU CANNOT USE % OPERATOR IN THE IMPLEMENTATION
bool is_divisible_by_five(int num){
	int digit = get_digit(num, 0);
	if ((digit == 0) || (digit == 5)) {
		return true;
	}
	else {
		return false;
	}
}


// Based on the ring_num, finds the shelf number of a book using the book_num and returns it
int find_shelf_number (int book_num, int ring_num){
	if (ring_num == 0) {
		int shelf = find_max_2_consecutive_digits(book_num);
		return shelf;
	}
	else if (ring_num == 1) {
		int shelf = (reverse_number(book_num)) % 24;
		return shelf;
	}
	else if (ring_num == 2) {
		int length;
		int sum = sum_of_digits(book_num);
		length = number_of_digits(sum);
		while (length != 1) {
			sum = sum_of_digits(sum);
			length = number_of_digits(sum);
		}
		return sum;
	}
	return -1;
}

// Finds the largest number that can be derived with 2 consecutive digits of num and returns it
// (378342) -> 83
int find_max_2_consecutive_digits(int num){
	int length = number_of_digits(num);
	int i;
	int max = 0;
	for (i = 0; i < length; ++i) {
		int low = get_digit(num, i);
		int high = get_digit(num, i + 1);
		int new_num = high * 10 + low;
		if (new_num > max) {
			max = new_num;
		}
	}
	return max;
}

// Based on the rules we had, finds and returns the ring number
int find_ring_number(int num){
	bool div3 = is_divisible_by_three(num);
	bool div5 = is_divisible_by_five(num);
	if ((div3 == true) && (div5 == true)) {
		return 1;
	}
	else if ((div3 == true) && (div5 == false)) {
		return 1;
	}
	else if ((div3 == false) && (div5 == true)) {
		return 2;
	}
	else if ((div3 == false) && (div5 == false)) {
		return 0;
	}
	return -1;
}
