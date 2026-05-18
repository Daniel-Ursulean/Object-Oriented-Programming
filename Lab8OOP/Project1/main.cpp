#include <iostream>
#include <string>
#include <map>
#include <fstream>
#include <queue>

struct comparator
{
	bool operator() (std::pair<std::string, int> a, std::pair<std::string, int> b){
		if (a.second != b.second) 
			return a.second < b.second;
		return a.first > b.first;
	}
};

void toLower(std::string& word)
{
	int n = word.size();
	for (int i = 0; i < n; i++)
		word[i] = tolower(word[i]);
	return;
}

int main()
{
	std::ifstream fin("phrase.txt");
	std::string s;
	const std::string separators = "., ?!";
	std::getline(fin,s);

	std::map<std::string,int> count;

	int n = s.size(), i = 0, start, end;
	start = -1;
	for (i; i < n; i++)
	{
		if (start == -1 && separators.find(s[i]) == std::string::npos)
			start = i;
		else if (start != -1 && separators.find(s[i]) != std::string::npos)
		{
			end = i;
			std::string word = s.substr(start, end - start);
			toLower(word);	
			count[word]++;
			start = -1;
		}
	}
	if (start != -1)
	{
		std::string word = s.substr(start, n - start);
		toLower(word);
		count[word]++;
	}

	std::priority_queue< std::pair<std::string,int>, std::vector<std::pair<std::string, int>>, comparator> pq;
	std::map<std::string,int>::iterator it = count.begin();
	for (it; it != count.end(); it++)
		pq.push(*it);

	while (!pq.empty()) 
	{
		std::cout << pq.top().first << " => " << pq.top().second << std::endl;
		pq.pop();
	}
	return 0;
}