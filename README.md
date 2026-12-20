# Word Cloud Generator

Data Structures Term Project - CS-211

Student: Moaz Mujahid

## Description

This C++ program reads a text file, counts the words and generates an HTML word cloud. Words with higher frequencies are displayed in a larger font.

## Features

- Reads local text files.
- Converts text to lowercase and extracts words.
- Filters short words and stop words.
- Counts words with an unordered map.
- Filters words by minimum frequency and selects the most frequent words.
- Calculates font sizes and creates an HTML file.

## How to run

A C++ compiler such as g++ is required. From the repository root, open Command Prompt and run:

```cmd
cd DSA_Final_Project
g++ main.cpp -o program.exe
program.exe sample.txt
start cloud.html
```

The default stop-word file is swf.txt. Keep it in the same folder as the program.

## Examples

```cmd
program.exe sample.txt --min-len 4
program.exe sample.txt --stopwords swf.txt
```

The current version uses a default minimum count of 2, a maximum of 100 words, and linear font scaling from 12 to 80 pixels.

## Files

- main.cpp: C++ source code
- sample.txt: Example input
- swf.txt: Stop-word list
- cloud.html: Example output

## Limitations

The basic local-file HTML version works. Full bigram filtering, configurable count and top-word limits, alternate map backend, URL input, HTML stripping, SVG output, benchmarks, and other advanced options are not complete.

ChatGPT was used for learning, debugging guidance and documentation assistance.
