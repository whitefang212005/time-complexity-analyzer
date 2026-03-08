#include <bits/stdc++.h>
using namespace std;


int maxLoopDepth = 0;
int currentDepth = 0;
bool hasLogLoop = false;
bool hasRecursion = false;
string currentFunction;

bool contains(string line, string key) {
    return line.find(key) != string::npos;
}


void analyzeLoopType(string line) {
    if (contains(line, "*=2") || contains(line, "/=2") || 
        contains(line, "left=mid+1") || contains(line, "right=mid-1") ||
        contains(line, "left = mid + 1") || contains(line, "right = mid - 1") ||
        (contains(line, "mid") && (contains(line, "+1") || contains(line, "-1")))) {
        hasLogLoop = true;
    }
}



void analyzeCode(vector<string>& code) {
    for (string line : code) {
        if (contains(line, "for(") || contains(line, "for (") || 
            contains(line, "while(") || contains(line, "while (")) {
            currentDepth++;
            maxLoopDepth = max(maxLoopDepth, currentDepth);
            analyzeLoopType(line);
        }

        
        // check for mid +/- 1 updates; trim spaces to catch variants like "mid + 1"
        {
            string tmp = line;
            tmp.erase(remove(tmp.begin(), tmp.end(), ' '), tmp.end());
            if (contains(tmp, "mid+1") || contains(tmp, "mid-1") ||
                contains(tmp, "left=mid+1") || contains(tmp, "right=mid-1")) {
                hasLogLoop = true;
            }
        }

        if (contains(line, "}")) {
            currentDepth = max(0, currentDepth - 1);
            
            if (currentDepth == 0) {
                currentFunction = "";
            }
        }

       
        line.erase(remove(line.begin(), line.end(), ' '), line.end());

        
        if (contains(line, "(") && contains(line, ")") && contains(line, "{")) {
            int pos = line.find("(");
            string before = line.substr(0, pos);
            if (before.find("int") != string::npos ||
                before.find("void") != string::npos) {
                currentFunction = before.substr(before.find_last_of("*")+1);
            }
        }

        if (!currentFunction.empty() && currentFunction != "main" && currentDepth > 0) {
            if (contains(line, currentFunction + "(")) {
                hasRecursion = true;
            }
        }
    }
}


void printComplexity() {
    cout << "\n---- Analysis Result ----\n";

    if (hasRecursion) {
        cout << "Estimated Time Complexity: O(n)\n";
        return;
    }

    if (maxLoopDepth == 0) {
        
        cout << "Estimated Time Complexity: O(1)\n";
    }
    else if (hasLogLoop && maxLoopDepth == 1) {
        
        cout << "Estimated Time Complexity: O(log n)\n";
    }
    else if (hasLogLoop && maxLoopDepth > 1) {
        
        cout << "Estimated Time Complexity: O(n^" << maxLoopDepth-1 << " log n)\n";
    }
    else {
        
        cout << "Estimated Time Complexity: O(n^" << maxLoopDepth << ")\n";
    }
}





int main() 
{
    ifstream file("../temp/code.cpp");
    if (!file.is_open()) {
        cout << "Error opening file\n";
        return 0;
    }

    vector<string> code;
    string line;
    while (getline(file, line)) {
        code.push_back(line);
    }

    analyzeCode(code);
    printComplexity();

    return 0;
}