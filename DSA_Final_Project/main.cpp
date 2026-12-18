#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <cctype>
#include <vector>

void to_lowercase(std::string &);

bool is_letter_digit(char);

std::vector<std::string> tokenizer(std::string);


int main() {

	std::ifstream file("sample.txt", std::ios::binary);
	if (!file) {
		std::cout << "Error! couldn't open the file.";
		return -1;
	}


	else {

		std::string text;
		std::ostringstream buffer;
		buffer << file.rdbuf();
		text = buffer.str();


		std::cout << text << std::endl;
		to_lowercase(text);


		std::cout << text<<std::endl;

		std::vector<std::string> vec;

		vec = tokenizer(text);

		for (auto i : vec) {
			std::cout << i << " ";
		}

		return 0;
	}

 }

void to_lowercase(std::string& s) {
	for (auto &ch : s) {
		ch=static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
	}
}

bool is_letter_digit(char c) {
	if (std::isalnum(static_cast<unsigned char>(c)))
		return true;
	else if (c == '\'' || c == '-') {
		return true;
	}
	return false;
}

std::vector<std::string> tokenizer(std::string str) {

	std::vector<std::string> vec;
	std::string currentWord;
	for (auto ch : str) {
		if (is_letter_digit(ch) || ch == '\'' || ch == '-') {
			if (ch == '\'' && is_letter_digit(ch-1)) {
				if (is_letter_digit(ch + 1)) {
					currentWord += ch;
				}
			}
			else {
				currentWord += ch;
			}
		}
		else {
			vec.push_back(currentWord);
			currentWord.clear();
		}
	}

	return vec;
}
