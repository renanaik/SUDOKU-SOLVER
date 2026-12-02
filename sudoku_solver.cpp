#include <arpa/inet.h>
#include <cctype>
#include <cerrno>
#include <cstring>
#include <iostream>
#include <netinet/in.h>
#include <sstream>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <vector>

using namespace std;

const int SIZE = 9;
const int SERVER_PORT = 8081;

// Small constraint-checking helpers
bool isInRow(int board[SIZE][SIZE], int row, int num) {
    for (int col = 0; col < SIZE; col++) {
        if (board[row][col] == num) {
            return true;
        }
    }
    return false;
}

bool isInCol(int board[SIZE][SIZE], int col, int num) {
    for (int row = 0; row < SIZE; row++) {
        if (board[row][col] == num) {
            return true;
        }
    }
    return false;
}

bool isInSubGrid(int board[SIZE][SIZE], int startRow, int startCol, int num) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[startRow + i][startCol + j] == num) {
                return true;
            }
        }
    }
    return false;
}

// Check if 'num' can be safely placed at board[row][col]
bool isSafe(int board[SIZE][SIZE], int row, int col, int num) {
    int startRow = row - (row % 3);
    int startCol = col - (col % 3);

    return !isInRow(board, row, num) &&
           !isInCol(board, col, num) &&
           !isInSubGrid(board, startRow, startCol, num);
}

// Validate the initial 9x9 board for out-of-range values and row/col/subgrid duplicates
bool isValidInitialBoard(int board[SIZE][SIZE], string &errorMessage, int &errorRow, int &errorCol) {
    errorRow = -1;
    errorCol = -1;

    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            int num = board[row][col];
            if (num < 0 || num > 9) {
                errorRow = row;
                errorCol = col;
                errorMessage = "Invalid value at row " + to_string(row + 1) +
                               ", column " + to_string(col + 1) +
                               ". Allowed values are 0 to 9 (0 for empty).";
                return false;
            }

            if (num != 0) {
                // Temporarily clear the cell to check against all other cells
                board[row][col] = 0;

                if (isInRow(board, row, num)) {
                    board[row][col] = num;
                    errorRow = row;
                    errorCol = col;
                    errorMessage = "Invalid puzzle: duplicate number " + to_string(num) +
                                   " in row " + to_string(row + 1) + ".";
                    return false;
                }

                if (isInCol(board, col, num)) {
                    board[row][col] = num;
                    errorRow = row;
                    errorCol = col;
                    errorMessage = "Invalid puzzle: duplicate number " + to_string(num) +
                                   " in column " + to_string(col + 1) + ".";
                    return false;
                }

                int startRow = row - (row % 3);
                int startCol = col - (col % 3);
                if (isInSubGrid(board, startRow, startCol, num)) {
                    board[row][col] = num;
                    errorRow = row;
                    errorCol = col;
                    errorMessage = "Invalid puzzle: duplicate number " + to_string(num) +
                                   " in 3x3 subgrid containing row " + to_string(row + 1) +
                                   ", column " + to_string(col + 1) + ".";
                    return false;
                }

                board[row][col] = num;
            }
        }
    }

    return true;
}

// Core recursive backtracking Sudoku solver
bool solveSudoku(int board[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (board[row][col] == 0) {
                for (int num = 1; num <= 9; num++) {
                    if (isSafe(board, row, col, num)) {
                        board[row][col] = num;

                        if (solveSudoku(board)) {
                            return true;
                        }

                        // Backtrack
                        board[row][col] = 0;
                    }
                }
                return false;
            }
        }
    }
    return true; // All cells filled
}

// Print the 9x9 Sudoku board neatly
void printBoard(int board[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        if (row > 0 && row % 3 == 0) {
            cout << "---------------------\n";
        }
        for (int col = 0; col < SIZE; col++) {
            if (col > 0 && col % 3 == 0) {
                cout << "| ";
            }
            if (board[row][col] == 0) {
                cout << ". ";
            } else {
                cout << board[row][col] << " ";
            }
        }
        cout << "\n";
    }
}

string trim(const string &value) {
    size_t start = value.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = value.find_last_not_of(" \t\r\n");
    return value.substr(start, end - start + 1);
}

// Read a custom 9x9 puzzle from console input (0 represents an empty cell)
bool readBoardFromConsole(int board[SIZE][SIZE]) {
    cout << "\nEnter your 9x9 Sudoku puzzle row by row.\n";
    cout << "Use 9 numbers (0-9) separated by spaces on each row (0 = empty cell).\n\n";

    for (int row = 0; row < SIZE; row++) {
        while (true) {
            cout << "Row " << (row + 1) << ": ";
            string line;
            if (!getline(cin, line)) {
                return false;
            }

            istringstream iss(line);
            vector<string> tokens;
            string token;
            while (iss >> token) {
                tokens.push_back(token);
            }

            if (tokens.size() != SIZE) {
                cout << "Please enter exactly 9 numbers for Row " << (row + 1) << ".\n";
                continue;
            }

            bool rowValid = true;
            int parsedRow[SIZE];
            for (int col = 0; col < SIZE; col++) {
                const string &t = tokens[col];
                bool isDigitsOnly = true;
                for (char ch : t) {
                    if (!isdigit(static_cast<unsigned char>(ch))) {
                        isDigitsOnly = false;
                        break;
                    }
                }

                if (!isDigitsOnly) {
                    cout << "Invalid entry '" << t << "'. Enter integers between 0 and 9 only.\n";
                    rowValid = false;
                    break;
                }

                try {
                    int val = stoi(t);
                    if (val < 0 || val > 9) {
                        cout << "Value " << val << " is out of range. Enter numbers between 0 and 9.\n";
                        rowValid = false;
                        break;
                    }
                    parsedRow[col] = val;
                } catch (...) {
                    cout << "Invalid number '" << t << "'. Enter numbers between 0 and 9.\n";
                    rowValid = false;
                    break;
                }
            }

            if (rowValid) {
                for (int col = 0; col < SIZE; col++) {
                    board[row][col] = parsedRow[col];
                }
                break;
            }
        }
    }

    return true;
}

void loadSampleBoard(int board[SIZE][SIZE]) {
    int sample[SIZE][SIZE] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            board[r][c] = sample[r][c];
        }
    }
}

void runConsoleMode() {
    cout << "=====================================\n";
    cout << "         C++ Sudoku Solver           \n";
    cout << "=====================================\n";

    while (true) {
        cout << "\n1. Enter a custom 9x9 Sudoku puzzle\n";
        cout << "2. Solve built-in sample puzzle\n";
        cout << "3. Exit\n";
        cout << "Choose an option (1-3): ";

        string choiceLine;
        if (!getline(cin, choiceLine)) {
            break;
        }
        choiceLine = trim(choiceLine);

        int board[SIZE][SIZE];
        if (choiceLine == "1") {
            if (!readBoardFromConsole(board)) {
                break;
            }
        } else if (choiceLine == "2") {
            loadSampleBoard(board);
        } else if (choiceLine == "3") {
            cout << "Goodbye!\n";
            break;
        } else {
            cout << "Invalid choice. Please enter 1, 2, or 3.\n";
            continue;
        }

        cout << "\n--- Initial Sudoku Puzzle ---\n";
        printBoard(board);

        string errorMessage;
        int errorRow = -1;
        int errorCol = -1;
        if (!isValidInitialBoard(board, errorMessage, errorRow, errorCol)) {
            cout << "\n[Error] " << errorMessage << "\n";
            continue;
        }

        if (solveSudoku(board)) {
            cout << "\n--- Solved Sudoku ---\n";
            printBoard(board);
        } else {
            cout << "\nNo solution exists for this puzzle!\n";
        }
    }
}

// --- Lightweight HTTP Server Mode for the HTML/JS Frontend ---

string toLowerCopy(const string &value) {
    string result = value;
    for (char &ch : result) {
        ch = static_cast<char>(tolower(static_cast<unsigned char>(ch)));
    }
    return result;
}

string escapeJson(const string &value) {
    string escaped;
    for (char ch : value) {
        if (ch == '"') escaped += "\\\"";
        else if (ch == '\\') escaped += "\\\\";
        else escaped.push_back(ch);
    }
    return escaped;
}

string boardToJson(int board[SIZE][SIZE]) {
    ostringstream oss;
    oss << "[";
    for (int r = 0; r < SIZE; r++) {
        if (r > 0) oss << ",";
        oss << "[";
        for (int c = 0; c < SIZE; c++) {
            if (c > 0) oss << ",";
            oss << board[r][c];
        }
        oss << "]";
    }
    oss << "]";
    return oss.str();
}

// Parse JSON body containing {"board": [[...], ...]} into a 9x9 array
bool parseBoardFromJson(const string &body, int board[SIZE][SIZE], string &errorMessage) {
    size_t boardKey = body.find("\"board\"");
    if (boardKey == string::npos) {
        errorMessage = "Missing 'board' field in request.";
        return false;
    }

    size_t arrayStart = body.find('[', boardKey);
    if (arrayStart == string::npos) {
        errorMessage = "Invalid 'board' format in request.";
        return false;
    }

    vector<int> values;
    size_t pos = arrayStart;
    while (pos < body.size()) {
        char ch = body[pos];
        if (ch == '-' || isdigit(static_cast<unsigned char>(ch))) {
            size_t endPos = pos + 1;
            while (endPos < body.size() && isdigit(static_cast<unsigned char>(body[endPos]))) {
                endPos++;
            }
            try {
                values.push_back(stoi(body.substr(pos, endPos - pos)));
            } catch (...) {
                errorMessage = "Invalid integer in puzzle grid.";
                return false;
            }
            pos = endPos;
        } else {
            pos++;
        }
    }

    if (values.size() != SIZE * SIZE) {
        errorMessage = "Invalid grid size. Expected 81 numbers (9x9).";
        return false;
    }

    int idx = 0;
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            board[r][c] = values[idx++];
        }
    }
    return true;
}

string buildHttpResponse(int statusCode, const string &statusText, const string &body) {
    ostringstream response;
    response << "HTTP/1.1 " << statusCode << " " << statusText << "\r\n";
    response << "Content-Type: application/json\r\n";
    response << "Content-Length: " << body.size() << "\r\n";
    response << "Access-Control-Allow-Origin: *\r\n";
    response << "Access-Control-Allow-Methods: GET, POST, OPTIONS\r\n";
    response << "Access-Control-Allow-Headers: Content-Type\r\n";
    response << "Connection: close\r\n\r\n";
    response << body;
    return response.str();
}

int extractContentLength(const string &headerSection) {
    istringstream stream(headerSection);
    string line;
    while (getline(stream, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        size_t colon = line.find(':');
        if (colon != string::npos && toLowerCopy(trim(line.substr(0, colon))) == "content-length") {
            try {
                return stoi(trim(line.substr(colon + 1)));
            } catch (...) {
                return 0;
            }
        }
    }
    return 0;
}

string handleHttpRequest(const string &rawRequest) {
    size_t headerEnd = rawRequest.find("\r\n\r\n");
    string headerSection = rawRequest.substr(0, headerEnd == string::npos ? rawRequest.size() : headerEnd);
    string body = (headerEnd == string::npos) ? "" : rawRequest.substr(headerEnd + 4);

    istringstream headerStream(headerSection);
    string requestLine;
    getline(headerStream, requestLine);
    istringstream reqLineStream(requestLine);
    string method;
    string path;
    reqLineStream >> method >> path;

    cout << "Received request: " << method << " " << path << endl;

    if (method == "OPTIONS") {
        return buildHttpResponse(200, "OK", "{\"success\":true,\"message\":\"Preflight OK\"}");
    }

    if (method == "GET") {
        return buildHttpResponse(200, "OK", "{\"success\":true,\"message\":\"Sudoku C++ backend is running.\"}");
    }

    if (method != "POST" || path != "/solve") {
        return buildHttpResponse(404, "Not Found", "{\"success\":false,\"message\":\"Endpoint not found.\"}");
    }

    int board[SIZE][SIZE];
    string errorMessage;
    if (!parseBoardFromJson(body, board, errorMessage)) {
        return buildHttpResponse(400, "Bad Request",
                                 "{\"success\":false,\"message\":\"" + escapeJson(errorMessage) + "\"}");
    }

    int errorRow = -1;
    int errorCol = -1;
    if (!isValidInitialBoard(board, errorMessage, errorRow, errorCol)) {
        ostringstream errJson;
        errJson << "{\"success\":false,\"message\":\"" << escapeJson(errorMessage)
                << "\",\"errorRow\":" << errorRow << ",\"errorCol\":" << errorCol << "}";
        return buildHttpResponse(400, "Bad Request", errJson.str());
    }

    if (solveSudoku(board)) {
        ostringstream okJson;
        okJson << "{\"success\":true,\"message\":\"Puzzle Solved Successfully!\",\"board\":"
               << boardToJson(board) << "}";
        return buildHttpResponse(200, "OK", okJson.str());
    }

    return buildHttpResponse(200, "OK",
                             "{\"success\":false,\"message\":\"No solution exists for this puzzle.\"}");
}

void runServerMode() {
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        cerr << "Failed to create socket: " << strerror(errno) << endl;
        return;
    }

    int reuse = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(SERVER_PORT);

    if (::bind(serverSocket, reinterpret_cast<sockaddr *>(&address), static_cast<socklen_t>(sizeof(address))) < 0) {
        cerr << "Failed to bind server to port " << SERVER_PORT << ": " << strerror(errno) << endl;
        close(serverSocket);
        return;
    }

    if (listen(serverSocket, 10) < 0) {
        cerr << "Failed to listen on port " << SERVER_PORT << ": " << strerror(errno) << endl;
        close(serverSocket);
        return;
    }

    cout << "Sudoku C++ backend listening at http://127.0.0.1:" << SERVER_PORT << endl;
    cout << "Open index.html in your browser and click 'Solve Puzzle'." << endl;

    while (true) {
        int clientSocket = accept(serverSocket, nullptr, nullptr);
        if (clientSocket < 0) {
            continue;
        }

        string requestBuffer;
        while (true) {
            char buffer[4096];
            ssize_t bytesRead = recv(clientSocket, buffer, sizeof(buffer), 0);
            if (bytesRead <= 0) {
                break;
            }
            requestBuffer.append(buffer, bytesRead);

            size_t headerEnd = requestBuffer.find("\r\n\r\n");
            if (headerEnd == string::npos) {
                continue;
            }

            int contentLength = extractContentLength(requestBuffer.substr(0, headerEnd));
            size_t bodyLength = requestBuffer.size() - (headerEnd + 4);
            if (contentLength <= 0 || bodyLength >= static_cast<size_t>(contentLength)) {
                break;
            }
        }

        string response = handleHttpRequest(requestBuffer);
        send(clientSocket, response.c_str(), response.size(), 0);
        close(clientSocket);
    }
}

int main(int argc, char *argv[]) {
    if (argc > 1 && (string(argv[1]) == "--server" || string(argv[1]) == "server")) {
        runServerMode();
    } else {
        runConsoleMode();
    }
    return 0;
}
