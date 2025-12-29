#include <iostream>
#include "functions.h"

int main(){
	// test section
	// std::cout << "testing num of digits using 1234" << std::endl;
	// std::cout << number_of_digits(1234) << std::endl;

	// std::cout << "testing get digit" << std::endl;
	// std::cout << get_digit(1234, 0) << std::endl;

	 


	int book_number = 0;

	// Input and verification
	std::cin >> book_number;
	if(!is_book_number_valid(book_number)){
		return -1;
	}
	// // test statement
	//std::cout << "book number:" << book_number;

	// Program Logic
	int ring_number = find_ring_number(book_number);
	int shelf_number = find_shelf_number(book_number, ring_number);

	// Output
	std::cout << "Ring number is : " << ring_number << "\nShelf number is : " << shelf_number << std::endl;
}
