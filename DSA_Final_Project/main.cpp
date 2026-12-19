#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <cctype>
#include <vector>
#include <set>

void to_lowercase(std::string &);

bool is_letter_digit(char);

std::vector<std::string> tokenizer(std::string);

void word_filter(std::vector<std::string>&, int);

void stop_words_filter(std::vector<std::string>&,const std::set<std::string>&);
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


		word_filter(vec,0);

		for (auto i : vec) {
			std::cout << i << " ";
		}

		std::cout << std::endl;

		std::set<std::string> s{ "on","is","the","a","an" };

		stop_words_filter(vec, s);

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

	return false;
}

std::vector<std::string> tokenizer(std::string str) {
	std::vector<std::string> vec;
	std::string currentWord;
	for (int i = 0; i < str.size(); i++ ) {
		if (is_letter_digit(str[i]) || str[i] == '\'' || str[i] == '-') {
			if (str[i] == '\'' || str[i] == '-') {
				if (i!=0) {
					if (i != str.size()-1) {
						if (is_letter_digit(str[i - 1]) && is_letter_digit(str[i + 1]))
							currentWord += str[i];
						else {
							if (currentWord.size()) {
								vec.push_back(currentWord);
								currentWord.clear();
							}
							else {
								currentWord.clear();
							}
						}
					}	
				}
			}
			else {
				currentWord += str[i];
			}
		}
		else {
			if (currentWord.size()) {
				vec.push_back(currentWord);
				currentWord.clear();
			}
			else {
				currentWord.clear();
			}
		}
	}
	if (currentWord.size()) {
		vec.push_back(currentWord);
	}
	else {
		currentWord.clear();
	}
	return vec;
}

void word_filter(std::vector<std::string>& vec, int n) {
	for (int i = 0;i < vec.size() ;) {
		if (vec[i].size() < n) {
			auto it = vec.begin() + i;
			vec.erase(it);
		}
		else
			i++;
	}
}

void stop_words_filter(std::vector<std::string>& vec,const std::set<std::string>& s) {

	for (int i = 0;i < vec.size();) {
		auto it = s.find(vec[i]);
		if (it != s.end()) {
			auto it = vec.begin() + i;
			vec.erase(it);
		}
		else
			i++;
	}
}
