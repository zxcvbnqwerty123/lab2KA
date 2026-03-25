#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <algorithm>
#include <random>
struct Result {
    int index;
    long long comparisons;
};
Result LinearSearch(const std::string& s, const std::string& x);
int linearSearch(const std::string& s, const std::string& x);
int BoyerMoore(const std::string& text, const std::string& pattern);
Result BoyerM(const std::string& s, const std::string& x);
Result KnutMorrisPratt(const std::string& text, const std::string& key);
int KMP(const std::string& s, const std::string& x);
int RabeenKarp(const std::string& text, const std::string& key);
Result RabinKarp(const std::string& text, const std::string& key);
std::pair<std::string, std::string> readData(std::string filename);
void Task1();
void Task2();