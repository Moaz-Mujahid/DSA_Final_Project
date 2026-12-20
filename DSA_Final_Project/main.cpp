#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <cctype>
#include <vector>
#include <set>
#include <unordered_map>
#include <map>
#include <utility>
#include <functional>

void to_lowercase(std::string &);

bool is_letter_digit(char);

std::vector<std::string> tokenizer(std::string);

void word_filter(std::vector<std::string>&, int);

void stop_words_filter(std::vector<std::string>&,const std::set<std::string>&);

void stop_words_filtering(std::vector<std::string>&, std::string);

std::unordered_map<std::string, std::string> parse_options(int, char**);

std::vector<std::string> generate_bigrams(std::vector<std::string>);

void min_count_filter(std::unordered_map<std::string, int>&, int);

std::map<int, std::vector<std::string>, std::greater<int>> group_by_count(std::unordered_map<std::string, int>);

std::vector<std::pair<std::string, int>> select_top_words(std::map<int, std::vector<std::string>, std::greater<int>>,int);

double calculate_font_size(double, double, double, double, double);

void generate_html(std::vector<std::pair<std::string, int>>, std::string);


int main(int argc,char** argv) {

	if (argc<=1) {
		std::cout << "Error: input filename is required."<<std::endl;
		return -1;
	}
	//reading file
	std::ifstream file(argv[1], std::ios::binary);
	if (!file) {
		std::cout << "Error: couldn't open the file."<<std::endl;
		return -1;
	}


	else {

		//new: reading everything in the file in one string 
		std::string text;
		std::ostringstream buffer;
		buffer << file.rdbuf();
		text = buffer.str();

		if (!text.size()) {
			std::cout << "Error: the file is empty."<<std::endl;
			return -1;
		}

		//converting into lowercase
		std::cout << text << std::endl;
		to_lowercase(text);


		//tokenizing
		std::vector<std::string> vec;
		vec = tokenizer(text);


		std::unordered_map<std::string, std::string> m = parse_options(argc, argv);

		//generate_bigrams function call
		auto it = m.find("--ngrams");
		if (it->second == "2") {
			vec = generate_bigrams(vec);
		}

		//word_filter function call
		auto it1 = m.find("--min-len");
		if (it->second == "3") {
			std::cout << "Warning: No custom --min-lenc provided, the dufault value (3) will be used."<<std::endl;
		}
		int num = std::stoi(it1->second);
		word_filter(vec, num);


		//stop_words_filtering function call
		auto it2 = m.find("--stopwords");
		if (it1->second == "swf.txt") {
			std::cout << "Warning: No custom stopwords file provided, the dufault file will be used." << std::endl;
		}
		stop_words_filtering(vec, it2->second);

		//displaying the vector
		for (auto i : vec) {
			std::cout << i << " ";
		}
		std::cout << std::endl;


		//displaying every word and its frequency
		std::unordered_map<std::string, int> un_map;
		for (int i = 0;i < vec.size();i++) {
			un_map[vec[i]] = un_map[vec[i]] + 1;
		}
		for (auto i : un_map) {

			std::cout << i.second << " : " << i.first<<std::endl;
		}

		min_count_filter(un_map,2);
		std::map<int, std::vector<std::string>, std::greater<int>> map = group_by_count(un_map);
		std::vector<std::pair<std::string, int>> v = select_top_words(map,100);
		generate_html(v, "cloud.html");
		return 0;
	}

 }

void to_lowercase(std::string& s) {
	for (auto &ch : s) {
		ch=static_cast<char>(std::tolower(static_cast<unsigned char>(ch))); //static casting to avoid error
	}
}

bool is_letter_digit(char c) {
	if (std::isalnum(static_cast<unsigned char>(c))) //we are simply using isalnum which returns true if its char and number 
		return true;

	return false;
}

std::vector<std::string> tokenizer(std::string str) {
	std::vector<std::string> vec;
	std::string currentWord;
	for (int i = 0; i < str.size(); i++ ) {
		if (is_letter_digit(str[i]) || str[i] == '\'' || str[i] == '-') { //our is_letter_digit function does not handle ' and - so we handle it here
			if (str[i] == '\'' || str[i] == '-') {
				if (i!=0) { //checking if its first for exmaple " 'hello " we don't want it included 
					if (i != str.size()-1) { //becasuse we are going to check i + 1 we must check i that it isn't the last char
						if (is_letter_digit(str[i - 1]) && is_letter_digit(str[i + 1])) //final check before adding it, valid exmaple " don't "
							currentWord += str[i];
						else {
							if (currentWord.size()) {
								vec.push_back(currentWord);//pushing it then clearing currentWord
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
				currentWord += str[i]; // if its isn't ' or - add it to currentWord
			}
		}
		else {
			if (currentWord.size()) { // to avoid adding spaces in the vector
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
		if (vec[i].size() < n) { //checking one by one and deleting if its shorter then n
			auto it = vec.begin() + i;
			vec.erase(it);
		}
		else
			i++;
	}
}

void stop_words_filter(std::vector<std::string>& vec,const std::set<std::string>& s) {

	for (int i = 0;i < vec.size();) { //here happens the actual deleting 
		auto it = s.find(vec[i]);
		if (it != s.end()) {
			auto it = vec.begin() + i;
			vec.erase(it);
		}
		else
			i++;
	}
}


void stop_words_filtering(std::vector<std::string>& vec, std::string str) {
	std::set<std::string> s;
	std::string t;
	std::ifstream swf(str); // receving the file and handling everything related to it

	if (!swf) {
		std::cout << "Error: couldn't open the file. Stop words filtering will be skipped"<<std::endl;
		return ;
	}


	std::ostringstream buff;
	buff << swf.rdbuf();
	t = buff.str();

	if (!t.size()) {
		std::cout << "Error: the stop_words file is empty, stop words proccess will be skipped."<<std::endl;
		return;
	}
	to_lowercase(t);

	std::vector<std::string> temp = tokenizer(t);

	for (int i = 0;i < temp.size();i++) {
		s.insert(temp[i]);
	}

	stop_words_filter(vec, s); //stop_words_filter function call


}


std::unordered_map<std::string, std::string> parse_options(int argc, char** argv) {
	//unordered map because of insertion and finding time complexity is on average 1
	std::unordered_map<std::string, std::string> cmd_list{ { "--min-len","3" } ,{ "--stopwords","swf.txt" },{ "--max-words","100" } ,{ "--min-count","2" },{ "--backend","umap" },{ "--ngrams","1" } };
	for (int i = 2;i < argc;i++) {
		if (argc > i+1) {
			auto it = cmd_list.find(argv[i]);
			if (it != cmd_list.end()) {
				if (argv[i + 1][0] != '-') {
					it->second = argv[i + 1];
					i++;
				}
				else {
					std::cout << "Warning: No custom " << it->first << " provided, the dufault value " << it->second << "will be used. ";
				}
			}
		}

	}
	return cmd_list;
}


std::vector<std::string> generate_bigrams(std::vector<std::string> vec) {
	std::vector<std::string> v;
	for (int i = 0;i < vec.size();i++) {
		if(i+1 != vec.size())
		v.push_back(vec[i] + ' ' + vec[i + 1]); // just adding two strings into one sperated by space
	}
	return v;
}


void min_count_filter(std::unordered_map<std::string, int>& m , int count) {
	auto it = m.begin();
	while (it != m.end()) {
		if (it->second < count) {
			it = m.erase(it);
		}
		else {
			it++;
		}
	}
}


std::map<int, std::vector<std::string>, std::greater<int>> group_by_count(std::unordered_map<std::string, int> m) {
	std::map<int, std::vector<std::string>, std::greater<int>> map;
	auto it = m.begin();
	while (it != m.end()) {
		map[it->second].push_back(it->first);
		it++;
	}
	return map;
}


std::vector<std::pair<std::string, int>> select_top_words(std::map<int, std::vector<std::string>, std::greater<int>> m, int num) {
	std::vector<std::pair<std::string, int>> vec;
	auto it = m.begin();
	if (num == 0 || num < 0)
		return vec;
	while (it != m.end()) {
		auto it1 = it->second.begin();
		while (it1 != it->second.end()) {
			std::pair<std::string, int> p;
			p.first = *it1;
			p.second = it->first;
			vec.push_back(p);
			if (vec.size() == num) {
				return vec;
			}
			it1++;
		}
		it++;
	}
	return vec;
}

double calculate_font_size(double curr_fre, double min_fre, double max_fre, double min_font, double max_font) {
	double result;
	if (min_fre == max_fre) {
		return (min_font + max_font) / 2.0;
	}
	result = min_font + ((curr_fre - min_fre) / (max_fre - min_fre)) * (max_font - min_font);
	return result;

}

void generate_html(std::vector<std::pair<std::string, int>>vec, std::string str) {
	if (vec.empty())
		return;
	std::ofstream file(str);
	int min_fre, max_fre;
	min_fre = vec.back().second;
	max_fre = vec.front().second;
	file << "<!DOCTYPE html>" << std::endl
		<< "<html>" << std::endl
		<< "<head>" << std::endl
		<< "</head>" << std::endl
		<< "<body>" << std::endl;
		for (auto i : vec) {
			double d = calculate_font_size(i.second, min_fre, max_fre, 12, 80);
			file << "<span style=\"font-size:" << d << "px;\">";

			file << i.first;
			file << "</span>" <<std::endl;

		}
		
	file <<"</body>" << std::endl
		<<"</html>" << std::endl;
}
