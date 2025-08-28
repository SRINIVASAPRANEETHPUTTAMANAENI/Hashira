#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <cmath>

using namespace std;

// Convert character to numeric value
int charToValue(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'z') return c - 'a' + 10;
    if (c >= 'A' && c <= 'Z') return c - 'A' + 10;
    return 0;
}

// Convert string from any base to decimal
long long baseToDecimal(const string& numStr, int base) {
    long long result = 0;
    long long power = 1;
    
    for (int i = numStr.size() - 1; i >= 0; i--) {
        int digit = charToValue(numStr[i]);
        result += digit * power;
        power *= base;
    }
    return result;
}

// Remove unwanted characters from string
string cleanString(string str) {
    str.erase(remove(str.begin(), str.end(), '\"'), str.end());
    str.erase(remove(str.begin(), str.end(), ','), str.end());
    str.erase(remove(str.begin(), str.end(), ' '), str.end());
    str.erase(remove(str.begin(), str.end(), '\t'), str.end());
    return str;
}

// Parse JSON file and extract data
void parseJSONFile(const string& filename, int& n, int& k, map<int, pair<int, string>>& points) {
    ifstream file(filename);
    string line;
    
    while (getline(file, line)) {
        string cleanLine = cleanString(line);
        
        // Extract n value
        if (cleanLine.find("n:") != string::npos) {
            size_t pos = cleanLine.find(":");
            n = stoi(cleanLine.substr(pos + 1));
        }
        // Extract k value
        else if (cleanLine.find("k:") != string::npos) {
            size_t pos = cleanLine.find(":");
            k = stoi(cleanLine.substr(pos + 1));
        }
        // Extract point data (like "1":, "2":, etc.)
        else if (cleanLine.find(":") != string::npos && cleanLine.find("{") == string::npos) {
            size_t colonPos = cleanLine.find(":");
            string keyStr = cleanLine.substr(0, colonPos);
            
            if (!keyStr.empty() && keyStr != "keys") {
                int x = stoi(keyStr);
                
                // Read next lines for base and value
                string baseLine, valueLine;
                if (getline(file, baseLine) && getline(file, valueLine)) {
                    string cleanBase = cleanString(baseLine);
                    string cleanValue = cleanString(valueLine);
                    
                    if (cleanBase.find("base:") != string::npos && cleanValue.find("value:") != string::npos) {
                        int base = stoi(cleanBase.substr(5)); // Skip "base:"
                        string value = cleanValue.substr(6);  // Skip "value:"
                        points[x] = {base, value};
                    }
                }
            }
        }
    }
}

// Lagrange interpolation to find constant term c = f(0)
long long lagrangeInterpolation(const vector<long long>& x, const vector<long long>& y) {
    int n = x.size();
    long long result = 0;
    
    for (int i = 0; i < n; i++) {
        long long term = y[i];
        for (int j = 0; j < n; j++) {
            if (j != i) {
                term = term * (0 - x[j]) / (x[i] - x[j]);
            }
        }
        result += term;
    }
    return result;
}

int main() {
    cout << "Polynomial Solver - Finding Constant Term c" << endl;
    cout << "===========================================" << endl;
    
    try {
        int n, k;
        map<int, pair<int, string>> encodedPoints;
        
        // Read and parse the JSON file
        parseJSONFile("test_case.json", n, k, encodedPoints);
        
        cout << "n = " << n << ", k = " << k << endl;
        cout << "Polynomial degree: " << (k - 1) << endl << endl;
        
        // Decode all points
        vector<pair<long long, long long>> points;
        for (const auto& item : encodedPoints) {
            int x = item.first;
            int base = item.second.first;
            string encodedValue = item.second.second;
            
            long long y = baseToDecimal(encodedValue, base);
            points.push_back({x, y});
            
            cout << "Point: x = " << x << ", base = " << base 
                 << ", encoded = '" << encodedValue << "', decoded = " << y << endl;
        }
        
        // Sort by x-value and take first k points
        sort(points.begin(), points.end());
        
        if (points.size() < k) {
            cerr << "Error: Need " << k << " points but only " << points.size() << " available!" << endl;
            return 1;
        }
        
        vector<long long> x_vals, y_vals;
        for (int i = 0; i < k; i++) {
            x_vals.push_back(points[i].first);
            y_vals.push_back(points[i].second);
        }
        
        cout << "\nUsing " << k << " points for interpolation:" << endl;
        for (int i = 0; i < k; i++) {
            cout << "f(" << x_vals[i] << ") = " << y_vals[i] << endl;
        }
        
        // Calculate constant term
        long long c = lagrangeInterpolation(x_vals, y_vals);
        
        cout << "\n===========================================" << endl;
        cout << "SECRET CONSTANT TERM c = " << c << endl;
        cout << "===========================================" << endl;
        
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}