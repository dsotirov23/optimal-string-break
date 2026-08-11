#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

using namespace std;


// Function to recursively print the break points.
void printBreaks(int i, int j, const vector<vector<int>>& split, const vector<int>& P) 
{
	// If the segment's length is 1 or less, we finish processing this segment.
	if (j - i <= 1) 
	{
		return;
	}

	// Index of the break point
	int k = split[i][j];

	// If k is 0, there are no more break points in this segment.
	if (k == 0)
	{
		return;
	}
	cout << "Break at index " << P[k] << " (segment length: " << P[j] - P[i] << ")" << endl;

	// Use recursion to print break points for the left and right segments.
	printBreaks(i, k, split, P);
	printBreaks(k, j, split, P);
}

void solve() {
	// Get file name from user input.
	string filename;
	cout << "Enter the filename: ";
	cin >> filename;

	ifstream file(filename);

	// Check for erros when opening file.
	if (!file.is_open())
	{	
		cerr << "Error opening file!" << endl;
		return;
	}

	// Read all lines from the file into a vector.
	vector<string> lines;
	string line;
	while (getline(file, line))
	{
		if (!line.empty()) {
			lines.push_back(line);
		}
	}

	// CHeck if file has at least two lines, because there needs to be a line for the string and a line for the break points.
	if (lines.size() < 2) {
		cerr << "Invalid file format!" << endl;
		return;
	}

	// Last line has the break points, previous lines are the string.
	string splitline = lines.back();
	lines.pop_back();

	string fullString = "";
	for (string s : lines) {
		fullString += s;
	}
	
	int n = fullString.length();
	stringstream ss(splitline);

	// Break points are stored in the P vector.
	vector<int> P;
	P.push_back(0); // Starting point
	int temp;
	while (ss >> temp) 
	{
		P.push_back(temp);
	}
	P.push_back(n); // Ending point

	// Tables that store the minimum cost and the break points for each segment.
	int m = P.size();
	vector<vector<long long>> minCost(m, vector<long long>(m, 0));
	vector<vector<int>> split(m, vector<int>(m, 0));

	// Find the minimum cost for each segment of the string. Starts at 2 (segment of 1 has no cost) and goes through the whole string.
	for (int length = 2; length < m; ++length)
	{
		// i is the starting index of the segment, j is the ending index of the segment.
		for (int i = 0; i < m - length; ++i) 
		{
			int j = i + length;
			minCost[i][j] = 1e15; // <- 1 followed by 15 zeros. We need a very large number to represent infinity.
			
			// k is the index of the break point.
			for (int k = i + 1; k < j; ++k) 
			{
				// The current cost is the cost of breaking at k and the current segment length.
				long long currentCost = minCost[i][k] + minCost[k][j] + (P[j] - P[i]);
				// If the current cost is less than the minimum cost for this segment, we update the minimum cost and the break point.
				if (currentCost < minCost[i][j])
				{
					minCost[i][j] = currentCost;
					split[i][j] = k;
				}
			}
		}
	}
	cout << "\n===== Result =====" << endl;
	cout << "Total string length: " << n << endl;
	cout << "Minimal cost: " << minCost[0][m - 1] << endl;
	cout << "Optimal break points:" << endl;
	printBreaks(0, m - 1, split, P);
}

int main()
{
	solve();
	return 0;
}
