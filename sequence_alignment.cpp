#include <iostream>
#include <vector>
using namespace std;

// Function for Testing
void printMatrix(vector<vector<int>> matrix, string dna1, string dna2) {
    int row = dna1.size() + 1;
    int col = dna2.size() + 1;
    // print out results
    // header for dna2 (cols)
    cout << "   ";
    for (int x = 0; x < dna2.size(); x++) {
        cout << dna2[x];
        if (x != dna2.size() - 1) cout << " ";
        else cout << endl;
    }

    // matrix + header for dna1 (rows)
    for (int i = 0; i < row; i++) {
        if (i == 0) cout << "  " << "[";
        else cout << dna1[i-1] << " [";
        for (int j = 0; j < col; j++) {
            cout << matrix[i][j];
            if (j != col - 1) cout << " ";
            else {
                cout << "] " << endl;
            }
        }
    }
}


//////////////////// Print Functions ////////////////////

void printOutput(vector<vector<int>> alignmentMatrix, string dna1, string dna2) {
    cout << "Alignment Score: " << alignmentMatrix[alignmentMatrix.size()-1][alignmentMatrix[0].size()-1] << endl;
    cout << "Alignment 1: " << dna1 << endl;
    cout << "Alignment 2: " << dna2 << endl;
}

void printInputPrompt(vector<string> responses, int index) {
    if (index >= responses.size() || index < 0) {
        cout << "Invalid index." << endl;
    }
    else {
        cout << responses[index] << endl;
    }
}


//////////////////// Helper Functions ////////////////////

string vectorToString(vector<string> input) {
    string res = "";
    for (int i = 1; i < input.size(); i++) {
        res += input[i];
    }
    return res;
}

int letterToIndex(string dna, int index){
    int result = 0;
    // validate before accessing
    if (index >= dna.length() || index < 0) {
        return -2;
    }
    else {
        switch(dna[index]) {
            case 'A':
                result = 0;
                break;
            case 'T':
                result = 1;
                break;
            case 'G':
                result = 2;
                break;
            case 'C':
                result = 3;
                break;
            default:
                result = -1;
        }
    }
    return result;
}

bool verifyCharacter(string dna, int index) {
    if (letterToIndex(dna, index) < 0)
        return false;
    else return true;
}

string formatDnaString(string dna) {
    string formattedString = "";
    for (int i = 0; i < dna.length(); i++) {
        formattedString += toupper(dna[i]);
        if (!verifyCharacter(formattedString, i)) return "INVALID";
    }
    return formattedString;
}

string getInput() {
    string dna = "";
    string line = "";
    vector<string> inputVector;

    while(getline(cin, line)){
        if (line.empty()) break;
        inputVector.push_back(line);
    }

    dna = formatDnaString(vectorToString(inputVector));
    return dna;
}


//////////////////// Algorithm Implementation ////////////////////

void initialRowAndCol (vector<vector<int>> &matrix, string dna1, string dna2, int gapPenalty) {
    matrix[0][0] = 0;
    // fill out first row with gap penalties
    for (int col = 1; col <= dna2.size(); col++) {
        matrix[0][col] = col*gapPenalty;
    }
    // fill out first col with gap penalties
    for (int row = 1; row <= dna1.size(); row++) {
        matrix[row][0] = row*gapPenalty;
    }
}

void initialRowAndColDirections (vector<vector<int>> &matrix, string dna1, string dna2) {
    // first row already filled with 0's (left)
    // fill out first col with up (2)
    for (int row = 1; row <= dna1.size(); row++) {
        matrix[row][0] = 2;
    }
}

void findAlignmentMatrix (vector<vector<int>> &matrix, vector<vector<int>> &directionMatrix, string dna1, string dna2, int gapPenalty, const int substitutionMatrix[][4]) {
    
    // fill in initial row and column
    initialRowAndCol(matrix, dna1, dna2, gapPenalty);
    initialRowAndColDirections(directionMatrix, dna1, dna2);

    int diagonalScore = 0;
    int leftScore = 0; 
    int upScore = 0;
    int bestScore = 0;

    for (int row = 1; row < matrix.size(); row++) {
        for (int col = 1; col < matrix[row].size(); col++) {
            // check diagonal + alignment 
            diagonalScore = matrix[row-1][col-1] + substitutionMatrix[letterToIndex(dna1, row-1)][letterToIndex(dna2, col-1)];
            // check left + gap penalty
            leftScore = matrix[row][col-1] + gapPenalty;
            // check up + gap penalty
            upScore = matrix[row-1][col] + gapPenalty;
            // find best option, record direction & number
            bestScore = max(diagonalScore, max(leftScore, upScore));
            
            if (bestScore == leftScore) directionMatrix[row][col] = 0;
            else if (bestScore == diagonalScore) directionMatrix[row][col] = 1;
            else if (bestScore == upScore) directionMatrix[row][col] = 2;

            matrix[row][col] = bestScore;
        }
    }
}

vector<string> findAlignment (vector<vector<int>> &matrix, vector<vector<int>> &directionMatrix, string dna1, string dna2) {
    int row = matrix.size() - 1;
    int col = matrix[0].size() - 1;
    int counter = 0;
    int insertIndex = 0;

    // Vertical arrows will align a gap ("-") to the letter of the row (the "side" sequence)
    // Horizontal arrows will align a gap to the letter of the column (the "top" sequence).
    while (row != 0 || col != 0) {
        switch (directionMatrix[row][col]) {
            // left direction
            case 0:
                insertIndex = dna1.size() - counter;
                if (insertIndex < 0) insertIndex = 0;
                dna1.insert(dna1.size()-counter, 1, '-');
                col--;
                break;
            // diagonal
            case 1:
                col--;
                row--;
                break;
            // up
            case 2:
                insertIndex = dna2.size() - counter;
                if (insertIndex < 0) insertIndex = 0;
                dna2.insert(dna2.size()-counter, 1, '-');
                row--;
                break;
            default:
                break;
        }
        counter++;
    }
    vector<string> res;
    res.push_back(dna1);
    res.push_back(dna2);
    return res;
}


//////////////////// Main Functions ////////////////////

vector<string> userInterface(vector<string> responses) {
    vector<string> res;
    string dna1 = "";
    string dna2 = "";

    while (true) {
        printInputPrompt(responses, 0);
        dna1 = getInput();
        if (dna1 == "INVALID" || dna1 == "") {
            cout << "Invalid input. Try again." << endl;
            dna1 = "";
            continue;
        }
        break;
    }
    res.push_back(dna1);

    while (true) {
        printInputPrompt(responses, 1);
        dna2 = getInput();
        if (dna2 == "INVALID" || dna2 == "") {
            cout << "Invalid input. Try again." << endl;
            dna2 = "";
            continue;
        }
        break;
    }
    res.push_back(dna2);

    return res;
}

int main()
{
    // User Input
    vector<string> responses;
    responses.push_back("Input first DNA sequence in FASTA format, enter empty line when finished: ");
    responses.push_back("Input second DNA sequence in FASTA format, enter empty line when finished: ");

    vector<string> inputVector = userInterface(responses);

    // Needleman Wunsch Algorithm
    string dna1 = inputVector[0];
    string dna2 = inputVector[1];
    const int gapPenalty = -2;
    const int row = dna1.size() + 1;
    const int col = dna2.size() + 1;
    const int substitutionMatrix[4][4] = {
        {1, -1, -1, -1},
        {-1, 1, -1, -1},
        {-1, -1, 1, -1},
        {-1, -1, -1, 1}
    };

    vector<vector<int>> alignmentMatrix(row, vector<int>(col));
    vector<vector<int>> directionMatrix(row, vector<int>(col));
    findAlignmentMatrix(alignmentMatrix, directionMatrix, dna1, dna2, gapPenalty, substitutionMatrix);

    // Output
    vector<string> alignments = findAlignment(alignmentMatrix, directionMatrix, dna1, dna2);
    // printMatrix(alignmentMatrix, dna1, dna2);
    // printMatrix(directionMatrix, dna1, dna2);
    printOutput(alignmentMatrix, alignments[0], alignments[1]);
    
   return 0;
}